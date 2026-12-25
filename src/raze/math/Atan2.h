#ifndef RAZE_GUARD_SRC_RAZE_MATH_ATAN2_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ATAN2_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct atan2_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::atan2_op>, ::raze::meta::expr_ops::atan2_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T y, T x) noexcept { return std::atan2(y, x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::atan2_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise quadrant-aware arctangent `atan2(y, x)` in `[-π, π]`.
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B>
 *     requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
 * auto operator()(const A& y, const B& x) const noexcept;
 *
 * template <std::floating_point T1, std::floating_point T2>
 * std::common_type_t<T1, T2> operator()(const T1& y, const T2& x) const noexcept;
 * ```
 *
 * ### Parameters
 * - `y` — Vertical coordinate (floating-point scalar or SIMD vector).
 * - `x` — Horizontal coordinate (floating-point scalar or SIMD vector; scalars broadcast with vectors).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Angle in radians between the positive x-axis and `(x, y)` in `[-π, π]`. Unselected lanes are
 * zero-filled (`[m]`, `[cond]`) or filled from `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Evaluated directly in platform SIMD backends (`x86`, `NEON`, `SVE`) following IEEE-754 quadrant
 * and signed-zero/infinity rules (`atan2(±0.0, -0.0) == ±π`, `atan2(±Inf, +Inf) == ±π/4`, etc.).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V y{1.0f, 1.0f, -1.0f, -1.0f};
 *     const V x{1.0f, -1.0f, -1.0f, 1.0f};
 *     std::cout << raze::math::atan2(y, x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [0.785398, 2.35619, -2.35619, -0.785398]
 * ```
 *
 * ### See also
 * `raze::math::atan`, `raze::math::hypot`, `raze::math::tan`
*/
constexpr inline auto atan2 = options::functor<binary_fp_value_factory<atan2_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
