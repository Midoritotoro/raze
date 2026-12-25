#ifndef RAZE_GUARD_SRC_RAZE_MATH_COS_H_
#define RAZE_GUARD_SRC_RAZE_MATH_COS_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct cos_kernel {
    template <class Options>
    using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::cos_op>, ::raze::meta::expr_ops::cos_op>;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::cos(x); }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::cos_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise cosine `cos(x)` of a floating-point scalar or SIMD vector.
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
 * Element-wise `cos(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Uses native SIMD Cody–Waite range reduction with Payne–Hanek fallback for huge angles on platform
 * backends (`x86`, `NEON`, `SVE`). Returns `1.0` for `±0.0` and `NaN` for `±Inf` and `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{0.0f, raze::math::half_pi_v<float>, raze::math::pi_v<float>, raze::math::two_pi_v<float>};
 *     std::cout << raze::math::cos(x) << " | " << raze::math::cos(0.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [1, -4.37114e-08, -1, 1] | 1
 * ```
 *
 * ### See also
 * `raze::math::sin`, `raze::math::tan`, `raze::math::sincos`, `raze::math::acos`
*/
constexpr inline auto cos = options::functor<unary_fp_value_factory<cos_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
