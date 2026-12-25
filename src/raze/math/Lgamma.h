#ifndef RAZE_GUARD_SRC_RAZE_MATH_LGAMMA_H_
#define RAZE_GUARD_SRC_RAZE_MATH_LGAMMA_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct lgamma_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::lgamma_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::lgamma(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::lgamma_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise natural logarithm of the absolute value of the gamma function, `ln(|Γ(x)|)`.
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
 * Element-wise `lgamma(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * On x86 SIMD, uses Stirling's asymptotic series with argument shifting for `x >= 2.5` and delegates
 * `x < 2.5` (including poles at non-positive integers and roots at `1.0`, `2.0`), overflow, and
 * non-finite inputs to `std::lgamma`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{1.0f, 2.0f, 5.0f, 10.0f};
 *     std::cout << raze::math::lgamma(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [0, 0, 3.17805, 12.8018]
 * ```
 *
 * ### See also
 * `raze::math::tgamma`, `raze::math::log`
*/
constexpr inline auto lgamma = options::functor<unary_fp_value_factory<lgamma_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

