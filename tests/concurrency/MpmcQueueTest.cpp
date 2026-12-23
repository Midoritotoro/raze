#include <tests/rts/rts.h>
#include <raze/concurrency/MpmcQueue.h>
#include <raze/concurrency/InlineTask.h>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#if RAZE_HAS_THREADS
#  include <thread>
#endif

namespace {

template <std::size_t Cap>
void test_mpmc_single_thread() {
    raze::concurrency::mpmc_queue<int, Cap> q;
    int out = -1;
    RTTS_EXPECT(!q.pop(out));

    // Fill to capacity and verify full emplace returns false.
    for (std::size_t i = 0; i < Cap; ++i)
        RTTS_EXPECT(q.emplace(static_cast<int>(i + 1)));

    int extra = 999;
    RTTS_EXPECT(!q.emplace(extra));
    RTTS_EQUAL(extra, 999);

    // Pop in FIFO order.
    for (std::size_t i = 0; i < Cap; ++i) {
        out = -1;
        RTTS_EXPECT(q.pop(out));
        RTTS_EQUAL(out, static_cast<int>(i + 1));
    }
    RTTS_EXPECT(!q.pop(out));

    // Repeated wrap-around (> 10x capacity).
    int expected = 0;
    int next_val = 0;
    for (std::size_t round = 0; round < Cap * 12; ++round) {
        RTTS_EXPECT(q.emplace(next_val++));
        if (round % 3 == 1) {
            RTTS_EXPECT(q.emplace(next_val++));
            RTTS_EXPECT(q.pop(out));
            RTTS_EQUAL(out, expected++);
        }
        RTTS_EXPECT(q.pop(out));
        RTTS_EQUAL(out, expected++);
    }
    RTTS_EXPECT(!q.pop(out));
}

} // namespace

RTTS_CASE("raze::concurrency::mpmc_queue single-threaded capacities and wrap-around") {
    test_mpmc_single_thread<2>();
    test_mpmc_single_thread<4>();
    test_mpmc_single_thread<64>();
    test_mpmc_single_thread<4096>();
};

RTTS_CASE("raze::concurrency::mpmc_queue move-only elements") {
    raze::concurrency::mpmc_queue<std::unique_ptr<int>, 4> q;

    auto p1 = std::make_unique<int>(10);
    auto p2 = std::make_unique<int>(20);
    auto p3 = std::make_unique<int>(30);
    auto p4 = std::make_unique<int>(40);
    auto p5 = std::make_unique<int>(50);

    RTTS_EXPECT(q.emplace(std::move(p1)));
    RTTS_EXPECT(q.emplace(std::move(p2)));
    RTTS_EXPECT(q.emplace(std::move(p3)));
    RTTS_EXPECT(q.emplace(std::move(p4)));
    // Full queue must NOT consume p5.
    RTTS_EXPECT(!q.emplace(std::move(p5)));
    RTTS_EXPECT(p5 != nullptr && *p5 == 50);

    std::unique_ptr<int> out;
    for (int exp : { 10, 20, 30, 40 }) {
        RTTS_EXPECT(q.pop(out));
        RTTS_EXPECT(out != nullptr && *out == exp);
    }
    RTTS_EXPECT(!q.pop(out));

    // inline_task compatibility.
    raze::concurrency::mpmc_queue<raze::concurrency::inline_task, 8> tq;
    int ran = 0;
    RTTS_EXPECT(tq.emplace(raze::concurrency::inline_task([&ran]() noexcept { ran += 7; })));
    raze::concurrency::inline_task task;
    RTTS_EXPECT(tq.pop(task));
    task();
    RTTS_EQUAL(ran, 7);
};

#if RAZE_HAS_THREADS
RTTS_CASE("raze::concurrency::mpmc_queue multi-producer multi-consumer stress") {
    constexpr std::size_t producers = 4;
    constexpr std::size_t consumers = 4;
    constexpr std::size_t per_producer = 25000;
    constexpr std::size_t total = producers * per_producer;

    raze::concurrency::mpmc_queue<std::size_t, 256> q;
    std::vector<std::atomic<int>> seen(total);
    for (auto& s : seen) s.store(0, std::memory_order_relaxed);

    std::atomic<std::size_t> produced_sum{ 0 };
    std::atomic<std::size_t> consumed_sum{ 0 };
    std::atomic<std::size_t> consumed_cnt{ 0 };

    std::vector<std::thread> prod_threads;
    std::vector<std::thread> cons_threads;
    prod_threads.reserve(producers);
    cons_threads.reserve(consumers);

    for (std::size_t p = 0; p < producers; ++p) {
        prod_threads.emplace_back([&, p]() {
            const std::size_t base = p * per_producer;
            std::size_t local_sum = 0;
            for (std::size_t i = 0; i < per_producer; ++i) {
                const std::size_t id = base + i;
                while (!q.emplace(id))
                    std::this_thread::yield();
                local_sum += id;
            }
            produced_sum.fetch_add(local_sum, std::memory_order_relaxed);
        });
    }

    for (std::size_t c = 0; c < consumers; ++c) {
        cons_threads.emplace_back([&]() {
            std::size_t local_sum = 0;
            std::size_t local_cnt = 0;
            std::size_t val = 0;
            while (consumed_cnt.load(std::memory_order_relaxed) < total) {
                if (q.pop(val)) {
                    seen[val].fetch_add(1, std::memory_order_relaxed);
                    local_sum += val;
                    ++local_cnt;
                    consumed_cnt.fetch_add(1, std::memory_order_relaxed);
                }
                else {
                    raze::concurrency::cpu_pause();
                }
            }
            consumed_sum.fetch_add(local_sum, std::memory_order_relaxed);
        });
    }

    for (auto& t : prod_threads) t.join();
    for (auto& t : cons_threads) t.join();

    RTTS_EQUAL(consumed_cnt.load(), total);
    RTTS_EQUAL(consumed_sum.load(), produced_sum.load());

    std::size_t bad = 0;
    for (std::size_t i = 0; i < total; ++i) {
        if (seen[i].load(std::memory_order_relaxed) != 1)
            ++bad;
    }
    RTTS_EQUAL(bad, std::size_t(0));
};
#endif

