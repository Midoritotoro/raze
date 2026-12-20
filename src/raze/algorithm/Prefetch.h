#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_PREFETCH_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_PREFETCH_H_
#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/compatibility/Inline.h>
#include <type_traits>

#if defined(raze_cpp_msvc_only)
#  if defined(raze_processor_x86)
#    include <xmmintrin.h>
#  elif defined(raze_processor_arm_64) || defined(raze_processor_arm)
#    include <intrin.h>
#  endif
#endif

__RAZE_ALGORITHM_NAMESPACE_BEGIN

enum class prefetch_kind : u8 {
	read  = 0,
	write = 1
};

namespace __detail {

template <prefetch_kind Kind>
raze_always_inline void emit_prefetch(const char* addr) noexcept {
#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
	__builtin_prefetch(addr, static_cast<int>(Kind), 3);
#elif defined(raze_cpp_msvc_only) && defined(raze_processor_x86)
	_mm_prefetch(addr, _MM_HINT_T0);
#elif defined(raze_cpp_msvc_only) && (defined(raze_processor_arm_64) || defined(raze_processor_arm))
	__prefetch(addr);
#else
	(void)addr;
#endif
}

template <prefetch_kind Kind, sizetype DistanceBytes>
raze_always_inline constexpr void prefetch_line(const void* ptr) noexcept {
	if constexpr (DistanceBytes > 0) {
		if (!std::is_constant_evaluated())
			emit_prefetch<Kind>(static_cast<const char*>(ptr) + DistanceBytes);
	}
}

} // namespace __detail

template <sizetype DistanceBytes>
raze_always_inline constexpr void prefetch_read(const void* ptr) noexcept {
	__detail::prefetch_line<prefetch_kind::read, DistanceBytes>(ptr);
}

template <sizetype DistanceBytes>
raze_always_inline constexpr void prefetch_write(const void* ptr) noexcept {
	__detail::prefetch_line<prefetch_kind::write, DistanceBytes>(ptr);
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
