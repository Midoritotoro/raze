#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_TRANSFORMREDUCE_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_TRANSFORMREDUCE_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_TRANSFORMREDUCE_H_ 1
#endif
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/numeric/ReduceHelpers.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <raze/options/Options.h>
#include <functional>
#include <iterator>
#include <src/raze/algorithm/numeric/ReduceParallel.h>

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
		using iterator_type = typename source_type::iterator_type;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;
		using vt = std::iter_value_t<unchecked_iterator_type>;

		static constexpr reduce_op reduce_kind = classify_reduce_op<ReduceOp, vt>();

		static consteval bool vectorizable() noexcept {
			return can_vectorize_unary_transform_reduce<Traits, source_type, T, ReduceOp, TransformOp>();
		}

		using vector_value_type = std::conditional_t<vectorizable(), vt, void>;
		using align = options::alignments<Traits, 1>;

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

		constexpr void expects() const {
			align::verify(_source);
		}

		raze_always_inline constexpr void operator()() {
			algorithm::run_scalar_transform_reduce_unary<Traits>(_it, _sent, _init, _reduce, _transform);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) requires(vectorizable()) {
			auto* ptr = algorithm::to_address(_it);
			_init = algorithm::reduce_simd<reduce_kind, Traits, align, Tag>(ptr, aligned_size, _init, _transform);
			source_type::from_ptr(_it, ptr);
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag) requires(vectorizable()) {
			auto* const base = algorithm::to_address(_it);
			const sizetype count = size() / sizeof(vt);
			_init = algorithm::reduce_predicated<reduce_kind, Traits, align, Tag>(base, count, _init, _transform);
			source_type::from_ptr(_it, base + count);
		}

		template <class ParTraits>
		raze_always_inline void operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_read_iter<unchecked_iterator_type, unchecked_sentinel_type> &&
				std::is_copy_constructible_v<ReduceOp> && std::is_copy_constructible_v<TransformOp> &&
				std::invocable<ReduceOp&, T, T> &&
				std::is_move_assignable_v<T> &&
				std::is_constructible_v<T, std::invoke_result_t<TransformOp&, std::iter_reference_t<unchecked_iterator_type>>>)
		{
			par::numeric_transform_reduce<transform_reduce_t, vectorizable(), reduce_kind>(
				tr, _it, count, _init, _reduce, _transform);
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
			algorithm::run_scalar_transform_reduce_binary<Traits, false>(
				_it1, _sent1, _it2, false, _init, _reduce, _transform);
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

		static constexpr reduce_op reduce_kind = classify_reduce_op<ReduceOp, vt1>();

		static consteval bool vectorizable() noexcept {
			return can_vectorize_binary_transform_reduce<Traits, source1_type, source2_type, T, ReduceOp, TransformOp>();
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
			algorithm::run_scalar_transform_reduce_binary<Traits, true>(
				_it1, _sent1, _it2, _sent2, _init, _reduce, _transform);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype aligned_size) requires(vectorizable()) {
			auto* p1 = algorithm::to_address(_it1);
			auto* p2 = algorithm::to_address(_it2);
			_init = algorithm::reduce_simd<reduce_kind, Traits, align, Tag>(
				p1, p2, aligned_size, _init,
				algorithm::resolve_binary_transform<ReduceOp, TransformOp, vt1>(_transform));
			source1_type::from_ptr(_it1, p1);
			source2_type::from_ptr(_it2, p2);
		}

		template <predicated_vector_tag Tag>
		raze_always_inline void operator()(predicated_tag, Tag) requires(vectorizable()) {
			auto* const base1 = algorithm::to_address(_it1);
			auto* const base2 = algorithm::to_address(_it2);
			const sizetype count = size() / sizeof(vt1);
			_init = algorithm::reduce_predicated<reduce_kind, Traits, align, Tag>(
				base1, base2, count, _init,
				algorithm::resolve_binary_transform<ReduceOp, TransformOp, vt1>(_transform));
			source1_type::from_ptr(_it1, base1 + count);
			source2_type::from_ptr(_it2, base2 + count);
		}

		template <class ParTraits>
		raze_always_inline void operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_read_iter<unchecked_iterator1_type, unchecked_sentinel1_type> &&
				par::can_read_iter<unchecked_iterator2_type, unchecked_sentinel2_type> &&
				std::is_copy_constructible_v<ReduceOp> && std::is_copy_constructible_v<TransformOp> &&
				std::invocable<ReduceOp&, T, T> &&
				std::is_move_assignable_v<T> &&
				std::is_constructible_v<T, std::invoke_result_t<TransformOp&, std::iter_reference_t<unchecked_iterator1_type>, std::iter_reference_t<unchecked_iterator2_type>>>)
		{
			par::numeric_transform_reduce<transform_reduce_t, vectorizable(), reduce_kind>(
				tr, _it1, _it2, count, _init, _reduce, _transform);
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
		if constexpr (std::sized_sentinel_for<Sent1, It1> && std::random_access_iterator<It2>) {
			auto last2 = first2 + (last1 - first1);
			return (*this)(std::move(first1), std::move(last1), std::move(first2), std::move(last2),
				std::move(init), std::move(reduce_op), std::move(transform_op));
		}
		else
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
