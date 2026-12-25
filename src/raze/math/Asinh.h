#ifndef RAZE_GUARD_SRC_RAZE_MATH_ASINH_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ASINH_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct asinh_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::asinh_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::asinh(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::asinh_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise inverse hyperbolic sine `asinh(x)` of a floating-point scalar or SIMD vector.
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
 * Element-wise `asinh(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Cancellation-free via `log1p` for moderate `|x|` and overflow-safe via `log(|x|) + ln(2)` for large `|x|`.
 * Preserves the sign of `±0.0`, returns `±Inf` for `±Inf`, and propagates `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-1.0f, 0.0f, 1.0f, 10.0f};
 *     std::cout << raze::math::asinh(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [-0.881374, 0, 0.881374, 2.99822]
 * ```
 *
 * ### See also
 * `raze::math::sinh`, `raze::math::acosh`, `raze::math::atanh`
*/
constexpr inline auto asinh = options::functor<unary_fp_value_factory<asinh_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

