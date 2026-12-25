#ifndef RAZE_GUARD_SRC_RAZE_MATH_SIN_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SIN_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct sin_kernel {
    template <class Options>
    using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::sin_op>, ::raze::meta::expr_ops::sin_op>;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::sin(x); }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::sin_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise sine `sin(x)` of a floating-point scalar or SIMD vector.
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
 * - `x` — Input angle in radians (floating-point scalar or SIMD vector).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `sin(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Uses native SIMD Cody–Waite range reduction with Payne–Hanek fallback for huge angles on platform
 * backends (`x86`, `NEON`, `SVE`). Preserves `±0.0` and returns `NaN` for `±Inf` and `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{0.0f, raze::math::half_pi_v<float>, raze::math::pi_v<float>, -raze::math::half_pi_v<float>};
 *     std::cout << raze::math::sin(x) << " | " << raze::math::sin(0.5f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [0, 1, -8.74228e-08, -1] | 0.479426
 * ```
 *
 * ### See also
 * `raze::math::cos`, `raze::math::tan`, `raze::math::sincos`, `raze::math::sinc_pi`, `raze::math::asin`
*/
constexpr inline auto sin = options::functor<unary_fp_value_factory<sin_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
