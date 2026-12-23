#include <tests/rts/rts.h>
#include <raze/concurrency/SpinLatch.h>
#include <raze/concurrency/ThreadPool.h>

#include <atomic>
#include <vector>

#if RAZE_HAS_THREADS
#  include <chrono>
#  include <thread>
#endif

RTTS_CASE("raze::concurrency::spin_latch basic and cooperative wait") {
    using raze::concurrency::spin_latch;
    using raze::concurrency::thread_pool;

    spin_latch zero(0);
    RTTS_EXPECT(zero.try_wait());

    spin_latch l1(2);
    RTTS_EXPECT(!l1.try_wait());
    l1.count_down();
    RTTS_EXPECT(!l1.try_wait());
    l1.count_down();
    RTTS_EXPECT(l1.try_wait());

    // Cooperative waiting with thread_pool::try_execute_one.
    constexpr std::size_t num_tasks = 64;
    thread_pool pool(2);
    spin_latch latch(num_tasks);
    std::atomic<std::size_t> done{ 0 };

    for (std::size_t i = 0; i < num_tasks; ++i) {
        pool.submit([&]() noexcept {
            done.fetch_add(1, std::memory_order_relaxed);
            latch.count_down();
        });
    }

    while (!latch.try_wait()) {
        if (!pool.try_execute_one())
            raze::concurrency::cpu_pause();
    }
    RTTS_EQUAL(done.load(), num_tasks);
};

RTTS_CASE("raze::concurrency::blocking_latch basic and multi-waiter") {
    using raze::concurrency::blocking_latch;

    blocking_latch zero(0);
    zero.wait();

    blocking_latch l1(2);
    l1.count_down();
    l1.count_down();
    // Extra count_down after reaching 0 must not underflow.
    l1.count_down();
    l1.wait();
    RTTS_EXPECT(true);

#if RAZE_HAS_THREADS
    constexpr std::size_t producers = 4;
    constexpr std::size_t waiters = 4;
    blocking_latch latch(producers);
    std::atomic<std::size_t> data{ 0 };
    std::atomic<std::size_t> woken{ 0 };

    std::vector<std::thread> wait_threads;
    wait_threads.reserve(waiters);
    for (std::size_t w = 0; w < waiters; ++w) {
        wait_threads.emplace_back([&]() {
            latch.wait();
            if (data.load(std::memory_order_acquire) == producers)
                woken.fetch_add(1, std::memory_order_release);
        });
    }

    std::vector<std::thread> prod_threads;
    prod_threads.reserve(producers);
    for (std::size_t p = 0; p < producers; ++p) {
        prod_threads.emplace_back([&, p]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(1 + (p % 3)));
            data.fetch_add(1, std::memory_order_release);
            latch.count_down();
        });
    }

    for (auto& t : prod_threads) t.join();
    for (auto& t : wait_threads) t.join();

    RTTS_EQUAL(woken.load(), waiters);
#endif
};

