#ifndef RAZE_GUARD_SRC_RAZE_MATH_TGAMMA_H_
#define RAZE_GUARD_SRC_RAZE_MATH_TGAMMA_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct tgamma_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::tgamma_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::tgamma(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::tgamma_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise gamma function `Γ(x)`.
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
 * Element-wise `Γ(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * On x86 SIMD, uses Stirling's series with argument shifting (`y >= 10`) and split exponentiation
 * `y^(y/2 - 1/4) * exp(-y/2)` for `[0.5, 34.9f]` / `[0.5, 170.5]`, falling back to `std::tgamma`
 * outside that range and for non-finite values.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{1.0f, 3.0f, 4.0f, 5.0f};
 *     std::cout << raze::math::tgamma(x) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [1, 2, 6, 24]
 * ```
 *
 * ### See also
 * `raze::math::lgamma`
*/
constexpr inline auto tgamma = options::functor<unary_fp_value_factory<tgamma_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

