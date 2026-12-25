#ifndef RAZE_GUARD_SRC_RAZE_MATH_ATANH_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ATANH_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct atanh_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::atanh_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::atanh(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::atanh_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise inverse hyperbolic tangent `atanh(x)` of a floating-point scalar or SIMD vector.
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
 * - `x` — Floating-point scalar or SIMD vector (domain `[-1, +1]`).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `atanh(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Preserves `±0.0`, returns `±Inf` for `x == ±1`, and `NaN` for `|x| > 1` or `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-0.5f, 0.0f, 0.5f, 0.9f};
 *     std::cout << raze::math::atanh(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [-0.549306, 0, 0.549306, 1.47222]
 * ```
 *
 * ### See also
 * `raze::math::tanh`, `raze::math::asinh`, `raze::math::acosh`
*/
constexpr inline auto atanh = options::functor<unary_fp_value_factory<atanh_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

