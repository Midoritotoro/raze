#ifndef RAZE_GUARD_SRC_RAZE_MATH_LERP_H_
#define RAZE_GUARD_SRC_RAZE_MATH_LERP_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct lerp_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::lerp_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T a, T b, T t) noexcept { return std::lerp(a, b, t); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::lerp_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise C++20 linear interpolation `a + t * (b - a)` with exact endpoints.
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B, class C>
 *     requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B, C>)
 * auto operator()(const A& a, const B& b, const C& t) const noexcept;
 *
 * template <std::floating_point T1, std::floating_point T2, std::floating_point T3>
 * constexpr std::common_type_t<T1, T2, T3> operator()(const T1& a, const T2& b, const T3& t) const noexcept;
 * ```
 *
 * ### Parameters
 * - `a` — Start value (floating-point scalar or SIMD vector).
 * - `b` — End value (floating-point scalar or SIMD vector).
 * - `t` — Interpolation factor (floating-point scalar or SIMD vector; extrapolation supported for `t` outside `[0, 1]`).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Linearly interpolated value between `a` and `b` at `t`. Unselected lanes are zero-filled
 * (`[m]`, `[cond]`) or filled from `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Matches C++20 `std::lerp` semantics: `lerp(a, b, 0) == a`, `lerp(a, b, 1) == b`, and
 * `lerp(a, a, t) == a` for finite `t`. Uses FMA-accelerated branchless selection on x86 and SVE
 * with scalar fallback for non-finite lanes.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V a{0.0f, 10.0f, -2.0f, 4.0f};
 *     const V b{10.0f, 20.0f, 6.0f, 4.0f};
 *     std::cout << raze::math::lerp(a, b, 0.25f) << " | "
 *               << raze::math::lerp(1.0f, 5.0f, 1.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [2.5, 12.5, 0, 4] | 5
 * ```
 *
 * ### See also
 * `raze::math::midpoint`, `raze::math::fma`
*/
constexpr inline auto lerp = options::functor<ternary_fp_value_factory<lerp_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

