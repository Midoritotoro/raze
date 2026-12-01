#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_)
#    define RAZE_P10_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_)
#    define RAZE_P20_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_)
#    define RAZE_P30_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_)
#    define RAZE_P40_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_)
#    define RAZE_P50_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/vx/Algorithm.h>
#include <src/raze/math/MinMax.h>
#include <src/raze/algorithm/RangesSize.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/DataSource.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/math/IntegralTypesConversions.h>
#include <functional>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct min_element_t : Traits, dispatchable<min_element_t<Traits>> {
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
                vectorizable_binary_predicate<Comp, unchecked_iterator_type> &&
                vectorizable_projection<Projection, unchecked_iterator_type>;
        }

        raze_no_unique_address source_type _source;
        unchecked_iterator_type _iterator;
        raze_no_unique_address unchecked_sentinel_type _sentinel;
        raze_no_unique_address Comp _comp;
        raze_no_unique_address Projection _proj;
        unchecked_iterator_type _best;
        bool _started = false;

        constexpr explicit kernel(Source&& source, Comp comp, Projection proj)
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
            auto it = _iterator;
            if (it == _sentinel) return;

            auto best = _best;
            if (!_started) {
                best = it;
                ++it;
                _started = true;
            }

            raze_novec_loop((; it != _sentinel; ++it), {
                if (std::invoke(_comp, std::invoke(_proj, *it), std::invoke(_proj, *best)))
                    best = it;
            })

            _best = std::move(best);
            _iterator = std::move(it);
        }

        template <vectorizable_tag Tag>
        raze_always_inline void operator()(Tag, sizetype aligned_size) {
            using unsigned_t = typename IntegerForSizeof<value_type>::Unsigned;
            using index_simd_t = vx::simd<unsigned_t, vx::abi_t<Tag>>;

            constexpr auto alignment = align::template policy_for<0, Tag>;
            auto* ptr = std::to_address(_iterator);
            auto* best_ptr = std::to_address(_best);
            bool started = _started;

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

                auto best_vals = vx::load<Tag>[alignment](ptr);
                auto best_idxs = vx::zero<index_simd_t>();
                auto curr_idxs = vx::zero<index_simd_t>();

                advance_bytes(ptr, sizeof(Tag));

                raze_disable_unrolling
                while (ptr != stop_at) {
                    ++curr_idxs;
                    const auto curr_vals = vx::load<Tag>[alignment](ptr);
                    const auto better = _comp(curr_vals, best_vals);

                    best_idxs = vx::select(vx::convert<unsigned_t>(better), curr_idxs, best_idxs);

                    if constexpr (is_less_comparator<Comp, value_type> && has_native_vertical_minmax<Tag>())
                        best_vals = vx::vertical_min(curr_vals, best_vals);
                    else if constexpr (is_greater_comparator<Comp, value_type> && has_native_vertical_minmax<Tag>())
                        best_vals = vx::vertical_max(curr_vals, best_vals);
                    else
                        best_vals = vx::select(better, curr_vals, best_vals);

                    advance_bytes(ptr, sizeof(Tag));
                }

                value_type portion_min;
                if constexpr (is_less_comparator<Comp, value_type>)
                    portion_min = vx::horizontal_min(best_vals);
                else if constexpr (is_greater_comparator<Comp, value_type>)
                    portion_min = vx::horizontal_max(best_vals);
                else
                    portion_min = vx::fold(best_vals, [&](const auto& x, const auto& y) raze_always_inline_lambda {
                        return vx::select(_comp(y, x), y, x);
                    });

                if (!started || std::invoke(_comp, portion_min, *best_ptr)) {
                    typename Tag::mask_type eq_mask;
                    if constexpr (is_less_comparator<Comp, value_type> || is_greater_comparator<Comp, value_type>)
                        eq_mask = (best_vals == portion_min);
                    else {
                        const Tag min_vec(portion_min);
                        eq_mask = (!_comp(best_vals, min_vec)) & (!_comp(min_vec, best_vals));
                    }

                    if (vx::any_of(eq_mask)) {
                        const auto idx_eq_mask = vx::convert<unsigned_t>(eq_mask);
                        const auto masked_idxs = vx::select(idx_eq_mask, best_idxs, vx::all_bits<index_simd_t>());
                        const auto min_idx = vx::horizontal_min(masked_idxs);
                        const auto h_pos = vx::find_first_set[vx::not_null](masked_idxs == min_idx);
                        const auto v_pos = static_cast<sizetype>(best_idxs[h_pos]);

                        auto* candidate = bytes_pointer_offset(portion_begin,
                            v_pos * sizeof(Tag) + static_cast<sizetype>(h_pos) * sizeof(value_type));

                        if (!started || std::invoke(_comp, *candidate, *best_ptr))
                            best_ptr = candidate;
                    }
                    started = true;
                }
            }

            _started = started;
            source_type::from_ptr(_iterator, ptr);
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

    template <std::forward_iterator It, std::sentinel_for<It> Sent,
        class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline It
    operator()(It first, Sent last, Comp comp = {}, Projection proj = {}) const
        requires(std::indirect_strict_weak_order<Comp, std::projected<It, Projection>>)
    {
        return this->dispatch(get_source(std::move(first), std::move(last)),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }

    template <std::ranges::forward_range R,
        class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline std::ranges::borrowed_iterator_t<R>
    operator()(R&& r, Comp comp = {}, Projection proj = {}) const
        requires(std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Projection>>)
    {
        return this->dispatch(get_source(std::forward<R>(r)),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }
};

/**
 * @ingroup raze_algo_extreme
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Finds an iterator to the smallest element in a range.
 *
 * 1) Finds the smallest element in the range `[first, last)` according to the comparator `comp`
 *    after applying the projection `proj`.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `min_element(std::ranges::begin(r), std::ranges::end(r), comp, proj)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::forward_iterator It, std::sentinel_for<It> Sent,
 *           class Comp = std::less<>, class Projection = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<It, Projection>>)
 * constexpr It
 * min_element( It first, Sent last, Comp comp = {}, Projection proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::forward_range R,
 *           class Comp = std::less<>, class Projection = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Projection>>)
 * constexpr std::ranges::borrowed_iterator_t<R>
 * min_element( R&& r, Comp comp = {}, Projection proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the range of elements to examine
 * - `r`             - the range of elements to examine
 * - `comp`          - comparison function object returning `true` if the first argument is less than the second (defaults to `std::less<>`)
 * - `proj`          - projection to apply to the elements (defaults to `std::identity`)
 *
 * ### Return value
 * Iterator to the smallest element in `[first, last)` (or `r`). If several elements are equivalent to the
 * smallest element, returns the iterator to the first such element. Returns an iterator comparing equal to
 * `last` (or `std::ranges::end(r)`) if the range is empty.
 *
 * ### Complexity
 * Linear in `N = std::ranges::distance(first, last)` (or `std::ranges::distance(r)`):
 * `max(N - 1, 0)` comparisons and projections in the scalar path, or `O(N / W)` vector comparisons
 * in the explicit SIMD path.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **`raze::options::aligned<N>`:** Declares alignment for the contiguous range (1 range).
 *
 * ### Notes
 * - Explicit `raze::vx` SIMD tracks per-lane chunk indices in SIMD registers (partitioning large inputs for
 *   narrow element types to avoid index overflow) to recover the exact first-occurrence iterator.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/extreme/MinElement.h>
 *
 * int main() {
 *     const std::vector<int> v{3, 1, -14, 1, 5, -14, 9};
 *
 *     auto it = raze::algorithm::min_element(v);
 *     std::cout << "Min value: " << *it << " at index " << (it - v.begin()) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * Min value: -14 at index 2
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::min`
 * - `raze::algorithm::max_element`
 * - `raze::algorithm::minmax_element`
*/
constexpr inline auto min_element = options::function_with_traits<min_element_t>;

__RAZE_ALGORITHM_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
