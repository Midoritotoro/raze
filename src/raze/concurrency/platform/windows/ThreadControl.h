#pragma once

#include <src/raze/concurrency/platform/windows/Win32Api.h>
#include <raze/concurrency/ThreadAttributes.h>

#if defined(raze_os_windows) && RAZE_HAS_THREADS

#include <algorithm>
#include <limits>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

struct win_thread_control {
	raze_nodiscard static unsigned int resolve_stack_size(sizetype requested_bytes) noexcept {
		if (requested_bytes == 0)
			return 0u;
		constexpr sizetype max_u = (std::numeric_limits<unsigned int>::max)();
		return static_cast<unsigned int>((std::min)(requested_bytes, max_u));
	}

	raze_nodiscard static unsigned long current_thread_id() noexcept {
		return ::GetCurrentThreadId();
	}

	static void apply_priority(void* handle, thread_priority priority) noexcept {
		if (priority == thread_priority::high)
			::SetThreadPriority(handle, __win_detail::thread_priority_above_normal);
	}

	static void apply_affinity(void* handle, i32 core_affinity) noexcept {
		if (core_affinity >= 0 && core_affinity < static_cast<i32>(sizeof(raze_win_ulong_ptr) * 8)) {
			raze_win_ulong_ptr proc_mask = 0;
			raze_win_ulong_ptr sys_mask  = 0;
			if (::GetProcessAffinityMask(::GetCurrentProcess(), &proc_mask, &sys_mask)) {
				const raze_win_ulong_ptr thread_mask = static_cast<raze_win_ulong_ptr>(1) << core_affinity;
				if ((proc_mask & thread_mask) != 0)
					::SetThreadAffinityMask(handle, thread_mask);
			}
		}
	}

	static void apply_attributes(void* handle, const thread_attributes& attr) noexcept {
		apply_priority(handle, attr.priority);
		apply_affinity(handle, attr.core_affinity);
	}
};

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_windows) && RAZE_HAS_THREADS

