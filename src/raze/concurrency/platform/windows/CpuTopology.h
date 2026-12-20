#pragma once

#include <src/raze/concurrency/platform/windows/Win32Api.h>

#if defined(raze_os_windows) && RAZE_HAS_THREADS

#include <vector>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

struct win_cpu_topology {
	static std::vector<i32> available_cores() {
		std::vector<i32> cores;
		raze_win_ulong_ptr proc_mask = 0;
		raze_win_ulong_ptr sys_mask  = 0;
		if (::GetProcessAffinityMask(::GetCurrentProcess(), &proc_mask, &sys_mask)) {
			constexpr i32 max_bits = static_cast<i32>(sizeof(raze_win_ulong_ptr) * 8);
			for (i32 c = 0; c < max_bits; ++c) {
				if ((proc_mask & (static_cast<raze_win_ulong_ptr>(1) << c)) != 0)
					cores.push_back(c);
			}
		}
		return cores;
	}
};

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_windows) && RAZE_HAS_THREADS

