#ifndef RAZE_GUARD_SRC_RAZE_MATH_EXP2_H_
#define RAZE_GUARD_SRC_RAZE_MATH_EXP2_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct exp2_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::exp2_op>, ::raze::meta::expr_ops::exp2_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::exp2(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::exp2_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise base-2 exponential `2^x` of a floating-point scalar or SIMD vector.
 *
 * ### Declarations
 * ```cpp
 * template <vx::floating_point_simd V>
 * V operator()(const V& x) const noexcept;
 *
 * template <std::floating_point T>
 * T operator()(const T& x) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — Floating-point scalar or SIMD vector.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `2^x`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Splits `x = k + r` directly without multiplying by `log2(e)` on platform SIMD backends (`x86`,
 * `NEON`, `SVE`). Returns exact powers of two for integral exponents, `+Inf` on overflow, `+0.0` on
 * underflow, and propagates `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-2.0f, 0.0f, 1.0f, 4.0f};
 *     std::cout << raze::math::exp2(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [0.25, 1, 2, 16]
 * ```
 *
 * ### See also
 * `raze::math::exp`, `raze::math::exp10`, `raze::math::log2`, `raze::math::pow`
*/
constexpr inline auto exp2 = options::functor<unary_fp_value_factory<exp2_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
