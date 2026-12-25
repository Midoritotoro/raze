#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_STRICTFP_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_STRICTFP_H_
#include <src/raze/RazeNamespace.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/algorithm/numeric/ReduceTraits.h>
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/compatibility/Inline.h>
#include <concepts>
#include <type_traits>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class T>
raze_always_inline constexpr void strict_fp_barrier(T& value) noexcept {
	if constexpr (std::floating_point<std::remove_cvref_t<T>>) {
		if (!std::is_constant_evaluated()) {
			if constexpr (sizeof(std::remove_cvref_t<T>) <= 8) {
#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
#  if defined(raze_processor_x86)
				__asm__ __volatile__("" : "+x"(value));
#  elif defined(raze_processor_arm_64)
				__asm__ __volatile__("" : "+w"(value));
#  elif defined(raze_processor_riscv)
				__asm__ __volatile__("" : "+f"(value));
#  elif defined(raze_processor_power)
				__asm__ __volatile__("" : "+d"(value));
#  else
				volatile T tmp = value;
				value = tmp;
#  endif
#else
				volatile T tmp = value;
				value = tmp;
#endif
			}
			else {
				volatile T tmp = value;
				value = tmp;
			}
		}
	}
}

#if defined(raze_cpp_clang)
#  if !defined(raze_processor_wasm)
#    pragma float_control(precise, on, push)
#  endif
#  define RAZE_STRICT_FP_NOINLINE __attribute__((noinline))
#  define RAZE_STRICT_FP_BODY     _Pragma("clang fp contract(off) reassociate(off)")
#elif defined(raze_cpp_gnu)
#  define RAZE_STRICT_FP_NOINLINE __attribute__((noinline, optimize("no-fast-math", "fp-contract=off")))
#  define RAZE_STRICT_FP_BODY
#elif defined(raze_cpp_msvc_only)
#  pragma float_control(precise, on, push)
#  pragma fp_contract(off)
#  define RAZE_STRICT_FP_NOINLINE __declspec(noinline)
#  define RAZE_STRICT_FP_BODY
#else
#  define RAZE_STRICT_FP_NOINLINE
#  define RAZE_STRICT_FP_BODY
#endif

namespace __detail {

template <class T, class Rhs, class BinaryOp>
raze_always_inline T strict_combine(T init, Rhs rhs, BinaryOp& op) {
	constexpr bool is_fp             = std::floating_point<std::remove_cvref_t<T>>;
	constexpr bool same_rhs          = std::same_as<std::remove_cvref_t<T>, std::remove_cvref_t<Rhs>>;
	constexpr auto kind              = classify_reduce_op<BinaryOp, T>();

	strict_fp_barrier(rhs);
	strict_fp_barrier(init);

	if constexpr (is_fp && same_rhs && kind == reduce_op::add) init = static_cast<T>(init + rhs);
	else if constexpr (is_fp && same_rhs && kind == reduce_op::mul) init = static_cast<T>(init * rhs);
	else init = static_cast<T>(algorithm::invoke(op, std::move(init), rhs));

	strict_fp_barrier(init);
	return init;
}

template <class T, class A, class B, class ReduceOp, class TransformOp>
raze_always_inline T strict_dot_combine(
	T init, A a, B b, ReduceOp& red, TransformOp& trans)
{
	strict_fp_barrier(a);
	strict_fp_barrier(b);

	constexpr bool same_ab = std::same_as<std::remove_cvref_t<T>, std::remove_cvref_t<A>> &&
	                         std::same_as<std::remove_cvref_t<T>, std::remove_cvref_t<B>>;
	if constexpr (std::floating_point<std::remove_cvref_t<T>> && same_ab &&
	              is_dot_product<ReduceOp, TransformOp, T>())
	{
		T prod = static_cast<T>(a * b);
		strict_fp_barrier(prod);
		init = static_cast<T>(init + prod);
		strict_fp_barrier(init);
		return init;
	}
	else {
		auto transformed = algorithm::invoke(trans, a, b);
		return strict_combine(std::move(init), std::move(transformed), red);
	}
}

template <bool Bounded, class It1, class Sent1, class It2, class Sent2,
          class T, class ReduceOp, class TransformOp>
RAZE_STRICT_FP_NOINLINE void strict_binary_loop(
	It1& it1, Sent1 sent1, It2& it2, Sent2 sent2,
	T& init, ReduceOp& red, TransformOp& trans)
{
	RAZE_STRICT_FP_BODY
	for (; it1 != sent1; ++it1, ++it2) {
		if constexpr (Bounded) {
			if (it2 == sent2) break;
		}
		init = strict_dot_combine(std::move(init), *it1, *it2, red, trans);
	}
}

} // namespace __detail

template <class Fn>
RAZE_STRICT_FP_NOINLINE decltype(auto) strict_fp_call(Fn&& fn) {
	RAZE_STRICT_FP_BODY
	return std::forward<Fn>(fn)();
}

template <class It, class Sent, class T, class BinaryOp>
RAZE_STRICT_FP_NOINLINE void strict_reduce_loop(
	It& it, Sent sent, T& init, BinaryOp& op)
{
	RAZE_STRICT_FP_BODY
	for (; it != sent; ++it)
		init = __detail::strict_combine(std::move(init), *it, op);
}

template <class It, class Sent, class T, class ReduceOp, class TransformOp>
RAZE_STRICT_FP_NOINLINE void strict_transform_reduce_unary_loop(
	It& it, Sent sent, T& init, ReduceOp& red, TransformOp& trans)
{
	RAZE_STRICT_FP_BODY
	for (; it != sent; ++it) {
		auto value = *it;
		strict_fp_barrier(value);
		auto transformed = algorithm::invoke(trans, value);
		init = __detail::strict_combine(std::move(init), std::move(transformed), red);
	}
}

template <class It1, class Sent1, class It2, class T, class ReduceOp, class TransformOp>
raze_always_inline void strict_transform_reduce_binary_loop(
	It1& it1, Sent1 sent1, It2& it2, T& init, ReduceOp& red, TransformOp& trans)
{
	__detail::strict_binary_loop<false>(it1, sent1, it2, false, init, red, trans);
}

template <class It1, class Sent1, class It2, class Sent2, class T, class ReduceOp, class TransformOp>
raze_always_inline void strict_transform_reduce_binary_loop(
	It1& it1, Sent1 sent1, It2& it2, Sent2 sent2, T& init, ReduceOp& red, TransformOp& trans)
{
	__detail::strict_binary_loop<true>(it1, sent1, it2, sent2, init, red, trans);
}

template <class Traits, bool NoVec = false, class It, class Sent, class T, class BinaryOp>
raze_always_inline constexpr void run_scalar_reduce(It& it, Sent sent, T& init, BinaryOp& op) {
	if constexpr (options::is_strict<Traits>()) {
		if (!std::is_constant_evaluated()) {
			algorithm::strict_reduce_loop(it, sent, init, op);
			return;
		}
	}
	if constexpr (NoVec) {
		raze_novec_loop((; it != sent; ++it), {
			init = algorithm::invoke(op, std::move(init), *it);
		})
	}
	else {
		for (; it != sent; ++it)
			init = algorithm::invoke(op, std::move(init), *it);
	}
}

template <class Traits, class It, class Sent, class T, class ReduceOp, class TransformOp>
raze_always_inline constexpr void run_scalar_transform_reduce_unary(
	It& it, Sent sent, T& init, ReduceOp& red, TransformOp& trans)
{
	if constexpr (options::is_strict<Traits>()) {
		if (!std::is_constant_evaluated()) {
			algorithm::strict_transform_reduce_unary_loop(it, sent, init, red, trans);
			return;
		}
	}
	for (; it != sent; ++it)
		init = algorithm::invoke(red, std::move(init), algorithm::invoke(trans, *it));
}

template <class Traits, bool Bounded, class It1, class Sent1, class It2, class Sent2,
	class T, class ReduceOp, class TransformOp>
raze_always_inline constexpr void run_scalar_transform_reduce_binary(
	It1& it1, Sent1 sent1, It2& it2, Sent2 sent2, T& init, ReduceOp& red, TransformOp& trans)
{
	if constexpr (options::is_strict<Traits>()) {
		if (!std::is_constant_evaluated()) {
			if constexpr (Bounded) algorithm::strict_transform_reduce_binary_loop(it1, sent1, it2, sent2, init, red, trans);
			else algorithm::strict_transform_reduce_binary_loop(it1, sent1, it2, init, red, trans);
			return;
		}
	}
	if constexpr (Bounded) {
		for (; it1 != sent1 && it2 != sent2; ++it1, ++it2)
			init = algorithm::invoke(red, std::move(init), algorithm::invoke(trans, *it1, *it2));
	}
	else {
		for (; it1 != sent1; ++it1, ++it2)
			init = algorithm::invoke(red, std::move(init), algorithm::invoke(trans, *it1, *it2));
	}
}

#undef RAZE_STRICT_FP_BODY
#undef RAZE_STRICT_FP_NOINLINE
#if defined(raze_cpp_clang)
#  if !defined(raze_processor_wasm)
#    pragma float_control(pop)
#  endif
#elif defined(raze_cpp_msvc_only)
#  pragma fp_contract(on)
#  pragma float_control(pop)
#endif

__RAZE_ALGORITHM_NAMESPACE_END
#endif
