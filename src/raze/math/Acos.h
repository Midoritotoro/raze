#ifndef RAZE_GUARD_SRC_RAZE_MATH_ACOS_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ACOS_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct acos_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::acos_op>, ::raze::meta::expr_ops::acos_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::acos(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::acos_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise arccosine `acos(x)` in `[0, π]` of a floating-point scalar or SIMD vector.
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
 * Element-wise `acos(x)` in radians. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Uses minimax polynomial approximation on platform SIMD backends (`x86`, `NEON`, `SVE`) with range
 * splitting at `|x| = 0.5`. Returns `+0.0` for `x = 1.0`, `π` for `x = -1.0`, and `NaN` for `|x| > 1` or `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-1.0f, 0.0f, 0.5f, 1.0f};
 *     std::cout << raze::math::acos(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [3.14159, 1.5708, 1.0472, 0]
 * ```
 *
 * ### See also
 * `raze::math::asin`, `raze::math::atan`, `raze::math::cos`, `raze::math::acosh`
*/
constexpr inline auto acos = options::functor<unary_fp_value_factory<acos_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
