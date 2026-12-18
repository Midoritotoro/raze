#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_ALIGNEDOPTION_H_
#include <src/raze/options/Keywords.h>
#include <src/raze/options/Option.h>


__RAZE_VX_NAMESPACE_BEGIN

struct aligned_mode {};

/**
 * @ingroup raze_vx_memory
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Memory access option instructing `load` / `store` / `compress_store` to use aligned SIMD instructions.
 *
 * The target pointer must be aligned to at least `alignof(V)`.
 *
 * ### See also
 * - `raze::vx::safe`
 * - `raze::vx::load`
 * - `raze::vx::store`
 * - `raze::vx::compress_store`
*/
constexpr inline auto aligned = options::flag(aligned_mode{});
struct aligned_option : options::exact_option<aligned> {};
 
struct safe_mode {};

/**
 * @ingroup raze_vx_memory
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Memory access option guaranteeing that masked-out memory lanes are not touched.
 *
 * Prevents speculative or full-vector memory reads/writes on unselected lanes, avoiding
 * page faults near unmapped memory boundaries on architectures without hardware masked instructions.
 *
 * ### See also
 * - `raze::vx::aligned`
 * - `raze::vx::load`
 * - `raze::vx::store`
*/
constexpr inline auto safe = options::flag(safe_mode{});
struct safe_option : options::exact_option<safe> {};

__RAZE_VX_NAMESPACE_END
#endif
