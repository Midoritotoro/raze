#ifndef RAZE_GUARD_SRC_RAZE_MATH_FDIM_H_
#define RAZE_GUARD_SRC_RAZE_MATH_FDIM_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct fdim_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::fdim_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x, T y) noexcept { return std::fdim(x, y); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::fdim_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise positive difference `max(x - y, +0.0)`.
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
 * - `x`, `y` — Floating-point scalars or SIMD vectors (scalars are broadcast when paired with a vector).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * `x - y` if `x > y`, `+0.0` if `x <= y`, and `NaN` if either operand is `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{4.0f, 1.0f, -2.0f, 5.0f};
 *     const V y{1.5f, 3.0f, -5.0f, 5.0f};
 *     std::cout << raze::math::fdim(x, y) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [2.5, 0, 3, 0]
 * ```
 *
 * ### See also
 * `raze::math::abs`, `raze::math::max`
*/
constexpr inline auto fdim = options::functor<binary_fp_value_factory<fdim_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

