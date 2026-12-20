#pragma once

#include <src/raze/concurrency/Config.h>
#include <vector>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

struct std_cpu_topology {
	static std::vector<i32> available_cores() {
		return {};
	}
};

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

