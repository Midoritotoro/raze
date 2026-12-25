#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_EXTREME_EXTREMECOMMON_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_EXTREME_EXTREMECOMMON_H_
#include <raze/vx/Algorithm.h>
#include <src/raze/math/MinMax.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/math/IntegralTypesConversions.h>
#include <functional>
#include <optional>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <bool IsMax, class Comp, class A, class B>
raze_always_inline constexpr bool extreme_is_better(Comp& comp, A&& cand, B&& best) {
    if constexpr (IsMax) return static_cast<bool>(algorithm::invoke(comp, std::forward<B>(best), std::forward<A>(cand)));
    else return static_cast<bool>(algorithm::invoke(comp, std::forward<A>(cand), std::forward<B>(best)));
}

template <bool IsMax, class Comp, class V>
raze_always_inline auto extreme_better_mask(Comp& comp, const V& curr, const V& best) {
    if constexpr (IsMax) return comp(best, curr);
    else return comp(curr, best);
}

template <bool IsMax, class Comp, class V>
raze_always_inline auto extreme_better_mask_pred(Comp& comp, const V& curr, const V& best) {
    if constexpr (IsMax) return algorithm::invoke_pred(comp, best, curr);
    else return algorithm::invoke_pred(comp, curr, best);
}

template <bool IsMax, class Comp, class ProjSample, class BestVals>
raze_always_inline ProjSample extreme_portion_best(const BestVals& best_vals, Comp& comp) {
    if constexpr (!IsMax) {
        if constexpr (is_less_comparator<Comp, ProjSample>) return vx::horizontal_min(best_vals);
        else if constexpr (is_greater_comparator<Comp, ProjSample>) return vx::horizontal_max(best_vals);
        else
            return vx::fold(best_vals, [comp](const auto& x, const auto& y) raze_always_inline_lambda {
                return vx::select(algorithm::invoke_pred(comp, y, x), y, x);
            });
    }
    else {
        if constexpr (is_less_comparator<Comp, ProjSample>) return vx::horizontal_max(best_vals);
        else if constexpr (is_greater_comparator<Comp, ProjSample>) return vx::horizontal_min(best_vals);
        else
            return vx::fold(best_vals, [comp](const auto& x, const auto& y) raze_always_inline_lambda {
                return vx::select(algorithm::invoke_pred(comp, x, y), y, x);
            });
    }
}

template <class Comp, class ProjTag, class ProjSample>
raze_always_inline typename ProjTag::mask_type extreme_eq_mask(
    const ProjTag& vals, ProjSample target, Comp& comp)
{
    if constexpr (is_less_comparator<Comp, ProjSample> || is_greater_comparator<Comp, ProjSample>) return (vals == target);
    else {
        const ProjTag target_vec(target);
        return (!comp(vals, target_vec)) & (!comp(target_vec, vals));
    }
}

template <class Comp, class ProjTag, class ProjSample, class Vals, class ValidProjMask>
raze_always_inline auto extreme_eq_mask_pred(
    const Vals& vals, ProjSample target, Comp& comp, const ValidProjMask& valid_proj_mask)
{
    if constexpr (is_less_comparator<Comp, ProjSample> || is_greater_comparator<Comp, ProjSample>)
        return vx::bit_and(vx::is_equal(vals, target), valid_proj_mask);
    else {
        const auto target_vec = vx::broadcast<ProjTag>(target);
        return vx::bit_and(
            vx::bit_and(vx::bit_not(algorithm::invoke_pred(comp, vals, target_vec)),
                        vx::bit_not(algorithm::invoke_pred(comp, target_vec, vals))),
            valid_proj_mask);
    }
}

template <bool UseMin, class V>
raze_always_inline V extreme_vertical(const V& a, const V& b) {
    if constexpr (UseMin) return vx::vertical_min(a, b);
    else                  return vx::vertical_max(a, b);
}

template <bool UseMin, class V>
raze_always_inline auto extreme_horizontal(const V& v) {
    if constexpr (UseMin) return vx::horizontal_min(v);
    else                  return vx::horizontal_max(v);
}

template <class Ptr, class IndexTag, class BestIdxs, class EqMask>
raze_always_inline Ptr extreme_extract_best_ptr(
    Ptr portion_begin, const BestIdxs& best_idxs, const EqMask& eq_mask, sizetype lanes)
{
    using unsigned_t = typename IndexTag::value_type;
    const auto idx_eq_mask = vx::convert<unsigned_t>(eq_mask);
    const auto masked_idxs = vx::select(idx_eq_mask, best_idxs, vx::all_bits<IndexTag>());
    const auto min_idx = vx::horizontal_min(masked_idxs);
    const auto h_pos = vx::find_first_set[vx::not_null](masked_idxs == min_idx);
    return portion_begin + static_cast<sizetype>(min_idx) * lanes + static_cast<sizetype>(h_pos);
}

template <class Ptr, class IndexTag, class BestIdxs, class EqMask, class ValidMask>
raze_always_inline Ptr extreme_extract_best_ptr_pred(
    Ptr portion_begin, const BestIdxs& best_idxs, const EqMask& eq_mask, const ValidMask& valid_mask, sizetype lanes)
{
    using unsigned_t = typename IndexTag::value_type;
    const auto idx_eq_mask = vx::convert<unsigned_t>(eq_mask);
    const auto masked_idxs = vx::select(idx_eq_mask, best_idxs, vx::all_bits<IndexTag>());
    const auto min_idx = vx::horizontal_min(masked_idxs);
    const auto h_pos = vx::find_first_set[vx::not_null][valid_mask](vx::is_equal(masked_idxs, min_idx));
    return portion_begin + static_cast<sizetype>(min_idx) * lanes + static_cast<sizetype>(h_pos);
}

template <bool IsMax, class Traits, source Source, class Comp, class Projection>
struct extreme_val_kernel {
    using source_type = std::remove_cvref_t<Source>;
    using iterator_type = typename source_type::iterator_type;

    using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
    using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

    using value_type = std::iter_value_t<unchecked_iterator_type>;
    using vector_value_type = value_type;
    using align = options::alignments<Traits, 1>;

    static consteval bool vectorizable() noexcept {
        return contiguous_source<source_type> &&
            !traits::is_iterator_volatile_v<iterator_type> &&
            vectorizable_projection<Projection, unchecked_iterator_type> &&
            vectorizable_binary_predicate<Comp, projected_simd_t<unchecked_iterator_type, Projection>>;
    }

    static constexpr bool use_flat_storage = std::is_trivially_default_constructible_v<value_type> &&
        std::is_trivially_destructible_v<value_type>;

    using storage_type = std::conditional_t<use_flat_storage, value_type, std::optional<value_type>>;
    struct empty_flag {};

    raze_no_unique_address source_type _source;
    unchecked_iterator_type _iterator;
    raze_no_unique_address unchecked_sentinel_type _sentinel;
    raze_no_unique_address Comp _comp;
    raze_no_unique_address Projection _proj;
    raze_no_unique_address storage_type _value{};
    raze_no_unique_address std::conditional_t<use_flat_storage, bool, empty_flag> _has_value{};

    raze_nodiscard constexpr raze_always_inline bool has_value() const noexcept {
        if constexpr (use_flat_storage) return _has_value;
        else return _value.has_value();
    }

    raze_nodiscard constexpr raze_always_inline value_type take_value() {
        if constexpr (use_flat_storage) return std::move(_value);
        else return std::move(*_value);
    }

    raze_always_inline constexpr void store_value(value_type&& v) {
        if constexpr (use_flat_storage) {
            _value = std::move(v);
            _has_value = true;
        }
        else _value.emplace(std::move(v));
    }

    raze_always_inline constexpr void merge_value(value_type&& v) {
        if (!has_value()) {
            store_value(std::move(v));
            return;
        }
        if constexpr (use_flat_storage) {
            if (extreme_is_better<IsMax>(_comp, algorithm::invoke(_proj, v), algorithm::invoke(_proj, _value))) _value = std::move(v);
        }
        else {
            if (extreme_is_better<IsMax>(_comp, algorithm::invoke(_proj, v), algorithm::invoke(_proj, *_value))) *_value = std::move(v);
        }
    }

    constexpr explicit extreme_val_kernel(Source&& source, Comp comp, Projection proj)
        : _source(std::forward<Source>(source)),
          _iterator(_source.ubegin()),
          _sentinel(_source.uend()),
          _comp(std::move(comp)),
          _proj(std::move(proj))
    {}

    raze_nodiscard constexpr raze_always_inline bool exit() const {
        return _iterator == _sentinel;
    }

    raze_nodiscard constexpr raze_always_inline std::optional<value_type> default_result() const noexcept {
        return std::nullopt;
    }

    raze_nodiscard constexpr raze_always_inline ::raze::algorithm::mt_optional<value_type> mt_default_result() const noexcept {
        return {};
    }

    raze_always_inline constexpr void operator()(autovectorizable_tag)
        requires(contiguous_source<source_type> && !traits::is_iterator_volatile_v<iterator_type>)
    {
        auto [first, last] = source_type::to_raw_range(_iterator, _sentinel);
        first = align::template assume<0>(first);

        auto [comp, proj] = localize(_comp, _proj);

        value_type best = *first;
        ++first;

        const sizetype len = last - first;

        for (sizetype i = 0; i < len; ++i)
            best = extreme_is_better<IsMax>(comp, algorithm::invoke(proj, first[i]), algorithm::invoke(proj, best)) ? first[i] : best;

        store_value(std::move(best));
        source_type::from_ptr(_iterator, last);
    }

    raze_always_inline constexpr void operator()() {
        if (_iterator == _sentinel) return;

        value_type best = [&]() -> value_type {
            if (has_value()) return take_value();
            value_type first_val = *_iterator;
            ++_iterator;
            return first_val;
        }();

        raze_novec_loop((; _iterator != _sentinel; ++_iterator), {
            if (extreme_is_better<IsMax>(_comp, algorithm::invoke(_proj, *_iterator), algorithm::invoke(_proj, best))) best = *_iterator;
        })

        store_value(std::move(best));
    }

    template <vectorizable_tag Tag>
    raze_always_inline void operator()(Tag, sizetype aligned_size) {
        constexpr auto alignment = align::template policy_for<0, Tag>;
        constexpr bool identity_proj = meta::target_identity_like<
            traits::function_unwrapped<meta::unwrap_lazy_callable_t<Projection>>>;
        auto* ptr = algorithm::to_address(_iterator);
        const auto aligned_end = bytes_pointer_offset(ptr, aligned_size);

        constexpr bool use_vertical_min = (!IsMax && is_less_comparator<Comp, value_type>) ||
                                          (IsMax && is_greater_comparator<Comp, value_type>);
        constexpr bool use_vertical_max = (!IsMax && is_greater_comparator<Comp, value_type>) ||
                                          (IsMax && is_less_comparator<Comp, value_type>);

        if constexpr ((use_vertical_min || use_vertical_max) && identity_proj) {
            auto vbest = vx::load<Tag>[alignment](ptr);
            ptr += Tag::size();

            if constexpr (std::floating_point<value_type>) {
                raze_disable_unrolling
                while (ptr != aligned_end) {
                    const auto loaded = vx::load<Tag>[alignment](ptr);
#if defined(raze_processor_x86)
                    vbest = extreme_vertical<use_vertical_min>(loaded, vbest);
#else
                    vbest = vx::select(extreme_better_mask<IsMax>(_comp, loaded, vbest), loaded, vbest);
#endif
                    ptr += Tag::size();
                }

                for (sizetype i = 0; i < Tag::size(); ++i)
                    merge_value(vbest[i]);
            }
            else {
                raze_disable_unrolling
                while (ptr != aligned_end) {
                    vbest = extreme_vertical<use_vertical_min>(vbest, vx::load<Tag>[alignment](ptr));
                    ptr += Tag::size();
                }

                merge_value(extreme_horizontal<use_vertical_min>(vbest));
            }
        }
        else {
            auto vbest = vx::load<Tag>[alignment](ptr);
            auto pbest = _proj(vbest);
            using idx_vec_t = vx::simd<u64, vx::resize_abi_t<vx::abi_t<Tag>, Tag::size()>>;
            auto vbest_idx = vx::zero<idx_vec_t>();
            auto vcurr_idx = vx::broadcast<idx_vec_t>(u64(1));
            const auto vone = vx::broadcast<idx_vec_t>(u64(1));
            ptr += Tag::size();

            raze_disable_unrolling
            while (ptr != aligned_end) {
                const auto loaded = vx::load<Tag>[alignment](ptr);
                const auto ploaded = _proj(loaded);
                const auto better = extreme_better_mask<IsMax>(_comp, ploaded, pbest);
                vbest = vx::select(vx::convert<value_type>(better), loaded, vbest);
                pbest = vx::select(better, ploaded, pbest);
                vbest_idx = vx::select(vx::convert<u64>(better), vcurr_idx, vbest_idx);
                vcurr_idx += vone;
                ptr += Tag::size();
            }

            using proj_value_type = typename decltype(pbest)::value_type;
            sizetype best_lane = 0;
            u64 best_chunk = vbest_idx[0];
            proj_value_type best_p = pbest[0];
            for (sizetype i = 1; i < Tag::size(); ++i) {
                const proj_value_type cand_p = pbest[i];
                const u64 cand_chunk = vbest_idx[i];
                if (extreme_is_better<IsMax>(_comp, cand_p, best_p) ||
                    (!extreme_is_better<IsMax>(_comp, best_p, cand_p) && cand_chunk < best_chunk))
                {
                    best_lane = i;
                    best_chunk = cand_chunk;
                    best_p = cand_p;
                }
            }
            merge_value(vbest[best_lane]);
        }

        source_type::from_ptr(_iterator, ptr);
    }

    template <predicated_vector_tag Tag>
    raze_always_inline void operator()(predicated_tag, Tag)
        requires(vla_same_width_tag<Tag, Projection, iterator_type, value_type>)
    {
        constexpr auto alignment = align::template policy_for<0, Tag>;
        constexpr bool identity_proj = meta::target_identity_like<
            traits::function_unwrapped<meta::unwrap_lazy_callable_t<Projection>>>;
        auto* const ptr = algorithm::to_address(_iterator);
        const sizetype count = _source.size() / sizeof(value_type);

        constexpr bool use_vertical_min = (!IsMax && is_less_comparator<Comp, value_type>) ||
                                          (IsMax && is_greater_comparator<Comp, value_type>);
        constexpr bool use_vertical_max = (!IsMax && is_greater_comparator<Comp, value_type>) ||
                                          (IsMax && is_less_comparator<Comp, value_type>);

        auto vbest = vx::broadcast<Tag>(*ptr);

        if constexpr ((use_vertical_min || use_vertical_max) && identity_proj) {
            algorithm::for_each_predicated<Tag>(count, [&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
                const auto loaded = vx::load<Tag>[vx::safe][pg][alignment](ptr + offset);
                if constexpr (use_vertical_min) vbest = vx::vertical_min[pg][vbest](vbest, loaded);
                else                            vbest = vx::vertical_max[pg][vbest](vbest, loaded);
            });

            merge_value(extreme_horizontal<use_vertical_min>(vbest));
        }
        else {
            auto pbest = algorithm::invoke_pred(_proj, vbest);
            using proj_value_type = typename vx::__elem_value_type<std::remove_cvref_t<decltype(pbest)>>::type;

            algorithm::for_each_predicated<Tag>(count, [&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
                const auto loaded = vx::load<Tag>[vx::safe][pg][alignment](ptr + offset);
                const auto ploaded = algorithm::invoke_pred(_proj, loaded);
                const auto pg_proj = vx::convert<proj_value_type>(pg);
                const auto better = vx::bit_and(extreme_better_mask_pred<IsMax>(_comp, ploaded, pbest), pg_proj);
                vbest = vx::select(vx::convert<value_type>(better), loaded, vbest);
                pbest = vx::select(better, ploaded, pbest);
            });

            merge_value(vx::fold(vbest, [comp = _comp, proj = _proj](const auto& x, const auto& y) raze_always_inline_lambda {
                return vx::select(vx::convert<value_type>(extreme_better_mask_pred<IsMax>(
                    comp, algorithm::invoke_pred(proj, y), algorithm::invoke_pred(proj, x))), y, x);
            }));
        }

        source_type::from_ptr(_iterator, algorithm::to_address(_iterator) + static_cast<sizetype>(algorithm::iter_distance(_iterator, _sentinel)));
    }

    raze_nodiscard constexpr raze_always_inline std::optional<value_type> result() const {
        if constexpr (use_flat_storage) return _has_value ? std::optional<value_type>{std::in_place, _value} : std::nullopt;
        else return _value;
    }

    raze_nodiscard constexpr raze_always_inline ::raze::algorithm::mt_optional<value_type> mt_result() const noexcept {
        if constexpr (use_flat_storage)
            return _has_value ? ::raze::algorithm::mt_optional<value_type>{ _value, true } : ::raze::algorithm::mt_optional<value_type>{};
        else
            return _value.has_value() ? ::raze::algorithm::mt_optional<value_type>{ *_value, true } : ::raze::algorithm::mt_optional<value_type>{};
    }

    raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
        requires(constexpr_sized_source<source_type>)
    {
        return source_type::static_size();
    }

    raze_nodiscard constexpr raze_always_inline auto size() const {
        return _source.size();
    }

    constexpr void expects() const {
        align::verify(_source);
    }
};

template <bool IsMax, class Traits, source Source, class Comp, class Projection>
struct extreme_element_kernel {
    using source_type = std::remove_cvref_t<Source>;
    using iterator_type = typename source_type::iterator_type;

    using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
    using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

    using value_type = std::iter_value_t<unchecked_iterator_type>;
    using vector_value_type = value_type;
    using align = options::alignments<Traits, 1>;

    static consteval bool vectorizable() noexcept {
        return contiguous_source<source_type> &&
            !traits::is_iterator_volatile_v<iterator_type> &&
            vectorizable_projection<Projection, unchecked_iterator_type> &&
            vectorizable_binary_predicate<Comp, projected_simd_t<unchecked_iterator_type, Projection>>;
    }

    raze_no_unique_address source_type _source;
    unchecked_iterator_type _iterator;
    raze_no_unique_address unchecked_sentinel_type _sentinel;
    raze_no_unique_address Comp _comp;
    raze_no_unique_address Projection _proj;
    unchecked_iterator_type _best;

    constexpr explicit extreme_element_kernel(Source&& source, Comp comp, Projection proj)
        : _source(std::forward<Source>(source)),
          _iterator(_source.ubegin()),
          _sentinel(_source.uend()),
          _comp(std::move(comp)),
          _proj(std::move(proj)),
          _best(_iterator)
    {}

    raze_nodiscard constexpr raze_always_inline bool exit() const {
        return _iterator == _sentinel;
    }

    raze_nodiscard constexpr raze_always_inline iterator_type default_result() const {
        return _source.wrap(_iterator);
    }

    raze_always_inline constexpr void operator()() {
        if (_iterator == _sentinel) return;

        auto it = _iterator;
        auto best = _best;
        if (it == best) ++it;

        raze_novec_loop((; it != _sentinel; ++it), {
            if (extreme_is_better<IsMax>(_comp, algorithm::invoke(_proj, *it), algorithm::invoke(_proj, *best))) best = it;
        })

        _best = std::move(best);
        _iterator = std::move(it);
    }

    template <vectorizable_tag Tag>
    raze_always_inline void operator()(Tag, sizetype aligned_size) {
        using unsigned_t = typename IntegerForSizeof<value_type>::Unsigned;
        using index_simd_t = vx::simd<unsigned_t, vx::abi_t<Tag>>;

        constexpr auto alignment = align::template policy_for<0, Tag>;
        auto* ptr = algorithm::to_address(_iterator);
        auto* best_ptr = algorithm::to_address(_best);

        constexpr bool needs_chunking = sizeof(unsigned_t) < sizeof(sizetype);
        constexpr sizetype max_portion_bytes = needs_chunking
            ? static_cast<sizetype>(math::max_limit<unsigned_t>()) * sizeof(Tag)
            : math::max_limit<sizetype>();

        while (aligned_size > 0) {
            const auto portion_bytes = needs_chunking
                ? math::min(max_portion_bytes, aligned_size)
                : aligned_size;
            aligned_size -= portion_bytes;

            auto* portion_begin = ptr;
            const auto stop_at = bytes_pointer_offset(ptr, portion_bytes);

            auto best_vals = _proj(vx::load<Tag>[alignment](ptr));
            using ProjTag = decltype(best_vals);
            using proj_value_type = typename ProjTag::value_type;

            auto best_idxs = vx::zero<index_simd_t>();
            sizetype blk = 0;

            ptr += Tag::size();

            raze_disable_unrolling
            while (ptr != stop_at) {
                ++blk;
                const auto curr_vals = _proj(vx::load<Tag>[alignment](ptr));
                const auto better = extreme_better_mask<IsMax>(_comp, curr_vals, best_vals);

                if (vx::any_of(better)) {
                    const auto curr_idxs = index_simd_t(static_cast<unsigned_t>(blk));
                    best_idxs = vx::select(vx::convert<unsigned_t>(better), curr_idxs, best_idxs);
                    best_vals = vx::select(better, curr_vals, best_vals);
                }

                ptr += Tag::size();
            }

            const proj_value_type portion_best = extreme_portion_best<IsMax, Comp, proj_value_type>(best_vals, _comp);

            if (extreme_is_better<IsMax>(_comp, portion_best, algorithm::invoke(_proj, *best_ptr))) {
                const auto eq_mask = extreme_eq_mask(best_vals, portion_best, _comp);

                if (vx::any_of(eq_mask))
                    best_ptr = extreme_extract_best_ptr<decltype(portion_begin), index_simd_t>(
                        portion_begin, best_idxs, eq_mask, Tag::size());
            }
        }

        source_type::from_ptr(_iterator, ptr);
        source_type::from_ptr(_best, best_ptr);
    }

    template <predicated_vector_tag Tag>
    raze_always_inline void operator()(predicated_tag, Tag)
        requires(vla_same_width_tag<Tag, Projection, iterator_type, value_type>)
    {
        using unsigned_t = typename IntegerForSizeof<value_type>::Unsigned;
        using IndexTag = vx::rebind_tag_t<unsigned_t, Tag>;
        using ProjSample = std::decay_t<decltype(algorithm::invoke(_proj, *algorithm::to_address(_iterator)))>;
        using ProjTag = vx::rebind_tag_t<ProjSample, Tag>;

        constexpr auto alignment = align::template policy_for<0, Tag>;
        const sizetype lanes = vx::size<Tag>();
        auto* ptr = algorithm::to_address(_iterator);
        auto* best_ptr = algorithm::to_address(_best);
        sizetype remaining = _source.size() / sizeof(value_type);

        const bool needs_chunking = sizeof(unsigned_t) < sizeof(sizetype);
        const sizetype max_portion_elems = needs_chunking
            ? static_cast<sizetype>(math::max_limit<unsigned_t>()) * lanes
            : math::max_limit<sizetype>();

        while (remaining > 0) {
            const auto portion_count = needs_chunking
                ? math::min(max_portion_elems, remaining)
                : remaining;
            remaining -= portion_count;

            auto* portion_begin = ptr;
            const auto raw_valid = [&]() raze_always_inline_lambda {
                if constexpr (vx::vla_tag_type<Tag>) return vx::vla_first_n<Tag>(portion_count);
                else return vx::first_n(portion_count, options::as<typename Tag::mask_type>());
            }();
            const typename Tag::mask_type valid_mask{ raw_valid };
            const auto valid_proj_mask = vx::convert<ProjSample>(valid_mask);

            auto best_vals = vx::broadcast<ProjTag>(algorithm::invoke(_proj, *portion_begin));
            auto best_idxs = vx::zero<IndexTag>();
            auto curr_idxs = vx::zero<IndexTag>();

            algorithm::for_each_predicated<Tag>(portion_count, [&](sizetype chunk_off, const typename Tag::mask_type& pg) raze_always_inline_lambda {
                const auto curr_vals = algorithm::invoke_pred(_proj, vx::load<Tag>[vx::safe][pg][alignment](portion_begin + chunk_off));
                const auto better = vx::bit_and(extreme_better_mask_pred<IsMax>(_comp, curr_vals, best_vals), vx::convert<ProjSample>(pg));

                best_idxs = vx::select(vx::convert<unsigned_t>(better), curr_idxs, best_idxs);
                best_vals = vx::select(better, curr_vals, best_vals);
                curr_idxs = vx::add(curr_idxs, static_cast<unsigned_t>(1));
            });
            ptr += portion_count;

            const ProjSample portion_best = extreme_portion_best<IsMax, Comp, ProjSample>(best_vals, _comp);

            if (extreme_is_better<IsMax>(_comp, portion_best, algorithm::invoke(_proj, *best_ptr))) {
                const auto eq_mask = extreme_eq_mask_pred<Comp, ProjTag>(best_vals, portion_best, _comp, valid_proj_mask);

                if (vx::any_of[valid_mask](eq_mask))
                    best_ptr = extreme_extract_best_ptr_pred<decltype(portion_begin), IndexTag>(
                        portion_begin, best_idxs, eq_mask, valid_mask, lanes);
            }
        }

        source_type::from_ptr(_iterator, algorithm::to_address(_iterator) + static_cast<sizetype>(algorithm::iter_distance(_iterator, _sentinel)));
        source_type::from_ptr(_best, best_ptr);
    }

    raze_nodiscard constexpr raze_always_inline iterator_type result() const {
        return _source.wrap(_best);
    }

    raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
        requires(constexpr_sized_source<source_type>)
    {
        return source_type::static_size();
    }

    raze_nodiscard constexpr raze_always_inline auto size() const {
        return _source.size();
    }

    constexpr void expects() const {
        align::verify(_source);
    }
};

__RAZE_ALGORITHM_NAMESPACE_END
#endif
