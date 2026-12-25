#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_COPY_COPY_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_COPY_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_COPY_COPY_H_ 1
#endif
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/configurable/arithmetic/Convert.h>

#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/memory/Memcpy.h>
#include <src/raze/algorithm/memory/Memmove.h>
#include <raze/options/Options.h>
#include <algorithm>
#include <src/raze/concurrency/ParallelDispatch.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct copy_t : Traits, dispatchable<copy_t<Traits>> {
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

		static consteval sizetype rvv_max_lmul() noexcept { return std::same_as<vt_in, vt_out> ? 8 : 1; }

		raze_no_unique_address source_type _source;
		raze_no_unique_address destination_type _dest;
		unchecked_iterator_type _in_iterator;
		raze_no_unique_address unchecked_sentinel_type _in_sentinel;
		unchecked_out_iterator_type _out_iterator;

		constexpr explicit kernel(Source&& source, Destination&& dest)
			: _source(std::forward<Source>(source)),
			  _dest(std::forward<Destination>(dest)),
			  _in_iterator(_source.ubegin()), _in_sentinel(_source.uend()),
			  _out_iterator(_dest.ubegin())
		{}

		raze_always_inline constexpr void operator()() {
			raze_novec_loop((; _in_iterator != _in_sentinel; ++_in_iterator, ++_out_iterator), {
				*_out_iterator = *_in_iterator;
			})
		}

		raze_always_inline void operator()(native_tag) requires(native()) {
			auto* in_ptr = algorithm::to_address(_in_iterator);
			auto* out_ptr = algorithm::to_address(_out_iterator);

			if constexpr (options::is_restrict<Traits>()) __raze_memcpy(out_ptr, in_ptr, size());
			else __raze_memmove(out_ptr, in_ptr, size());

			source_type::from_ptr(_in_iterator, bytes_pointer_offset(in_ptr, size()));
			destination_type::from_ptr(_out_iterator, bytes_pointer_offset(out_ptr, size()));
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) requires(vx::supports_fast_conversion<Tag, vt_out>) {
			constexpr bool is_res = options::is_restrict<Traits>();
			maybe_restrict_t<is_res, decltype(algorithm::to_address(_in_iterator))>  in_ptr  = algorithm::to_address(_in_iterator);
			maybe_restrict_t<is_res, decltype(algorithm::to_address(_out_iterator))> out_ptr = algorithm::to_address(_out_iterator);
			const auto aligned_end = bytes_pointer_offset(in_ptr, aligned_size);

			raze_disable_unrolling do {
				algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in_ptr);
				vx::store(out_ptr, vx::convert<vt_out>(vx::load<Tag>(in_ptr)));
				in_ptr  += Tag::size();
				out_ptr += Tag::size();
			} while (in_ptr != aligned_end);

			source_type::from_ptr(_in_iterator, in_ptr);
			destination_type::from_ptr(_out_iterator, out_ptr);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, tail_mask_type auto const& ignore) requires(std::same_as<vt_in, vt_out>) {
			if (ignore.tail_bytes() == 0) return;

			auto* in_ptr = algorithm::to_address(_in_iterator);
			auto* out_ptr = algorithm::to_address(_out_iterator);

			vx::store[ignore](out_ptr, vx::load<Tag>[ignore](in_ptr));

			source_type::from_ptr(_in_iterator, in_ptr + ignore.tail_elements());
			destination_type::from_ptr(_out_iterator, out_ptr + ignore.tail_elements());
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag, sizetype offset, typename Tag::mask_type const& pg)
			requires(std::same_as<vt_in, vt_out>)
		{
			auto* in_ptr = algorithm::to_address(_in_iterator) + offset;
			auto* out_ptr = algorithm::to_address(_out_iterator) + offset;
			algorithm::prefetch_read<options::get_prefetch_distance<Traits>()>(in_ptr);
			vx::store[vx::safe][pg](out_ptr, vx::load<Tag>[vx::safe][pg](in_ptr));
		}

		raze_always_inline void operator()(predicated_tag) {
			const auto count = size() / sizeof(vt_in);
			source_type::from_ptr(_in_iterator, algorithm::to_address(_in_iterator) + count);
			destination_type::from_ptr(_out_iterator, algorithm::to_address(_out_iterator) + count);
		}

		template <class ParTraits>
		raze_always_inline void operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_read_iter<unchecked_iterator_type, unchecked_sentinel_type> &&
				par::writable_it<unchecked_out_iterator_type>)
		{
			if (options::is_restrict<ParTraits>() || par::disjoint_or_same(_in_iterator, _out_iterator, count)) {
				par::map2<copy_t>(tr, _in_iterator, _out_iterator, count);
				_in_iterator  += static_cast<std::iter_difference_t<unchecked_iterator_type>>(count);
				_out_iterator += static_cast<std::iter_difference_t<unchecked_out_iterator_type>>(count);
				return;
			}
			auto res = options::rebind_algo<copy_t>(options::drop_par(tr))(
				_in_iterator, _in_sentinel, _out_iterator);
			_in_iterator  = std::move(res.in);
			_out_iterator = std::move(res.out);
		}

		constexpr raze_always_inline std::ranges::in_out_result<iterator_type, out_iterator_type> result() {
			return { _source.wrap(std::move(_in_iterator)), _dest.wrap(std::move(_out_iterator)) };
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

	template <std::input_iterator InIt, std::sentinel_for<InIt> Sent, std::weakly_incrementable OutIt>
	constexpr raze_always_inline std::ranges::in_out_result<InIt, OutIt> operator()(InIt first, 
		Sent last, OutIt result) const requires(std::indirectly_copyable<InIt, OutIt>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)), get_destination(std::move(result)));
	}

	template <std::ranges::input_range R, std::weakly_incrementable OutIt>
	constexpr raze_always_inline std::ranges::in_out_result<std::ranges::borrowed_iterator_t<R>, OutIt>
		operator()(R&& r, OutIt result) const requires(std::indirectly_copyable<std::ranges::iterator_t<R>, OutIt>)
	{
		return this->dispatch(get_source(std::forward<R>(r)), get_destination(std::move(result)));
	}
};


/**
 * @ingroup raze_algo_copy
 * @razeheader{raze/algorithm/copy/Copy.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Copies the elements in a range to another range.
 *
 * 1) Copies all elements in the range `[first, last)` to another range beginning at `result`.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `copy(std::ranges::begin(r), std::ranges::end(r), std::move(result))`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator InIt, std::sentinel_for<InIt> Sent,
 *           std::weakly_incrementable OutIt >
 *   requires(std::indirectly_copyable<InIt, OutIt>)
 * constexpr std::ranges::in_out_result<InIt, OutIt>
 * copy( InIt first, Sent last, OutIt result );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R, std::weakly_incrementable OutIt >
 *   requires(std::indirectly_copyable<std::ranges::iterator_t<R>, OutIt>)
 * constexpr std::ranges::in_out_result<std::ranges::borrowed_iterator_t<R>, OutIt>
 * copy( R&& r, OutIt result );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the source range of elements to copy
 * - `r`             - the source range of elements to copy
 * - `result`        - the beginning of the destination range (must be large enough to hold all copied elements)
 *
 * ### Return value
 * A `std::ranges::in_out_result` containing:
 * - `in`: an iterator comparing equal to `last` (or `std::ranges::end(r)`).
 * - `out`: an iterator pointing past the last written element in the destination range.
 *
 * ### Complexity
 * Linear: exactly `std::ranges::distance(first, last)` (or `std::ranges::distance(r)`) assignments.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **Defaults:** `raze::options::unroll<4>`.
 *
 * ### Notes
 * - The behavior is undefined if the source and destination ranges overlap. For overlapping rightward shifts,
 *   use `raze::algorithm::copy_backward`.
 * - Contiguous ranges of identical trivially copyable types take the native `memcpy` fast path; distinct
 *   arithmetic types satisfying `raze::vx::supports_fast_conversion` use explicit SIMD `raze::vx::convert`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/copy/Copy.h>
 *
 * void println(const auto& seq) {
 *     for (const auto& elem : seq) std::cout << elem << ' ';
 *     std::cout << '\n';
 * }
 *
 * int main() {
 *     const std::vector<int> src{1, 2, 3, 4, 5};
 *
 *     // Identical trivially copyable types (native memcpy path)
 *     std::vector<int> dst_i(src.size());
 *     raze::algorithm::copy(src, dst_i.begin());
 *     println(dst_i);
 *
 *     // Cross-type arithmetic copy (explicit SIMD conversion path via vx::convert)
 *     std::vector<float> dst_f(src.size());
 *     auto [in, out] = raze::algorithm::copy(src, dst_f.begin());
 *     println(dst_f);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 1 2 3 4 5
 * 1 2 3 4 5
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::copy_backward`
 * - `raze::algorithm::copy_if`
 * - `raze::algorithm::copy_n`
*/
constexpr inline auto copy = options::function_with_traits<copy_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_COPY_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/copy/Copy.h>
#  define RAZE_ALGO_TPL    copy_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_COPY_H_ 1
#endif
