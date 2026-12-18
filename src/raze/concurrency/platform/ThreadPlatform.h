#pragma once

#include <src/raze/concurrency/Config.h>
#include <src/raze/concurrency/platform/Win32ThreadBackend.h>
#include <src/raze/concurrency/platform/PosixThreadBackend.h>
#include <src/raze/concurrency/platform/StdThreadBackend.h>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

#if defined(raze_os_windows) && RAZE_HAS_THREADS
using os_thread       = win_thread_backend;
using os_cpu_topology = win_cpu_topology;
#elif defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS
using os_thread       = posix_thread_backend;
using os_cpu_topology = posix_cpu_topology;
#else
using os_thread       = std_thread_backend;
using os_cpu_topology = std_cpu_topology;
#endif

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

