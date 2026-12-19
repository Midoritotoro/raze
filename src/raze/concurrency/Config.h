#pragma once

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/arch/ProcessorDetection.h>

#include <cstdio>
#include <cstdlib>
#include <exception>
#include <functional>
#include <type_traits>
#include <utility>

#if defined(RAZE_NO_THREADS) || defined(raze_os_wasm) || defined(raze_os_wasi) || \
	(defined(raze_os_emscripten) && !defined(__EMSCRIPTEN_PTHREADS__))
#  define RAZE_HAS_THREADS 0
#else
#  define RAZE_HAS_THREADS 1
#endif

#if RAZE_HAS_THREADS
#  include <thread>
#endif

#if defined(__SANITIZE_THREAD__)
#  define RAZE_TSAN_ENABLED 1
#elif __has_feature(thread_sanitizer)
#  define RAZE_TSAN_ENABLED 1
#endif
#ifndef RAZE_TSAN_ENABLED
#  define RAZE_TSAN_ENABLED 0
#endif

#if defined(__SANITIZE_ADDRESS__)
#  define RAZE_ASAN_ENABLED 1
#elif __has_feature(address_sanitizer)
#  define RAZE_ASAN_ENABLED 1
#endif
#ifndef RAZE_ASAN_ENABLED
#  define RAZE_ASAN_ENABLED 0
#endif

#if defined(__SANITIZE_UNDEFINED__)
#  define RAZE_UBSAN_ENABLED 1
#elif __has_feature(undefined_behavior_sanitizer)
#  define RAZE_UBSAN_ENABLED 1
#endif
#ifndef RAZE_UBSAN_ENABLED
#  define RAZE_UBSAN_ENABLED 0
#endif

#define RAZE_ANY_SANITIZER_ENABLED (RAZE_TSAN_ENABLED || RAZE_ASAN_ENABLED || RAZE_UBSAN_ENABLED)

#if RAZE_TSAN_ENABLED && RAZE_ASAN_ENABLED
#  error "RAZE: TSan and ASan cannot be enabled in the same binary."
#endif

#if RAZE_HAS_THREADS && defined(__cpp_lib_atomic_wait) && __cpp_lib_atomic_wait >= 201907L
#  if defined(raze_os_apple) && defined(__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__) && \
      (__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__ < 110000)
#    define RAZE_HAS_ATOMIC_WAIT 0
#  elif defined(raze_os_apple) && defined(__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__) && \
        (__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__ < 140000)
#    define RAZE_HAS_ATOMIC_WAIT 0
#  else
#    define RAZE_HAS_ATOMIC_WAIT 1
#  endif
#else
#  define RAZE_HAS_ATOMIC_WAIT 0
#endif

#if defined(raze_processor_x86)
#  if defined(raze_cpp_msvc)
#    include <intrin.h>
#  elif defined(raze_processor_x86_64)
#    include <immintrin.h>
#  endif
#elif defined(raze_processor_arm_64) && defined(raze_cpp_msvc)
#  include <intrin.h>
#endif

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

constexpr inline sizetype cache_line_size = 64;

raze_always_inline void cpu_pause() noexcept {
#if defined(raze_processor_x86)
#  if defined(raze_cpp_msvc) || defined(raze_processor_x86_64)
	_mm_pause();
#  elif defined(raze_cpp_gnu) || defined(raze_cpp_clang)
	__builtin_ia32_pause();
#  elif RAZE_HAS_THREADS
	std::this_thread::yield();
#  endif
#elif defined(raze_processor_arm_64)
#  if defined(raze_cpp_msvc)
	__yield();
#  elif defined(raze_cpp_gnu) || defined(raze_cpp_clang)
	__asm__ __volatile__("yield" ::: "memory");
#  elif RAZE_HAS_THREADS
	std::this_thread::yield();
#  endif
#elif defined(raze_processor_power) && (defined(raze_cpp_gnu) || defined(raze_cpp_clang))
	__asm__ __volatile__("or 27,27,27" ::: "memory");
#elif defined(raze_processor_riscv) && (defined(raze_cpp_gnu) || defined(raze_cpp_clang))
#  if defined(__riscv_zihintpause)
	__asm__ __volatile__("pause" ::: "memory");
#  else
	__asm__ __volatile__("nop" ::: "memory");
#  endif
#elif RAZE_HAS_THREADS
	std::this_thread::yield();
#endif
}

namespace __detail {

raze_noreturn inline void fatal_error(const char* where, const char* what) noexcept {
	std::fprintf(stderr, "RAZE FATAL [%s]: %s\n", where, what ? what : "(no message)");
	std::fflush(stderr);
	std::abort();
}

template <class F, class... Args>
raze_always_inline auto invoke_guarded([[maybe_unused]] const char* where, F&& f, Args&&... args) noexcept
	-> std::invoke_result_t<F, Args...>
{
	using result_type = std::invoke_result_t<F, Args...>;
	if constexpr (std::is_nothrow_invocable_v<F, Args...>) {
		if constexpr (std::is_void_v<result_type>)
			std::invoke(std::forward<F>(f), std::forward<Args>(args)...);
		else
			return std::invoke(std::forward<F>(f), std::forward<Args>(args)...);
	}
	else {
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
		try {
			if constexpr (std::is_void_v<result_type>)
				std::invoke(std::forward<F>(f), std::forward<Args>(args)...);
			else
				return std::invoke(std::forward<F>(f), std::forward<Args>(args)...);
		}
		catch (const std::exception& e) {
			fatal_error(where, e.what());
		}
		catch (...) {
			fatal_error(where, "unknown exception escaped user callback");
		}
#else
		if constexpr (std::is_void_v<result_type>)
			std::invoke(std::forward<F>(f), std::forward<Args>(args)...);
		else
			return std::invoke(std::forward<F>(f), std::forward<Args>(args)...);
#endif
	}
}

#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
#  define __RAZE_PAR_TRY try
#  define __RAZE_PAR_CATCH(where_str) \
	catch (const std::exception& __raze_e) { ::raze::concurrency::__detail::fatal_error((where_str), __raze_e.what()); } \
	catch (...) { ::raze::concurrency::__detail::fatal_error((where_str), "unknown exception escaped user callback"); }
#else
#  define __RAZE_PAR_TRY
#  define __RAZE_PAR_CATCH(where_str)
#endif

raze_always_inline u32 fast_rand(u32& state) noexcept {
	u32 x = state;
	if (x == 0)
		x = 0x87654321u;
	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	return state = x;
}

} // namespace __detail

__RAZE_CONCURRENCY_NAMESPACE_END

