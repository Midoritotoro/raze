#include <tests/rts/rts.h>
#include <raze/concurrency/ThreadPool.h>
#include <raze/concurrency/SpinLatch.h>

#include <atomic>
#include <cstddef>
#include <list>
#include <vector>

#if RAZE_HAS_THREADS
#  include <chrono>
#  include <thread>
#endif

RTTS_CASE("raze::concurrency::thread_pool construction and default_pool") {
    using raze::concurrency::cpu_topology;
    using raze::concurrency::spin_latch;
    using raze::concurrency::thread_pool;

    thread_pool p0(0);
    thread_pool p1(1);
    thread_pool p2(2);
    thread_pool p4(4);

#if RAZE_HAS_THREADS
    RTTS_EQUAL(p0.thread_count(), static_cast<std::size_t>(cpu_topology::hardware_concurrency()));
    RTTS_EQUAL(p1.thread_count(), std::size_t(1));
    RTTS_EQUAL(p2.thread_count(), std::size_t(2));
    RTTS_EQUAL(p4.thread_count(), std::size_t(4));
#else
    RTTS_EQUAL(p0.thread_count(), std::size_t(1));
    RTTS_EQUAL(p1.thread_count(), std::size_t(1));
    RTTS_EQUAL(p2.thread_count(), std::size_t(1));
    RTTS_EQUAL(p4.thread_count(), std::size_t(1));
#endif

    auto& d1 = thread_pool::default_pool();
    auto& d2 = thread_pool::default_pool();
    RTTS_EXPECT(&d1 == &d2);

    std::atomic<int> sum{ 0 };
    spin_latch l(4);
    for (int i = 1; i <= 4; ++i) {
        d1.submit([&sum, &l, i]() noexcept {
            sum.fetch_add(i, std::memory_order_relaxed);
            l.count_down();
        });
    }
    while (!l.try_wait()) {
        if (!d1.try_execute_one())
            raze::concurrency::cpu_pause();
    }
    RTTS_EQUAL(sum.load(), 10);
};

RTTS_CASE("raze::concurrency::thread_pool submit_bulk and backpressure") {
    using raze::concurrency::inline_task;
    using raze::concurrency::spin_latch;
    using raze::concurrency::thread_pool;

    thread_pool pool(4);

    // Empty bulk submit is a no-op.
    pool.submit_bulk(static_cast<inline_task*>(nullptr), 0);
    std::vector<inline_task> empty_vec;
    pool.submit_bulk(empty_vec);

    // Pointer + count bulk submit.
    {
        constexpr std::size_t n = 128;
        std::atomic<std::size_t> sum{ 0 };
        spin_latch l(n);
        std::vector<inline_task> tasks;
        tasks.reserve(n);
        for (std::size_t i = 1; i <= n; ++i) {
            tasks.emplace_back([&sum, &l, i]() noexcept {
                sum.fetch_add(i, std::memory_order_relaxed);
                l.count_down();
            });
        }
        pool.submit_bulk(tasks.data(), tasks.size());
        while (!l.try_wait()) {
            if (!pool.try_execute_one())
                raze::concurrency::cpu_pause();
        }
        RTTS_EQUAL(sum.load(), n * (n + 1) / 2);
    }

    // Non-contiguous std::list bulk submit.
    {
        constexpr std::size_t n = 64;
        std::atomic<std::size_t> cnt{ 0 };
        spin_latch l(n);
        std::list<inline_task> tasks;
        for (std::size_t i = 0; i < n; ++i) {
            tasks.emplace_back([&cnt, &l]() noexcept {
                cnt.fetch_add(1, std::memory_order_relaxed);
                l.count_down();
            });
        }
        pool.submit_bulk(tasks);
        while (!l.try_wait()) {
            if (!pool.try_execute_one())
                raze::concurrency::cpu_pause();
        }
        RTTS_EQUAL(cnt.load(), n);
    }

    // Large batch > queue_capacity (4096) exercises backpressure and cooperative helping.
    {
        constexpr std::size_t n = 5000;
        std::atomic<std::size_t> cnt{ 0 };
        spin_latch l(n);
        std::vector<inline_task> tasks;
        tasks.reserve(n);
        for (std::size_t i = 0; i < n; ++i) {
            tasks.emplace_back([&cnt, &l]() noexcept {
                cnt.fetch_add(1, std::memory_order_relaxed);
                l.count_down();
            });
        }
        pool.submit_bulk(tasks);
        while (!l.try_wait()) {
            if (!pool.try_execute_one())
                raze::concurrency::cpu_pause();
        }
        RTTS_EQUAL(cnt.load(), n);
    }

    // try_execute_one() returns false when idle.
#if RAZE_HAS_THREADS
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
#endif
    RTTS_EXPECT(!pool.try_execute_one());
};

namespace {

struct recursive_submit_ctx {
    raze::concurrency::thread_pool* pool;
    std::atomic<int>* leaves;
};

void run_recursive(recursive_submit_ctx* ctx, int depth, raze::concurrency::spin_latch* done) noexcept {
    if (depth == 0) {
        ctx->leaves->fetch_add(1, std::memory_order_relaxed);
        done->count_down();
        return;
    }

    raze::concurrency::spin_latch child(2);
    ctx->pool->submit([ctx, depth, &child]() noexcept {
        run_recursive(ctx, depth - 1, &child);
    });
    ctx->pool->submit([ctx, depth, &child]() noexcept {
        run_recursive(ctx, depth - 1, &child);
    });

    while (!child.try_wait()) {
        if (!ctx->pool->try_execute_one())
            raze::concurrency::cpu_pause();
    }
    done->count_down();
}

} // namespace

RTTS_CASE("raze::concurrency::thread_pool nested submission, parker wakeup, and shutdown drain") {
    using raze::concurrency::blocking_latch;
    using raze::concurrency::spin_latch;
    using raze::concurrency::thread_pool;

    // Nested recursive submission on a small pool (2^8 = 256 leaves) must not deadlock.
    {
        thread_pool pool(2);
        std::atomic<int> leaves{ 0 };
        recursive_submit_ctx ctx{ &pool, &leaves };
        spin_latch root(1);
        pool.submit([&ctx, &root]() noexcept {
            run_recursive(&ctx, 8, &root);
        });
        while (!root.try_wait()) {
            if (!pool.try_execute_one())
                raze::concurrency::cpu_pause();
        }
        RTTS_EQUAL(leaves.load(), 256);
    }

#if RAZE_HAS_THREADS
    // Idle park & wakeup stress targeting thread_parker lost-wakeup races.
    {
        thread_pool pool(4);
        for (int round = 0; round < 200; ++round) {
            blocking_latch l(1);
            pool.submit([&l]() noexcept {
                l.count_down();
            });
            l.wait();
            if ((round & 7) == 0)
                std::this_thread::sleep_for(std::chrono::microseconds(200));
            else
                std::this_thread::yield();
        }
        RTTS_EXPECT(true);
    }
#endif

    // Shutdown drain: submit 500 tasks (with worker-spawned children) and immediately destroy pool.
    {
        std::atomic<int> executed{ 0 };
        {
            thread_pool pool(4);
            for (int i = 0; i < 250; ++i) {
                pool.submit([&pool, &executed]() noexcept {
                    executed.fetch_add(1, std::memory_order_relaxed);
                    pool.submit([&executed]() noexcept {
                        executed.fetch_add(1, std::memory_order_relaxed);
                    });
                });
            }
        }
        RTTS_EQUAL(executed.load(), 500);
    }
};

