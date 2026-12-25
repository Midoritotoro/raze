#ifndef RAZE_GUARD_SRC_RAZE_MATH_LOG1PMX_H_
#define RAZE_GUARD_SRC_RAZE_MATH_LOG1PMX_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct log1pmx_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::log1pmx_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return vx::cpu_scalar_log1pmx(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::log1pmx_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes `ln(1 + x) - x` accurately near `x = 0` (matching `boost::math::log1pmx`).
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
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Notes
 * Cancels the linear term algebraically via `s = x / (2 + x)` for `|x| <= 0.35`. Returns `+0.0` at
 * `±0.0`, `-Inf` at `-1.0` and `+Inf`, and `NaN` for `x < -1.0` or `NaN`.
 *
 * ### See also
 * `raze::math::log1p`, `raze::math::expm1`, `raze::math::sqrt1pm1`
*/
constexpr inline auto log1pmx = options::functor<unary_fp_value_factory<log1pmx_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

