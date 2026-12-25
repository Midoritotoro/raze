#ifndef RAZE_GUARD_SRC_RAZE_MATH_ATAN_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ATAN_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct atan_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::atan_op>, ::raze::meta::expr_ops::atan_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::atan(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::atan_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise arctangent `atan(x)` in `[-π/2, π/2]` of a floating-point scalar or SIMD vector.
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
 * Element-wise `atan(x)` in radians. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Uses Cody–Waite style range reduction with polynomial evaluation on platform SIMD backends
 * (`x86`, `NEON`, `SVE`). Preserves `±0.0`, returns `±π/2` for `±Inf`, and propagates `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-1.0f, 0.0f, 1.0f, 1000.0f};
 *     std::cout << raze::math::atan(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [-0.785398, 0, 0.785398, 1.5698]
 * ```
 *
 * ### See also
 * `raze::math::atan2`, `raze::math::asin`, `raze::math::acos`, `raze::math::tan`, `raze::math::atanh`
*/
constexpr inline auto atan = options::functor<unary_fp_value_factory<atan_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
