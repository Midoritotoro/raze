#ifndef RAZE_GUARD_SRC_RAZE_MATH_SINPI_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SINPI_H_
#include <src/raze/math/MathBackendIncludes.h>
#include <src/raze/math/Options.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct sinpi_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::sinpi_op>, ::raze::meta::expr_ops::sinpi_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return vx::cpu_scalar_sinpi(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::sinpi_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise half-turn sine `sin(π * x)` (C23 `sinpi`).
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
 * - `x` — Input in half-revolutions (floating-point scalar or SIMD vector).
 *
 * ### Options
 * - `raze::math::fast` — Skips exact integer-limit, signed-zero, and non-finite checks.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `sin(π * x)`, with exact zeros at all integers (`sinpi(n) == ±0.0`) and exact `±1.0`
 * at half-integers (`±0.5`, `±1.5`, ...).
 *
 * ### Notes
 * Range reduction `r = x - 0.5 * round(2 * x)` is exact (no Payne–Hanek needed). Returns `NaN` for `±Inf` and `NaN`.
 *
 * ### See also
 * `raze::math::cospi`, `raze::math::tanpi`, `raze::math::sincospi`, `raze::math::sinc`, `raze::math::sin`
*/
constexpr inline auto sinpi = options::functor<unary_fp_value_factory<sinpi_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

