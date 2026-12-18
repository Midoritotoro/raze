#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_OPTIONS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_OPTIONS_H_
#include <src/raze/options/Keywords.h>
#include <src/raze/options/Option.h>


__RAZE_VX_NAMESPACE_BEGIN

struct not_null_mode {};

/**
 * @ingroup raze_vx_mask_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Optimization hint asserting that the input mask contains at least one active/target lane.
 *
 * Used with `find_first_set`, `find_first_not_set`, `find_last_set`, `find_last_not_set`,
 * `find_next_set`, `clear_first`, and `clear_last` to omit zero-mask checks.
 * Invoking an operation with `not_null` on a mask that violates this precondition results in undefined behavior.
 *
 * ### See also
 * - `raze::vx::find_first_set`
 * - `raze::vx::find_first_not_set`
 * - `raze::vx::find_last_set`
 * - `raze::vx::find_last_not_set`
 * - `raze::vx::find_next_set`
 * - `raze::vx::clear_first`
 * - `raze::vx::clear_last`
*/
constexpr inline auto not_null = options::flag(not_null_mode{});
struct not_null_option : options::exact_option<not_null> {};

__RAZE_VX_NAMESPACE_END
#endif
