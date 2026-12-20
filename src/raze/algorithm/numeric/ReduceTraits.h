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
#include <src/raze/vx/hw/configurable/bitwise/And.h>
#include <src/raze/vx/hw/configurable/bitwise/Or.h>
#include <src/raze/vx/hw/configurable/bitwise/Xor.h>
#include <src/raze/vx/hw/configurable/construct/Broadcast.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/merge/Select.h>
#include <src/raze/vx/hw/configurable/reduce/Fold.h>
#include <src/raze/vx/hw/configurable/reduce/HorizontalSum.h>
#include <concepts>
#include <functional>
#include <type_traits>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

enum class numeric_reduce_kind : u8 {
	none    = 0,
	add     = 1,
	mul     = 2,
	bit_and = 3,
	bit_or  = 4,
	bit_xor = 5
};

template <class Op>
consteval auto unwrap_reduce_op_type() noexcept {
	using clean_op = std::remove_cvref_t<Op>;
	if constexpr (requires(const clean_op& o) { o._orig; })
		return std::type_identity<std::remove_cvref_t<decltype(std::declval<const clean_op&>()._orig)>>{};
	else if constexpr (requires(const clean_op& o) { o.orig(); })
		return std::type_identity<std::remove_cvref_t<decltype(std::declval<const clean_op&>().orig())>>{};
	else
		return std::type_identity<clean_op>{};
}

template <class Op, class V>
consteval numeric_reduce_kind classify_reduce_op() noexcept {
	using clean_op = typename decltype(unwrap_reduce_op_type<Op>())::type;
	using clean_v  = std::remove_cvref_t<V>;

	if constexpr (std::is_same_v<clean_op, std::plus<>> || std::is_same_v<clean_op, std::plus<clean_v>>)
		return numeric_reduce_kind::add;
	else if constexpr (std::is_same_v<clean_op, std::multiplies<>> || std::is_same_v<clean_op, std::multiplies<clean_v>>)
		return numeric_reduce_kind::mul;
	else if constexpr (std::integral<clean_v> && (std::is_same_v<clean_op, std::bit_and<>> || std::is_same_v<clean_op, std::bit_and<clean_v>>))
		return numeric_reduce_kind::bit_and;
	else if constexpr (std::integral<clean_v> && (std::is_same_v<clean_op, std::bit_or<>> || std::is_same_v<clean_op, std::bit_or<clean_v>>))
		return numeric_reduce_kind::bit_or;
	else if constexpr (std::integral<clean_v> && (std::is_same_v<clean_op, std::bit_xor<>> || std::is_same_v<clean_op, std::bit_xor<clean_v>>))
		return numeric_reduce_kind::bit_xor;
	else
		return numeric_reduce_kind::none;
}

template <class Op1, class Op2, class V>
consteval bool is_dot_product_ops() noexcept {
	using clean_op2 = typename decltype(unwrap_reduce_op_type<Op2>())::type;
	using clean_v   = std::remove_cvref_t<V>;

	return classify_reduce_op<Op1, clean_v>() == numeric_reduce_kind::add &&
		(std::is_same_v<clean_op2, std::multiplies<>> || std::is_same_v<clean_op2, std::multiplies<clean_v>>);
}

template <numeric_reduce_kind Kind, class V>
struct numeric_reduce_ops {
	static constexpr V identity() noexcept {
		if constexpr (Kind == numeric_reduce_kind::mul)          return V{ 1 };
		else if constexpr (Kind == numeric_reduce_kind::bit_and) return static_cast<V>(~V{ 0 });
		else                                                     return V{ 0 };
	}

	static constexpr V combine(V a, V b) noexcept {
		if constexpr (Kind == numeric_reduce_kind::add)          return static_cast<V>(a + b);
		else if constexpr (Kind == numeric_reduce_kind::mul)     return static_cast<V>(a * b);
		else if constexpr (Kind == numeric_reduce_kind::bit_and) return static_cast<V>(a & b);
		else if constexpr (Kind == numeric_reduce_kind::bit_or)  return static_cast<V>(a | b);
		else if constexpr (Kind == numeric_reduce_kind::bit_xor) return static_cast<V>(a ^ b);
		else                                                     return a;
	}

	template <class Tag>
	static raze_always_inline auto simd_identity() noexcept {
		if constexpr (vx::vla_tag_type<Tag>) return vx::broadcast<Tag>(identity());
		else                                 return Tag(identity());
	}

	template <class Vec>
	static raze_always_inline Vec simd_step(const Vec& acc, const Vec& x) noexcept {
		if constexpr (Kind == numeric_reduce_kind::add)          return vx::add(acc, x);
		else if constexpr (Kind == numeric_reduce_kind::mul)     return vx::mul(acc, x);
		else if constexpr (Kind == numeric_reduce_kind::bit_and) return vx::bit_and(acc, x);
		else if constexpr (Kind == numeric_reduce_kind::bit_or)  return vx::bit_or(acc, x);
		else if constexpr (Kind == numeric_reduce_kind::bit_xor) return vx::bit_xor(acc, x);
		else                                                     return acc;
	}

	template <class Vec>
	static raze_always_inline V simd_horizontal(const Vec& acc) noexcept {
		if constexpr (Kind == numeric_reduce_kind::add)          return static_cast<V>(vx::hsum(acc));
		else if constexpr (Kind == numeric_reduce_kind::mul)     return static_cast<V>(vx::fold(acc, vx::mul));
		else if constexpr (Kind == numeric_reduce_kind::bit_and) return static_cast<V>(vx::fold(acc, vx::bit_and));
		else if constexpr (Kind == numeric_reduce_kind::bit_or)  return static_cast<V>(vx::fold(acc, vx::bit_or));
		else if constexpr (Kind == numeric_reduce_kind::bit_xor) return static_cast<V>(vx::fold(acc, vx::bit_xor));
		else                                                     return identity();
	}

	template <class Traits, class Align, class Tag, class Ptr>
	static raze_always_inline V run_simd(Ptr& ptr, sizetype aligned_size, V init) {
		constexpr auto     policy        = Align::template policy_for<0, Tag>;
		constexpr sizetype prefetch_dist = options::get_prefetch_distance<Traits>();
		const auto         aligned_end   = bytes_pointer_offset(ptr, aligned_size);
		auto               acc           = simd_identity<Tag>();

		raze_disable_unrolling do {
			algorithm::prefetch_read<prefetch_dist>(ptr);
			acc = simd_step(acc, vx::load<Tag>[policy](ptr));
			advance_bytes(ptr, sizeof(Tag));
		} while (ptr != aligned_end);

		return combine(init, simd_horizontal(acc));
	}

	template <class Traits, class Align, class Tag>
	static raze_always_inline V run_predicated(const V* base, sizetype count, V init) {
		constexpr auto     policy        = Align::template policy_for<0, Tag>;
		constexpr sizetype prefetch_dist = options::get_prefetch_distance<Traits>();
		auto               acc           = simd_identity<Tag>();

		algorithm::for_each_predicated<Tag>(
			count,
			[&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
				algorithm::prefetch_read<prefetch_dist>(base + offset);
				const auto loaded = vx::load<Tag>[vx::safe][pg][policy](base + offset);
				acc = vx::select[pg][acc](simd_step(acc, loaded));
			}
		);

		return combine(init, simd_horizontal(acc));
	}
};

template <class V>
struct dot_product_ops {
	template <class Traits, class Align, class Tag, class Ptr1, class Ptr2>
	static raze_always_inline V run_simd(
		Ptr1& p1, Ptr2& p2, sizetype aligned_size, V init)
	{
		constexpr auto     p1_policy     = Align::template policy_for<0, Tag>;
		constexpr auto     p2_policy     = Align::template policy_for<1, Tag>;
		constexpr sizetype prefetch_dist = options::get_prefetch_distance<Traits>();
		const auto         aligned_end   = bytes_pointer_offset(p1, aligned_size);
		auto               acc           = Tag(V{ 0 });

		raze_disable_unrolling do {
			algorithm::prefetch_read<prefetch_dist>(p1);
			algorithm::prefetch_read<prefetch_dist>(p2);
			acc = vx::add(acc, vx::mul(vx::load<Tag>[p1_policy](p1), vx::load<Tag>[p2_policy](p2)));
			p1 += Tag::size();
			p2 += Tag::size();
		} while (p1 != aligned_end);

		return static_cast<V>(init + static_cast<V>(vx::hsum(acc)));
	}

	template <class Traits, class Align, class Tag>
	static raze_always_inline V run_predicated(
		const V* base1, const V* base2, sizetype count, V init)
	{
		constexpr auto     p1_policy     = Align::template policy_for<0, Tag>;
		constexpr auto     p2_policy     = Align::template policy_for<1, Tag>;
		constexpr sizetype prefetch_dist = options::get_prefetch_distance<Traits>();
		auto               acc           = vx::broadcast<Tag>(V{ 0 });

		algorithm::for_each_predicated<Tag>(
			count,
			[&](sizetype offset, const typename Tag::mask_type& pg) raze_always_inline_lambda {
				algorithm::prefetch_read<prefetch_dist>(base1 + offset);
				algorithm::prefetch_read<prefetch_dist>(base2 + offset);
				const auto v1 = vx::load<Tag>[vx::safe][pg][p1_policy](base1 + offset);
				const auto v2 = vx::load<Tag>[vx::safe][pg][p2_policy](base2 + offset);
				acc = vx::select[pg][acc](vx::add(acc, vx::mul(v1, v2)));
			}
		);

		return static_cast<V>(init + static_cast<V>(vx::hsum(acc)));
	}
};

__RAZE_ALGORITHM_NAMESPACE_END
#endif
