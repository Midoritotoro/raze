#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_
#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class T>
using reduce_type = std::conditional_t<std::is_floating_point_v<T>, f64,
    std::conditional_t<std::is_unsigned_v<T>, u64, i64>>;

__RAZE_VX_NAMESPACE_END
#endif
