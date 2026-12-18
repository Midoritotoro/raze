#pragma once

#include <src/raze/concurrency/Config.h>

#if RAZE_HAS_THREADS
#  include <chrono>
#  include <thread>
#endif

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

namespace __detail {

class spin_backoff {
public:
	raze_always_inline void reset() noexcept {
		_spin_count  = 0;
		_yield_count = 0;
	}

	raze_always_inline void pause_or_yield() noexcept {
		if (_spin_count < _spin_limit) {
			cpu_pause();
			++_spin_count;
		}
#if RAZE_HAS_THREADS
		else {
			std::this_thread::yield();
		}
#endif
	}

	inline void wait_step() noexcept {
		if (_spin_count < _spin_limit) {
			cpu_pause();
			++_spin_count;
		}
#if RAZE_HAS_THREADS
		else if (_yield_count < _yield_limit) {
			std::this_thread::yield();
			_spin_count = 0;
			++_yield_count;
		}
		else {
			std::this_thread::sleep_for(std::chrono::microseconds(50));
		}
#endif
	}

private:
	static constexpr u32 _spin_limit  = 64;
	static constexpr u32 _yield_limit = 2048;

	u32 _spin_count  = 0;
	u32 _yield_count = 0;
};

} // namespace __detail

__RAZE_CONCURRENCY_NAMESPACE_END

