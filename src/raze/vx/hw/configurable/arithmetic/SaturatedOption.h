#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_SATURATEDOPTION_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_SATURATEDOPTION_H_
#include <src/raze/options/Keywords.h>
#include <src/raze/options/Option.h>

__RAZE_VX_NAMESPACE_BEGIN

struct saturated_mode {};

/**
 * @ingroup raze_vx_arith
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Option enabling saturating semantics for numeric arithmetic, shifts, and conversions.
 *
 * Clamps out-of-range integer results to the representable bounds `[min, max]` of the element type
 * instead of wrapping modulo `2^N`. Floating-point operations retain standard IEEE-754 semantics.
 * @see add, sub, mul, div, neg, bit_shl, convert, math::abs, math::fma, math::fms
*/
inline constexpr auto saturated = options::flag(saturated_mode{});
struct saturated_option : options::exact_option<saturated> {};

__RAZE_VX_NAMESPACE_END
#endif
