#include <tests/rts/rts.h>
#include <raze/concurrency/Thread.h>

#include <atomic>
#include <memory>
#include <utility>

RTTS_CASE("raze::concurrency::cpu_topology queries") {
    using raze::concurrency::cpu_topology;

    const auto hw = cpu_topology::hardware_concurrency();
    RTTS_EXPECT(hw >= 1u);
    RTTS_EQUAL(raze::concurrency::thread::hardware_concurrency(), hw);

    const auto cores = cpu_topology::available_cores();
#if defined(raze_os_windows) && RAZE_HAS_THREADS
    RTTS_EXPECT(!cores.empty());
#endif
    for (auto c : cores)
        RTTS_EXPECT(c >= 0);
};

RTTS_CASE("raze::concurrency::thread lifecycle, move, restart and attributes") {
    using raze::concurrency::cpu_topology;
    using raze::concurrency::thread;
    using raze::concurrency::thread_attributes;
    using raze::concurrency::thread_priority;

    thread t;
    RTTS_EXPECT(!t.joinable());
    t.join(); // safe no-op

    std::atomic<int> out{ 0 };
    t.start(thread_attributes{}, [&out](int a, int b) {
        out.store(a + b, std::memory_order_release);
    }, 19, 23);

#if RAZE_HAS_THREADS
    RTTS_EXPECT(t.joinable());
#endif
    t.join();
    RTTS_EXPECT(!t.joinable());
    t.join(); // second join is safe no-op
    RTTS_EQUAL(out.load(), 42);

    // Move-only argument forwarding.
    std::atomic<int> ptr_val{ 0 };
    auto up = std::make_unique<int>(77);
    t.start(thread_attributes{}, [&ptr_val](std::unique_ptr<int> p) {
        ptr_val.store(*p, std::memory_order_release);
    }, std::move(up));
    t.join();
    RTTS_EQUAL(ptr_val.load(), 77);

    // Move constructor and move assignment (including overwriting joinable thread).
    std::atomic<int> m1{ 0 }, m2{ 0 };
    thread a;
    a.start(thread_attributes{}, [&m1]() { m1.store(1, std::memory_order_release); });
    thread b(std::move(a));
    RTTS_EXPECT(!a.joinable());

    thread c;
    c.start(thread_attributes{}, [&m2]() { m2.store(2, std::memory_order_release); });
    b = std::move(c); // auto-joins previous b
    RTTS_EQUAL(m1.load(), 1);
    b.join();
    RTTS_EQUAL(m2.load(), 2);

    // Re-calling start() on already-joinable thread auto-joins previous thread.
    std::atomic<int> r1{ 0 }, r2{ 0 };
    thread reuse;
    reuse.start(thread_attributes{}, [&r1]() { r1.store(11, std::memory_order_release); });
    reuse.start(thread_attributes{}, [&r2]() { r2.store(22, std::memory_order_release); });
    RTTS_EQUAL(r1.load(), 11);
    reuse.join();
    RTTS_EQUAL(r2.load(), 22);

    // Custom stack_reserve, priority::high, valid affinity, and out-of-range affinity.
    const auto cores = cpu_topology::available_cores();
    thread_attributes custom;
    custom.stack_reserve = 256u * 1024u;
    custom.priority = thread_priority::high;
    custom.core_affinity = cores.empty() ? -1 : cores[0];

    std::atomic<int> attr_ok{ 0 };
    t.start(custom, [&attr_ok]() { attr_ok.store(1, std::memory_order_release); });
    t.join();
    RTTS_EQUAL(attr_ok.load(), 1);

    thread_attributes bad_affinity;
    bad_affinity.core_affinity = 9999;
    attr_ok.store(0);
    t.start(bad_affinity, [&attr_ok]() { attr_ok.store(2, std::memory_order_release); });
    t.join();
    RTTS_EQUAL(attr_ok.load(), 2);
};

