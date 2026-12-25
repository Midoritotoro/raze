#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_ADJACENTDIFFERENCE_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_ADJACENTDIFFERENCE_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_ADJACENTDIFFERENCE_H_ 1
#endif
#include <src/raze/algorithm/numeric/ScanCommon.h>
#include <raze/options/Options.h>
#include <algorithm>
#include <functional>
#include <iterator>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct adjacent_difference_t : Traits, dispatchable<adjacent_difference_t<Traits>> {
	template <source Source, destination Destination, class BinaryOp>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using dest_type = std::remove_cvref_t<Destination>;

		using iterator_type = typename source_type::iterator_type;
		using out_iterator_type = typename dest_type::iterator_type;

		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;
		using unchecked_out_iterator_type = typename dest_type::unchecked_iterator_type;

		using value_type = std::iter_value_t<unchecked_iterator_type>;
		using vector_value_type = value_type;

		static consteval bool vectorizable() noexcept {
			return contiguous_source<source_type> && contiguous_destination<dest_type>
				&& !traits::is_iterator_volatile_v<iterator_type>
				&& !traits::is_iterator_volatile_v<out_iterator_type>
				&& std::same_as<value_type, destination_value_t<dest_type>>
				&& vectorizable_value_type<value_type>
				&& (is_adj_diff_std_op<BinaryOp, value_type>()
					|| std::invocable<BinaryOp&, vx::simd<value_type, vx::default_abi>, vx::simd<value_type, vx::default_abi>>);
		}

		raze_no_unique_address source_type _source;
		raze_no_unique_address dest_type _dest;
		unchecked_iterator_type _in;
		raze_no_unique_address unchecked_sentinel_type _sent;
		unchecked_out_iterator_type _out;
		raze_no_unique_address BinaryOp _op;

		constexpr explicit kernel(Source&& src, Destination&& dst, BinaryOp op)
			: _source(std::forward<Source>(src)),
			  _dest(std::forward<Destination>(dst)),
			  _in(_source.ubegin()),
			  _sent(_source.uend()),
			  _out(_dest.ubegin()),
			  _op(std::move(op))
		{}

		raze_always_inline constexpr void operator()() {
			if (_in == _sent) return;

			std::iter_value_t<unchecked_iterator_type> acc = *_in;
			*_out = acc;
			++_out;
			for (++_in; _in != _sent; ++_in, ++_out) {
				std::iter_value_t<unchecked_iterator_type> val = *_in;
				*_out = algorithm::invoke(_op, val, std::move(acc));
				acc = std::move(val);
			}
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) requires(vx::native<Tag>) {
			const auto* in_ptr = algorithm::to_address(_in);
			const auto* end_ptr = in_ptr + static_cast<sizetype>(algorithm::iter_distance(_in, _sent));
			auto* out_ptr = algorithm::to_address(_out);

			value_type first_val = *in_ptr;
			*out_ptr = first_val;
			++in_ptr; ++out_ptr;

			const auto* aligned_end = bytes_pointer_offset(in_ptr, aligned_size);
			value_type tail_acc = first_val;

			if (out_ptr >= end_ptr || out_ptr + (end_ptr - in_ptr) <= in_ptr - 1) {
				raze_disable_unrolling
				while (in_ptr != aligned_end) {
					const auto cur = vx::load<Tag>(in_ptr);
					const auto prev = vx::load<Tag>(in_ptr - 1);
					vx::store(out_ptr, adj_diff_combine<BinaryOp, value_type>(_op, cur, prev));
					advance_bytes(in_ptr, out_ptr, sizeof(Tag));
				}
				tail_acc = *(in_ptr - 1);
			}
			else {
				auto prev_v = vx::broadcast<Tag>(first_val);
				raze_disable_unrolling
				while (in_ptr != aligned_end) {
					const auto cur = vx::load<Tag>(in_ptr);
					const auto shifted = vx::slide_right_merge(cur, prev_v, std::integral_constant<sizetype, 1>{});
					vx::store(out_ptr, adj_diff_combine<BinaryOp, value_type>(_op, cur, shifted));
					prev_v = cur;
					advance_bytes(in_ptr, out_ptr, sizeof(Tag));
				}
				tail_acc = prev_v[Tag::size() - 1];
			}

			if (in_ptr != end_ptr) {
				value_type acc = std::move(tail_acc);
				for (; in_ptr != end_ptr; ++in_ptr, ++out_ptr) {
					value_type val = *in_ptr;
					*out_ptr = algorithm::invoke(_op, val, std::move(acc));
					acc = std::move(val);
				}
			}

			source_type::from_ptr(_in, in_ptr);
			dest_type::from_ptr(_out, out_ptr);
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			const auto total = _source.size();
			return total > sizeof(value_type) ? total - sizeof(value_type) : sizetype(0);
		}

		raze_nodiscard constexpr raze_always_inline
		std::ranges::in_out_result<iterator_type, out_iterator_type> result() {
			return { _source.wrap(std::move(_in)), _dest.wrap(std::move(_out)) };
		}
	};

	template <std::input_iterator It, std::sentinel_for<It> Sent, std::weakly_incrementable Out,
		class BinaryOp = std::minus<>>
	constexpr raze_always_inline std::ranges::in_out_result<It, Out>
	operator()(It first, Sent last, Out result, BinaryOp op = {}) const
		requires(std::indirectly_writable<Out, const std::iter_value_t<It>&> &&
			std::invocable<BinaryOp&, const std::iter_value_t<It>&, std::iter_value_t<It>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			get_destination(std::move(result)), traits::fwd_fn(op));
	}

	template <std::ranges::input_range R, std::weakly_incrementable Out,
		class BinaryOp = std::minus<>>
	constexpr raze_always_inline std::ranges::in_out_result<std::ranges::borrowed_iterator_t<R>, Out>
	operator()(R&& r, Out result, BinaryOp op = {}) const
		requires(std::indirectly_writable<Out, const std::ranges::range_value_t<R>&> &&
			std::invocable<BinaryOp&, const std::ranges::range_value_t<R>&, std::ranges::range_value_t<R>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)),
			get_destination(std::move(result)), traits::fwd_fn(op));
	}
};

/**
 * @ingroup raze_algo_numeric
 * @razeheader{raze/algorithm/numeric/AdjacentDifference.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Computes differences between adjacent elements of a range.
 *
 * 1) Writes `*first` to `*result`, and for each subsequent element writes `std::invoke(op, x_i, x_{i-1})`
 *    to `*(result + i)`. Safe when `result == first` (in-place).
 *
 * 2) Same as (1), using range `r`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent,
 *           std::weakly_incrementable Out, class BinaryOp = std::minus<> >
 * constexpr std::ranges::in_out_result<It, Out>
 * adjacent_difference( It first, Sent last, Out result, BinaryOp op = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R,
 *           std::weakly_incrementable Out, class BinaryOp = std::minus<> >
 * constexpr std::ranges::in_out_result<std::ranges::borrowed_iterator_t<R>, Out>
 * adjacent_difference( R&& r, Out result, BinaryOp op = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last`, `r` - input range of elements
 * - `result`             - beginning of destination range (may equal `first`)
 * - `op`                 - binary difference operation (defaults to `std::minus<>`)
 *
 * ### Return value
 * A `std::ranges::in_out_result` `{in, out}`.
 *
 * ### Complexity
 * Linear: `max(N - 1, 0)` applications of `op`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/numeric/AdjacentDifference.h>
 *
 * int main() {
 *     std::vector<int> v{2, 4, 6, 8, 10};
 *     raze::algorithm::adjacent_difference(v, v.begin());
 *     for (int x : v) std::cout << x << ' ';
 *     std::cout << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 2 2 2 2 2 
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::partial_sum`
 */
constexpr inline auto adjacent_difference = options::function_with_traits<adjacent_difference_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_ADJACENTDIFFERENCE_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/numeric/AdjacentDifference.h>
#  define RAZE_ALGO_TPL    adjacent_difference_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_ADJACENTDIFFERENCE_H_ 1
#endif
