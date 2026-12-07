#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_COPY_COPYBACKWARD_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_COPYBACKWARD_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_COPY_COPYBACKWARD_H_ 1
#endif
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/configurable/arithmetic/Convert.h>

#include <src/raze/algorithm/RangesSize.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/algorithm/DataSource.h>
#include <src/raze/algorithm/Destination.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/memory/Memmove.h>
#include <raze/options/Options.h>
#include <algorithm>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct copy_backward_t : Traits, dispatchable<copy_backward_t<Traits>> {
	template <source Source, destination Destination>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using destination_type = std::remove_cvref_t<Destination>;

		using iterator_type = typename source_type::iterator_type;
		using out_iterator_type = typename destination_type::iterator_type;

		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;
		using unchecked_out_iterator_type = typename destination_type::unchecked_iterator_type;

		using vt_in = std::iter_value_t<unchecked_iterator_type>;
		using vt_out = destination_value_t<destination_type>;

		using vector_value_type = vt_in;

		static consteval bool vectorizable() noexcept { 
			return contiguous_source<source_type> && contiguous_destination<destination_type> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				!traits::is_iterator_volatile_v<out_iterator_type> &&
				vectorizable_value_type<vt_in> && vectorizable_value_type<vt_out>;
		}

		static consteval bool native() noexcept {
			return contiguous_source<source_type> && contiguous_destination<destination_type> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				!traits::is_iterator_volatile_v<out_iterator_type> &&
				std::is_trivially_copyable_v<vt_in> && std::is_trivially_copy_assignable_v<vt_in> &&
				std::same_as<vt_in, vt_out>;
		}

		source_type _source;
		destination_type _dest;
		unchecked_iterator_type _in_iterator;
		unchecked_iterator_type _in_end;
		unchecked_iterator_type _in_start_ret;
		unchecked_out_iterator_type _out_iterator;

		constexpr explicit kernel(Source&& source, Destination&& dest)
			: _source(std::forward<Source>(source)),
			  _dest(std::forward<Destination>(dest)),
			  _in_iterator(_source.ubegin()),
			  _in_end(std::ranges::next(_in_iterator, _source.uend())),
			  _in_start_ret(_in_end),
			  _out_iterator(_dest.ubegin())
		{}

		raze_always_inline constexpr void operator()() {
			raze_disable_unrolling
			for ( ; _in_iterator != _in_end; )
				*--_out_iterator = *--_in_end;
		}

		raze_always_inline void operator()(native_tag) requires(native()) {
			auto* in_ptr = std::to_address(_in_iterator);
			auto* out_ptr = std::to_address(_out_iterator);
			rewind_bytes(out_ptr, size());
			__raze_memmove(out_ptr, in_ptr, size());
			destination_type::from_ptr(_out_iterator, out_ptr);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) requires(vx::supports_fast_conversion<Tag, vt_out>) {
			auto* in_end_ptr = std::to_address(_in_end);
			auto* out_ptr = std::to_address(_out_iterator);

			auto aligned_begin = std::to_address(in_end_ptr);
			rewind_bytes(aligned_begin, aligned_size);

			raze_disable_unrolling do {
				in_end_ptr -= Tag::size();
				out_ptr -= Tag::size();
				vx::store(out_ptr, vx::convert<vt_out>(vx::load<Tag>(in_end_ptr)));
			} while (in_end_ptr != aligned_begin);

			source_type::from_ptr(_in_end, in_end_ptr);
			destination_type::from_ptr(_out_iterator, out_ptr);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, tail_mask_type auto const& ignore) requires(std::same_as<vt_in, vt_out>) {
			if (ignore.tail_bytes() == 0) return;
			auto* in_ptr = std::to_address(_in_end);
			auto* out_ptr = std::to_address(_out_iterator);
			const auto count = ignore.tail_elements();
			in_ptr -= count;
			out_ptr -= count;
			vx::store[ignore](out_ptr, vx::load<Tag>[ignore](in_ptr));
			source_type::from_ptr(_in_end, in_ptr);
			destination_type::from_ptr(_out_iterator, out_ptr);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag)
			requires(std::same_as<vt_in, vt_out>)
		{
			constexpr sizetype lanes = Tag::size();
			const sizetype count = size() / sizeof(vt_in);
			auto* in_ptr = std::to_address(_in_end);
			auto* out_ptr = std::to_address(_out_iterator);

			if (count != 0) {
				sizetype rem = count;
				raze_disable_unrolling
				do {
					const sizetype active = rem > lanes ? lanes : rem;
					rem -= active;
					in_ptr -= active;
					out_ptr -= active;
					const auto pg = vx::first_n(active, options::as<typename Tag::mask_type>());
					vx::store[vx::safe][pg](out_ptr, vx::load<Tag>[vx::safe][pg](in_ptr));
				} while (rem != 0);

				source_type::from_ptr(_in_end, in_ptr);
				destination_type::from_ptr(_out_iterator, out_ptr);
			}
		}

		constexpr raze_always_inline std::ranges::in_out_result<iterator_type, out_iterator_type> result() const {
			return { _source.wrap(_in_start_ret), _dest.wrap(_out_iterator) };
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source_type>)
		{
			return source_type::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}
	};

	template <std::bidirectional_iterator InIt, std::sentinel_for<InIt> Sent, std::bidirectional_iterator OutIt>
	constexpr raze_always_inline std::ranges::in_out_result<InIt, OutIt> operator()(InIt first, 
		Sent last, OutIt result) const requires(std::indirectly_copyable<InIt, OutIt>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)), get_destination(std::move(result)));
	}

	template <std::ranges::bidirectional_range R, std::bidirectional_iterator OutIt>
	constexpr raze_always_inline std::ranges::in_out_result<std::ranges::borrowed_iterator_t<R>, OutIt>
		operator()(R&& r, OutIt result) const requires(std::indirectly_copyable<std::ranges::iterator_t<R>, OutIt>)
	{
		return this->dispatch(get_source(std::forward<R>(r)), get_destination(std::move(result)));
	}
};

/**
 * @ingroup raze_algo_copy
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Copies a range of elements in backward order.
 *
 * 1) Copies all elements from the range `[first, last)` to another range ending at `result`.
 *    Elements are copied in reverse order (from the last element to the first), preserving their
 *    relative order in the destination range.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `copy_backward(std::ranges::begin(r), std::ranges::end(r), std::move(result))`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::bidirectional_iterator InIt, std::sentinel_for<InIt> Sent,
 *           std::weakly_incrementable OutIt >
 *   requires(std::indirectly_copyable<InIt, OutIt>)
 * constexpr std::ranges::in_out_result<InIt, OutIt>
 * copy_backward( InIt first, Sent last, OutIt result );
 *
 * // (2) Range overload
 * template< std::ranges::bidirectional_range R, std::weakly_incrementable OutIt >
 *   requires(std::indirectly_copyable<std::ranges::iterator_t<R>, OutIt>)
 * constexpr std::ranges::in_out_result<std::ranges::borrowed_iterator_t<R>, OutIt>
 * copy_backward( R&& r, OutIt result );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the source range of elements to copy
 * - `r`             - the source range of elements to copy
 * - `result`        - past-the-end iterator of the destination range (must have at least
 *                     `std::ranges::distance(first, last)` writable elements preceding it)
 *
 * ### Return value
 * A `std::ranges::in_out_result` containing:
 * - `in`: an iterator comparing equal to `last` (or `std::ranges::end(r)`).
 * - `out`: an iterator pointing to the first written element in the destination range (`result - N`).
 *
 * ### Complexity
 * Linear: exactly `std::ranges::distance(first, last)` (or `std::ranges::distance(r)`) assignments.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **Defaults:** `raze::options::unroll<4>`.
 *
 * ### Notes
 * - Suitable for overlapping ranges when shifting elements toward higher addresses; the behavior is undefined
 *   if `result` lies within `(first, last]`.
 * - Contiguous ranges of identical trivially copyable types take the native `memmove` fast path; distinct
 *   arithmetic types satisfying `raze::vx::supports_fast_conversion` use reverse-order explicit SIMD `raze::vx::convert`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/copy/CopyBackward.h>
 *
 * void println(const auto& seq) {
 *     for (const auto& elem : seq) std::cout << elem << ' ';
 *     std::cout << '\n';
 * }
 *
 * int main() {
 *     // Overlapping shift to the right (native memmove path)
 *     std::vector<int> v{1, 2, 3, 4, 0, 0};
 *     auto [in, out] = raze::algorithm::copy_backward(v.begin(), v.begin() + 4, v.end());
 *     println(v);
 *
 *     // Cross-type arithmetic copy in reverse order (SIMD conversion path via vx::convert)
 *     const std::vector<int> src{1, 2, 3, 4, 5};
 *     std::vector<double> dst(src.size());
 *     raze::algorithm::copy_backward(src, dst.end());
 *     println(dst);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 1 2 1 2 3 4
 * 1 2 3 4 5
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::copy`
 * - `raze::algorithm::copy_if`
 * - `raze::algorithm::copy_n`
*/
constexpr inline auto copy_backward = options::function_with_traits<copy_backward_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_COPYBACKWARD_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/copy/CopyBackward.h>
#  define RAZE_ALGO_TPL    copy_backward_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_COPYBACKWARD_H_ 1
#endif
