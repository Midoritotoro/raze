#ifndef RAZE_GUARD_SRC_RAZE_MATH_LOG_H_
#define RAZE_GUARD_SRC_RAZE_MATH_LOG_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct log_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::log_op>, ::raze::meta::expr_ops::log_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::log(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::log_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise natural logarithm `ln(x)` of a floating-point scalar or SIMD vector.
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
 * - `x` — Positive floating-point scalar or SIMD vector.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `ln(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Decomposes `x = m * 2^e` with `m` normalized to `[√½, √2]` on platform SIMD backends (`x86`,
 * `NEON`, `SVE`). Returns `-Inf` for `±0.0`, `+0.0` for `1.0`, `+Inf` for `+Inf`, and `NaN` for
 * negative operands or `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{1.0f, raze::math::e_v<float>, raze::math::e_v<float> * raze::math::e_v<float>, 10.0f};
 *     std::cout << raze::math::log(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [0, 1, 2, 2.30259]
 * ```
 *
 * ### See also
 * `raze::math::log2`, `raze::math::log10`, `raze::math::log1p`, `raze::math::exp`
*/
constexpr inline auto log = options::functor<unary_fp_value_factory<log_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
