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
#include <limits>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

struct posix_thunk_base {
	void (*run_and_delete)(posix_thunk_base*) noexcept;
};

template <class F>
struct posix_thunk final : posix_thunk_base {
	F func;

	explicit posix_thunk(F&& f) noexcept(std::is_nothrow_move_constructible_v<F>)
		: posix_thunk_base{ +[](posix_thunk_base* base) noexcept {
			  std::unique_ptr<posix_thunk> self(static_cast<posix_thunk*>(base));
			  self->func();
		  } },
		  func(std::move(f))
	{}
};

raze_unmangled inline void* raze_posix_thread_entry(void* raw) {
	auto* base = static_cast<posix_thunk_base*>(raw);
	base->run_and_delete(base);
	return nullptr;
}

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
};

class posix_thread_backend {
public:
	posix_thread_backend() noexcept = default;

	~posix_thread_backend() noexcept {
		if (_joinable)
			join();
	}

	posix_thread_backend(const posix_thread_backend&) = delete;
	posix_thread_backend& operator=(const posix_thread_backend&) = delete;

	posix_thread_backend(posix_thread_backend&& other) noexcept
		: _handle(std::exchange(other._handle, pthread_t{})),
		  _joinable(std::exchange(other._joinable, false))
	{}

	posix_thread_backend& operator=(posix_thread_backend&& other) noexcept {
		if (this != &other) {
			if (_joinable)
				join();
			_handle   = std::exchange(other._handle, pthread_t{});
			_joinable = std::exchange(other._joinable, false);
		}
		return *this;
	}

	template <class F>
	void start(const thread_attributes& attr, F&& func)
		noexcept(std::is_nothrow_constructible_v<std::decay_t<F>, F&&>)
	{
		static_assert(std::is_nothrow_invocable_v<std::decay_t<F>&>,
			"RAZE [POSIX]: thread entry point must be noexcept-invocable.");

		if (_joinable)
			join();

		const thread_priority prio          = attr.priority;
		const i32             affinity_core = attr.core_affinity;

		auto wrapped = [prio, affinity_core, f = std::forward<F>(func)]() mutable noexcept {
			posix_current_thread::apply_affinity(affinity_core);
			posix_current_thread::apply_priority(prio);
			f();
		};

		using decayed_f = std::decay_t<decltype(wrapped)>;
		auto thunk = std::unique_ptr<posix_thunk<decayed_f>>(
			new (std::nothrow) posix_thunk<decayed_f>(std::move(wrapped))
		);
		if (!thunk)
			__detail::fatal_error("POSIX", "allocation failed for thread context");

		posix_thread_attr pattr;
		pattr.set_stack_size(attr.stack_reserve);
		pattr.set_affinity(attr.core_affinity);

		const int res = ::pthread_create(
			&_handle,
			pattr.native_handle(),
			&raze_posix_thread_entry,
			static_cast<posix_thunk_base*>(thunk.get())
		);
		if (res != 0)
			__detail::fatal_error("POSIX", "pthread_create failed");

		thunk.release();
		_joinable = true;
	}

	void join() noexcept {
		if (_joinable) {
			::pthread_join(_handle, nullptr);
			_handle   = pthread_t{};
			_joinable = false;
		}
	}

	raze_nodiscard bool joinable() const noexcept {
		return _joinable;
	}

private:
	pthread_t _handle{};
	bool      _joinable = false;
};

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

