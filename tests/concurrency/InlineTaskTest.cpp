#include <tests/rts/rts.h>
#include <raze/concurrency/InlineTask.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

struct lifecycle_stats {
    int ctors = 0;
    int moves = 0;
    int dtors = 0;
    int runs  = 0;
};

struct tracked_payload {
    lifecycle_stats* stats = nullptr;
    int value = 0;
    bool moved_from = false;

    explicit tracked_payload(lifecycle_stats* s, int v) noexcept
        : stats(s), value(v)
    {
        if (stats) ++stats->ctors;
    }

    tracked_payload(tracked_payload&& other) noexcept
        : stats(other.stats), value(other.value), moved_from(false)
    {
        other.moved_from = true;
        if (stats) ++stats->moves;
    }

    tracked_payload(const tracked_payload&) = delete;
    tracked_payload& operator=(const tracked_payload&) = delete;
    tracked_payload& operator=(tracked_payload&&) = delete;

    ~tracked_payload() noexcept {
        if (stats) ++stats->dtors;
    }

    void operator()() noexcept {
        if (stats && !moved_from) {
            ++stats->runs;
            stats->ctors += 0;
        }
    }
};

struct alignas(16) aligned16_payload {
    std::uint64_t a = 0;
    std::uint64_t b = 0;
    std::uint64_t* out = nullptr;

    void operator()() const noexcept {
        if (out) *out = a ^ b;
    }
};

struct max_sbo_payload {
    std::array<std::byte, 48> pad{};
    int* out = nullptr;

    void operator()() const noexcept {
        if (out) *out = static_cast<int>(pad[0]) + static_cast<int>(pad[47]);
    }
};

} // namespace

RTTS_CASE("raze::concurrency::inline_task layout and empty state") {
    using raze::concurrency::cache_line_size;
    using raze::concurrency::inline_task;

    static_assert(sizeof(inline_task) == cache_line_size);
    static_assert(alignof(inline_task) == cache_line_size);
    static_assert(sizeof(max_sbo_payload) == 56);
    static_assert(alignof(aligned16_payload) == 16);

    inline_task empty;
    RTTS_EXPECT(!static_cast<bool>(empty));
    empty();
    empty.reset();
    RTTS_EXPECT(!static_cast<bool>(empty));

    inline_task moved_empty(std::move(empty));
    RTTS_EXPECT(!static_cast<bool>(moved_empty));
    RTTS_EXPECT(!static_cast<bool>(empty));
};

RTTS_CASE("raze::concurrency::inline_task trivial, aligned16, and max SBO payloads") {
    using raze::concurrency::inline_task;

    int x = 0;
    inline_task t1([&x]() noexcept { x = 42; });
    RTTS_EXPECT(static_cast<bool>(t1));
    t1();
    RTTS_EQUAL(x, 42);
    RTTS_EXPECT(!static_cast<bool>(t1));
    t1();
    RTTS_EQUAL(x, 42);

    std::uint64_t aligned_out = 0;
    inline_task t2(aligned16_payload{ 0x123456789ABCDEF0ull, 0x0F0F0F0F0F0F0F0Full, &aligned_out });
    inline_task t2_moved(std::move(t2));
    RTTS_EXPECT(!static_cast<bool>(t2));
    RTTS_EXPECT(static_cast<bool>(t2_moved));
    t2_moved();
    RTTS_EQUAL(aligned_out, (0x123456789ABCDEF0ull ^ 0x0F0F0F0F0F0F0F0Full));

    int sbo_out = 0;
    max_sbo_payload p{};
    p.pad[0] = std::byte{ 17 };
    p.pad[47] = std::byte{ 25 };
    p.out = &sbo_out;
    inline_task t3(p);
    t3();
    RTTS_EQUAL(sbo_out, 42);
};

RTTS_CASE("raze::concurrency::inline_task non-trivial lifecycle and moves") {
    using raze::concurrency::inline_task;

    // Execute destroys payload once.
    {
        lifecycle_stats s{};
        inline_task t(tracked_payload(&s, 1));
        RTTS_EQUAL(s.ctors, 1);
        RTTS_EQUAL(s.moves, 1);
        RTTS_EQUAL(s.dtors, 1); // temporary destroyed

        t();
        RTTS_EQUAL(s.runs, 1);
        RTTS_EQUAL(s.dtors, 2); // stored payload destroyed after execute
        RTTS_EXPECT(!static_cast<bool>(t));
    }

    // reset() destroys without running.
    {
        lifecycle_stats s{};
        inline_task t(tracked_payload(&s, 2));
        t.reset();
        RTTS_EQUAL(s.runs, 0);
        RTTS_EQUAL(s.dtors, 2);
        RTTS_EXPECT(!static_cast<bool>(t));
        t.reset();
        RTTS_EQUAL(s.dtors, 2);
    }

    // Destructor destroys unexecuted payload.
    {
        lifecycle_stats s{};
        {
            inline_task t(tracked_payload(&s, 3));
        }
        RTTS_EQUAL(s.runs, 0);
        RTTS_EQUAL(s.dtors, 2);
    }

    // Move constructor and move assignment (including overwriting non-empty target).
    {
        lifecycle_stats s1{};
        lifecycle_stats s2{};
        inline_task a(tracked_payload(&s1, 10));
        inline_task b(std::move(a));
        RTTS_EXPECT(!static_cast<bool>(a));
        RTTS_EXPECT(static_cast<bool>(b));
        RTTS_EQUAL(s1.runs, 0);

        inline_task c(tracked_payload(&s2, 20));
        c = std::move(b);
        RTTS_EXPECT(!static_cast<bool>(b));
        RTTS_EXPECT(static_cast<bool>(c));
        // Old payload s2 in c must have been destroyed without running.
        RTTS_EQUAL(s2.runs, 0);
        RTTS_EQUAL(s2.dtors, 2);

        // Self-move assignment must remain valid and safe.
        auto* c_ptr = &c;
        c = std::move(*c_ptr);
        RTTS_EXPECT(static_cast<bool>(c));

        c();
        RTTS_EQUAL(s1.runs, 1);
        RTTS_EQUAL(s1.ctors + s1.moves, s1.dtors);
    }

    // Move-assign empty into non-empty destroys target.
    {
        lifecycle_stats s{};
        inline_task a(tracked_payload(&s, 30));
        inline_task empty;
        a = std::move(empty);
        RTTS_EXPECT(!static_cast<bool>(a));
        RTTS_EQUAL(s.runs, 0);
        RTTS_EQUAL(s.ctors + s.moves, s.dtors);
    }
};

