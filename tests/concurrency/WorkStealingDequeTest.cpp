#include <tests/rts/rts.h>
#include <raze/concurrency/WorkStealingDeque.h>
#include <raze/concurrency/InlineTask.h>

#include <atomic>
#include <cstddef>
#include <list>
#include <vector>

#if RAZE_HAS_THREADS
#  include <thread>
#endif

namespace {

struct dtor_counter_task {
    int* counter = nullptr;
    bool armed = false;

    explicit dtor_counter_task(int* c) noexcept : counter(c), armed(true) {}
    dtor_counter_task(dtor_counter_task&& o) noexcept : counter(o.counter), armed(o.armed) { o.armed = false; }
    dtor_counter_task(const dtor_counter_task&) = delete;
    dtor_counter_task& operator=(const dtor_counter_task&) = delete;
    dtor_counter_task& operator=(dtor_counter_task&&) = delete;

    ~dtor_counter_task() noexcept {
        if (armed && counter) ++(*counter);
    }

    void operator()() noexcept {
        armed = false;
    }
};

} // namespace

RTTS_CASE("raze::concurrency::work_stealing_deque LIFO pop, FIFO steal, capacity and wrap-around") {
    using raze::concurrency::steal_status;
    using raze::concurrency::work_stealing_deque;

    constexpr std::size_t Cap = 8;
    work_stealing_deque<int, Cap> dq;

    int out = -1;
    RTTS_EXPECT(!dq.pop(out));
    RTTS_EXPECT(dq.try_steal(out) == steal_status::empty);
    RTTS_EXPECT(!dq.steal(out));

    // Push 1..Cap.
    for (std::size_t i = 0; i < Cap; ++i)
        RTTS_EXPECT(dq.push(static_cast<int>(i + 1)));

    int overflow = 999;
    RTTS_EXPECT(!dq.push(std::move(overflow)));

    // Owner pops LIFO: 8, 7.
    RTTS_EXPECT(dq.pop(out));
    RTTS_EQUAL(out, 8);
    RTTS_EXPECT(dq.pop(out));
    RTTS_EQUAL(out, 7);

    // Thief steals FIFO: 1, 2.
    RTTS_EXPECT(dq.try_steal(out) == steal_status::success);
    RTTS_EQUAL(out, 1);
    RTTS_EXPECT(dq.steal(out));
    RTTS_EQUAL(out, 2);

    // Remaining: 3, 4, 5, 6.
    RTTS_EXPECT(dq.pop(out));
    RTTS_EQUAL(out, 6);
    RTTS_EXPECT(dq.steal(out));
    RTTS_EQUAL(out, 3);
    RTTS_EXPECT(dq.pop(out));
    RTTS_EQUAL(out, 5);
    RTTS_EXPECT(dq.try_steal(out) == steal_status::success);
    RTTS_EQUAL(out, 4);
    RTTS_EXPECT(!dq.pop(out));
    RTTS_EXPECT(dq.try_steal(out) == steal_status::empty);

    // Wrap-around > 8 * Cap cycles.
    for (std::size_t cycle = 0; cycle < Cap * 12; ++cycle) {
        RTTS_EXPECT(dq.push(static_cast<int>(cycle)));
        RTTS_EXPECT(dq.push(static_cast<int>(cycle + 10000)));
        int s = -1;
        RTTS_EXPECT(dq.steal(s));
        RTTS_EQUAL(s, static_cast<int>(cycle));
        int p = -1;
        RTTS_EXPECT(dq.pop(p));
        RTTS_EQUAL(p, static_cast<int>(cycle + 10000));
    }
    RTTS_EXPECT(!dq.pop(out));
};

RTTS_CASE("raze::concurrency::work_stealing_deque push_bulk edge cases and destructor cleanup") {
    using raze::concurrency::inline_task;
    using raze::concurrency::work_stealing_deque;

    constexpr std::size_t Cap = 8;
    work_stealing_deque<int, Cap> dq;

    // count == 0 is a no-op returning true.
    RTTS_EXPECT(dq.push_bulk(static_cast<int*>(nullptr), 0));

    // count > Capacity rejected.
    std::vector<int> too_big(Cap + 1, 5);
    RTTS_EXPECT(!dq.push_bulk(too_big.data(), too_big.size()));

    // Exact capacity push via pointer+count.
    std::vector<int> exact{ 10, 20, 30, 40, 50, 60, 70, 80 };
    RTTS_EXPECT(dq.push_bulk(exact.data(), exact.size()));

    // Steal 3 (10,20,30) leaving 5 items.
    int v = 0;
    for (int exp : { 10, 20, 30 }) {
        RTTS_EXPECT(dq.steal(v));
        RTTS_EQUAL(v, exp);
    }

    // Non-contiguous list of size 4 exceeds remaining space (3) -> must fail without altering deque.
    std::list<int> over{ 100, 101, 102, 103 };
    RTTS_EXPECT(!dq.push_bulk(over));

    // Non-contiguous list of size 3 fits exactly.
    std::list<int> fit{ 90, 91, 92 };
    RTTS_EXPECT(dq.push_bulk(fit));

    // Pop remaining LIFO: 92, 91, 90, 80, 70, 60, 50, 40.
    for (int exp : { 92, 91, 90, 80, 70, 60, 50, 40 }) {
        RTTS_EXPECT(dq.pop(v));
        RTTS_EQUAL(v, exp);
    }
    RTTS_EXPECT(!dq.pop(v));

    // Destructor must clean up unpopped inline_tasks.
    int destroyed = 0;
    {
        work_stealing_deque<inline_task, 8> tq;
        RTTS_EXPECT(tq.push(inline_task(dtor_counter_task(&destroyed))));
        RTTS_EXPECT(tq.push(inline_task(dtor_counter_task(&destroyed))));
        RTTS_EXPECT(tq.push(inline_task(dtor_counter_task(&destroyed))));
    }
    RTTS_EQUAL(destroyed, 3);
};

#if RAZE_HAS_THREADS
RTTS_CASE("raze::concurrency::work_stealing_deque multi-thief concurrent stress") {
    constexpr std::size_t total = 50000;
    constexpr std::size_t thieves = 4;

    raze::concurrency::work_stealing_deque<std::size_t, 1024> dq;
    std::vector<std::atomic<int>> seen(total);
    for (auto& s : seen) s.store(0, std::memory_order_relaxed);

    std::atomic<bool> owner_done{ false };
    std::atomic<std::size_t> popped_count{ 0 };
    std::atomic<std::size_t> stolen_count{ 0 };
    std::atomic<std::size_t> contended_count{ 0 };

    std::vector<std::thread> thief_threads;
    thief_threads.reserve(thieves);
    for (std::size_t t = 0; t < thieves; ++t) {
        thief_threads.emplace_back([&]() {
            std::size_t val = 0;
            std::size_t local_stolen = 0;
            std::size_t local_contended = 0;
            for (;;) {
                const auto st = dq.try_steal(val);
                if (st == raze::concurrency::steal_status::success) {
                    seen[val].fetch_add(1, std::memory_order_relaxed);
                    ++local_stolen;
                }
                else if (st == raze::concurrency::steal_status::contended) {
                    ++local_contended;
                    raze::concurrency::cpu_pause();
                }
                else {
                    if (owner_done.load(std::memory_order_acquire))
                        break;
                    raze::concurrency::cpu_pause();
                }
            }
            stolen_count.fetch_add(local_stolen, std::memory_order_relaxed);
            contended_count.fetch_add(local_contended, std::memory_order_relaxed);
        });
    }

    // Owner pushes and pops interspersed.
    std::size_t local_popped = 0;
    std::size_t tmp = 0;
    for (std::size_t i = 0; i < total; ++i) {
        while (!dq.push(std::size_t(i))) {
            if (dq.pop(tmp)) {
                seen[tmp].fetch_add(1, std::memory_order_relaxed);
                ++local_popped;
            }
            else {
                raze::concurrency::cpu_pause();
            }
        }
        if ((i & 3u) == 3u && dq.pop(tmp)) {
            seen[tmp].fetch_add(1, std::memory_order_relaxed);
            ++local_popped;
        }
    }
    while (dq.pop(tmp)) {
        seen[tmp].fetch_add(1, std::memory_order_relaxed);
        ++local_popped;
    }
    popped_count.store(local_popped, std::memory_order_relaxed);
    owner_done.store(true, std::memory_order_release);

    for (auto& th : thief_threads) th.join();

    // Verify no leftover items.
    RTTS_EXPECT(!dq.pop(tmp));
    RTTS_EQUAL(popped_count.load() + stolen_count.load(), total);

    std::size_t bad = 0;
    for (std::size_t i = 0; i < total; ++i) {
        if (seen[i].load(std::memory_order_relaxed) != 1)
            ++bad;
    }
    RTTS_EQUAL(bad, std::size_t(0));
};
#endif
