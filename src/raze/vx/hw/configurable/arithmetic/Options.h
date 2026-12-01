#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_OPTIONS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Keywords.h>
#include <src/raze/options/Option.h>

__RAZE_VX_NAMESPACE_BEGIN

struct raw_mode {};

/**
 * @ingroup raze_vx_arith
 * @memberof raze::vx
 * @hideinitializer
 * @brief Arithmetic option selecting fast hardware reciprocal/rsqrt approximations (`rcpps`/`rsqrtps`/`rcp14`/`rsqrt14`).
 *
 * Trades full IEEE-754 precision for single-instruction hardware throughput (~12-bit precision on SSE/AVX,
 * ~14-bit precision on AVX-512).
 * @see rsqrt, rcp
*/
constexpr inline auto raw = options::flag(raw_mode{});
struct raw_option : options::exact_option<raw> {};

__RAZE_VX_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
