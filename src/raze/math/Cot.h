#ifndef RAZE_GUARD_SRC_RAZE_MATH_COT_H_
#define RAZE_GUARD_SRC_RAZE_MATH_COT_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct cot_kernel {
    template <class Options>
    using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::cot_op>, ::raze::meta::expr_ops::cot_op>;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return vx::cpu_scalar_cot(x); }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::cot_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise cotangent `cot(x) = cos(x) / sin(x)` of a floating-point scalar or SIMD vector.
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
 * Element-wise `cot(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Evaluated directly in platform SIMD backends with Cody–Waite range reduction and Payne–Hanek fallback
 * for large angles. Returns `±Inf` for `±0.0` (preserving sign) and `NaN` for `±Inf` and `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{raze::math::quarter_pi_v<float>, -raze::math::quarter_pi_v<float>, raze::math::half_pi_v<float>, 1.0f};
 *     std::cout << raze::math::cot(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [1, -1, -4.37114e-08, 0.642093]
 * ```
 *
 * ### See also
 * `raze::math::tan`, `raze::math::sin`, `raze::math::cos`, `raze::math::atan`
*/
constexpr inline auto cot = options::functor<unary_fp_value_factory<cot_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
