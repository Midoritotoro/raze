#pragma once

#include <src/raze/concurrency/Config.h>

#if defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS

#if defined(raze_os_linux) && !defined(_GNU_SOURCE)
#  define _GNU_SOURCE
#endif

#include <pthread.h>
#include <sched.h>
#include <unistd.h>

#include <algorithm>
#include <limits>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

class posix_thread_attr {
public:
	posix_thread_attr() noexcept {
		if (::pthread_attr_init(&_attr) != 0)
			__detail::fatal_error("POSIX", "pthread_attr_init failed");
		_initialized = true;
	}

	~posix_thread_attr() noexcept {
		if (_initialized)
			::pthread_attr_destroy(&_attr);
	}

	posix_thread_attr(const posix_thread_attr&) = delete;
	posix_thread_attr& operator=(const posix_thread_attr&) = delete;

	void set_stack_size(sizetype requested_bytes) noexcept {
		if (requested_bytes == 0)
			return;

		sizetype min_stack = 128 * 1024;
#if defined(PTHREAD_STACK_MIN)
		const long pmin = static_cast<long>(PTHREAD_STACK_MIN);
		if (pmin > 0)
			min_stack = (std::max)(min_stack, static_cast<sizetype>(pmin));
#endif
		sizetype stack_sz = (std::max)(min_stack, requested_bytes);
		const long page_sz = ::sysconf(_SC_PAGESIZE);
		if (page_sz > 0) {
			const sizetype ps  = static_cast<sizetype>(page_sz);
			const sizetype rem = stack_sz % ps;
			if (rem != 0 && stack_sz <= (std::numeric_limits<sizetype>::max)() - (ps - rem))
				stack_sz += (ps - rem);
		}
		::pthread_attr_setstacksize(&_attr, stack_sz);
	}

	void set_affinity([[maybe_unused]] i32 core_affinity) noexcept {
#if defined(raze_os_linux) && defined(__GLIBC__)
		if (core_affinity >= 0 && core_affinity < CPU_SETSIZE) {
			cpu_set_t proc_mask;
			CPU_ZERO(&proc_mask);
			if (::sched_getaffinity(0, sizeof(cpu_set_t), &proc_mask) == 0 &&
				CPU_ISSET(core_affinity, &proc_mask))
			{
				cpu_set_t cpuset;
				CPU_ZERO(&cpuset);
				CPU_SET(core_affinity, &cpuset);
				::pthread_attr_setaffinity_np(&_attr, sizeof(cpu_set_t), &cpuset);
			}
		}
#endif
	}

	raze_nodiscard pthread_attr_t* native_handle() noexcept {
		return &_attr;
	}

private:
	pthread_attr_t _attr{};
	bool           _initialized = false;
};

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS

