#ifndef RAZE_GUARD_SRC_RAZE_MATH_ERF_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ERF_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct erf_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::erf_op>, ::raze::meta::expr_ops::erf_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::erf(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::erf_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise Gauss error function `erf(x)` of a floating-point scalar or SIMD vector.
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
 * Element-wise `erf(x)` in `[-1, 1]`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled
 * from `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Uses Cody's (1969) 3-interval Chebyshev rational approximation on x86 SIMD (≤ 3 ULP).
 * Preserves `±0.0`, returns `±1.0` for `±Inf`, and propagates `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-1.0f, 0.0f, 1.0f, 2.0f};
 *     std::cout << raze::math::erf(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [-0.842701, 0, 0.842701, 0.995322]
 * ```
 *
 * ### See also
 * `raze::math::erfc`
*/
constexpr inline auto erf = options::functor<unary_fp_value_factory<erf_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

