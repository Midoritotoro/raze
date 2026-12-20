#pragma once

#include <src/raze/concurrency/Config.h>

#if defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS

#if defined(raze_os_linux) && !defined(_GNU_SOURCE)
#  define _GNU_SOURCE
#endif

#include <sched.h>
#include <vector>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

struct posix_cpu_topology {
	static std::vector<i32> available_cores() {
		std::vector<i32> cores;
#if defined(raze_os_linux)
		cpu_set_t proc_cpuset;
		CPU_ZERO(&proc_cpuset);
		if (::sched_getaffinity(0, sizeof(cpu_set_t), &proc_cpuset) == 0) {
			for (i32 c = 0; c < CPU_SETSIZE; ++c) {
				if (CPU_ISSET(c, &proc_cpuset))
					cores.push_back(c);
			}
		}
#endif
		return cores;
	}
};

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS

