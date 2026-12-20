#pragma once

#include <src/raze/concurrency/Config.h>

#if defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS

#include <memory>
#include <new>
#include <type_traits>
#include <utility>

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

template <class F>
raze_nodiscard inline std::unique_ptr<posix_thunk<std::decay_t<F>>> make_posix_thunk(F&& func)
	noexcept(std::is_nothrow_constructible_v<std::decay_t<F>, F&&>)
{
	using decayed_f = std::decay_t<F>;
	return std::unique_ptr<posix_thunk<decayed_f>>(
		new (std::nothrow) posix_thunk<decayed_f>(std::forward<F>(func))
	);
}

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS

