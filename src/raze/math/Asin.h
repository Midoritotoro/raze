#ifndef RAZE_GUARD_SRC_RAZE_MATH_ASIN_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ASIN_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct asin_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::asin_op>, ::raze::meta::expr_ops::asin_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::asin(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::asin_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise arcsine `asin(x)` in `[-π/2, π/2]` of a floating-point scalar or SIMD vector.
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
 * - `x` — Input value in `[-1, 1]` (floating-point scalar or SIMD vector).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `asin(x)` in radians. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Uses minimax polynomial approximation on platform SIMD backends (`x86`, `NEON`, `SVE`) with range
 * splitting at `|x| = 0.5`. Preserves `±0.0`; returns `NaN` for `|x| > 1` or `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-1.0f, -0.5f, 0.0f, 1.0f};
 *     std::cout << raze::math::asin(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [-1.5708, -0.523599, 0, 1.5708]
 * ```
 *
 * ### See also
 * `raze::math::acos`, `raze::math::atan`, `raze::math::sin`, `raze::math::asinh`
*/
constexpr inline auto asin = options::functor<unary_fp_value_factory<asin_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
