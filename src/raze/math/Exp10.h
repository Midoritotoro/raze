#ifndef RAZE_GUARD_SRC_RAZE_MATH_EXP10_H_
#define RAZE_GUARD_SRC_RAZE_MATH_EXP10_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct exp10_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::exp10_op>, ::raze::meta::expr_ops::exp10_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return vx::cpu_scalar_exp10(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::exp10_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise base-10 exponential `10^x` of a floating-point scalar or SIMD vector.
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
 * Element-wise `10^x`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Uses Cody–Waite range reduction to `2^k * exp(r)` on SIMD backends (`x86`, `NEON`, `SVE`).
 * Returns `+Inf` on overflow (`x > ~38.53f` / `~308.25`), `+0.0` on underflow, and propagates `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{0.0f, 1.0f, 2.0f, -1.0f};
 *     std::cout << raze::math::exp10(x) << " | " << raze::math::exp10(3.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [1, 10, 100, 0.1] | 1000
 * ```
 *
 * ### See also
 * `raze::math::exp`, `raze::math::exp2`, `raze::math::log10`, `raze::math::pow`
*/
constexpr inline auto exp10 = options::functor<unary_fp_value_factory<exp10_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

