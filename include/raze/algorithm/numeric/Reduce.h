#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_REDUCE_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_REDUCE_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_REDUCE_H_ 1
#endif
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/numeric/ReduceTraits.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <raze/options/Options.h>
#include <functional>
#include <iterator>
#include <src/raze/concurrency/ParallelDispatch.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct reduce_t : Traits, dispatchable<reduce_t<Traits>> {
	template <source Source, class T, class BinaryOp>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using iterator_type = typename source_type::iterator_type;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;
		using raw_value_type = std::iter_value_t<unchecked_iterator_type>;

		static constexpr numeric_reduce_kind kind = classify_reduce_op<BinaryOp, raw_value_type>();

		static consteval bool vectorizable() noexcept {
			return contiguous_source<source_type> &&
				!traits::is_iterator_volatile_v<iterator_type> &&
				vectorizable_value_type<raw_value_type> &&
				std::same_as<std::remove_cvref_t<T>, std::remove_cvref_t<raw_value_type>> &&
				kind != numeric_reduce_kind::none &&
				(std::integral<raw_value_type> || options::is_associative<Traits>());
		}

		using vector_value_type = std::conditional_t<vectorizable(), raw_value_type, void>;
		using align = options::alignments<Traits, 1>;

		raze_no_unique_address source_type _source;
		unchecked_iterator_type _it;
		raze_no_unique_address unchecked_sentinel_type _sent;
		T _init;
		raze_no_unique_address BinaryOp _op;

		constexpr explicit kernel(Source&& src, T init, BinaryOp op)
			: _source(std::forward<Source>(src)),
			  _it(_source.ubegin()),
			  _sent(_source.uend()),
			  _init(std::move(init)),
			  _op(std::move(op))
		{}

		constexpr void expects() const {
			align::verify(_source);
		}

		raze_always_inline constexpr void operator()() {
			if constexpr (options::is_strict<Traits>()) {
				if (!std::is_constant_evaluated()) {
					algorithm::strict_reduce_loop(_it, _sent, _init, _op);
					return;
				}
			}
			raze_novec_loop((; _it != _sent; ++_it), {
				_init = algorithm::invoke(_op, std::move(_init), *_it);
			})
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) requires(vectorizable()) {
			auto* ptr = algorithm::to_address(_it);
			_init = numeric_reduce_ops<kind, raw_value_type>::template run_simd<Traits, align, Tag>(ptr, aligned_size, _init);
			source_type::from_ptr(_it, ptr);
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag) requires(vectorizable()) {
			auto* const base = algorithm::to_address(_it);
			const sizetype count = size() / sizeof(raw_value_type);
			_init = numeric_reduce_ops<kind, raw_value_type>::template run_predicated<Traits, align, Tag>(base, count, _init);
			source_type::from_ptr(_it, base + count);
		}

		template <class ParTraits>
		raze_always_inline bool operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_read_iter<unchecked_iterator_type, unchecked_sentinel_type> &&
				std::is_constructible_v<T, std::iter_reference_t<unchecked_iterator_type>> &&
				std::is_copy_constructible_v<BinaryOp>)
		{
			if constexpr (options::is_strict<ParTraits>() && std::floating_point<std::remove_cvref_t<T>>)
				return false;
			const auto first = _it;
			auto op = _op;
			const auto chunk_tr = options::drop_par(tr);
			return par::reduce_if_large<T, sizeof(raw_value_type)>(
				tr, count,
				[first, op, chunk_tr](sizetype off, sizetype cnt) -> T {
					using diff_t = std::iter_difference_t<unchecked_iterator_type>;
					auto local_op = op;
					if constexpr (vectorizable()) {
						return options::rebind_algo<reduce_t>(chunk_tr)(
							first + static_cast<diff_t>(off),
							first + static_cast<diff_t>(off + cnt),
							numeric_reduce_ops<kind, raw_value_type>::identity(),
							local_op);
					}
					else {
						T acc = static_cast<T>(first[static_cast<diff_t>(off)]);
						for (sizetype i = 1; i < cnt; ++i)
							acc = algorithm::invoke(local_op, std::move(acc), first[static_cast<diff_t>(off + i)]);
						return acc;
					}
				},
				_init, _op);
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source_type>)
		{
			return source_type::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source.size();
		}

		raze_nodiscard constexpr raze_always_inline T result() {
			return std::move(_init);
		}
	};

	template <std::input_iterator It, std::sentinel_for<It> Sent>
	raze_nodiscard constexpr raze_always_inline std::iter_value_t<It>
	operator()(It first, Sent last) const
		requires(std::default_initializable<std::iter_value_t<It>>)
	{
		return (*this)(std::move(first), std::move(last), std::iter_value_t<It>{}, std::plus<>{});
	}

	template <std::ranges::input_range R>
	raze_nodiscard constexpr raze_always_inline std::ranges::range_value_t<R>
	operator()(R&& r) const
		requires(std::default_initializable<std::ranges::range_value_t<R>>)
	{
		return (*this)(std::forward<R>(r), std::ranges::range_value_t<R>{}, std::plus<>{});
	}

	template <std::input_iterator It, std::sentinel_for<It> Sent,
		class T = std::iter_value_t<It>, class BinaryOp = std::plus<>>
	raze_nodiscard constexpr raze_always_inline T
	operator()(It first, Sent last, T init, BinaryOp op = {}) const
		requires(std::invocable<BinaryOp&, T, std::iter_reference_t<It>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			std::move(init), traits::fwd_fn(op));
	}

	template <std::ranges::input_range R,
		class T = std::ranges::range_value_t<R>, class BinaryOp = std::plus<>>
	raze_nodiscard constexpr raze_always_inline T
	operator()(R&& r, T init, BinaryOp op = {}) const
		requires(std::invocable<BinaryOp&, T, std::ranges::range_reference_t<R>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)),
			std::move(init), traits::fwd_fn(op));
	}
};

/**
 * @ingroup raze_algo_numeric
 * @razeheader{raze/algorithm/numeric/Reduce.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Reduces a range of elements using a binary associative/commutative operation.
 *
 * 1) Reduces `[first, last)` starting from `std::iter_value_t<It>{}` using `std::plus<>`.
 *
 * 2) Same as (1), using range `r`.
 *
 * 3) Reduces `[first, last)` starting from `init` using `op`.
 *
 * 4) Same as (3), using range `r`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel default sum overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent >
 * constexpr std::iter_value_t<It> reduce( It first, Sent last );
 *
 * // (2) Range default sum overload
 * template< std::ranges::input_range R >
 * constexpr std::ranges::range_value_t<R> reduce( R&& r );
 *
 * // (3) Iterator-sentinel custom init/op overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent,
 *           class T = std::iter_value_t<It>, class BinaryOp = std::plus<> >
 * constexpr T reduce( It first, Sent last, T init, BinaryOp op = {} );
 *
 * // (4) Range custom init/op overload
 * template< std::ranges::input_range R,
 *           class T = std::ranges::range_value_t<R>, class BinaryOp = std::plus<> >
 * constexpr T reduce( R&& r, T init, BinaryOp op = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - input range of elements
 * - `r`             - input range of elements
 * - `init`          - initial value
 * - `op`            - associative and commutative binary reduction operation (defaults to `std::plus<>`)
 *
 * ### Return value
 * The reduced value.
 *
 * ### Complexity
 * Linear: `O(N)` applications of `op`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/numeric/Reduce.h>
 *
 * int main() {
 *     const std::vector<int> v{1, 2, 3, 4, 5};
 *     std::cout << raze::algorithm::reduce(v) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 15
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::accumulate`
 * - `raze::algorithm::transform_reduce`
 */
constexpr inline auto reduce = options::function_with_traits<reduce_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_REDUCE_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/numeric/Reduce.h>
#  define RAZE_ALGO_TPL    reduce_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_REDUCE_H_ 1
#endif
