#ifndef RAZE_GUARD_SRC_RAZE_MATH_OPTIONS_H_
#define RAZE_GUARD_SRC_RAZE_MATH_OPTIONS_H_
#include <src/raze/options/Keywords.h>
#include <src/raze/options/Options.h>

__RAZE_MATH_NAMESPACE_BEGIN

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

__RAZE_MATH_NAMESPACE_END
#endif
