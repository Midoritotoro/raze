#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MEMORY_PREFETCH_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>


__RAZE_VX_NAMESPACE_BEGIN

enum class prefetch_level: i32 {
	NTA = _MM_HINT_NTA,
	L1 = _MM_HINT_T0,
	L2 = _MM_HINT_T1,
	L3 = _MM_HINT_T2
};

template <prefetch_level Level, any_iterator_or_pointer Mem>
raze_always_inline void prefetch_(Mem ptr) noexcept {
	_mm_prefetch(const_cast<const char*>(reinterpret_cast<const volatile char*>(
		std::to_address(ptr))), static_cast<int>(Level));
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
