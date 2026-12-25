#ifndef RAZE_GUARD_SRC_RAZE_MATH_POW_H_
#define RAZE_GUARD_SRC_RAZE_MATH_POW_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct pow_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::pow_op>, ::raze::meta::expr_ops::pow_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x, T y) noexcept { return std::pow(x, y); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::pow_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise power `x^y` of floating-point scalars or SIMD vectors.
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B>
 *     requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
 * auto operator()(const A& x, const B& y) const noexcept;
 *
 * template <std::floating_point T1, std::floating_point T2>
 * std::common_type_t<T1, T2> operator()(const T1& x, const T2& y) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — Base (floating-point scalar or SIMD vector).
 * - `y` — Exponent (floating-point scalar or SIMD vector; scalars broadcast when paired with a vector).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `x^y`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Uses extended-precision `log2(x) * y` via Dekker `TwoProd` + `exp2` in platform SIMD backends (`x86`,
 * `NEON`, `SVE`) with slow-path fallback to `std::pow` for negative bases, non-finite operands,
 * subnormals, and `x == 1.0` (ensuring `pow(1.0, huge) == 1.0` and IEEE-754 parity on `0^0`, `(-1)^±Inf`, etc.).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{2.0f, 3.0f, 4.0f, 10.0f};
 *     const V y{3.0f, 2.0f, 0.5f, -1.0f};
 *     std::cout << raze::math::pow(x, y) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [8, 9, 2, 0.1]
 * ```
 *
 * ### See also
 * `raze::math::exp`, `raze::math::exp2`, `raze::math::exp10`, `raze::math::log`, `raze::math::sqrt`, `raze::math::cbrt`
*/
constexpr inline auto pow = options::functor<binary_fp_value_factory<pow_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
