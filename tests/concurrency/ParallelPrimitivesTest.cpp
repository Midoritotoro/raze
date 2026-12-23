#include <tests/rts/rts.h>
#include <raze/concurrency/Concurrency.h>
#include <src/raze/concurrency/ChunkPartitioner.h>
#include <src/raze/concurrency/PaddedSlot.h>
#include <src/raze/concurrency/ParallelExecutor.h>
#include <src/raze/concurrency/RangeAliasing.h>
#include <src/raze/concurrency/SpinBackoff.h>
#include <src/raze/concurrency/ThreadParker.h>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#if RAZE_HAS_THREADS
#  include <thread>
#endif

namespace {

struct slot_tracked {
    int id = 0;
    int* dtors = nullptr;

    explicit slot_tracked(int i, int* d) noexcept : id(i), dtors(d) {}
    slot_tracked(const slot_tracked&) = delete;
    slot_tracked& operator=(const slot_tracked&) = delete;
    slot_tracked(slot_tracked&& o) noexcept : id(o.id), dtors(o.dtors) { o.dtors = nullptr; }
    slot_tracked& operator=(slot_tracked&&) = delete;

    ~slot_tracked() noexcept {
        if (dtors) ++(*dtors);
    }
};

} // namespace

RTTS_CASE("raze::concurrency::calculate_chunk_geometry edge cases") {
    using raze::concurrency::cache_line_size;
    using raze::concurrency::calculate_chunk_geometry;

    auto g0 = calculate_chunk_geometry(0, 4, 64, 4);
    RTTS_EQUAL(g0.chunk_size, std::size_t(0));
    RTTS_EQUAL(g0.num_chunks, std::size_t(0));

    auto g1 = calculate_chunk_geometry(1000, 1, 64, 4);
    RTTS_EQUAL(g1.chunk_size, std::size_t(1000));
    RTTS_EQUAL(g1.num_chunks, std::size_t(1));

    auto g_zero_thr = calculate_chunk_geometry(1000, 0, 64, 4);
    RTTS_EQUAL(g_zero_thr.chunk_size, std::size_t(1000));
    RTTS_EQUAL(g_zero_thr.num_chunks, std::size_t(1));

    auto g_small = calculate_chunk_geometry(64, 8, 64, 4);
    RTTS_EQUAL(g_small.chunk_size, std::size_t(64));
    RTTS_EQUAL(g_small.num_chunks, std::size_t(1));

    // Alignment rounding to 128 bytes for 4-byte elements => multiple of 32 elems.
    auto g_align = calculate_chunk_geometry(10000, 4, 64, 4, 128);
    RTTS_EXPECT(g_align.num_chunks >= 2);
    RTTS_EQUAL(g_align.chunk_size % 32, std::size_t(0));
    RTTS_EXPECT(g_align.chunk_size * g_align.num_chunks >= 10000);

    // elem_size == 0 and elem_size > cache_line_size.
    auto g_ez = calculate_chunk_geometry(5000, 4, 64, 0);
    RTTS_EXPECT(g_ez.num_chunks >= 1);
    auto g_big = calculate_chunk_geometry(5000, 4, 64, 256);
    RTTS_EXPECT(g_big.num_chunks >= 1);

    // Near-SIZE_MAX threads must not overflow target_chunks.
    auto g_ovf = calculate_chunk_geometry(5000, (std::numeric_limits<std::size_t>::max)(), 64, 4);
    RTTS_EXPECT(g_ovf.num_chunks >= 1);
    RTTS_EXPECT(g_ovf.chunk_size >= 64);
    RTTS_EXPECT(g_ovf.chunk_size >= cache_line_size / 4);
};

RTTS_CASE("raze::concurrency RangeAliasing and padded_slot") {
    using raze::concurrency::cache_line_size;
    using raze::concurrency::classify_memory_overlap;
    using raze::concurrency::has_proxy_reference_iter_v;
    using raze::concurrency::is_contiguous_non_bool_iter_v;
    using raze::concurrency::memory_overlap;
    using raze::concurrency::padded_slot;

    static_assert(has_proxy_reference_iter_v<std::vector<bool>::iterator>);
    static_assert(!has_proxy_reference_iter_v<int*>);
    static_assert(!is_contiguous_non_bool_iter_v<std::vector<bool>::iterator>);
    static_assert(!is_contiguous_non_bool_iter_v<bool*>);
    static_assert(is_contiguous_non_bool_iter_v<int*>);

    std::vector<int> buf(64, 0);
    RTTS_EXPECT(classify_memory_overlap(buf.data(), buf.data() + 1, 0) == memory_overlap::disjoint);
    RTTS_EXPECT(classify_memory_overlap(buf.data(), buf.data() + 16, 16) == memory_overlap::disjoint);
    RTTS_EXPECT(classify_memory_overlap(buf.data(), buf.data(), 16) == memory_overlap::same_element_wise);
    RTTS_EXPECT(classify_memory_overlap(buf.data(), buf.data() + 4, 16) == memory_overlap::partial_backward);
    RTTS_EXPECT(classify_memory_overlap(buf.data() + 4, buf.data(), 16) == memory_overlap::partial_forward);

    // Mixed element sizes with same base address.
    auto* as_u8 = reinterpret_cast<const std::uint8_t*>(buf.data());
    auto* as_u32 = reinterpret_cast<const std::uint32_t*>(buf.data());
    RTTS_EXPECT(classify_memory_overlap(as_u8, as_u32, 8) == memory_overlap::partial_backward);
    RTTS_EXPECT(classify_memory_overlap(as_u32, as_u8, 8) == memory_overlap::partial_forward);

    static_assert(alignof(padded_slot<int>) >= cache_line_size);
    int dtors = 0;
    {
        padded_slot<slot_tracked> slot;
        RTTS_EXPECT(!slot.has_value());
        slot.emplace(1, &dtors);
        RTTS_EXPECT(slot.has_value());
        RTTS_EQUAL(slot.value().id, 1);
        RTTS_EQUAL(dtors, 0);
        // Re-emplace destroys old value first.
        slot.emplace(2, &dtors);
        RTTS_EQUAL(dtors, 1);
        RTTS_EQUAL(slot.value().id, 2);
    }
    RTTS_EQUAL(dtors, 2);
};

RTTS_CASE("raze::concurrency parallel_desc and parallel_executor") {
    using raze::concurrency::parallel_desc;
    using raze::concurrency::parallel_executor;
    using raze::concurrency::thread_pool;

    // parallel_desc packing & clamping.
    constexpr auto d = parallel_desc::make(4, 512, 8, 64);
    static_assert(d.requested_threads() == 4);
    static_assert(d.effective_grain() == 512);
    static_assert(d.elem_size() == 8);
    static_assert(d.align_bytes() == 64);

    constexpr auto d_zero = parallel_desc::make(0, 0, 4, 1);
    static_assert(d_zero.effective_grain() == 2048);

    constexpr auto d_clamp = parallel_desc::make(
        static_cast<std::size_t>(0x1FFFFFFFFull), 100, 0x20000u, 0x30000u);
    static_assert(d_clamp.requested_threads() == 0xFFFFFFFFull);
    static_assert(d_clamp.elem_size() == 0xFFFFu);
    static_assert(d_clamp.align_bytes() == 0xFFFFu);

    thread_pool pool(4);
    constexpr std::size_t n = 4096;
    std::vector<int> data(n, 0);

    // parallel_map returns false for small/1-thread, true for empty.
    RTTS_EXPECT(parallel_executor::parallel_map(&pool, 0, 4, 64, 4, 64, [](std::size_t, std::size_t) {}));
    RTTS_EXPECT(!parallel_executor::parallel_map(&pool, 32, 4, 64, 4, 64, [](std::size_t, std::size_t) {}));
    RTTS_EXPECT(!parallel_executor::parallel_map(&pool, n, 1, 64, 4, 64, [](std::size_t, std::size_t) {}));

#if RAZE_HAS_THREADS
    RTTS_EXPECT(parallel_executor::parallel_map(&pool, n, 4, 64, 4, 64, [&](std::size_t off, std::size_t cnt) {
        for (std::size_t i = off; i < off + cnt; ++i)
            data[i] = static_cast<int>(i + 1);
    }));
#else
    RTTS_EXPECT(!parallel_executor::parallel_map(&pool, n, 4, 64, 4, 64, [&](std::size_t off, std::size_t cnt) {
        for (std::size_t i = off; i < off + cnt; ++i)
            data[i] = static_cast<int>(i + 1);
    }));
    for (std::size_t i = 0; i < n; ++i)
        data[i] = static_cast<int>(i + 1);
#endif

    long long expected = static_cast<long long>(n) * static_cast<long long>(n + 1) / 2;

    // parallel_map_run with custom pool and default pool.
    parallel_executor::parallel_map_run<4, 64, 4, 64>(&pool, n, [&](std::size_t off, std::size_t cnt) {
        for (std::size_t i = off; i < off + cnt; ++i)
            data[i] *= 2;
    });
    parallel_executor::parallel_map_run<0, 64, 4, 64>(nullptr, n, [&](std::size_t off, std::size_t cnt) {
        for (std::size_t i = off; i < off + cnt; ++i)
            data[i] /= 2;
    });

    // parallel_reduce with stateless op.
    long long init_s = 0;
#if RAZE_HAS_THREADS
    RTTS_EXPECT(parallel_executor::parallel_reduce(
        &pool, n, 4, 64, 4, 64,
        [&](std::size_t off, std::size_t cnt) -> long long {
            long long s = 0;
            for (std::size_t i = off; i < off + cnt; ++i) s += data[i];
            return s;
        },
        init_s, std::plus<long long>{}));
    RTTS_EQUAL(init_s, expected);
#else
    RTTS_EXPECT(!parallel_executor::parallel_reduce(
        &pool, n, 4, 64, 4, 64,
        [&](std::size_t off, std::size_t cnt) -> long long {
            long long s = 0;
            for (std::size_t i = off; i < off + cnt; ++i) s += data[i];
            return s;
        },
        init_s, std::plus<long long>{}));
#endif

    // parallel_reduce_run with stateful combine op.
    int bias = 0;
    long long init_st = 0;
    parallel_executor::parallel_reduce_run<long long, 4, 64, 4, 64>(
        &pool, n,
        [&](std::size_t off, std::size_t cnt) -> long long {
            long long s = 0;
            for (std::size_t i = off; i < off + cnt; ++i) s += data[i];
            return s;
        },
        init_st,
        [&bias](long long a, long long b) { return a + b + bias; });
    RTTS_EQUAL(init_st, expected);

    // parallel_reduce_if_large with non-trivially-copyable T (std::string).
    std::string acc;
    const bool ran_str = parallel_executor::parallel_reduce_if_large<std::string, 4, 64, 4, 64>(
        &pool, n,
        [&](std::size_t off, std::size_t cnt) -> std::string {
            return std::to_string(cnt) + ";";
        },
        acc,
        [](std::string a, std::string b) { return a + b; });
    RTTS_EXPECT(ran_str);
    RTTS_EXPECT(!acc.empty());

#if RAZE_HAS_THREADS
    // > 32 workers exercises __slot_buffer heap fallback path.
    thread_pool big_pool(36);
    long long big_sum = 0;
    constexpr std::size_t big_n = 36 * 64 * 2;
    parallel_executor::parallel_reduce_run<long long, 36, 64, 4, 64>(
        &big_pool, big_n,
        [](std::size_t, std::size_t cnt) -> long long {
            return static_cast<long long>(cnt);
        },
        big_sum, std::plus<long long>{});
    RTTS_EQUAL(big_sum, static_cast<long long>(big_n));
#endif
};

RTTS_CASE("raze::concurrency spin_backoff and thread_parker") {
    raze::concurrency::__detail::spin_backoff backoff;
    for (int i = 0; i < 70; ++i) backoff.pause_or_yield();
    backoff.reset();
    for (int i = 0; i < 130; ++i) backoff.wait_step();
    backoff.reset();

    raze::concurrency::__detail::thread_parker parker;
    const auto t0 = parker.prepare_wait();
    parker.cancel_wait();
    parker.notify_one();
    parker.notify_all();
    parker.notify_all_unconditional();
    (void)t0;
    RTTS_EXPECT(true);

#if RAZE_HAS_THREADS
    // Concurrent commit_wait + notify_one / notify_all / notify_all_unconditional.
    for (int mode = 0; mode < 3; ++mode) {
        std::atomic<bool> ready{ false };
        std::atomic<bool> woke{ false };
        std::thread waiter([&]() {
            const auto ticket = parker.prepare_wait();
            if (ready.load(std::memory_order_seq_cst)) {
                parker.cancel_wait();
            }
            else {
                parker.commit_wait(ticket);
            }
            woke.store(true, std::memory_order_release);
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
        ready.store(true, std::memory_order_seq_cst);
        if (mode == 0) parker.notify_one();
        else if (mode == 1) parker.notify_all();
        else parker.notify_all_unconditional();
        waiter.join();
        RTTS_EXPECT(woke.load());
    }
#endif
};
