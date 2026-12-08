#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_SWAP_SWAP_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_SWAP_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_SWAP_SWAP_H_ 1
#endif
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/configurable/arithmetic/Convert.h>

#include <src/raze/algorithm/RangesSize.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/math/MinMax.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <algorithm>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct swap_ranges_t : Traits, dispatchable<swap_ranges_t<Traits>> {
	template <source Source1, source Source2>
	struct kernel {
		using source1_type = std::remove_cvref_t<Source1>;
		using source2_type = std::remove_cvref_t<Source2>;

		using iterator1_type = typename source1_type::iterator_type;
		using iterator2_type = typename source2_type::iterator_type;

		using unchecked_iterator1_type = typename source1_type::unchecked_iterator_type;
		using unchecked_sentinel1_type = typename source1_type::unchecked_sentinel_type;
		using unchecked_iterator2_type = typename source2_type::unchecked_iterator_type;
		using unchecked_sentinel2_type = typename source2_type::unchecked_sentinel_type;

		template <class T>
		static consteval auto deduce_vector_value_type() noexcept {
			if constexpr (vectorizable_value_type<T>)
				return T{};
			else if constexpr (sizeof(T) <= 8 && sizeof(T) != 0 && ((sizeof(T) & (sizeof(T) - 1)) == 0))
				return typename IntegerForSizeof<T>::Unsigned{};
		}

		using InT1 = std::iter_value_t<unchecked_iterator1_type>;
		using InT2 = std::iter_value_t<unchecked_iterator2_type>;

		using vtype1 = decltype(deduce_vector_value_type<InT1>());
		using vtype2 = decltype(deduce_vector_value_type<InT2>());

		using vector_value_type = vtype1;

		static consteval bool vectorizable() noexcept {
			return contiguous_source<Source1> && contiguous_source<Source2> &&
				!traits::is_iterator_volatile_v<iterator1_type> &&
				!traits::is_iterator_volatile_v<iterator2_type> &&
				!std::same_as<vtype1, void> && !std::same_as<vtype2, void> &&
				((vectorizable_value_type<InT1> && vectorizable_value_type<InT2> && has_common_type<InT1, InT2>)
					|| (traits::trivially_swappable<InT1> && std::same_as<InT1, InT2>));
		}

		source1_type _source1;
		source2_type _source2;
		unchecked_iterator1_type _in1_iterator;
		unchecked_sentinel1_type _in1_sentinel;
		unchecked_iterator2_type _in2_iterator;
		unchecked_sentinel2_type _in2_sentinel;

		constexpr explicit kernel(Source1&& source1, Source2&& source2)
			: _source1(std::forward<Source1>(source1)),
			  _source2(std::forward<Source2>(source2)),
			  _in1_iterator(_source1.ubegin()), _in1_sentinel(_source1.uend()),
			  _in2_iterator(_source2.ubegin()), _in2_sentinel(_source2.uend())
		{}

		raze_always_inline constexpr void operator()() {
			raze_novec_loop((; _in1_iterator != _in1_sentinel && _in2_iterator != _in2_sentinel; ++_in1_iterator, ++_in2_iterator), {
				std::ranges::iter_swap(_in1_iterator, _in2_iterator);
			})
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size)
			requires(vx::supports_fast_conversion<Tag, vtype2> &&
				vx::supports_fast_conversion<vx::rebind_simd_lanes_t<vtype2, Tag>, vtype1>)
		{
			using FirstTag = Tag;
			using SecondTag = vx::rebind_simd_lanes_t<vtype2, Tag>;

			auto* in1_ptr = __RAZE_ALGORITHM_NS::to_address(_in1_iterator);
			auto* in2_ptr = __RAZE_ALGORITHM_NS::to_address(_in2_iterator);

			const auto aligned_end = bytes_pointer_offset(in1_ptr, aligned_size);

			raze_disable_unrolling do {
				const auto v1 = vx::load<FirstTag>(in1_ptr);
				const auto v2 = vx::load<SecondTag>(in2_ptr);
				vx::store(in1_ptr, vx::convert<vtype1>[vx::ignore_unsupported](v2));
				vx::store(in2_ptr, vx::convert<vtype2>[vx::ignore_unsupported](v1));
				advance_bytes(in1_ptr, sizeof(vtype1) * Tag::size());
				advance_bytes(in2_ptr, sizeof(vtype2) * Tag::size());
			} while (in1_ptr != aligned_end);

			source1_type::from_ptr(_in1_iterator, in1_ptr);
			source2_type::from_ptr(_in2_iterator, in2_ptr);
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
			requires(std::same_as<vtype1, vtype2>)
		{
			auto* in1_ptr = __RAZE_ALGORITHM_NS::to_address(_in1_iterator) + offset;
			auto* in2_ptr = __RAZE_ALGORITHM_NS::to_address(_in2_iterator) + offset;
			const auto v1 = vx::load<Tag>[vx::safe][pg](in1_ptr);
			const auto v2 = vx::load<Tag>[vx::safe][pg](in2_ptr);
			vx::store[vx::safe][pg](in1_ptr, v2);
			vx::store[vx::safe][pg](in2_ptr, v1);
		}

		raze_always_inline void operator()(predicated_tag) {
			const auto count = size() / sizeof(InT1);
			source1_type::from_ptr(_in1_iterator, __RAZE_ALGORITHM_NS::to_address(_in1_iterator) + count);
			source2_type::from_ptr(_in2_iterator, __RAZE_ALGORITHM_NS::to_address(_in2_iterator) + count);
		}

		constexpr raze_always_inline std::ranges::swap_ranges_result<iterator1_type, iterator2_type> result() const {
			return { _source1.wrap(_in1_iterator), _source2.wrap(_in2_iterator) };
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<Source1> && constexpr_sized_source<Source2>)
		{
			constexpr sizetype n1 = sizetype(Source1::static_size()) / sizeof(InT1);
			constexpr sizetype n2 = sizetype(Source2::static_size()) / sizeof(InT2);
			constexpr sizetype n = n1 < n2 ? n1 : n2;
			return std::integral_constant<sizetype, n * sizeof(InT1)>{};
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			const auto n1 = _source1.size() / sizeof(InT1);
			const auto n2 = _source2.size() / sizeof(InT2);
			return math::min(n1, n2) * sizeof(InT1);
		}
	};

	template <std::input_iterator InIt1, std::sentinel_for<InIt1> Sent1,
		std::input_iterator InIt2, std::sentinel_for<InIt2> Sent2>
	constexpr raze_always_inline std::ranges::swap_ranges_result<InIt1, InIt2> operator()(
		InIt1 first1, Sent1 last1, InIt2 first2, Sent2 last2) const
			requires(std::indirectly_swappable<InIt1, InIt2>)
	{
		return this->dispatch(get_source(std::move(first1), std::move(last1)),
			get_source(std::move(first2), std::move(last2)));
	}

	template <std::ranges::input_range R1, std::ranges::input_range R2>
	constexpr raze_always_inline std::ranges::swap_ranges_result<
		std::ranges::borrowed_iterator_t<R1>, std::ranges::borrowed_iterator_t<R2>> operator()(R1&& r1, R2&& r2) const
			requires(std::indirectly_swappable<std::ranges::iterator_t<R1>, std::ranges::iterator_t<R2>>)
	{
		return this->dispatch(get_source(std::forward<R1>(r1)), get_source(std::forward<R2>(r2)));
	}
};

/**
 * @ingroup raze_algo_swap
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Exchanges elements between two ranges.
 *
 * 1) Exchanges elements from the range `[first1, last1)` with elements from the range
 *    `[first2, last2)`, as if by `std::ranges::iter_swap(first1, first2)`.
 *    The exchange stops when either range reaches its end.
 *
 * 2) Same as (1), but uses `r1` and `r2` as the source ranges, as if by:
 *    `swap_ranges(std::ranges::begin(r1), std::ranges::end(r1), std::ranges::begin(r2), std::ranges::end(r2))`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator InIt1, std::sentinel_for<InIt1> Sent1,
 *           std::input_iterator InIt2, std::sentinel_for<InIt2> Sent2 >
 *   requires(std::indirectly_swappable<InIt1, InIt2>)
 * constexpr std::ranges::swap_ranges_result<InIt1, InIt2>
 * swap_ranges( InIt1 first1, Sent1 last1, InIt2 first2, Sent2 last2 );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R1, std::ranges::input_range R2 >
 *   requires(std::indirectly_swappable<std::ranges::iterator_t<R1>, std::ranges::iterator_t<R2>>)
 * constexpr std::ranges::swap_ranges_result<std::ranges::borrowed_iterator_t<R1>,
 *                                           std::ranges::borrowed_iterator_t<R2>>
 * swap_ranges( R1&& r1, R2&& r2 );
 * ```
 *
 * ### Parameters
 * - `first1`, `last1` - the first range of elements to swap
 * - `first2`, `last2` - the second range of elements to swap
 * - `r1`              - the first range of elements to swap
 * - `r2`              - the second range of elements to swap
 *
 * ### Return value
 * A `std::ranges::swap_ranges_result` containing:
 * - `in1`: an iterator pointing past the last swapped element in the first range.
 * - `in2`: an iterator pointing past the last swapped element in the second range.
 *
 * ### Complexity
 * Linear: exactly `min(std::ranges::distance(first1, last1), std::ranges::distance(first2, last2))`
 * (or `min(std::ranges::distance(r1), std::ranges::distance(r2))`) swap operations.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **Defaults:** `raze::options::unroll<4>`.
 *
 * ### Notes
 * - Safely accepts ranges of unequal lengths, stopping at the end of the shorter range.
 * - The behavior is undefined if the two ranges overlap.
 * - Explicit `raze::vx` SIMD supports contiguous ranges of identical trivially swappable types as well as
 *   distinct arithmetic types sharing a common type (via `raze::vx::convert`).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/swap/Swap.h>
 *
 * void println(const auto& prefix, const auto& seq) {
 *     std::cout << prefix << ": ";
 *     for (const auto& elem : seq) std::cout << elem << ' ';
 *     std::cout << '\n';
 * }
 *
 * int main() {
 *     std::vector<int> v1{1, 2, 3, 4, 5};
 *     std::vector<int> v2{10, 20, 30, 40, 50, 60, 70};
 *
 *     // Swaps elements between v1 and v2 up to min(v1.size(), v2.size())
 *     raze::algorithm::swap_ranges(v1, v2);
 *
 *     println("v1", v1);
 *     println("v2", v2);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * v1: 10 20 30 40 50
 * v2: 1 2 3 4 5 60 70
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::reverse`
 * - `raze::algorithm::rotate`
*/
constexpr inline auto swap_ranges = options::function_with_traits<swap_ranges_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_SWAP_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/swap/Swap.h>
#  define RAZE_ALGO_TPL    swap_ranges_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_SWAP_H_ 1
#endif
