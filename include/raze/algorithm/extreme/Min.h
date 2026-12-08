#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MIN_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_MIN_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MIN_H_ 1
#endif
#include <raze/vx/Algorithm.h>
#include <src/raze/algorithm/RangesSize.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/DataSource.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/algorithm/Localize.h>
#include <initializer_list>
#include <optional>
#include <functional>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct min_t : Traits, dispatchable<min_t<Traits>> {
    template <source Source, class Comp, class Projection>
    struct kernel {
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
            else {
                _value.emplace(std::move(v));
            }
        }

        raze_always_inline constexpr void merge_value(value_type&& v) {
            if (!has_value()) {
                store_value(std::move(v));
                return;
            }
            if constexpr (use_flat_storage) {
                if (__RAZE_ALGORITHM_NS::invoke(_comp, __RAZE_ALGORITHM_NS::invoke(_proj, v), __RAZE_ALGORITHM_NS::invoke(_proj, _value)))
                    _value = std::move(v);
            }
            else {
                if (__RAZE_ALGORITHM_NS::invoke(_comp, __RAZE_ALGORITHM_NS::invoke(_proj, v), __RAZE_ALGORITHM_NS::invoke(_proj, *_value)))
                    *_value = std::move(v);
            }
        }

        constexpr explicit kernel(Source&& source, Comp comp, Projection proj)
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

            raze_vectorize for (sizetype i = 0; i < len; ++i)
                best = __RAZE_ALGORITHM_NS::invoke(comp, __RAZE_ALGORITHM_NS::invoke(proj, first[i]), __RAZE_ALGORITHM_NS::invoke(proj, best)) ? first[i] : best;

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
                if (__RAZE_ALGORITHM_NS::invoke(_comp, __RAZE_ALGORITHM_NS::invoke(_proj, *_iterator), __RAZE_ALGORITHM_NS::invoke(_proj, best)))
                    best = *_iterator;
            })

            store_value(std::move(best));
        }

        template <vectorizable_tag Tag>
        raze_always_inline void operator()(Tag, sizetype aligned_size) {
            constexpr auto alignment = align::template policy_for<0, Tag>;
            // Returning unprojected elements preserves original values; only identity projections can accumulate in vertical_min/max.
            constexpr bool identity_proj = std::same_as<
                std::remove_cvref_t<traits::function_unwrapped<meta::unwrap_lazy_callable_t<Projection>>>,
                std::identity>;
            auto* ptr = __RAZE_ALGORITHM_NS::to_address(_iterator);
            const auto aligned_end = bytes_pointer_offset(ptr, aligned_size);

            if constexpr (is_less_comparator<Comp, value_type> && identity_proj) {
                auto vmin = vx::load<Tag>[alignment](ptr);
                ptr += Tag::size();

                raze_disable_unrolling
                while (ptr != aligned_end) {
                    vmin = vx::vertical_min(vmin, vx::load<Tag>[alignment](ptr));
                    ptr += Tag::size();
                }

                merge_value(vx::horizontal_min(vmin));
            }
            else if constexpr (is_greater_comparator<Comp, value_type> && identity_proj) {
                auto vmin = vx::load<Tag>[alignment](ptr);
                ptr += Tag::size();

                raze_disable_unrolling
                while (ptr != aligned_end) {
                    vmin = vx::vertical_max(vmin, vx::load<Tag>[alignment](ptr));
                    ptr += Tag::size();
                }

                merge_value(vx::horizontal_max(vmin));
            }
            else {
                auto vmin = vx::load<Tag>[alignment](ptr);
                auto pmin = _proj(vmin);
                ptr += Tag::size();

                raze_disable_unrolling
                while (ptr != aligned_end) {
                    const auto loaded = vx::load<Tag>[alignment](ptr);
                    const auto ploaded = _proj(loaded);
                    const auto better = _comp(ploaded, pmin);
                    vmin = vx::select(vx::convert<value_type>(better), loaded, vmin);
                    pmin = vx::select(better, ploaded, pmin);
                    ptr += Tag::size();
                }

                merge_value(vx::fold(vmin, [comp = _comp, proj = _proj](const auto& x, const auto& y) raze_always_inline_lambda {
                    return vx::select(vx::convert<value_type>(comp(proj(y), proj(x))), y, x);
                }));
            }

            source_type::from_ptr(_iterator, ptr);
        }

        template <predicated_vector_tag Tag>
        raze_always_inline void operator()(predicated_tag, Tag)
            requires(vla_same_width_tag<Tag, Projection, iterator_type, value_type>)
        {
            constexpr auto alignment = align::template policy_for<0, Tag>;
            constexpr bool identity_proj = std::same_as<
                std::remove_cvref_t<traits::function_unwrapped<meta::unwrap_lazy_callable_t<Projection>>>,
                std::identity>;
            auto* const ptr = __RAZE_ALGORITHM_NS::to_address(_iterator);
            const sizetype count = _source.size() / sizeof(value_type);

            auto vmin = vx::broadcast<Tag>(*ptr);

            if constexpr (is_less_comparator<Comp, value_type> && identity_proj) {
                __RAZE_ALGORITHM_NS::for_each_predicated<Tag>(count, [&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
                    const auto loaded = vx::load<Tag>[vx::safe][pg][alignment](ptr + offset);
                    vmin = vx::select(pg, vx::vertical_min(vmin, loaded), vmin);
                });

                merge_value(vx::horizontal_min(vmin));
            }
            else if constexpr (is_greater_comparator<Comp, value_type> && identity_proj) {
                __RAZE_ALGORITHM_NS::for_each_predicated<Tag>(count, [&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
                    const auto loaded = vx::load<Tag>[vx::safe][pg][alignment](ptr + offset);
                    vmin = vx::select(pg, vx::vertical_max(vmin, loaded), vmin);
                });

                merge_value(vx::horizontal_max(vmin));
            }
            else {
                auto pmin = __RAZE_ALGORITHM_NS::invoke_pred(_proj, vmin);
                using proj_value_type = typename vx::__elem_value_type<std::remove_cvref_t<decltype(pmin)>>::type;

                __RAZE_ALGORITHM_NS::for_each_predicated<Tag>(count, [&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
                    const auto loaded = vx::load<Tag>[vx::safe][pg][alignment](ptr + offset);
                    const auto ploaded = __RAZE_ALGORITHM_NS::invoke_pred(_proj, loaded);
                    const auto pg_proj = vx::convert<proj_value_type>(pg);
                    const auto better = vx::bit_and(__RAZE_ALGORITHM_NS::invoke_pred(_comp, ploaded, pmin), pg_proj);
                    vmin = vx::select(vx::convert<value_type>(better), loaded, vmin);
                    pmin = vx::select(better, ploaded, pmin);
                });

                merge_value(vx::fold(vmin, [comp = _comp, proj = _proj](const auto& x, const auto& y) raze_always_inline_lambda {
                    return vx::select(vx::convert<value_type>(__RAZE_ALGORITHM_NS::invoke_pred(
                        comp, __RAZE_ALGORITHM_NS::invoke_pred(proj, y), __RAZE_ALGORITHM_NS::invoke_pred(proj, x))), y, x);
                }));
            }

            source_type::from_ptr(_iterator, __RAZE_ALGORITHM_NS::to_address(_sentinel));
        }

        raze_nodiscard constexpr raze_always_inline std::optional<value_type> result() const {
            if constexpr (use_flat_storage)
                return _has_value ? std::optional<value_type>{std::in_place, _value} : std::nullopt;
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

    template <std::input_iterator It, std::sentinel_for<It> Sent,
        class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline std::optional<std::iter_value_t<It>>
    operator()(It first, Sent last, Comp comp = {}, Projection proj = {}) const
        requires(std::indirect_strict_weak_order<Comp, std::projected<It, Projection>>)
    {
        return this->dispatch(get_source(std::move(first), std::move(last)),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }

    template <std::ranges::input_range R,
        class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline std::optional<std::ranges::range_value_t<R>>
    operator()(R&& r, Comp comp = {}, Projection proj = {}) const
        requires(!std::same_as<std::remove_cvref_t<R>, std::initializer_list<std::ranges::range_value_t<R>>> &&
            std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Projection>>)
    {
        return this->dispatch(get_source(std::forward<R>(r)),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }

    template <class T, class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline std::optional<T>
    operator()(std::initializer_list<T> ilist, Comp comp = {}, Projection proj = {}) const
        requires(std::indirect_strict_weak_order<Comp, std::projected<const T*, Projection>>)
    {
        return this->dispatch(get_source(ilist.begin(), ilist.end()),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }
};

/**
 * @ingroup raze_algo_extreme
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Returns the smallest element in a range.
 *
 * 1) Finds the smallest element in the range `[first, last)` according to the comparator `comp`
 *    after applying the projection `proj`.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `min(std::ranges::begin(r), std::ranges::end(r), comp, proj)`.
 *
 * 3) Same as (1), operating on `std::initializer_list<T>`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent,
 *           class Comp = std::less<>, class Projection = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<It, Projection>>)
 * constexpr std::optional<std::iter_value_t<It>>
 * min( It first, Sent last, Comp comp = {}, Projection proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R,
 *           class Comp = std::less<>, class Projection = std::identity >
 *   requires(!std::same_as<std::remove_cvref_t<R>, std::initializer_list<std::ranges::range_value_t<R>>> &&
 *            std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Projection>>)
 * constexpr std::optional<std::ranges::range_value_t<R>>
 * min( R&& r, Comp comp = {}, Projection proj = {} );
 *
 * // (3) Initializer-list overload
 * template< class T, class Comp = std::less<>, class Projection = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<const T*, Projection>>)
 * constexpr std::optional<T>
 * min( std::initializer_list<T> ilist, Comp comp = {}, Projection proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the range of elements to examine
 * - `r`             - the range of elements to examine
 * - `ilist`         - initializer list with the values to compare
 * - `comp`          - comparison function object returning `true` if the first argument is less than the second (defaults to `std::less<>`)
 * - `proj`          - projection to apply to the elements (defaults to `std::identity`)
 *
 * ### Return value
 * A `std::optional` holding a copy of the smallest element in the range, or `std::nullopt` if the range is empty.
 * If several elements are equivalent to the smallest element, returns a copy of the first such element.
 *
 * ### Complexity
 * Linear in `N = std::ranges::distance(first, last)` (or `std::ranges::distance(r)`):
 * `max(N - 1, 0)` comparisons in the scalar path, or `O(N / W)` vector comparisons in the explicit SIMD path.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **Defaults:** `raze::options::unroll<4>`.
 * - **`raze::options::aligned<N>`:** Declares alignment for the contiguous range (1 range).
 * - **Auto-vectorization:** Provides an `autovec` kernel (see @ref autovec_behavior).
 *
 * ### Notes
 * - Explicit `raze::vx` SIMD uses hardware `vertical_min`/`horizontal_min` for standard comparators
 *   (`std::less`/`std::greater`) with identity projection, and vector `vx::fold` for custom vectorizable
 *   comparators or projections.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/extreme/Min.h>
 *
 * int main() {
 *     const std::vector<int> v{3, 1, -14, 1, 5, 9};
 *
 *     if (auto m = raze::algorithm::min(v))
 *         std::cout << "Min: " << *m << '\n';
 *
 *     std::cout << "Init list min: " << *raze::algorithm::min({7, 2, -5, 4}) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * Min: -14
 * Init list min: -5
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::max`
 * - `raze::algorithm::minmax`
 * - `raze::algorithm::min_element`
*/
constexpr inline auto min = options::function_with_traits<min_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_MIN_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/extreme/Min.h>
#  define RAZE_ALGO_TPL    min_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_MIN_H_ 1
#endif
