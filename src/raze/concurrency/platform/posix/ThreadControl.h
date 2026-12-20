#pragma once

#include <src/raze/concurrency/Config.h>
#include <raze/concurrency/ThreadAttributes.h>

#if defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS

#if defined(raze_os_linux) && !defined(_GNU_SOURCE)
#  define _GNU_SOURCE
#endif

#include <pthread.h>
#include <sched.h>
#include <sys/resource.h>
#include <unistd.h>
#if defined(raze_os_linux)
#  include <sys/syscall.h>
#endif
#if defined(raze_os_apple)
#  include <pthread/qos.h>
#endif

#include <algorithm>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

struct posix_current_thread {
	static void apply_affinity([[maybe_unused]] i32 core_affinity) noexcept {
#if defined(raze_os_linux) && !defined(__GLIBC__)
		if (core_affinity >= 0 && core_affinity < CPU_SETSIZE) {
			cpu_set_t proc_mask;
			CPU_ZERO(&proc_mask);
			if (::sched_getaffinity(0, sizeof(cpu_set_t), &proc_mask) == 0 &&
				CPU_ISSET(core_affinity, &proc_mask))
			{
				cpu_set_t cpuset;
				CPU_ZERO(&cpuset);
				CPU_SET(core_affinity, &cpuset);
				::sched_setaffinity(0, sizeof(cpu_set_t), &cpuset);
			}
		}
#endif
	}

	static void apply_priority(thread_priority priority) noexcept {
#if defined(raze_os_apple)
		::pthread_set_qos_class_self_np(
			priority == thread_priority::high ? QOS_CLASS_USER_INTERACTIVE : QOS_CLASS_USER_INITIATED,
			0
		);
#else
		if (priority == thread_priority::high) {
			sched_param sp{};
			int policy = SCHED_OTHER;
			if (::pthread_getschedparam(::pthread_self(), &policy, &sp) == 0) {
				const int max_p = ::sched_get_priority_max(policy);
				const int min_p = ::sched_get_priority_min(policy);
				if (max_p > min_p) {
					sp.sched_priority = (std::min)(sp.sched_priority + 1, max_p);
					::pthread_setschedparam(::pthread_self(), policy, &sp);
				}
			}
#  if defined(raze_os_linux) && defined(PRIO_PROCESS) && defined(SYS_gettid)
			const pid_t tid = static_cast<pid_t>(::syscall(SYS_gettid));
			::setpriority(PRIO_PROCESS, static_cast<id_t>(tid), -2);
#  endif
		}
#endif
	}

	static void apply_attributes(const thread_attributes& attr) noexcept {
		apply_affinity(attr.core_affinity);
		apply_priority(attr.priority);
	}

	raze_nodiscard static bool is_current(pthread_t handle) noexcept {
		return ::pthread_equal(::pthread_self(), handle) != 0;
	}
};

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS

