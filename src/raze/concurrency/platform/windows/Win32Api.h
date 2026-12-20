#pragma once

#include <src/raze/concurrency/Config.h>

#if defined(raze_os_windows) && RAZE_HAS_THREADS

#include <process.h>
#include <type_traits>

#if !defined(_WINBASE_)
using raze_win_ulong_ptr = std::conditional_t<sizeof(void*) == 8, unsigned long long, unsigned long>;
#  if !defined(_APISETHANDLE_)
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
#  endif
#  if !defined(_PROCESSTHREADSAPI_H_)
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess(void);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void*);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void*, int);
#  endif
#  if !defined(_WINBASE_)
extern "C" __declspec(dllimport) int __stdcall GetProcessAffinityMask(void*, raze_win_ulong_ptr*, raze_win_ulong_ptr*);
extern "C" __declspec(dllimport) raze_win_ulong_ptr __stdcall SetThreadAffinityMask(void*, raze_win_ulong_ptr);
#  endif
#  if !defined(_SYNCHAPI_H_)
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
#  endif
#else
using raze_win_ulong_ptr = DWORD_PTR;
#endif

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

namespace __win_detail {

constexpr inline unsigned int  create_suspended             = 0x00000004u;
constexpr inline unsigned long wait_infinite                = 0xFFFFFFFFul;
constexpr inline unsigned long resume_failed                = 0xFFFFFFFFul;
constexpr inline int           thread_priority_above_normal = 1;

raze_always_inline void* invalid_handle_value() noexcept {
	return reinterpret_cast<void*>(static_cast<intptr>(-1));
}

} // namespace __win_detail

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_windows) && RAZE_HAS_THREADS

