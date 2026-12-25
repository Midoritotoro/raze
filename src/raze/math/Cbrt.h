#ifndef RAZE_GUARD_SRC_RAZE_MATH_CBRT_H_
#define RAZE_GUARD_SRC_RAZE_MATH_CBRT_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct cbrt_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::cbrt_op>, ::raze::meta::expr_ops::cbrt_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::cbrt(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::cbrt_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise cube root `cbrt(x)` of a floating-point scalar or SIMD vector.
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
 * - `x` — Floating-point scalar or SIMD vector (negative values are valid).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise real cube root of `x`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Uses Kahan bit-hack initial guess followed by Newton–Raphson/Halley refinement in platform SIMD
 * backends (`x86`, `NEON`, `SVE`), with scaling for subnormals and extreme finite values (`FLT_MAX` /
 * `DBL_MAX`). Preserves `±0.0` and `±Inf`; propagates `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-27.0f, -8.0f, 0.0f, 64.0f};
 *     std::cout << raze::math::cbrt(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [-3, -2, 0, 4]
 * ```
 *
 * ### See also
 * `raze::math::sqrt`, `raze::math::pow`, `raze::math::hypot`
*/
constexpr inline auto cbrt = options::functor<unary_fp_value_factory<cbrt_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
