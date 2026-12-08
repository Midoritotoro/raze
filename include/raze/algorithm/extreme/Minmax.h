#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MINMAX_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_MINMAX_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MINMAX_H_ 1
#endif
#include <raze/vx/Algorithm.h>
#include <src/raze/algorithm/RangesSize.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/DataSource.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/algorithm/Localize.h>
#include <algorithm>
#include <initializer_list>
#include <optional>
#include <functional>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct minmax_t : Traits, dispatchable<minmax_t<Traits>> {
    template <source Source, class Comp, class Projection>
    struct kernel {
        using source_type = std::remove_cvref_t<Source>;
        using iterator_type = typename source_type::iterator_type;

        using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
        using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

        using value_type = std::iter_value_t<unchecked_iterator_type>;
        using result_type = std::ranges::minmax_result<value_type>;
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

        using storage_type = std::conditional_t<use_flat_storage, result_type, std::optional<result_type>>;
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

        raze_nodiscard constexpr raze_always_inline result_type take_value() {
            if constexpr (use_flat_storage) return std::move(_value);
            else return std::move(*_value);
        }

        raze_always_inline constexpr void store_value(result_type&& v) {
            if constexpr (use_flat_storage) {
                _value = std::move(v);
                _has_value = true;
            }
            else {
                _value.emplace(std::move(v));
            }
        }

        raze_always_inline constexpr void merge_value(result_type&& v) {
            if (!has_value()) {
                store_value(std::move(v));
                return;
            }
            if constexpr (use_flat_storage) {
                if (__RAZE_ALGORITHM_NS::invoke(_comp, __RAZE_ALGORITHM_NS::invoke(_proj, v.min), __RAZE_ALGORITHM_NS::invoke(_proj, _value.min)))
                    _value.min = std::move(v.min);
                if (!__RAZE_ALGORITHM_NS::invoke(_comp, __RAZE_ALGORITHM_NS::invoke(_proj, v.max), __RAZE_ALGORITHM_NS::invoke(_proj, _value.max)))
                    _value.max = std::move(v.max);
            }
            else {
                if (__RAZE_ALGORITHM_NS::invoke(_comp, __RAZE_ALGORITHM_NS::invoke(_proj, v.min), __RAZE_ALGORITHM_NS::invoke(_proj, _value->min)))
                    _value->min = std::move(v.min);
                if (!__RAZE_ALGORITHM_NS::invoke(_comp, __RAZE_ALGORITHM_NS::invoke(_proj, v.max), __RAZE_ALGORITHM_NS::invoke(_proj, _value->max)))
                    _value->max = std::move(v.max);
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

        raze_nodiscard constexpr raze_always_inline std::optional<result_type> default_result() const noexcept {
            return std::nullopt;
        }

        raze_nodiscard constexpr raze_always_inline ::raze::algorithm::mt_optional<result_type> mt_default_result() const noexcept {
            return {};
        }

        raze_always_inline constexpr void operator()(autovectorizable_tag)
            requires(contiguous_source<source_type> && !traits::is_iterator_volatile_v<iterator_type>)
        {
            auto [first, last] = source_type::to_raw_range(_iterator, _sentinel);
            first = align::template assume<0>(first);

            auto [comp, proj] = localize(_comp, _proj);

            value_type best_min = *first;
            value_type best_max = best_min;
            ++first;

            const sizetype len = last - first;

            raze_vectorize for (sizetype i = 0; i < len; ++i) {
                const auto& cur = first[i];
                best_min = __RAZE_ALGORITHM_NS::invoke(comp, __RAZE_ALGORITHM_NS::invoke(proj, cur), __RAZE_ALGORITHM_NS::invoke(proj, best_min)) ? cur : best_min;
                best_max = !__RAZE_ALGORITHM_NS::invoke(comp, __RAZE_ALGORITHM_NS::invoke(proj, cur), __RAZE_ALGORITHM_NS::invoke(proj, best_max)) ? cur : best_max;
            }

            store_value({ std::move(best_min), std::move(best_max) });
            source_type::from_ptr(_iterator, last);
        }

        raze_always_inline constexpr void operator()() {
            if (_iterator == _sentinel) return;

            result_type best = [&]() -> result_type {
                if (has_value()) return take_value();
                value_type first_val = *_iterator;
                ++_iterator;
                return { first_val, std::move(first_val) };
            }();

            raze_novec_loop((; _iterator != _sentinel; ++_iterator), {
                decltype(auto) cur = *_iterator;
                if (__RAZE_ALGORITHM_NS::invoke(_comp, __RAZE_ALGORITHM_NS::invoke(_proj, cur), __RAZE_ALGORITHM_NS::invoke(_proj, best.min)))
                    best.min = cur;
                if (!__RAZE_ALGORITHM_NS::invoke(_comp, __RAZE_ALGORITHM_NS::invoke(_proj, cur), __RAZE_ALGORITHM_NS::invoke(_proj, best.max)))
                    best.max = cur;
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
                auto vmax = vmin;
                ptr += Tag::size();

                raze_disable_unrolling
                while (ptr != aligned_end) {
                    const auto loaded = vx::load<Tag>[alignment](ptr);
                    vmin = vx::vertical_min(loaded, vmin);
                    vmax = vx::vertical_max(vmax, loaded);
                    ptr += Tag::size();
                }

                merge_value({ vx::horizontal_min(vmin), vx::horizontal_max(vmax) });
            }
            else if constexpr (is_greater_comparator<Comp, value_type> && identity_proj) {
                auto vmin = vx::load<Tag>[alignment](ptr);
                auto vmax = vmin;
                ptr += Tag::size();

                raze_disable_unrolling
                while (ptr != aligned_end) {
                    const auto loaded = vx::load<Tag>[alignment](ptr);
                    vmin = vx::vertical_max(loaded, vmin);
                    vmax = vx::vertical_min(vmax, loaded);
                    ptr += Tag::size();
                }

                merge_value({ vx::horizontal_max(vmin), vx::horizontal_min(vmax) });
            }
            else {
                auto vmin = vx::load<Tag>[alignment](ptr);
                auto vmax = vmin;
                auto pmin = _proj(vmin);
                auto pmax = pmin;
                ptr += Tag::size();

                raze_disable_unrolling
                while (ptr != aligned_end) {
                    const auto loaded = vx::load<Tag>[alignment](ptr);
                    const auto ploaded = _proj(loaded);

                    const auto better_min = _comp(ploaded, pmin);
                    vmin = vx::select(vx::convert<value_type>(better_min), loaded, vmin);
                    pmin = vx::select(better_min, ploaded, pmin);

                    const auto keep_max = _comp(ploaded, pmax);
                    vmax = vx::select(vx::convert<value_type>(keep_max), vmax, loaded);
                    pmax = vx::select(keep_max, pmax, ploaded);

                    ptr += Tag::size();
                }

                auto cand_min = vx::fold(vmin, [comp = _comp, proj = _proj](const auto& x, const auto& y) raze_always_inline_lambda {
                    return vx::select(vx::convert<value_type>(comp(proj(y), proj(x))), y, x);
                });
                auto cand_max = vx::fold(vmax, [comp = _comp, proj = _proj](const auto& x, const auto& y) raze_always_inline_lambda {
                    return vx::select(vx::convert<value_type>(comp(proj(y), proj(x))), x, y);
                });
                merge_value({ std::move(cand_min), std::move(cand_max) });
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
            auto vmax = vmin;

            if constexpr (is_less_comparator<Comp, value_type> && identity_proj) {
                __RAZE_ALGORITHM_NS::for_each_predicated<Tag>(count, [&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
                    const auto loaded = vx::load<Tag>[vx::safe][pg][alignment](ptr + offset);
                    vmin = vx::select(pg, vx::vertical_min(loaded, vmin), vmin);
                    vmax = vx::select(pg, vx::vertical_max(vmax, loaded), vmax);
                });

                merge_value({ vx::horizontal_min(vmin), vx::horizontal_max(vmax) });
            }
            else if constexpr (is_greater_comparator<Comp, value_type> && identity_proj) {
                __RAZE_ALGORITHM_NS::for_each_predicated<Tag>(count, [&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
                    const auto loaded = vx::load<Tag>[vx::safe][pg][alignment](ptr + offset);
                    vmin = vx::select(pg, vx::vertical_max(loaded, vmin), vmin);
                    vmax = vx::select(pg, vx::vertical_min(vmax, loaded), vmax);
                });

                merge_value({ vx::horizontal_max(vmin), vx::horizontal_min(vmax) });
            }
            else {
                auto pmin = __RAZE_ALGORITHM_NS::invoke_pred(_proj, vmin);
                auto pmax = pmin;
                using proj_value_type = typename vx::__elem_value_type<std::remove_cvref_t<decltype(pmin)>>::type;

                __RAZE_ALGORITHM_NS::for_each_predicated<Tag>(count, [&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
                    const auto loaded = vx::load<Tag>[vx::safe][pg][alignment](ptr + offset);
                    const auto ploaded = __RAZE_ALGORITHM_NS::invoke_pred(_proj, loaded);
                    const auto pg_proj = vx::convert<proj_value_type>(pg);

                    const auto better_min = vx::bit_and(__RAZE_ALGORITHM_NS::invoke_pred(_comp, ploaded, pmin), pg_proj);
                    vmin = vx::select(vx::convert<value_type>(better_min), loaded, vmin);
                    pmin = vx::select(better_min, ploaded, pmin);

                    const auto update_max = vx::bit_and(vx::bit_not(__RAZE_ALGORITHM_NS::invoke_pred(_comp, ploaded, pmax)), pg_proj);
                    vmax = vx::select(vx::convert<value_type>(update_max), loaded, vmax);
                    pmax = vx::select(update_max, ploaded, pmax);
                });

                auto cand_min = vx::fold(vmin, [comp = _comp, proj = _proj](const auto& x, const auto& y) raze_always_inline_lambda {
                    return vx::select(vx::convert<value_type>(__RAZE_ALGORITHM_NS::invoke_pred(
                        comp, __RAZE_ALGORITHM_NS::invoke_pred(proj, y), __RAZE_ALGORITHM_NS::invoke_pred(proj, x))), y, x);
                });
                auto cand_max = vx::fold(vmax, [comp = _comp, proj = _proj](const auto& x, const auto& y) raze_always_inline_lambda {
                    return vx::select(vx::convert<value_type>(__RAZE_ALGORITHM_NS::invoke_pred(
                        comp, __RAZE_ALGORITHM_NS::invoke_pred(proj, y), __RAZE_ALGORITHM_NS::invoke_pred(proj, x))), x, y);
                });
                merge_value({ std::move(cand_min), std::move(cand_max) });
            }

            source_type::from_ptr(_iterator, __RAZE_ALGORITHM_NS::to_address(_sentinel));
        }

        raze_nodiscard constexpr raze_always_inline std::optional<result_type> result() const {
            if constexpr (use_flat_storage)
                return _has_value ? std::optional<result_type>{std::in_place, _value} : std::nullopt;
            else return _value;
        }

        raze_nodiscard constexpr raze_always_inline ::raze::algorithm::mt_optional<result_type> mt_result() const noexcept {
            if constexpr (use_flat_storage)
                return _has_value ? ::raze::algorithm::mt_optional<result_type>{ _value, true } : ::raze::algorithm::mt_optional<result_type>{};
            else
                return _value.has_value() ? ::raze::algorithm::mt_optional<result_type>{ *_value, true } : ::raze::algorithm::mt_optional<result_type>{};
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
    raze_nodiscard constexpr raze_always_inline std::optional<std::ranges::minmax_result<std::iter_value_t<It>>>
    operator()(It first, Sent last, Comp comp = {}, Projection proj = {}) const
        requires(std::indirect_strict_weak_order<Comp, std::projected<It, Projection>>)
    {
        return this->dispatch(get_source(std::move(first), std::move(last)),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }

    template <std::ranges::input_range R,
        class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline std::optional<std::ranges::minmax_result<std::ranges::range_value_t<R>>>
    operator()(R&& r, Comp comp = {}, Projection proj = {}) const
        requires(!std::same_as<std::remove_cvref_t<R>, std::initializer_list<std::ranges::range_value_t<R>>> &&
            std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Projection>>)
    {
        return this->dispatch(get_source(std::forward<R>(r)),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }

    template <class T, class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline std::optional<std::ranges::minmax_result<T>>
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
 * @brief Returns both the smallest and largest elements in a range.
 *
 * 1) Finds both the smallest and largest elements in the range `[first, last)` according to
 *    the comparator `comp` after applying the projection `proj`.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `minmax(std::ranges::begin(r), std::ranges::end(r), comp, proj)`.
 *
 * 3) Same as (1), operating on `std::initializer_list<T>`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent,
 *           class Comp = std::less<>, class Projection = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<It, Projection>>)
 * constexpr std::optional<std::ranges::minmax_result<std::iter_value_t<It>>>
 * minmax( It first, Sent last, Comp comp = {}, Projection proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R,
 *           class Comp = std::less<>, class Projection = std::identity >
 *   requires(!std::same_as<std::remove_cvref_t<R>, std::initializer_list<std::ranges::range_value_t<R>>> &&
 *            std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Projection>>)
 * constexpr std::optional<std::ranges::minmax_result<std::ranges::range_value_t<R>>>
 * minmax( R&& r, Comp comp = {}, Projection proj = {} );
 *
 * // (3) Initializer-list overload
 * template< class T, class Comp = std::less<>, class Projection = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<const T*, Projection>>)
 * constexpr std::optional<std::ranges::minmax_result<T>>
 * minmax( std::initializer_list<T> ilist, Comp comp = {}, Projection proj = {} );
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
 * A `std::optional<std::ranges::minmax_result<T>>` containing `{min, max}`, or `std::nullopt` if the range is empty.
 * If several elements are equivalent to the smallest, `result->min` is a copy of the first such element.
 * If several elements are equivalent to the largest, `result->max` is a copy of the last such element.
 *
 * ### Complexity
 * Linear in `N = std::ranges::distance(first, last)` (or `std::ranges::distance(r)`):
 * at most `2 * max(N - 1, 0)` comparisons in the scalar path, or `O(N / W)` vector comparisons
 * in the explicit SIMD path.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **Defaults:** `raze::options::unroll<4>`.
 * - **`raze::options::aligned<N>`:** Declares alignment for the contiguous range (1 range).
 * - **Auto-vectorization:** Provides an `autovec` kernel (see @ref autovec_behavior).
 *
 * ### Notes
 * - Explicit `raze::vx` SIMD uses hardware `vertical_min`/`vertical_max` with horizontal reductions for
 *   standard comparators (`std::less`/`std::greater`) with identity projection, and vector `vx::fold`
 *   for custom vectorizable comparators or projections.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/extreme/Minmax.h>
 *
 * int main() {
 *     const std::vector<int> v{3, 1, -14, 1, 5, 9, 2};
 *
 *     if (auto res = raze::algorithm::minmax(v))
 *         std::cout << "Min: " << res->min << ", Max: " << res->max << '\n';
 *
 *     auto il = raze::algorithm::minmax({7, 2, 10, -4, 6});
 *     std::cout << "Init list: " << il->min << " .. " << il->max << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * Min: -14, Max: 9
 * Init list: -4 .. 10
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::min`
 * - `raze::algorithm::max`
 * - `raze::algorithm::minmax_element`
*/
constexpr inline auto minmax = options::function_with_traits<minmax_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_MINMAX_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/extreme/Minmax.h>
#  define RAZE_ALGO_TPL    minmax_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_MINMAX_H_ 1
#endif
