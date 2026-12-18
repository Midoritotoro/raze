#pragma once

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

enum class thread_priority : u8 {
	normal = 0,
	high   = 1
};

struct thread_attributes {
	sizetype        stack_reserve = 0;
	thread_priority priority      = thread_priority::normal;
	i32             core_affinity = -1;
};

__RAZE_CONCURRENCY_NAMESPACE_END

