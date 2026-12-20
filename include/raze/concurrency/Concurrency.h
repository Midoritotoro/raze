#pragma once

/**
 * @file Concurrency.h
 * @ingroup raze_concurrency
 * @brief Umbrella header exposing all `raze::concurrency` primitives.
 *
 * Includes `thread_attributes`, `thread`, `cpu_topology`, `inline_task`, `mpmc_queue`,
 * `work_stealing_deque`, `spin_latch`, `blocking_latch`, and `thread_pool`.
 *
 * @see @ref concurrency_guide
 */

#include <raze/concurrency/ThreadAttributes.h>
#include <raze/concurrency/Thread.h>
#include <raze/concurrency/InlineTask.h>
#include <raze/concurrency/MpmcQueue.h>
#include <raze/concurrency/WorkStealingDeque.h>
#include <raze/concurrency/SpinLatch.h>
#include <raze/concurrency/ThreadPool.h>

