#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_NUMERIC_REDUCETRAITS_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_NUMERIC_REDUCETRAITS_H_
#include <src/raze/RazeNamespace.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/algorithm/Prefetch.h>
#include <src/raze/algorithm/dispatch/PredicatedDriver.h>
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/options/Traits.h>
#include <src/raze/vx/hw/configurable/arithmetic/Add.h>
#include <src/raze/vx/hw/configurable/arithmetic/Mul.h>
#include <src/raze/vx/hw/configurable/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/configurable/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/configurable/bitwise/And.h>
#include <src/raze/vx/hw/configurable/bitwise/Not.h>
#include <src/raze/vx/hw/configurable/bitwise/Or.h>
#include <src/raze/vx/hw/configurable/bitwise/Xor.h>
#include <src/raze/vx/hw/configurable/compare/IsEqual.h>
#include <src/raze/vx/hw/configurable/compare/IsNotEqual.h>
#include <src/raze/vx/hw/configurable/construct/Broadcast.h>
#include <src/raze/vx/hw/configurable/mask/AnyOf.h>
#include <src/raze/vx/hw/configurable/mask/NoneOf.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/merge/Select.h>
#include <src/raze/vx/hw/configurable/reduce/Fold.h>
#include <src/raze/vx/hw/configurable/reduce/HorizontalMax.h>
#include <src/raze/vx/hw/configurable/reduce/HorizontalMin.h>
#include <src/raze/vx/hw/configurable/reduce/HorizontalSum.h>
#include <src/raze/meta/expr/ast/Operators.h>
#include <algorithm>
#include <concepts>
#include <functional>
#include <limits>
#include <type_traits>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

enum class reduce_op : u8 {
	none,
	add,
	mul,
	bit_and,
	bit_or,
	bit_xor,
	bit_xnor,
	min,
	max,
	logical_and,
	logical_or
};

template <class A, class B>
inline constexpr bool is_binary_placeholder_pair_v =
	(std::same_as<std::remove_cvref_t<A>, meta::placeholder<0>> &&
	 std::same_as<std::remove_cvref_t<B>, meta::placeholder<1>>) ||
	(std::same_as<std::remove_cvref_t<A>, meta::placeholder<1>> &&
	 std::same_as<std::remove_cvref_t<B>, meta::placeholder<0>>);

template <class OpTag, class CleanV>
consteval reduce_op classify_ast_tag() noexcept {
	namespace ops = meta::expr_ops;
	if constexpr (std::same_as<OpTag, ops::add_op>)              return reduce_op::add;
	else if constexpr (std::same_as<OpTag, ops::mul_op>)         return reduce_op::mul;
	else if constexpr (std::same_as<OpTag, ops::vmin_op>)        return reduce_op::min;
	else if constexpr (std::same_as<OpTag, ops::vmax_op>)        return reduce_op::max;
	else if constexpr (std::same_as<OpTag, ops::logical_and_op>) return reduce_op::logical_and;
	else if constexpr (std::same_as<OpTag, ops::logical_or_op>)  return reduce_op::logical_or;
	else if constexpr (std::integral<CleanV> && std::same_as<OpTag, ops::bit_and_op>) return reduce_op::bit_and;
	else if constexpr (std::integral<CleanV> && std::same_as<OpTag, ops::bit_or_op>)  return reduce_op::bit_or;
	else if constexpr (std::integral<CleanV> && std::same_as<OpTag, ops::bit_xor_op>) return reduce_op::bit_xor;
	else return reduce_op::none;
}

template <class Ast, class CleanV>
inline constexpr reduce_op classify_ast_v = reduce_op::none;

template <class OpTag, class A, class B, class CleanV>
	requires(is_binary_placeholder_pair_v<A, B>)
inline constexpr reduce_op classify_ast_v<meta::expr<OpTag, A, B>, CleanV> =
	classify_ast_tag<OpTag, CleanV>();

template <class A, class B, class CleanV>
	requires(std::integral<CleanV> && is_binary_placeholder_pair_v<A, B>)
inline constexpr reduce_op classify_ast_v<
	meta::expr<meta::expr_ops::bit_not_op, meta::expr<meta::expr_ops::bit_xor_op, A, B>>, CleanV> =
	reduce_op::bit_xnor;

template <class Op>
using binary_reduce_ast_t = typename decltype([]() consteval {
	using C = std::remove_cvref_t<Op>;
	if constexpr (requires(const C& o) { o._ast; })
		return std::type_identity<std::remove_cvref_t<decltype(std::declval<const C&>()._ast)>>{};
	else if constexpr (requires(const C& o) { o._ast2; })
		return std::type_identity<std::remove_cvref_t<decltype(std::declval<const C&>()._ast2)>>{};
	else if constexpr (requires(const C& o) { o.ast2(); })
		return std::type_identity<std::remove_cvref_t<decltype(std::declval<const C&>().ast2())>>{};
	else if constexpr (requires(const C& f) { { f(meta::placeholder<0>{}, meta::placeholder<1>{}) } -> meta::expr_node; })
		return std::type_identity<std::remove_cvref_t<decltype(std::declval<const C&>()(meta::placeholder<0>{}, meta::placeholder<1>{}))>>{};
	else return std::type_identity<void>{};
}())::type;

template <class Op>
using unwrap_reduce_op_t = typename decltype([]() consteval {
	using C = std::remove_cvref_t<Op>;
	if constexpr (requires(const C& o) { o._orig; })
		return std::type_identity<std::remove_cvref_t<decltype(std::declval<const C&>()._orig)>>{};
	else if constexpr (requires(const C& o) { o.orig(); })
		return std::type_identity<std::remove_cvref_t<decltype(std::declval<const C&>().orig())>>{};
	else return std::type_identity<C>{};
}())::type;

template <template <class> class StdOp, class CleanOp, class CleanV>
inline constexpr bool is_std_op_v =
	std::same_as<CleanOp, StdOp<void>> || std::same_as<CleanOp, StdOp<CleanV>>;

template <class Op, class V>
consteval reduce_op classify_reduce_op() noexcept {
	using clean_v  = std::remove_cvref_t<V>;
	if constexpr (classify_ast_v<binary_reduce_ast_t<Op>, clean_v> != reduce_op::none)
		return classify_ast_v<binary_reduce_ast_t<Op>, clean_v>;

	using clean_op = unwrap_reduce_op_t<Op>;
	if constexpr (is_std_op_v<std::plus, clean_op, clean_v>)                    return reduce_op::add;
	else if constexpr (is_std_op_v<std::multiplies, clean_op, clean_v>)         return reduce_op::mul;
	else if constexpr (std::integral<clean_v> && is_std_op_v<std::bit_and, clean_op, clean_v>) return reduce_op::bit_and;
	else if constexpr (std::integral<clean_v> && is_std_op_v<std::bit_or, clean_op, clean_v>)  return reduce_op::bit_or;
	else if constexpr (std::integral<clean_v> && is_std_op_v<std::bit_xor, clean_op, clean_v>) return reduce_op::bit_xor;
	else if constexpr (is_std_op_v<std::logical_and, clean_op, clean_v>)        return reduce_op::logical_and;
	else if constexpr (is_std_op_v<std::logical_or, clean_op, clean_v>)         return reduce_op::logical_or;
	else if constexpr (std::same_as<clean_op, std::remove_cvref_t<decltype(std::ranges::min)>>) return reduce_op::min;
	else if constexpr (std::same_as<clean_op, std::remove_cvref_t<decltype(std::ranges::max)>>) return reduce_op::max;
	else return reduce_op::none;
}

template <class Op1, class Op2, class V>
consteval bool is_dot_product() noexcept {
	using clean_v = std::remove_cvref_t<V>;
	return classify_reduce_op<Op1, clean_v>() == reduce_op::add &&
		classify_reduce_op<Op2, clean_v>() == reduce_op::mul;
}

template <class ReduceOp, class TransformOp, class V>
raze_always_inline constexpr decltype(auto) resolve_binary_transform(TransformOp& trans) noexcept {
	if constexpr (is_dot_product<ReduceOp, TransformOp, V>()) return vx::mul;
	else return (trans);
}

template <reduce_op Op, class V>
inline constexpr bool reduce_uses_mask_v =
	(Op == reduce_op::logical_and) || (Op == reduce_op::logical_or && std::floating_point<V>);

template <reduce_op Op, class V>
constexpr V reduce_identity() noexcept {
	if constexpr (Op == reduce_op::mul || Op == reduce_op::logical_and) return V{ 1 };
	else if constexpr (Op == reduce_op::bit_and || Op == reduce_op::bit_xnor) return static_cast<V>(~V{ 0 });
	else if constexpr (Op == reduce_op::min)
		return std::floating_point<V> ? std::numeric_limits<V>::infinity() : std::numeric_limits<V>::max();
	else if constexpr (Op == reduce_op::max)
		return std::floating_point<V> ? -std::numeric_limits<V>::infinity() : std::numeric_limits<V>::lowest();
	else return V{ 0 };
}

template <reduce_op Op, class V>
constexpr V reduce_combine(V a, V b) noexcept {
	if constexpr (Op == reduce_op::add)              return static_cast<V>(a + b);
	else if constexpr (Op == reduce_op::mul)         return static_cast<V>(a * b);
	else if constexpr (Op == reduce_op::bit_and)     return static_cast<V>(a & b);
	else if constexpr (Op == reduce_op::bit_or)      return static_cast<V>(a | b);
	else if constexpr (Op == reduce_op::bit_xor)     return static_cast<V>(a ^ b);
	else if constexpr (Op == reduce_op::bit_xnor)    return static_cast<V>(~(a ^ b));
	else if constexpr (Op == reduce_op::min)         return a < b ? a : b;
	else if constexpr (Op == reduce_op::max)         return a < b ? b : a;
	else if constexpr (Op == reduce_op::logical_and) return static_cast<V>(static_cast<bool>(a) && static_cast<bool>(b));
	else if constexpr (Op == reduce_op::logical_or)  return static_cast<V>(static_cast<bool>(a) || static_cast<bool>(b));
	else return a;
}

template <class Tag>
raze_always_inline auto reduce_simd_zero() noexcept {
	using V = typename Tag::value_type;
	if constexpr (vx::vla_tag_type<Tag>) return vx::broadcast<Tag>(V{ 0 });
	else return Tag(V{ 0 });
}

template <reduce_op Op, class Tag>
raze_always_inline auto reduce_simd_identity() noexcept {
	using V = typename Tag::value_type;
	if constexpr (reduce_uses_mask_v<Op, V>) {
		const auto z = reduce_simd_zero<Tag>();
		return vx::is_not_equal(z, z);
	}
	else if constexpr (vx::vla_tag_type<Tag>) return vx::broadcast<Tag>(reduce_identity<Op, V>());
	else return Tag(reduce_identity<Op, V>());
}

template <reduce_op Op, class Tag, class Acc, class Vec>
raze_always_inline Acc reduce_step(const Acc& acc, const Vec& x) noexcept {
	using V = typename Tag::value_type;
	if constexpr (Op == reduce_op::add)              return vx::add(acc, x);
	else if constexpr (Op == reduce_op::mul)         return vx::mul(acc, x);
	else if constexpr (Op == reduce_op::bit_and)     return vx::bit_and(acc, x);
	else if constexpr (Op == reduce_op::bit_or)      return vx::bit_or(acc, x);
	else if constexpr (Op == reduce_op::bit_xor)     return vx::bit_xor(acc, x);
	else if constexpr (Op == reduce_op::bit_xnor)    return vx::bit_not(vx::bit_xor(acc, x));
	else if constexpr (Op == reduce_op::min)         return vx::vertical_min(acc, x);
	else if constexpr (Op == reduce_op::max)         return vx::vertical_max(acc, x);
	else if constexpr (Op == reduce_op::logical_and) return vx::bit_or(acc, vx::is_equal(x, reduce_simd_zero<Tag>()));
	else if constexpr (Op == reduce_op::logical_or) {
		if constexpr (std::floating_point<V>) return vx::bit_or(acc, vx::is_not_equal(x, reduce_simd_zero<Tag>()));
		else return vx::bit_or(acc, x);
	}
	else return acc;
}

template <reduce_op Op, class Tag, class Acc, class Vec, class Pg>
raze_always_inline Acc reduce_step(const Acc& acc, const Vec& x, const Pg& pg) noexcept {
	using V = typename Tag::value_type;
	if constexpr (Op == reduce_op::logical_and)
		return vx::bit_or(acc, vx::bit_and(vx::is_equal(x, reduce_simd_zero<Tag>()), pg));
	else if constexpr (Op == reduce_op::logical_or && std::floating_point<V>)
		return vx::bit_or(acc, vx::bit_and(vx::is_not_equal(x, reduce_simd_zero<Tag>()), pg));
	else return vx::select[pg][acc](reduce_step<Op, Tag>(acc, x));
}

template <reduce_op Op, class Tag, class Acc>
raze_always_inline typename Tag::value_type reduce_horizontal(const Acc& acc) noexcept {
	using V = typename Tag::value_type;
	if constexpr (Op == reduce_op::add)              return static_cast<V>(vx::hsum(acc));
	else if constexpr (Op == reduce_op::mul)         return static_cast<V>(vx::fold(acc, vx::mul));
	else if constexpr (Op == reduce_op::bit_and)     return static_cast<V>(vx::fold(acc, vx::bit_and));
	else if constexpr (Op == reduce_op::bit_or)      return static_cast<V>(vx::fold(acc, vx::bit_or));
	else if constexpr (Op == reduce_op::bit_xor)     return static_cast<V>(vx::fold(acc, vx::bit_xor));
	else if constexpr (Op == reduce_op::bit_xnor)    return static_cast<V>(vx::fold(acc, [](const auto& a, const auto& b) raze_always_inline_lambda {
		return vx::bit_not(vx::bit_xor(a, b));
	}));
	else if constexpr (Op == reduce_op::min)         return static_cast<V>(vx::horizontal_min(acc));
	else if constexpr (Op == reduce_op::max)         return static_cast<V>(vx::horizontal_max(acc));
	else if constexpr (Op == reduce_op::logical_and) return vx::none_of(acc) ? V{ 1 } : V{ 0 };
	else if constexpr (Op == reduce_op::logical_or) {
		if constexpr (std::floating_point<V>) return vx::any_of(acc) ? V{ 1 } : V{ 0 };
		else return vx::any_of(vx::is_not_equal(acc, reduce_simd_zero<Tag>())) ? V{ 1 } : V{ 0 };
	}
	else return reduce_identity<Op, V>();
}

template <reduce_op Op, class Traits, class Align, class Tag, class Ptr, class V, class Transform = std::identity>
raze_always_inline V reduce_simd(Ptr& ptr, sizetype aligned_size, V init, Transform&& trans = {}) {
	constexpr auto     policy        = Align::template policy_for<0, Tag>;
	constexpr sizetype prefetch_dist = options::get_prefetch_distance<Traits>();
	const auto         aligned_end   = bytes_pointer_offset(ptr, aligned_size);
	auto               acc           = reduce_simd_identity<Op, Tag>();

	raze_disable_unrolling do {
		algorithm::prefetch_read<prefetch_dist>(ptr);
		if constexpr (std::same_as<std::remove_cvref_t<Transform>, std::identity>)
			acc = reduce_step<Op, Tag>(acc, vx::load<Tag>[policy](ptr));
		else acc = reduce_step<Op, Tag>(acc, trans(vx::load<Tag>[policy](ptr)));
		advance_bytes(ptr, sizeof(Tag));
	} while (ptr != aligned_end);

	return reduce_combine<Op>(init, static_cast<V>(reduce_horizontal<Op, Tag>(acc)));
}

template <reduce_op Op, class Traits, class Align, class Tag, class Ptr1, class Ptr2, class V, class Transform>
raze_always_inline V reduce_simd(
	Ptr1& p1, Ptr2& p2, sizetype aligned_size, V init, Transform&& trans)
{
	constexpr auto     p1_policy     = Align::template policy_for<0, Tag>;
	constexpr auto     p2_policy     = Align::template policy_for<1, Tag>;
	constexpr sizetype prefetch_dist = options::get_prefetch_distance<Traits>();
	const auto         aligned_end   = bytes_pointer_offset(p1, aligned_size);
	auto               acc           = reduce_simd_identity<Op, Tag>();

	raze_disable_unrolling do {
		algorithm::prefetch_read<prefetch_dist>(p1);
		algorithm::prefetch_read<prefetch_dist>(p2);
		acc = reduce_step<Op, Tag>(acc, trans(vx::load<Tag>[p1_policy](p1), vx::load<Tag>[p2_policy](p2)));
		p1 += Tag::size();
		p2 += Tag::size();
	} while (p1 != aligned_end);

	return reduce_combine<Op>(init, static_cast<V>(reduce_horizontal<Op, Tag>(acc)));
}

template <reduce_op Op, class Traits, class Align, class Tag, class V, class Transform = std::identity>
raze_always_inline V reduce_predicated(const V* base, sizetype count, V init, Transform&& trans = {}) {
	if (count == 0) return init;

	constexpr auto     policy        = Align::template policy_for<0, Tag>;
	constexpr sizetype prefetch_dist = options::get_prefetch_distance<Traits>();
	auto               acc           = reduce_simd_identity<Op, Tag>();

	algorithm::for_each_predicated<Tag>(
		count,
		[&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
			algorithm::prefetch_read<prefetch_dist>(base + offset);
			const auto loaded = vx::load<Tag>[vx::safe][pg][policy](base + offset);
			if constexpr (std::same_as<std::remove_cvref_t<Transform>, std::identity>)
				acc = reduce_step<Op, Tag>(acc, loaded, pg);
			else acc = reduce_step<Op, Tag>(acc, algorithm::invoke_pred(trans, loaded), pg);
		});

	return reduce_combine<Op>(init, static_cast<V>(reduce_horizontal<Op, Tag>(acc)));
}

template <reduce_op Op, class Traits, class Align, class Tag, class V, class Transform>
raze_always_inline V reduce_predicated(
	const V* base1, const V* base2, sizetype count, V init, Transform&& trans)
{
	if (count == 0) return init;

	constexpr auto     p1_policy     = Align::template policy_for<0, Tag>;
	constexpr auto     p2_policy     = Align::template policy_for<1, Tag>;
	constexpr sizetype prefetch_dist = options::get_prefetch_distance<Traits>();
	auto               acc           = reduce_simd_identity<Op, Tag>();

	algorithm::for_each_predicated<Tag>(
		count,
		[&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
			algorithm::prefetch_read<prefetch_dist>(base1 + offset);
			algorithm::prefetch_read<prefetch_dist>(base2 + offset);
			const auto v1 = vx::load<Tag>[vx::safe][pg][p1_policy](base1 + offset);
			const auto v2 = vx::load<Tag>[vx::safe][pg][p2_policy](base2 + offset);
			acc = reduce_step<Op, Tag>(acc, algorithm::invoke_pred(trans, v1, v2), pg);
		});

	return reduce_combine<Op>(init, static_cast<V>(reduce_horizontal<Op, Tag>(acc)));
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
