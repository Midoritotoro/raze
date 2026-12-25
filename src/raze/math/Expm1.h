#ifndef RAZE_GUARD_SRC_RAZE_MATH_EXPM1_H_
#define RAZE_GUARD_SRC_RAZE_MATH_EXPM1_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct expm1_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::expm1_op>, ::raze::meta::expr_ops::expm1_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::expm1(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::expm1_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise `e^x - 1` accurately even for small values of `x`.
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
 * Element-wise `e^x - 1`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Avoids catastrophic cancellation near `x = 0` by using a dedicated polynomial around zero on
 * platform SIMD backends (`x86`, `NEON`, `SVE`). Preserves `±0.0`, returns `-1.0` for `-Inf`,
 * `+Inf` for `+Inf`, and propagates `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{0.0f, 1e-6f, -1e-6f, 1.0f};
 *     std::cout << raze::math::expm1(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [0, 1e-06, -1e-06, 1.71828]
 * ```
 *
 * ### See also
 * `raze::math::exp`, `raze::math::log1p`, `raze::math::sinh`, `raze::math::tanh`
*/
constexpr inline auto expm1 = options::functor<unary_fp_value_factory<expm1_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
