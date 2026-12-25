#ifndef RAZE_GUARD_SRC_RAZE_MATH_REMAINDER_H_
#define RAZE_GUARD_SRC_RAZE_MATH_REMAINDER_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct remainder_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::remainder_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x, T y) noexcept { return std::remainder(x, y); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::remainder_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise IEEE-754 floating-point remainder `x - nearest(x / y) * y`.
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B>
 *     requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
 * auto operator()(const A& x, const B& y) const noexcept;
 *
 * template <std::floating_point T1, std::floating_point T2>
 * std::common_type_t<T1, T2> operator()(const T1& x, const T2& y) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — Dividend (floating-point scalar or SIMD vector).
 * - `y` — Divisor (floating-point scalar or SIMD vector; broadcast when paired with a vector).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * IEEE remainder in `[-|y|/2, |y|/2]` (ties to even quotient). Unselected lanes are zero-filled
 * (`[m]`, `[cond]`) or filled from `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * On x86 SIMD, uses an exact `TwoProd` residual when `|nearest(x / y)| < 2^23` (`f32`) / `2^52`
 * (`f64`) and inputs are normal; edge cases fall back lane-wise to `std::remainder`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{5.0f, 5.5f, 3.0f, -5.5f};
 *     std::cout << raze::math::remainder(x, 2.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [1, -0.5, -1, 0.5]
 * ```
 *
 * ### See also
 * `raze::math::fmod`, `raze::math::nearest`
*/
constexpr inline auto remainder = options::functor<binary_fp_value_factory<remainder_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

