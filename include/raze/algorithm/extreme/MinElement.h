#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_MINELEMENT_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_ 1
#endif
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
                vectorizable_projection<Projection, unchecked_iterator_type> &&
                vectorizable_binary_predicate<Comp, projected_simd_t<unchecked_iterator_type, Projection>>;
        }

        raze_no_unique_address source_type _source;
        unchecked_iterator_type _iterator;
        raze_no_unique_address unchecked_sentinel_type _sentinel;
        raze_no_unique_address Comp _comp;
        raze_no_unique_address Projection _proj;
        unchecked_iterator_type _best;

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
            if (_iterator == _sentinel) return;

            auto it = _iterator;
            auto best = _best;
            if (it == best) ++it;

            raze_novec_loop((; it != _sentinel; ++it), {
                if (__RAZE_ALGORITHM_NS::invoke(_comp, __RAZE_ALGORITHM_NS::invoke(_proj, *it), __RAZE_ALGORITHM_NS::invoke(_proj, *best)))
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
            auto* ptr = __RAZE_ALGORITHM_NS::to_address(_iterator);
            auto* best_ptr = __RAZE_ALGORITHM_NS::to_address(_best);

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
                auto curr_idxs = vx::zero<index_simd_t>();

                ptr += Tag::size();

                raze_disable_unrolling
                while (ptr != stop_at) {
                    ++curr_idxs;
                    const auto curr_vals = _proj(vx::load<Tag>[alignment](ptr));
                    const auto better = _comp(curr_vals, best_vals);

                    best_idxs = vx::select(vx::convert<unsigned_t>(better), curr_idxs, best_idxs);
                    best_vals = vx::select(better, curr_vals, best_vals);

                    ptr += Tag::size();
                }

                proj_value_type portion_min;
                if constexpr (is_less_comparator<Comp, proj_value_type>)
                    portion_min = vx::horizontal_min(best_vals);
                else if constexpr (is_greater_comparator<Comp, proj_value_type>)
                    portion_min = vx::horizontal_max(best_vals);
                else
                    portion_min = vx::fold(best_vals, [comp = _comp](const auto& x, const auto& y) raze_always_inline_lambda {
                        return vx::select(comp(y, x), y, x);
                    });

                if (__RAZE_ALGORITHM_NS::invoke(_comp, portion_min, __RAZE_ALGORITHM_NS::invoke(_proj, *best_ptr))) {
                    typename ProjTag::mask_type eq_mask;
                    if constexpr (is_less_comparator<Comp, proj_value_type> || is_greater_comparator<Comp, proj_value_type>)
                        eq_mask = (best_vals == portion_min);
                    else {
                        const ProjTag min_vec(portion_min);
                        eq_mask = (!_comp(best_vals, min_vec)) & (!_comp(min_vec, best_vals));
                    }

                    if (vx::any_of(eq_mask)) {
                        const auto idx_eq_mask = vx::convert<unsigned_t>(eq_mask);
                        const auto masked_idxs = vx::select(idx_eq_mask, best_idxs, vx::all_bits<index_simd_t>());
                        const auto min_idx = vx::horizontal_min(masked_idxs);
                        const auto h_pos = vx::find_first_set[vx::not_null](masked_idxs == min_idx);
                        const auto v_pos = static_cast<sizetype>(min_idx);

                        best_ptr = portion_begin + v_pos * Tag::size() + static_cast<sizetype>(h_pos);
                    }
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
            using ProjSample = std::decay_t<decltype(__RAZE_ALGORITHM_NS::invoke(_proj, *__RAZE_ALGORITHM_NS::to_address(_iterator)))>;
            using ProjTag = vx::rebind_tag_t<ProjSample, Tag>;

            constexpr auto alignment = align::template policy_for<0, Tag>;
            const sizetype lanes = vx::size<Tag>();
            auto* ptr = __RAZE_ALGORITHM_NS::to_address(_iterator);
            auto* best_ptr = __RAZE_ALGORITHM_NS::to_address(_best);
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

                auto best_vals = vx::broadcast<ProjTag>(__RAZE_ALGORITHM_NS::invoke(_proj, *portion_begin));
                auto best_idxs = vx::zero<IndexTag>();
                auto curr_idxs = vx::zero<IndexTag>();

                __RAZE_ALGORITHM_NS::for_each_predicated<Tag>(portion_count, [&](sizetype chunk_off, const typename Tag::mask_type& pg) raze_always_inline_lambda {
                    const auto curr_vals = __RAZE_ALGORITHM_NS::invoke_pred(_proj, vx::load<Tag>[vx::safe][pg][alignment](portion_begin + chunk_off));
                    const auto better = vx::bit_and(__RAZE_ALGORITHM_NS::invoke_pred(_comp, curr_vals, best_vals), vx::convert<ProjSample>(pg));

                    best_idxs = vx::select(vx::convert<unsigned_t>(better), curr_idxs, best_idxs);
                    best_vals = vx::select(better, curr_vals, best_vals);
                    curr_idxs = vx::add(curr_idxs, static_cast<unsigned_t>(1));
                });
                ptr += portion_count;

                ProjSample portion_min;
                if constexpr (is_less_comparator<Comp, ProjSample>)
                    portion_min = vx::horizontal_min(best_vals);
                else if constexpr (is_greater_comparator<Comp, ProjSample>)
                    portion_min = vx::horizontal_max(best_vals);
                else
                    portion_min = vx::fold(best_vals, [comp = _comp](const auto& x, const auto& y) raze_always_inline_lambda {
                        return vx::select(__RAZE_ALGORITHM_NS::invoke_pred(comp, y, x), y, x);
                    });

                if (__RAZE_ALGORITHM_NS::invoke(_comp, portion_min, __RAZE_ALGORITHM_NS::invoke(_proj, *best_ptr))) {
                    auto eq_mask = [&]() raze_always_inline_lambda {
                        if constexpr (is_less_comparator<Comp, ProjSample> || is_greater_comparator<Comp, ProjSample>) {
                            return vx::bit_and(vx::is_equal(best_vals, portion_min), valid_proj_mask);
                        }
                        else {
                            const auto min_vec = vx::broadcast<ProjTag>(portion_min);
                            return vx::bit_and(
                                vx::bit_and(vx::bit_not(__RAZE_ALGORITHM_NS::invoke_pred(_comp, best_vals, min_vec)),
                                            vx::bit_not(__RAZE_ALGORITHM_NS::invoke_pred(_comp, min_vec, best_vals))),
                                valid_proj_mask);
                        }
                    }();

                    if (vx::any_of[valid_mask](eq_mask)) {
                        const auto idx_eq_mask = vx::convert<unsigned_t>(eq_mask);
                        const auto masked_idxs = vx::select(idx_eq_mask, best_idxs, vx::all_bits<IndexTag>());
                        const auto min_idx = vx::horizontal_min(masked_idxs);
                        const auto h_pos = vx::find_first_set[vx::not_null][valid_mask](vx::is_equal(masked_idxs, min_idx));
                        const auto v_pos = static_cast<sizetype>(min_idx);

                        best_ptr = portion_begin + v_pos * lanes + static_cast<sizetype>(h_pos);
                    }
                }
            }

            source_type::from_ptr(_iterator, __RAZE_ALGORITHM_NS::to_address(_sentinel));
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
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_MINELEMENT_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/extreme/MinElement.h>
#  define RAZE_ALGO_TPL    min_element_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_MINELEMENT_H_ 1
#endif
