#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_EQUAL_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_EQUAL_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_EQUAL_H_ 1
#endif
#include <raze/vx/Algorithm.h>
#include <src/raze/algorithm/RangesSize.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/DataSource.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct equal_t : Traits, dispatchable<equal_t<Traits>> {
    template <source Source1, source Source2,
        class Predicate, class Projection1, class Projection2>
    struct kernel {
        using source1_type = std::remove_cvref_t<Source1>;
        using source2_type = std::remove_cvref_t<Source2>;

        using iterator1_type = typename source1_type::iterator_type;
        using iterator2_type = typename source2_type::iterator_type;

        using unchecked_iterator1_type = typename source1_type::unchecked_iterator_type;
        using unchecked_iterator2_type = typename source2_type::unchecked_iterator_type;

        using unchecked_sentinel1_type = typename source1_type::unchecked_sentinel_type;
        using unchecked_sentinel2_type = typename source2_type::unchecked_sentinel_type;

        using vector_value_type = std::iter_value_t<unchecked_iterator1_type>;

        source1_type _source1;
        source2_type _source2;

        unchecked_iterator1_type _iterator1;
        unchecked_iterator2_type _iterator2;
        unchecked_sentinel1_type _sentinel1;
        unchecked_sentinel2_type _sentinel2;

        raze_no_unique_address Predicate _predicate;
        raze_no_unique_address Projection1 _proj1;
        raze_no_unique_address Projection2 _proj2;

        bool _result = true;

        static consteval bool vectorizable() noexcept {
            return contiguous_source<source1_type> && contiguous_source<source2_type>
                && !traits::is_iterator_volatile_v<iterator1_type> && !traits::is_iterator_volatile_v<iterator2_type>
                && std::same_as<std::iter_value_t<unchecked_iterator1_type>, std::iter_value_t<unchecked_iterator2_type>>
                && vectorizable_projection<Projection1, unchecked_iterator1_type>
                && vectorizable_projection<Projection2, unchecked_iterator2_type>
                && vectorizable_binary_predicate<Predicate,
                    projected_simd_t<unchecked_iterator1_type, Projection1>,
                    projected_simd_t<unchecked_iterator2_type, Projection2>>;
        }

        constexpr explicit kernel(Source1&& src1, Source2&& src2,
            Predicate pred, Projection1 proj1, Projection2 proj2)
            : _source1(std::forward<Source1>(src1)),
              _source2(std::forward<Source2>(src2)),
              _iterator1(_source1.ubegin()),
              _iterator2(_source2.ubegin()),
              _sentinel1(_source1.uend()),
              _sentinel2(_source2.uend()),
              _predicate(std::move(pred)),
              _proj1(std::move(proj1)),
              _proj2(std::move(proj2))
        {}

        constexpr raze_always_inline void operator()() {
            if constexpr (std::sized_sentinel_for<unchecked_sentinel1_type, unchecked_iterator1_type>
                && std::sized_sentinel_for<unchecked_sentinel2_type, unchecked_iterator2_type>)
            {
                raze_disable_unrolling
                for (; _iterator1 != _sentinel1; ++_iterator1, ++_iterator2) {
                    if (!__RAZE_ALGORITHM_NS::invoke(_predicate, __RAZE_ALGORITHM_NS::invoke(_proj1, *_iterator1), __RAZE_ALGORITHM_NS::invoke(_proj2, *_iterator2))) {
                        _result = false;
                        return;
                    }
                }
            }
            else {
                raze_disable_unrolling
                for (; _iterator1 != _sentinel1 && _iterator2 != _sentinel2; ++_iterator1, ++_iterator2) {
                    if (!__RAZE_ALGORITHM_NS::invoke(_predicate, __RAZE_ALGORITHM_NS::invoke(_proj1, *_iterator1), __RAZE_ALGORITHM_NS::invoke(_proj2, *_iterator2))) {
                        _result = false;
                        return;
                    }
                }

                _result = (_iterator1 == _sentinel1 && _iterator2 == _sentinel2);
            }
        }

        template <vectorizable_tag Tag>
        raze_always_inline bool operator()(Tag, sizetype aligned_size) {
            auto* ptr1 = __RAZE_ALGORITHM_NS::to_address(_iterator1);
            auto* ptr2 = __RAZE_ALGORITHM_NS::to_address(_iterator2);

            const auto aligned_end = bytes_pointer_offset(ptr1, aligned_size);

            raze_disable_unrolling do {
                const auto mask = _predicate(_proj1(vx::load<Tag>(ptr1)), _proj2(vx::load<Tag>(ptr2)));

                if (!vx::all_of(mask)) {
                    _result = false;
                    return false;
                }

                advance_bytes(ptr1, ptr2, sizeof(Tag));
            } while (ptr1 != aligned_end);

            source1_type::from_ptr(_iterator1, ptr1);
            source2_type::from_ptr(_iterator2, ptr2);

            return true;
        }

        template <vectorizable_tag Tag>
        raze_always_inline void operator()(Tag, tail_mask_type auto const& ignore) {
            if (ignore.tail_bytes() == 0) return;

            auto* ptr1 = __RAZE_ALGORITHM_NS::to_address(_iterator1);
            auto* ptr2 = __RAZE_ALGORITHM_NS::to_address(_iterator2);

            _result = vx::all_of[ignore](vx::convert<vector_value_type>(_predicate(
                _proj1(vx::load<Tag>[ignore](ptr1)), _proj2(vx::load<Tag>[ignore](ptr2)))));

            advance_bytes(ptr1, ptr2, ignore.tail_bytes());
            source1_type::from_ptr(_iterator1, ptr1);
            source2_type::from_ptr(_iterator2, ptr2);
        }

        template <predicated_vector_tag Tag>
        raze_always_inline bool operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
            requires(vla_same_width_tag<Tag, Projection1, iterator1_type, vector_value_type> &&
                vla_same_width_tag<Tag, Projection2, iterator2_type, vector_value_type>)
        {
            auto* ptr1 = __RAZE_ALGORITHM_NS::to_address(_iterator1) + offset;
            auto* ptr2 = __RAZE_ALGORITHM_NS::to_address(_iterator2) + offset;
            const auto d1 = vx::load<Tag>[vx::safe][pg](ptr1);
            const auto d2 = vx::load<Tag>[vx::safe][pg](ptr2);
            const auto mask = [&]() raze_always_inline_lambda {
                if constexpr (vx::vla_tag_type<Tag>) {
                    const auto p1 = vx::vla_unwrap(__RAZE_ALGORITHM_NS::invoke_pred(_proj1, vx::vla_ref<const decltype(d1)>{ d1, pg }));
                    const auto p2 = vx::vla_unwrap(__RAZE_ALGORITHM_NS::invoke_pred(_proj2, vx::vla_ref<const decltype(d2)>{ d2, pg }));
                    return vx::convert<vector_value_type>(__RAZE_ALGORITHM_NS::invoke_pred(_predicate,
                        vx::vla_ref<const decltype(p1)>{ p1, pg },
                        vx::vla_ref<const decltype(p2)>{ p2, pg }));
                }
                else {
                    return vx::convert<vector_value_type>(__RAZE_ALGORITHM_NS::invoke_pred(_predicate,
                        __RAZE_ALGORITHM_NS::invoke_pred(_proj1, d1),
                        __RAZE_ALGORITHM_NS::invoke_pred(_proj2, d2)));
                }
            }();

            if (!vx::all_of[pg](mask)) {
                _result = false;
                return false;
            }
            return true;
        }

        raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
            requires(constexpr_sized_source<source1_type> || constexpr_sized_source<source2_type>)
        {
            if constexpr (constexpr_sized_source<source1_type>) return source1_type::static_size();
            else return source2_type::static_size();
        }

        raze_nodiscard constexpr raze_always_inline auto size() const {
            return _source1.size();
        }

        raze_nodiscard constexpr raze_always_inline bool exit() const requires(std::sized_sentinel_for<unchecked_sentinel1_type, unchecked_iterator1_type>
            && std::sized_sentinel_for<unchecked_sentinel2_type, unchecked_iterator2_type>)
        {
            return (_sentinel1 - _iterator1) != (_sentinel2 - _iterator2);
        }

        raze_nodiscard constexpr raze_always_inline bool result() const noexcept {
            return _result;
        }

        raze_nodiscard constexpr raze_always_inline bool default_result() const noexcept {
            return false;
        }
    };

    template <std::input_iterator It1, std::sentinel_for<It1> Sent1, std::input_iterator It2,
        std::sentinel_for<It2> Sent2, class Predicate = std::equal_to<>, class Projection1 = std::identity,
        class Projection2 = std::identity>
    raze_nodiscard constexpr raze_always_inline bool operator()(It1 first1, Sent1 sent1, It2 first2, Sent2 sent2,
        Predicate pred = {}, Projection1 proj1 = {}, Projection2 proj2 = {}) const
            requires(std::indirectly_comparable<It1, It2, Predicate, Projection1, Projection2>)
    {
        return this->dispatch(get_source(std::move(first1), std::move(sent1)),
            get_source(std::move(first2), std::move(sent2)),
            traits::fwd_fn(pred), traits::fwd_fn(proj1), traits::fwd_fn(proj2));
    }

    template <std::ranges::input_range R1, std::ranges::input_range R2,
        class Predicate = std::equal_to<>, class Projection1 = std::identity,
        class Projection2 = std::identity>
    raze_nodiscard constexpr raze_always_inline bool operator()(R1&& r1, R2&& r2,
        Predicate pred = {}, Projection1 proj1 = {}, Projection2 proj2 = {}) const
        requires(std::indirectly_comparable<std::ranges::iterator_t<R1>, 
            std::ranges::iterator_t<R2>, Predicate, Projection1, Projection2>)
    {
        return this->dispatch(get_source(std::forward<R1>(r1)), get_source(std::forward<R2>(r2)),
            traits::fwd_fn(pred), traits::fwd_fn(proj1), traits::fwd_fn(proj2));
    }
};

/**
 * @ingroup raze_algo_query
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Determines if two ranges have the same length and element-wise equivalent elements.
 *
 * 1) Returns `true` if `[first1, sent1)` and `[first2, sent2)` have equal lengths and
 *    `bool(std::invoke(pred, std::invoke(proj1, *i1), std::invoke(proj2, *i2)))` evaluates to `true`
 *    for every pair of corresponding elements.
 *
 * 2) Same as (1), but uses `r1` and `r2` as the input ranges, as if by:
 *    `equal(std::ranges::begin(r1), std::ranges::end(r1), std::ranges::begin(r2), std::ranges::end(r2), pred, proj1, proj2)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator It1, std::sentinel_for<It1> Sent1,
 *           std::input_iterator It2, std::sentinel_for<It2> Sent2,
 *           class Predicate = std::equal_to<>,
 *           class Projection1 = std::identity, class Projection2 = std::identity >
 *   requires(std::indirectly_comparable<It1, It2, Predicate, Projection1, Projection2>)
 * constexpr bool equal( It1 first1, Sent1 sent1, It2 first2, Sent2 sent2,
 *                       Predicate pred = {}, Projection1 proj1 = {}, Projection2 proj2 = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R1, std::ranges::input_range R2,
 *           class Predicate = std::equal_to<>,
 *           class Projection1 = std::identity, class Projection2 = std::identity >
 *   requires(std::indirectly_comparable<std::ranges::iterator_t<R1>, std::ranges::iterator_t<R2>,
 *                                       Predicate, Projection1, Projection2>)
 * constexpr bool equal( R1&& r1, R2&& r2,
 *                       Predicate pred = {}, Projection1 proj1 = {}, Projection2 proj2 = {} );
 * ```
 *
 * ### Parameters
 * - `first1`, `sent1` - the first range of elements to compare
 * - `first2`, `sent2` - the second range of elements to compare
 * - `r1`, `r2`        - the two ranges of elements to compare
 * - `pred`            - binary predicate applied to projected elements (defaults to `std::equal_to<>`)
 * - `proj1`, `proj2`  - projections to apply to elements of the first and second ranges (default to `std::identity`)
 *
 * ### Return value
 * `true` if both ranges have the same length and all corresponding projected elements satisfy `pred`,
 * `false` otherwise.
 *
 * ### Complexity
 * - O(1) if both sentinel pairs are sized and the range lengths differ.
 * - Otherwise linear: at most `min(N1, N2)` applications of `pred`, `proj1`, and `proj2`
 *   (short-circuiting on the first mismatch).
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Notes
 * - For sized sentinels, checks lengths in O(1) and returns `false` immediately on length mismatch.
 * - Explicit `raze::vx` SIMD compares matching-type contiguous ranges with `raze::vx::all_of` short-circuiting
 *   and masked tail evaluation.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/find/Equal.h>
 *
 * int main() {
 *     const std::vector<int> a{1, 2, 3, 4, 5};
 *     const std::vector<int> b{1, 2, 3, 4, 5};
 *     const std::vector<int> c{1, 2, 9, 4, 5};
 *
 *     std::cout << std::boolalpha
 *               << raze::algorithm::equal(a, b) << ' '
 *               << raze::algorithm::equal(a, c) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * true false
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::mismatch`
 * - `raze::algorithm::starts_with`
 * - `raze::algorithm::ends_with`
 * - `raze::algorithm::search`
*/
constexpr inline auto equal = options::function_with_traits<equal_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_EQUAL_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/find/Equal.h>
#  define RAZE_ALGO_TPL    equal_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_EQUAL_H_ 1
#endif
