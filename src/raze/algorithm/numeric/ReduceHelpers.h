#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_NUMERIC_REDUCEHELPERS_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_NUMERIC_REDUCEHELPERS_H_
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/numeric/ReduceTraits.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits, class SourceType, class T, class ReduceOp, bool RequireAssocForIntegral = false>
consteval bool can_vectorize_reduce_base() noexcept {
	using it_t  = typename SourceType::iterator_type;
	using raw_t = std::iter_value_t<typename SourceType::unchecked_iterator_type>;
	constexpr bool assoc_ok = RequireAssocForIntegral
		? options::is_associative<Traits>()
		: (std::integral<raw_t> || options::is_associative<Traits>());

	return assoc_ok &&
		contiguous_source<SourceType> &&
		!traits::is_iterator_volatile_v<it_t> &&
		vectorizable_value_type<raw_t> &&
		std::same_as<std::remove_cvref_t<T>, std::remove_cvref_t<raw_t>> &&
		classify_reduce_op<ReduceOp, raw_t>() != reduce_op::none;
}

template <class Traits, class SourceType, class T, class ReduceOp, class TransformOp>
consteval bool can_vectorize_unary_transform_reduce() noexcept {
	if constexpr (!can_vectorize_reduce_base<Traits, SourceType, T, ReduceOp>()) return false;
	else {
		using unchecked_it_t = typename SourceType::unchecked_iterator_type;
		using vt             = std::iter_value_t<unchecked_it_t>;
		using projected_t    = std::remove_cvref_t<std::invoke_result_t<TransformOp&, vt&>>;
		return std::same_as<projected_t, std::remove_cvref_t<vt>> &&
			vectorizable_projection<TransformOp, unchecked_it_t>;
	}
}

template <class Traits, class Source1Type, class Source2Type, class T, class ReduceOp, class TransformOp>
consteval bool can_vectorize_binary_transform_reduce() noexcept {
	using it2_t = typename Source2Type::iterator_type;
	using u1_t  = typename Source1Type::unchecked_iterator_type;
	using u2_t  = typename Source2Type::unchecked_iterator_type;
	using vt1   = std::iter_value_t<u1_t>;
	using vt2   = std::iter_value_t<u2_t>;

	if constexpr (!can_vectorize_reduce_base<Traits, Source1Type, T, ReduceOp>() ||
				  !contiguous_source<Source2Type> ||
				  traits::is_iterator_volatile_v<it2_t> ||
				  !std::same_as<std::remove_cvref_t<vt1>, std::remove_cvref_t<vt2>>)
		return false;
	else if constexpr (is_dot_product<ReduceOp, TransformOp, vt1>()) return true;
	else {
		using clean_t     = std::remove_cvref_t<vt1>;
		using projected_t = std::remove_cvref_t<std::invoke_result_t<TransformOp&, vt1&, vt2&>>;
		using clean_trans = traits::function_unwrapped<std::remove_cvref_t<TransformOp>>;
		if constexpr (!std::same_as<projected_t, clean_t> ||
					  !requires(clean_trans& f, simd_value_t<u1_t> a, simd_value_t<u2_t> b) {
						  { std::invoke(f, a, b) } -> vx::simd_type;
					  })
			return false;
		else {
			using simd_res_t = std::remove_cvref_t<decltype(std::invoke(
				std::declval<clean_trans&>(), std::declval<simd_value_t<u1_t>>(), std::declval<simd_value_t<u2_t>>()))>;
			return std::same_as<typename simd_res_t::value_type, clean_t>;
		}
	}
}

template <bool IsAccumulate, class Traits, source Source, class T, class BinaryOp>
struct reduce_kernel {
	using source_type             = std::remove_cvref_t<Source>;
	using iterator_type           = typename source_type::iterator_type;
	using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
	using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;
	using raw_value_type          = std::iter_value_t<unchecked_iterator_type>;

	static constexpr reduce_op kind = classify_reduce_op<BinaryOp, raw_value_type>();

	static consteval bool vectorizable() noexcept {
		return can_vectorize_reduce_base<Traits, source_type, T, BinaryOp, IsAccumulate>();
	}

	using vector_value_type = std::conditional_t<vectorizable(), raw_value_type, void>;
	using align             = options::alignments<Traits, 1>;

	raze_no_unique_address source_type _source;
	unchecked_iterator_type _it;
	raze_no_unique_address unchecked_sentinel_type _sent;
	T _init;
	raze_no_unique_address BinaryOp _op;

	constexpr explicit reduce_kernel(Source&& src, T init, BinaryOp op)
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
		algorithm::run_scalar_reduce<Traits, IsAccumulate>(_it, _sent, _init, _op);
	}

	template <vectorizable_tag Tag>
	raze_always_inline void operator()(Tag, sizetype aligned_size) requires(vectorizable()) {
		auto* ptr = algorithm::to_address(_it);
		_init = algorithm::reduce_simd<kind, Traits, align, Tag>(ptr, aligned_size, _init);
		source_type::from_ptr(_it, ptr);
	}

	template <predicated_vector_tag Tag>
	raze_always_inline void operator()(predicated_tag, Tag) requires(vectorizable()) {
		auto* const base     = algorithm::to_address(_it);
		const sizetype count = size() / sizeof(raw_value_type);
		_init = algorithm::reduce_predicated<kind, Traits, align, Tag>(base, count, _init);
		source_type::from_ptr(_it, base + count);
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

__RAZE_ALGORITHM_NAMESPACE_END
#endif
