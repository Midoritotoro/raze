#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Keywords.h>
#include <src/raze/options/Option.h>


__RAZE_VX_NAMESPACE_BEGIN

struct aligned_mode {};

/**
 * @ingroup raze_vx_memory
 * @memberof raze::vx
 * @hideinitializer
 * @brief Memory access option instructing `load` / `store` / `compress_store` to use aligned SIMD instructions.
 *
 * The target pointer must be aligned to at least `alignof(V)`.
*/
constexpr inline auto aligned = options::flag(aligned_mode{});
struct aligned_option : options::exact_option<aligned> {};
 
struct safe_mode {};

/**
 * @ingroup raze_vx_memory
 * @memberof raze::vx
 * @hideinitializer
 * @brief Memory access option guaranteeing that masked-out memory lanes are not touched.
 *
 * Prevents speculative or full-vector memory reads/writes on unselected lanes, avoiding
 * page faults near unmapped memory boundaries on architectures without hardware masked instructions.
*/
constexpr inline auto safe = options::flag(safe_mode{});
struct safe_option : options::exact_option<safe> {};

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
