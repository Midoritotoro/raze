#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_TRANSFORMREDUCE_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_TRANSFORMREDUCE_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_TRANSFORMREDUCE_H_ 1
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
struct transform_reduce_t : Traits, dispatchable<transform_reduce_t<Traits>> {
	template <class... Args>
	struct kernel;

	template <source Source, class T, class ReduceOp, class TransformOp>
	kernel(Source&&, T, ReduceOp, TransformOp)
		-> kernel<Source, T, ReduceOp, TransformOp>;

	template <source Source1, std::input_iterator It2, class T, class ReduceOp, class TransformOp>
	kernel(Source1&&, It2, T, ReduceOp, TransformOp)
		-> kernel<Source1, It2, T, ReduceOp, TransformOp>;

	template <source Source1, source Source2, class T, class ReduceOp, class TransformOp>
	kernel(Source1&&, Source2&&, T, ReduceOp, TransformOp)
		-> kernel<Source1, Source2, T, ReduceOp, TransformOp>;

	template <source Source, class T, class ReduceOp, class TransformOp>
	struct kernel<Source, T, ReduceOp, TransformOp> {
		using source_type = std::remove_cvref_t<Source>;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

		using vector_value_type = void;

		static consteval bool vectorizable() noexcept {
			return false;
		}

		raze_no_unique_address source_type _source;
		unchecked_iterator_type _it;
		raze_no_unique_address unchecked_sentinel_type _sent;
		T _init;
		raze_no_unique_address ReduceOp _reduce;
		raze_no_unique_address TransformOp _transform;

		constexpr explicit kernel(Source&& src, T init, ReduceOp red, TransformOp trans)
			: _source(std::forward<Source>(src)),
			  _it(_source.ubegin()),
			  _sent(_source.uend()),
			  _init(std::move(init)),
			  _reduce(std::move(red)),
			  _transform(std::move(trans))
		{}

		raze_always_inline constexpr void operator()() {
			if constexpr (options::is_strict<Traits>()) {
				if (!std::is_constant_evaluated()) {
					algorithm::strict_transform_reduce_unary_loop(_it, _sent, _init, _reduce, _transform);
					return;
				}
			}
			for (; _it != _sent; ++_it)
				_init = algorithm::invoke(_reduce, std::move(_init), algorithm::invoke(_transform, *_it));
		}

		template <class ParTraits>
		raze_always_inline bool operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_read_iter<unchecked_iterator_type, unchecked_sentinel_type> &&
				std::is_copy_constructible_v<ReduceOp> && std::is_copy_constructible_v<TransformOp>)
		{
			if constexpr (options::is_strict<ParTraits>() && std::floating_point<std::remove_cvref_t<T>>)
				return false;
			const auto first = _it;
			auto red = _reduce;
			auto trans = _transform;
			return par::reduce_if_large<T, sizeof(std::iter_value_t<unchecked_iterator_type>)>(
				tr, count,
				[first, red, trans](sizetype off, sizetype cnt) -> T {
					using diff_t = std::iter_difference_t<unchecked_iterator_type>;
					auto local_red = red;
					auto local_trans = trans;
					T acc = static_cast<T>(algorithm::invoke(local_trans, first[static_cast<diff_t>(off)]));
					for (sizetype i = 1; i < cnt; ++i)
						acc = algorithm::invoke(local_red, std::move(acc),
							algorithm::invoke(local_trans, first[static_cast<diff_t>(off + i)]));
					return acc;
				},
				_init, _reduce);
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

	template <source Source1, std::input_iterator It2, class T, class ReduceOp, class TransformOp>
	struct kernel<Source1, It2, T, ReduceOp, TransformOp> {
		using source1_type = std::remove_cvref_t<Source1>;
		using unchecked_iterator1_type = typename source1_type::unchecked_iterator_type;
		using unchecked_sentinel1_type = typename source1_type::unchecked_sentinel_type;

		using vector_value_type = void;

		static consteval bool vectorizable() noexcept {
			return false;
		}

		raze_no_unique_address source1_type _source1;
		unchecked_iterator1_type _it1;
		raze_no_unique_address unchecked_sentinel1_type _sent1;
		It2 _it2;
		T _init;
		raze_no_unique_address ReduceOp _reduce;
		raze_no_unique_address TransformOp _transform;

		constexpr explicit kernel(Source1&& s1, It2 it2, T init, ReduceOp red, TransformOp trans)
			: _source1(std::forward<Source1>(s1)),
			  _it1(_source1.ubegin()),
			  _sent1(_source1.uend()),
			  _it2(std::move(it2)),
			  _init(std::move(init)),
			  _reduce(std::move(red)),
			  _transform(std::move(trans))
		{}

		raze_always_inline constexpr void operator()() {
			if constexpr (options::is_strict<Traits>()) {
				if (!std::is_constant_evaluated()) {
					algorithm::strict_transform_reduce_binary_loop(_it1, _sent1, _it2, _init, _reduce, _transform);
					return;
				}
			}
			for (; _it1 != _sent1; ++_it1, ++_it2)
				_init = algorithm::invoke(_reduce, std::move(_init), algorithm::invoke(_transform, *_it1, *_it2));
		}

		template <class ParTraits>
		raze_always_inline bool operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_read_iter<unchecked_iterator1_type, unchecked_sentinel1_type> &&
				std::random_access_iterator<It2> &&
				std::is_copy_constructible_v<ReduceOp> && std::is_copy_constructible_v<TransformOp>)
		{
			if constexpr (options::is_strict<ParTraits>() && std::floating_point<std::remove_cvref_t<T>>)
				return false;
			const auto first1 = _it1;
			const auto first2 = _it2;
			auto red = _reduce;
			auto trans = _transform;
			constexpr sizetype s1 = sizeof(std::iter_value_t<unchecked_iterator1_type>);
			constexpr sizetype s2 = sizeof(std::iter_value_t<It2>);
			return par::reduce_if_large<T, (s1 < s2 ? s1 : s2)>(
				tr, count,
				[first1, first2, red, trans](sizetype off, sizetype cnt) -> T {
					using d1_t = std::iter_difference_t<unchecked_iterator1_type>;
					using d2_t = std::iter_difference_t<It2>;
					auto local_red = red;
					auto local_trans = trans;
					T acc = static_cast<T>(algorithm::invoke(local_trans,
						first1[static_cast<d1_t>(off)], first2[static_cast<d2_t>(off)]));
					for (sizetype i = 1; i < cnt; ++i)
						acc = algorithm::invoke(local_red, std::move(acc),
							algorithm::invoke(local_trans,
								first1[static_cast<d1_t>(off + i)], first2[static_cast<d2_t>(off + i)]));
					return acc;
				},
				_init, _reduce);
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source1_type>)
		{
			return source1_type::static_size();
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			return _source1.size();
		}

		raze_nodiscard constexpr raze_always_inline T result() {
			return std::move(_init);
		}
	};

	template <source Source1, source Source2, class T, class ReduceOp, class TransformOp>
	struct kernel<Source1, Source2, T, ReduceOp, TransformOp> {
		using source1_type = std::remove_cvref_t<Source1>;
		using source2_type = std::remove_cvref_t<Source2>;
		using iterator1_type = typename source1_type::iterator_type;
		using iterator2_type = typename source2_type::iterator_type;
		using unchecked_iterator1_type = typename source1_type::unchecked_iterator_type;
		using unchecked_sentinel1_type = typename source1_type::unchecked_sentinel_type;
		using unchecked_iterator2_type = typename source2_type::unchecked_iterator_type;
		using unchecked_sentinel2_type = typename source2_type::unchecked_sentinel_type;
		using vt1 = std::iter_value_t<unchecked_iterator1_type>;
		using vt2 = std::iter_value_t<unchecked_iterator2_type>;

		static consteval bool vectorizable() noexcept {
			return contiguous_source<source1_type> && contiguous_source<source2_type> &&
				!traits::is_iterator_volatile_v<iterator1_type> &&
				!traits::is_iterator_volatile_v<iterator2_type> &&
				vectorizable_value_type<vt1> &&
				std::same_as<std::remove_cvref_t<vt1>, std::remove_cvref_t<vt2>> &&
				std::same_as<std::remove_cvref_t<T>, std::remove_cvref_t<vt1>> &&
				is_dot_product_ops<ReduceOp, TransformOp, vt1>() &&
				(std::integral<vt1> || options::is_associative<Traits>());
		}

		using vector_value_type = std::conditional_t<vectorizable(), vt1, void>;
		using align = options::alignments<Traits, 2>;

		raze_no_unique_address source1_type _source1;
		raze_no_unique_address source2_type _source2;
		unchecked_iterator1_type _it1;
		raze_no_unique_address unchecked_sentinel1_type _sent1;
		unchecked_iterator2_type _it2;
		raze_no_unique_address unchecked_sentinel2_type _sent2;
		T _init;
		raze_no_unique_address ReduceOp _reduce;
		raze_no_unique_address TransformOp _transform;

		constexpr explicit kernel(Source1&& s1, Source2&& s2, T init, ReduceOp red, TransformOp trans)
			: _source1(std::forward<Source1>(s1)),
			  _source2(std::forward<Source2>(s2)),
			  _it1(_source1.ubegin()),
			  _sent1(_source1.uend()),
			  _it2(_source2.ubegin()),
			  _sent2(_source2.uend()),
			  _init(std::move(init)),
			  _reduce(std::move(red)),
			  _transform(std::move(trans))
		{}

		constexpr void expects() const {
			align::verify(_source1, _source2);
		}

		raze_always_inline constexpr void operator()() {
			if constexpr (options::is_strict<Traits>()) {
				if (!std::is_constant_evaluated()) {
					algorithm::strict_transform_reduce_binary_loop(_it1, _sent1, _it2, _sent2, _init, _reduce, _transform);
					return;
				}
			}
			raze_novec_loop((; _it1 != _sent1 && _it2 != _sent2; ++_it1, ++_it2), {
				_init = algorithm::invoke(_reduce, std::move(_init), algorithm::invoke(_transform, *_it1, *_it2));
			})
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) requires(vectorizable()) {
			auto* p1 = algorithm::to_address(_it1);
			auto* p2 = algorithm::to_address(_it2);
			_init = dot_product_ops<vt1>::template run_simd<Traits, align, Tag>(p1, p2, aligned_size, _init);
			source1_type::from_ptr(_it1, p1);
			source2_type::from_ptr(_it2, p2);
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag) requires(vectorizable()) {
			auto* const base1 = algorithm::to_address(_it1);
			auto* const base2 = algorithm::to_address(_it2);
			const sizetype count = size() / sizeof(vt1);
			_init = dot_product_ops<vt1>::template run_predicated<Traits, align, Tag>(base1, base2, count, _init);
			source1_type::from_ptr(_it1, base1 + count);
			source2_type::from_ptr(_it2, base2 + count);
		}

		template <class ParTraits>
		raze_always_inline bool operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_read_iter<unchecked_iterator1_type, unchecked_sentinel1_type> &&
				par::can_read_iter<unchecked_iterator2_type, unchecked_sentinel2_type> &&
				std::is_copy_constructible_v<ReduceOp> && std::is_copy_constructible_v<TransformOp>)
		{
			if constexpr (options::is_strict<ParTraits>() && std::floating_point<std::remove_cvref_t<T>>)
				return false;
			const auto first1 = _it1;
			const auto first2 = _it2;
			auto red = _reduce;
			auto trans = _transform;
			const auto chunk_tr = options::drop_par(tr);
			constexpr sizetype s1 = sizeof(vt1);
			constexpr sizetype s2 = sizeof(vt2);
			return par::reduce_if_large<T, (s1 < s2 ? s1 : s2)>(
				tr, count,
				[first1, first2, red, trans, chunk_tr](sizetype off, sizetype cnt) -> T {
					using d1_t = std::iter_difference_t<unchecked_iterator1_type>;
					using d2_t = std::iter_difference_t<unchecked_iterator2_type>;
					auto local_red = red;
					auto local_trans = trans;
					if constexpr (vectorizable()) {
						return options::rebind_algo<transform_reduce_t>(chunk_tr)(
							first1 + static_cast<d1_t>(off),
							first1 + static_cast<d1_t>(off + cnt),
							first2 + static_cast<d2_t>(off),
							first2 + static_cast<d2_t>(off + cnt),
							vt1{ 0 },
							local_red, local_trans);
					}
					else {
						T acc = static_cast<T>(algorithm::invoke(local_trans,
							first1[static_cast<d1_t>(off)], first2[static_cast<d2_t>(off)]));
						for (sizetype i = 1; i < cnt; ++i)
							acc = algorithm::invoke(local_red, std::move(acc),
								algorithm::invoke(local_trans,
									first1[static_cast<d1_t>(off + i)], first2[static_cast<d2_t>(off + i)]));
						return acc;
					}
				},
				_init, _reduce);
		}

		raze_nodiscard static constexpr raze_always_inline decltype(auto) static_size()
			requires(constexpr_sized_source<source1_type> && constexpr_sized_source<source2_type>)
		{
			constexpr sizetype s1 = sizeof(std::iter_value_t<unchecked_iterator1_type>);
			constexpr sizetype s2 = sizeof(std::iter_value_t<unchecked_iterator2_type>);
			constexpr sizetype n1 = sizetype(source1_type::static_size()) / s1;
			constexpr sizetype n2 = sizetype(source2_type::static_size()) / s2;
			constexpr sizetype n = n1 < n2 ? n1 : n2;
			return std::integral_constant<sizetype, n * s1>{};
		}

		raze_nodiscard constexpr raze_always_inline sizetype size() const {
			constexpr sizetype s1 = sizeof(std::iter_value_t<unchecked_iterator1_type>);
			constexpr sizetype s2 = sizeof(std::iter_value_t<unchecked_iterator2_type>);
			const auto n1 = _source1.size() / s1;
			const auto n2 = _source2.size() / s2;
			return (n1 < n2 ? n1 : n2) * s1;
		}

		raze_nodiscard constexpr raze_always_inline T result() {
			return std::move(_init);
		}
	};

	template <std::input_iterator It, std::sentinel_for<It> Sent,
		class T, class BinaryOp, class UnaryOp>
	raze_nodiscard constexpr raze_always_inline T
	operator()(It first, Sent last, T init, BinaryOp reduce_op, UnaryOp transform_op) const
		requires(std::invocable<UnaryOp&, std::iter_reference_t<It>> &&
			std::invocable<BinaryOp&, T, std::invoke_result_t<UnaryOp&, std::iter_reference_t<It>>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			std::move(init), traits::fwd_fn(reduce_op), traits::fwd_fn(transform_op));
	}

	template <std::ranges::input_range R, class T, class BinaryOp, class UnaryOp>
	raze_nodiscard constexpr raze_always_inline T
	operator()(R&& r, T init, BinaryOp reduce_op, UnaryOp transform_op) const
		requires(std::invocable<UnaryOp&, std::ranges::range_reference_t<R>> &&
			std::invocable<BinaryOp&, T, std::invoke_result_t<UnaryOp&, std::ranges::range_reference_t<R>>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)),
			std::move(init), traits::fwd_fn(reduce_op), traits::fwd_fn(transform_op));
	}

	template <std::input_iterator It1, std::sentinel_for<It1> Sent1, std::input_iterator It2,
		class T, class BinaryOp1 = std::plus<>, class BinaryOp2 = std::multiplies<>>
	raze_nodiscard constexpr raze_always_inline T
	operator()(It1 first1, Sent1 last1, It2 first2, T init,
		BinaryOp1 reduce_op = {}, BinaryOp2 transform_op = {}) const
			requires(!std::sentinel_for<T, It2> &&
				std::invocable<BinaryOp2&, std::iter_reference_t<It1>, std::iter_reference_t<It2>> &&
				std::invocable<BinaryOp1&, T,
					std::invoke_result_t<BinaryOp2&, std::iter_reference_t<It1>, std::iter_reference_t<It2>>>)
	{
		return this->dispatch(get_source(std::move(first1), std::move(last1)),
			std::move(first2), std::move(init),
			traits::fwd_fn(reduce_op), traits::fwd_fn(transform_op));
	}

	template <std::input_iterator It1, std::sentinel_for<It1> Sent1,
		std::input_iterator It2, std::sentinel_for<It2> Sent2,
		class T, class BinaryOp1 = std::plus<>, class BinaryOp2 = std::multiplies<>>
	raze_nodiscard constexpr raze_always_inline T
	operator()(It1 first1, Sent1 last1, It2 first2, Sent2 last2, T init,
		BinaryOp1 reduce_op = {}, BinaryOp2 transform_op = {}) const
			requires(std::invocable<BinaryOp2&, std::iter_reference_t<It1>, std::iter_reference_t<It2>> &&
				std::invocable<BinaryOp1&, T,
					std::invoke_result_t<BinaryOp2&, std::iter_reference_t<It1>, std::iter_reference_t<It2>>>)
	{
		return this->dispatch(get_source(std::move(first1), std::move(last1)),
			get_source(std::move(first2), std::move(last2)), std::move(init),
			traits::fwd_fn(reduce_op), traits::fwd_fn(transform_op));
	}

	template <std::ranges::input_range R1, std::ranges::input_range R2,
		class T, class BinaryOp1 = std::plus<>, class BinaryOp2 = std::multiplies<>>
	raze_nodiscard constexpr raze_always_inline T
	operator()(R1&& r1, R2&& r2, T init, BinaryOp1 reduce_op = {}, BinaryOp2 transform_op = {}) const
		requires(std::invocable<BinaryOp2&, std::ranges::range_reference_t<R1>, std::ranges::range_reference_t<R2>> &&
			std::invocable<BinaryOp1&, T,
				std::invoke_result_t<BinaryOp2&, std::ranges::range_reference_t<R1>, std::ranges::range_reference_t<R2>>>)
	{
		return this->dispatch(get_source(std::forward<R1>(r1)),
			get_source(std::forward<R2>(r2)), std::move(init),
			traits::fwd_fn(reduce_op), traits::fwd_fn(transform_op));
	}
};

/**
 * @ingroup raze_algo_numeric
 * @razeheader{raze/algorithm/numeric/TransformReduce.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Applies a unary or binary transformation and reduces the results into a single value.
 *
 * 1) Unary iterator-sentinel form: transforms each element of `[first, last)` via `transform_op`
 *    and reduces with `reduce_op` starting from `init`.
 *
 * 2) Unary range form: same as (1) using range `r`.
 *
 * 3) Binary iterator form (unbounded second range): transforms pairs `(*i1, *i2)` via `transform_op`
 *    (default `std::multiplies<>`) and reduces via `reduce_op` (default `std::plus<>`).
 *
 * 4) Binary iterator-sentinel form (two bounded ranges).
 *
 * 5) Binary range form using `r1` and `r2`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Unary iterator-sentinel
 * template< std::input_iterator It, std::sentinel_for<It> Sent,
 *           class T, class BinaryOp, class UnaryOp >
 * constexpr T transform_reduce( It first, Sent last, T init, BinaryOp reduce_op, UnaryOp transform_op );
 *
 * // (2) Unary range
 * template< std::ranges::input_range R, class T, class BinaryOp, class UnaryOp >
 * constexpr T transform_reduce( R&& r, T init, BinaryOp reduce_op, UnaryOp transform_op );
 *
 * // (3) Binary iterator (unbounded second sequence)
 * template< std::input_iterator It1, std::sentinel_for<It1> Sent1, std::input_iterator It2,
 *           class T, class BinaryOp1 = std::plus<>, class BinaryOp2 = std::multiplies<> >
 * constexpr T transform_reduce( It1 first1, Sent1 last1, It2 first2, T init,
 *                               BinaryOp1 reduce_op = {}, BinaryOp2 transform_op = {} );
 *
 * // (4) Binary iterator-sentinel (bounded)
 * template< std::input_iterator It1, std::sentinel_for<It1> Sent1,
 *           std::input_iterator It2, std::sentinel_for<It2> Sent2,
 *           class T, class BinaryOp1 = std::plus<>, class BinaryOp2 = std::multiplies<> >
 * constexpr T transform_reduce( It1 first1, Sent1 last1, It2 first2, Sent2 last2, T init,
 *                               BinaryOp1 reduce_op = {}, BinaryOp2 transform_op = {} );
 *
 * // (5) Binary range
 * template< std::ranges::input_range R1, std::ranges::input_range R2,
 *           class T, class BinaryOp1 = std::plus<>, class BinaryOp2 = std::multiplies<> >
 * constexpr T transform_reduce( R1&& r1, R2&& r2, T init,
 *                               BinaryOp1 reduce_op = {}, BinaryOp2 transform_op = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last`, `r`             - input range (unary form)
 * - `first1`, `last1`, `first2`, `last2`, `r1`, `r2` - input ranges (binary form)
 * - `init`                           - initial accumulator value
 * - `reduce_op`                      - binary reduction operation
 * - `transform_op`                   - unary or binary transformation operation
 *
 * ### Return value
 * The reduced value of type `T`.
 *
 * ### Complexity
 * Linear: `O(N)` applications of `transform_op` and `reduce_op`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/numeric/TransformReduce.h>
 *
 * int main() {
 *     const std::vector<int> a{1, 2, 3}, b{4, 5, 6};
 *     std::cout << raze::algorithm::transform_reduce(a, b, 0) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 32
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::reduce`
 * - `raze::algorithm::inner_product`
 */
constexpr inline auto transform_reduce = options::function_with_traits<transform_reduce_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_TRANSFORMREDUCE_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/numeric/TransformReduce.h>
#  define RAZE_ALGO_TPL    transform_reduce_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_TRANSFORMREDUCE_H_ 1
#endif
