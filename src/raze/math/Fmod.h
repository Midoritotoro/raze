#ifndef RAZE_GUARD_SRC_RAZE_MATH_FMOD_H_
#define RAZE_GUARD_SRC_RAZE_MATH_FMOD_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct fmod_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::fmod_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x, T y) noexcept { return std::fmod(x, y); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::fmod_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise floating-point remainder `x - trunc(x / y) * y`.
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
 * Floating-point remainder with the same sign as `x` and magnitude `< |y|`. Unselected lanes are
 * zero-filled (`[m]`, `[cond]`) or filled from `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * On x86 SIMD, uses an exact `TwoProd` error-free residual when `|trunc(x / y)| < 2^23` (`f32`) /
 * `2^52` (`f64`) and inputs are normal; subnormals, zero divisors, huge quotients, and non-finite
 * operands fall back lane-wise to `std::fmod`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{5.5f, -5.5f, 7.25f, 4.0f};
 *     std::cout << raze::math::fmod(x, 2.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [1.5, -1.5, 1.25, 0]
 * ```
 *
 * ### See also
 * `raze::math::remainder`, `raze::math::trunc`
*/
constexpr inline auto fmod = options::functor<binary_fp_value_factory<fmod_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

