#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_FIND_QUANTIFIERKERNEL_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_FIND_QUANTIFIERKERNEL_H_
#include <src/raze/vx/hw/configurable/mask/AllOf.h>
#include <src/raze/vx/hw/configurable/mask/AnyOf.h>
#include <src/raze/vx/hw/configurable/mask/NoneOf.h>
#include <src/raze/vx/hw/configurable/arithmetic/Convert.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/VlaRef.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

enum class quantifier_kind : u8 {
    any  = 0,
    all  = 1,
    none = 2
};

template <quantifier_kind Kind, class Traits, source Source, class Predicate, class Projection>
struct quantifier_kernel {
    using source_type = std::remove_cvref_t<Source>;
    using iterator_type = typename source_type::iterator_type;

    using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
    using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

    using vector_value_type = std::iter_value_t<unchecked_iterator_type>;

    static constexpr bool init_value = (Kind != quantifier_kind::any);
    static constexpr bool hit_value  = (Kind == quantifier_kind::any);
    static constexpr bool match_on_true = (Kind != quantifier_kind::all);

    source_type _source;
    unchecked_iterator_type _iterator;
    unchecked_sentinel_type _sentinel;
    raze_no_unique_address Predicate _predicate;
    raze_no_unique_address Projection _proj;
    bool _result = init_value;

    static consteval bool vectorizable() noexcept {
        return contiguous_source<source_type>
            && !traits::is_iterator_volatile_v<iterator_type>
            && vectorizable_projection<Projection, unchecked_iterator_type>
            && vectorizable_unary_predicate<Predicate, projected_simd_t<unchecked_iterator_type, Projection>>;
    }

    constexpr explicit quantifier_kernel(Source&& source, Predicate pred, Projection proj)
        : _source(std::forward<Source>(source)),
          _iterator(_source.ubegin()),
          _sentinel(_source.uend()),
          _predicate(std::move(pred)),
          _proj(std::move(proj))
    {}

    raze_always_inline constexpr void operator()(autovectorizable_tag)
        requires(contiguous_source<source_type> && !traits::is_iterator_volatile_v<iterator_type>)
    {
        auto [first, last] = source_type::to_raw_range(_iterator, _sentinel);

        for (; first != last; ++first) {
            const bool p = static_cast<bool>(algorithm::invoke(_predicate, algorithm::invoke(_proj, *first)));
            if (p == match_on_true) {
                _result = hit_value;
                break;
            }
        }

        source_type::from_ptr(_iterator, first);
    }

    raze_always_inline constexpr void operator()() {
        raze_disable_unrolling
        for (; _iterator != _sentinel; ++_iterator) {
            const bool p = static_cast<bool>(algorithm::invoke(_predicate, algorithm::invoke(_proj, *_iterator)));
            if (p == match_on_true) {
                _result = hit_value;
                return;
            }
        }
    }

    template <vectorizable_tag Tag>
    raze_always_inline bool operator()(Tag, sizetype aligned_size) {
        auto* ptr = algorithm::to_address(_iterator);
        const auto aligned_end = bytes_pointer_offset(ptr, aligned_size);

        raze_disable_unrolling do {
            const auto pred_mask = _predicate(_proj(vx::load<Tag>(ptr)));
            const bool triggered = [&]() raze_always_inline_lambda {
                if constexpr (Kind == quantifier_kind::all) return !vx::all_of(pred_mask);
                else return vx::any_of(pred_mask);
            }();
            if (triggered) {
                _result = hit_value;
                return false;
            }

            advance_bytes(ptr, sizeof(Tag));
        } while (ptr != aligned_end);

        source_type::from_ptr(_iterator, ptr);
        return true;
    }

    template <vectorizable_tag Tag>
    raze_always_inline void operator()(Tag, tail_mask_type auto const& ignore) {
        if (ignore.tail_bytes() == 0) return;

        const auto mask = vx::convert<vector_value_type>(
            _predicate(_proj(vx::load<Tag>[ignore](algorithm::to_address(_iterator)))));
        if constexpr (Kind == quantifier_kind::any) _result = vx::any_of[ignore](mask);
        else if constexpr (Kind == quantifier_kind::all) _result = vx::all_of[ignore](mask);
        else _result = vx::none_of[ignore](mask);
    }

    template <predicated_vector_tag Tag>
    raze_always_inline bool operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
        requires(vla_same_width_tag<Tag, Projection, iterator_type, vector_value_type>)
    {
        auto* ptr = algorithm::to_address(_iterator) + offset;
        const auto loaded = vx::load<Tag>[vx::safe][pg](ptr);
        decltype(auto) ref = vx::vla_wrap(loaded, pg);
        const auto mask = vx::convert<vector_value_type>(
            algorithm::invoke_pred(_predicate, algorithm::invoke_pred(_proj, ref)));

        const bool triggered = [&]() raze_always_inline_lambda {
            if constexpr (Kind == quantifier_kind::any) return vx::any_of[pg](mask);
            else if constexpr (Kind == quantifier_kind::all) return !vx::all_of[pg](mask);
            else return !vx::none_of[pg](mask);
        }();
        if (triggered) {
            _result = hit_value;
            return false;
        }
        return true;
    }

    raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
        requires(constexpr_sized_source<source_type>)
    {
        return source_type::static_size();
    }

    raze_nodiscard constexpr raze_always_inline auto size() const {
        return _source.size();
    }

    raze_nodiscard constexpr raze_always_inline bool result() const noexcept {
        return _result;
    }
};

__RAZE_ALGORITHM_NAMESPACE_END
#endif
