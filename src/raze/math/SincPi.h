#ifndef RAZE_GUARD_SRC_RAZE_MATH_SINCPI_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SINCPI_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct sinc_pi_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::sinc_pi_op>, ::raze::meta::expr_ops::sinc_pi_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return vx::cpu_scalar_sinc_pi(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::sinc_pi_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise unnormalized cardinal sine `sinc_pi(x) = sin(x) / x` (matching `boost::math::sinc_pi`).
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
 * - `x` — Angle in radians (floating-point scalar or SIMD vector).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `sin(x) / x`, with `1.0` at `x == ±0.0`. Unselected lanes are zero-filled (`[m]`,
 * `[cond]`) or filled from `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Uses the Taylor polynomial `1 - x^2/6 + x^4/120` for `|x| < 1e-3f` (`f32`) / `1e-4` (`f64`) to
 * avoid `0 / 0` and loss of precision near zero. Returns `0.0` for `±Inf` and propagates `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{0.0f, 1e-5f, raze::math::half_pi_v<float>, raze::math::pi_v<float>};
 *     std::cout << raze::math::sinc_pi(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [1, 1, 0.63662, 0]
 * ```
 *
 * ### See also
 * `raze::math::sin`, `raze::math::pi`
*/
constexpr inline auto sinc_pi = options::functor<unary_fp_value_factory<sinc_pi_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

