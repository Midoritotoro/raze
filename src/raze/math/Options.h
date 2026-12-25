#ifndef RAZE_GUARD_SRC_RAZE_MATH_OPTIONS_H_
#define RAZE_GUARD_SRC_RAZE_MATH_OPTIONS_H_
#include <src/raze/options/Keywords.h>
#include <src/raze/options/Options.h>
#include <src/raze/vx/hw/configurable/arithmetic/SaturatedOption.h>

__RAZE_MATH_NAMESPACE_BEGIN

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Alias for `raze::vx::saturated` enabling clamping integer semantics in `raze::math` operations.
 *
 * Clamps out-of-range integer results to `[min, max]` instead of wrapping modulo `2^N` (for example,
 * `abs[saturated](INT_MIN) == INT_MAX` and single-saturation exact `fma` / `fms` on integers).
 * Floating-point operations retain standard IEEE-754 semantics.
 * @see abs, fma, fms, raze::vx::saturated
*/
using vx::saturated;
using vx::saturated_option;

struct raw_mode {};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Arithmetic option selecting fast hardware reciprocal/rsqrt approximations (`rcpps`/`rsqrtps`/`rcp14`/`rsqrt14`).
 *
 * Trades full IEEE-754 precision for single-instruction hardware throughput (~12-bit precision on SSE/AVX,
 * ~14-bit precision on AVX-512).
 * @see rsqrt, rcp
*/
constexpr inline auto raw = options::flag(raw_mode{});
struct raw_option : options::exact_option<raw> {};

struct fast_mode {};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Option skipping edge-case branches (`NaN`/`Inf`/subnormals/Payne–Hanek) in transcendental math kernels.
 *
 * Intended for hot loops over validated finite normal inputs (e.g. ML, audio, graphics).
 * Behavior on `NaN`, `±Inf`, subnormals, overflow/underflow, or huge trig angles is relaxed.
 * @see sin, cos, tan, cot, sincos, sinpi, cospi, tanpi, sincospi, sinc, sinc_pi, exp, exp2, exp10, expm1, log, log2, log10, log1p, sinh, cosh, tanh, asin, acos, atan, atan2, cbrt, pow, erf, erfc
*/
constexpr inline auto fast = options::flag(fast_mode{});
struct fast_option : options::exact_option<fast> {};

__RAZE_MATH_NAMESPACE_END
#endif
