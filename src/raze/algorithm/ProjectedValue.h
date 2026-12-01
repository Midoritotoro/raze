#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_)
#    define RAZE_P10_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_)
#    define RAZE_P20_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_)
#    define RAZE_P30_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_)
#    define RAZE_P40_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_)
#    define RAZE_P50_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_PROJECTEDVALUE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/RazeNamespace.h>
#include <iterator>
#include <type_traits>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

/**
 * @ingroup raze_algo_concepts
 * @brief C++26 P2248 `projected_value_t` alias implemented for C++23.
 *
 * Computes the decayed result of invoking projection `Proj` on an lvalue of `std::iter_value_t<It>`,
 * enabling braced-init-list value arguments (e.g., `find(v, {1, 2})`) on algorithms taking a value parameter.
 */
template <std::indirectly_readable It, std::indirectly_regular_unary_invocable<It> Proj>
using projected_value_t = std::remove_cvref_t<std::invoke_result_t<Proj&, std::iter_value_t<It>&>>;

__RAZE_ALGORITHM_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
