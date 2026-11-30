#if !defined(RAZE_PASS_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_)
#  define RAZE_PASS_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <cstring>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

raze_always_inline void* __raze_memset(void* dst, int ch, sizetype count) noexcept {
	if (count == 0) return dst;
	return std::memset(dst, ch, count);
}

__RAZE_ALGORITHM_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
