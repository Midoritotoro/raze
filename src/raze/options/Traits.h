#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_TRAITS_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_TRAITS_H_
#include <src/raze/options/Callable.h>
#include <src/raze/algorithm/StrategyBuilder.h>
#include <src/raze/utility/Assert.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/memory/AlignedOption.h>
#include <cstdint>
#include <iterator>
#include <memory>
#include <ranges>
#include <utility>

namespace raze::concurrency {
class thread_pool;
}

__RAZE_OPTIONS_NAMESPACE_BEGIN

#if defined(RAZE_TARGET_NAMESPACE)
// Core traits & unrolling
using ::raze::options::traits_t;
using ::raze::options::unwrap_traits;
using ::raze::options::unwrap_traits_t;
using ::raze::options::no_traits;
using ::raze::options::index;
using ::raze::options::unroll_key_t;
using ::raze::options::unroll_key;
using ::raze::options::unroll;
using ::raze::options::get_unrolling;
using ::raze::options::rebind_unroll_t;

// Alignment
using ::raze::options::valid_alignment;
using ::raze::options::alignment_pack;
using ::raze::options::is_alignment_pack;
using ::raze::options::is_alignment_pack_v;
using ::raze::options::aligned_key_t;
using ::raze::options::aligned_key;
using ::raze::options::unaligned;
using ::raze::options::aligned;
using ::raze::options::alignment_pack_of;
using ::raze::options::get_alignment;
using ::raze::options::alignment_of;
using ::raze::options::drop_alignment;
using ::raze::options::rebind_alignment;
using ::raze::options::select_alignment;

// Execution strategy & dispatch modes
using ::raze::options::strategy_key_t;
using ::raze::options::strategy_key;
using ::raze::options::strategy;
using ::raze::options::get_strategy;
using ::raze::options::max_width_key_t;
using ::raze::options::max_width_key;
using ::raze::options::max_width;
using ::raze::options::get_max_width;
using ::raze::options::has_max_width;
using ::raze::options::fscalar_mode;
using ::raze::options::fscalar;
using ::raze::options::is_fscalar;
using ::raze::options::fautovec_mode;
using ::raze::options::fautovec;
using ::raze::options::is_fautovec;
using ::raze::options::fstatic_mode;
using ::raze::options::fstatic;
using ::raze::options::is_fstatic;

// Parallel execution
using ::raze::options::par_mode;
using ::raze::options::par;
using ::raze::options::is_par;
using ::raze::options::drop_par;
using ::raze::options::grain_size_key_t;
using ::raze::options::grain_size_key;
using ::raze::options::grain_size;
using ::raze::options::has_static_grain_size;
using ::raze::options::get_grain_size;
using ::raze::options::threads_key_t;
using ::raze::options::threads_key;
using ::raze::options::threads;
using ::raze::options::has_static_threads;
using ::raze::options::is_static_single_thread;
using ::raze::options::get_threads;
using ::raze::options::pool_key_t;
using ::raze::options::pool_key;
using ::raze::options::pool;
using ::raze::options::get_pool;

// Codegen, aliasing, prefetch & algorithmic tuning
using ::raze::options::strict_types_mode;
using ::raze::options::strict_types;
using ::raze::options::is_strict_types;
using ::raze::options::compact_mode;
using ::raze::options::compact;
using ::raze::options::is_compact;
using ::raze::options::small_mode;
using ::raze::options::small;
using ::raze::options::small_range;
using ::raze::options::is_small;
using ::raze::options::no_native_mode;
using ::raze::options::no_native;
using ::raze::options::is_no_native;
using ::raze::options::restrict_mode;
using ::raze::options::restrict;
using ::raze::options::is_restrict;
using ::raze::options::prefetch_key_t;
using ::raze::options::prefetch_key;
using ::raze::options::default_prefetch_distance;
using ::raze::options::prefetch;
using ::raze::options::get_prefetch_distance;
using ::raze::options::is_prefetch;
using ::raze::options::mid_anchor_mode;
using ::raze::options::mid_anchor;
using ::raze::options::is_mid_anchor;
using ::raze::options::dense_mode;
using ::raze::options::dense;
using ::raze::options::is_dense;
using ::raze::options::sparse_mode;
using ::raze::options::sparse;
using ::raze::options::is_sparse;
using ::raze::options::associative_mode;
using ::raze::options::associative;
using ::raze::options::is_associative;
using ::raze::options::strict_mode;
using ::raze::options::strict;
using ::raze::options::is_strict;
#else
template <class Settings>
struct traits_t : Settings {
    constexpr traits_t() noexcept
        requires (std::default_initializable<Settings>)
        = default;

    template <concepts::option ... Options>
        requires (sizeof...(Options) > 0)
    constexpr explicit traits_t(Options && ... opts) noexcept:
        Settings(std::forward<Options>(opts)...) 
    {}

    template <class ... Options>
    constexpr traits_t(const settings<Options...>& opts) noexcept:
        Settings(opts)
    {}
};

template <concepts::option ... Options>
traits_t(Options&& ... opts) -> traits_t<settings<std::decay_t<Options>...>>;

template <class ... Options>
traits_t(const settings<Options...>& opts) -> traits_t<settings<Options...>>;

template <class Traits>
struct unwrap_traits {
    using type = Traits;
};

template <class Traits>
    requires requires { typename Traits::traits_type; }
struct unwrap_traits<Traits> {
    using type = typename Traits::traits_type;
};

template <class Traits>
using unwrap_traits_t = typename unwrap_traits<std::remove_cvref_t<Traits>>::type;

struct unroll_key_t: as_keyword<unroll_key_t> {
    template <class Value> 
    constexpr auto operator=(const Value&) const noexcept {
        return option<unroll_key_t, Value>{};
    }
};
  
constexpr inline unroll_key_t unroll_key;

template <sizetype N>
constexpr inline auto index = std::integral_constant<sizetype, N>{};

/**
 * @ingroup raze_options
 * @brief Option hint that sets the loop unrolling factor (or RISC-V RVV LMUL scaling) for manual SIMD loops to @p N.
 *
 * On fixed-width SIMD and ARM SVE targets, duplicates the manual SIMD loop body @p N times per
 * iteration. On RISC-V RVV 1.0, opted-in memory-bound algorithms (`fill`, `copy`, `copy_backward`,
 * `reverse`, `reverse_copy`, `find` / `find_if`, `count` / `count_if`, `equal`, `mismatch`) map
 * @p N directly to hardware vector register grouping (`LMUL` = `m1`, `m2`, `m4`, or `m8`, capped
 * at `m4` for `reverse`) with an `m1` tail epilogue.
 *
 * ### Declarations
 * ```cpp
 * template< sizetype N >
 * constexpr inline *unspecified* unroll;
 * ```
 *
 * ### Notes
 * - Applies as a hint to explicit (manual) SIMD loops; forwarded as unroll hints where supported
 *   under `fautovec`, and ignored under `fscalar`.
 * - If not specified, algorithms provide their own default (typically `unroll<4>`).
 * - Setting `unroll<1>` disables manual SIMD loop unrolling (and selects `LMUL=1` / `m1` on RVV).
 *
 * ### Example
 * ```cpp
 * // Execute with a manual SIMD unrolling factor of 2 (LMUL=2 on RVV where supported)
 * raze::algorithm::replace[raze::options::unroll<2>](v, 0, 1);
 * ```
 */
template <sizetype N>
    requires (N != 0 && (N & (N - 1)) == 0)
constexpr inline auto unroll = (unroll_key = index<N>);

template <sizetype N>
concept valid_alignment = (N != 0) && ((N & (N - 1)) == 0);

template <sizetype... Ns>
struct alignment_pack {
    static constexpr sizetype count = sizeof...(Ns);
    static constexpr sizetype values[count] = { Ns... };

    template <sizetype Index>
        requires (count == 1 || Index < count)
    static consteval sizetype at() noexcept {
        if constexpr (count == 1) return values[0];
        else return values[Index];
    }

    static consteval bool is_unaligned() noexcept {
        return ((Ns == 1) && ...);
    }
};

template <class T>
struct is_alignment_pack : std::false_type {};

template <sizetype... Ns>
struct is_alignment_pack<alignment_pack<Ns...>> : std::true_type {};

template <class T>
constexpr inline bool is_alignment_pack_v = is_alignment_pack<std::remove_cvref_t<T>>::value;

struct aligned_key_t : as_keyword<aligned_key_t> {
    using as_keyword<aligned_key_t>::operator=;

    template <class T>
    static raze_always_inline constexpr bool check() noexcept {
        return is_alignment_pack_v<T>;
    }
};

constexpr inline aligned_key_t aligned_key;

/**
 * @ingroup raze_options
 * @brief Alignment sentinel indicating no alignment guarantee beyond the element type's natural alignment.
 *
 * Evaluates to `1` and is intended for use as a readable placeholder in multi-range
 * `raze::options::aligned<Ns...>` specifications when only a subset of the algorithm's
 * ranges are over-aligned.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline sizetype unaligned = 1;
 * ```
 *
 * ### Notes
 * - Equivalent to passing `1` directly in `raze::options::aligned<...>`.
 * - Instructs the algorithm to keep unaligned SIMD memory accesses and omit
 *   `std::assume_aligned` for the corresponding range.
 *
 * ### Example
 * ```cpp
 * alignas(64) std::array<float, 256> a{};
 * std::vector<float> b(256); // standard allocation, alignment not guaranteed
 * alignas(32) std::array<float, 256> out{};
 *
 * raze::algorithm::transform[
 *     raze::options::aligned<64, raze::options::unaligned, 32>
 * ](a, b, out.begin(), [](auto x, auto y) { return x + y; });
 * ```
*/
constexpr inline sizetype unaligned = 1;

/**
 * @ingroup raze_options
 * @brief Option decorator declaring minimum byte alignment(s) for contiguous range pointers.
 *
 * Allows SIMD kernels to emit aligned loads/stores and enables compiler alignment assumptions
 * (`std::assume_aligned`) whenever a range's guaranteed alignment satisfies the active ISA
 * register alignment (`N >= alignof(V)`).
 *
 * Supports two forms:
 * - **Broadcast form (`aligned<N>`)**: declares that *every* contiguous range/iterator
 *   passed to the algorithm is aligned to at least @p N bytes.
 * - **Positional form (`aligned<N1, N2, ...>`)**: declares an independent alignment for each
 *   range/iterator argument in exact parameter order (e.g., `<In, Out>` for binary copy/transform
 *   algorithms, `<In1, In2>` for two-input comparisons, `<In1, In2, Out>` for binary `transform`).
 *   Use `1` or `raze::options::unaligned` for arguments without extra alignment guarantees.
 *
 * ### Declarations
 * ```cpp
 * template< sizetype... Ns >
 *   requires (sizeof...(Ns) > 0 && ((Ns != 0 && (Ns & (Ns - 1)) == 0) && ...))
 * constexpr inline *unspecified* aligned;
 * ```
 *
 * ### Notes
 * - Every value in @p Ns must be a non-zero power of two (e.g., `1`, `16`, `32`, `64`).
 * - **Compile-time arity check**: `sizeof...(Ns)` must be either `1` or equal to the number of
 *   range/iterator arguments accepted by the algorithm; otherwise compilation fails with a
 *   `static_assert` (regardless of `fscalar`, `fautovec`, or iterator category).
 * - **Safe with dynamic dispatch & mixed types**: each buffer's alignment is checked independently
 *   against its own SIMD register type. If runtime CPU dispatch selects a wider ISA than @p N
 *   (e.g., AVX-512 requiring 64-byte alignment when `aligned<32>` was specified), or if a narrowing
 *   conversion breaks per-iteration alignment, that buffer automatically falls back to unaligned
 *   accesses instead of faulting.
 * - **Autovectorization**: in `autovec` paths, applies `std::assume_aligned<N>` per buffer
 *   whenever `N > alignof(T)`, helping the compiler eliminate alignment-peeling prologues.
 * - **Non-alignable access patterns**: operations whose memory accesses cannot preserve
 *   start-of-range alignment (such as variable-stride output writes in `remove_copy_if`/`copy_if`,
 *   offset loads in `search`/`adjacent_find`/`is_sorted`, or reverse scans starting from `end()`
 *   in `copy_backward`/`find_last`) safely ignore alignment for those specific accesses.
 * - **Overriding**: chaining multiple `aligned<...>` decorators replaces the previous one
 *   (`alg[aligned<32>][aligned<64, unaligned>]` resolves to `<64, 1>`).
 * - **Precondition**: for every contiguous range with `N > 1`, its initial data pointer must
 *   actually be aligned to at least `N` bytes; otherwise, the behavior is undefined.
 *
 * ### Example
 * ```cpp
 * // 1) Broadcast form: all contiguous buffers are aligned to at least 32 bytes
 * alignas(32) std::array<int, 256> src{};
 * alignas(32) std::array<int, 256> dst{};
 * raze::algorithm::copy[raze::options::aligned<32>](src, dst.begin());
 *
 * // 2) Binary positional form: aligned input, unaligned output
 * std::vector<int> unaligned_dst(256);
 * raze::algorithm::replace_copy_if[
 *     raze::options::aligned<32, raze::options::unaligned>
 * ](src, unaligned_dst.begin(), [](auto x) { return x < 0; }, 0);
 *
 * // 3) Ternary positional form: independent alignments for (in1, in2, out)
 * alignas(64) std::array<float, 256> lhs{};
 * std::vector<float> rhs(256);
 * alignas(32) std::array<float, 256> out{};
 * raze::algorithm::transform[
 *     raze::options::aligned<64, raze::options::unaligned, 32>
 * ](lhs, rhs, out.begin(), [](auto x, auto y) { return x * y; });
 * ```
*/
template <sizetype... Ns>
    requires (sizeof...(Ns) > 0 && (valid_alignment<Ns> && ...))
constexpr inline auto aligned = (aligned_key = alignment_pack<Ns...>{});

struct strategy_key_t : as_keyword<strategy_key_t> {
    template <class Value>
    constexpr auto operator=(const Value&) const noexcept {
        return option<strategy_key_t, Value>{};
    }
};

constexpr inline strategy_key_t strategy_key;

template <algorithm::strategy Strategy>
constexpr inline auto strategy = (strategy_key = Strategy);
 
struct fscalar_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag that forces scalar execution mode.
 *
 * When attached to an algorithm, `fscalar` completely disables all
 * SIMD hardware intrinsics (including compiler auto-vectorization via compiler pragmas).
 *
 * Forces the algorithm to execute using only standard scalar instructions and loops.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* fscalar;
 * ```
 *
 * ### Notes
 * - Guarantees strict sequential in-order execution when used in single-threaded mode.
 * - When combined with `par` (`[par][fscalar]`), executes in parallel across threads while
 *   keeping each thread's inner loop strictly scalar (similar to `std::execution::par`).
 *
 * ### Example
 * ```cpp
 * // Disables SIMD; forces scalar iteration
 * raze::algorithm::replace[raze::options::fscalar](vec, 42, 99);
 * ```
 */
constexpr inline auto fscalar = flag(fscalar_mode{});

struct fautovec_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag that bypasses `raze::vx::simd` probing and selects compiler auto-vectorization (`autovec`) when available.
 *
 * Primarily intended as a drop-in migration aid when moving existing code from `std::` / `std::ranges`
 * algorithms: attaching `fautovec` lets existing generic (`auto`) lambdas with scalar-only logic
 * (such as `if` branches or scalar-only operations) compile without rewriting them for `raze::vx::simd`,
 * while still gaining compiler auto-vectorization and runtime CPUID dynamic dispatch on supported compilers.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* fautovec;
 * ```
 *
 * ### Notes
 * - For callables where manual `raze::vx` vectorization is already inapplicable (e.g., explicit scalar
 *   parameter types like `[](int& x)` on contiguous ranges), supported compilers (`GCC`, `Clang`, `Clang-CL`, `ICPX`, `AOCC`, static `em++`)
 *   may automatically select the `autovec` path even without `fautovec`.
 * - On **MSVC** and **`nvc++`** — and for algorithms without an `autovec` kernel or non-contiguous ranges — `fautovec`
 *   effectively degrades to scalar execution (equivalent to `fscalar`, without `raze::vx::simd` probing).
 * - When combined with `par` (`[par][fautovec]`), runs the `autovec` (or scalar fallback) path inside
 *   each parallel chunk.
 * - In constant-evaluated contexts (`if consteval`), falls back to the scalar path.
 * - Should not be combined with `fscalar`.
 *
 * ### Example
 * ```cpp
 * // Drop-in migration of a generic `std::ranges` lambda with scalar branching:
 * // avoids `vx::simd` probing errors while still getting autovec + dynamic dispatch on GCC/Clang/ICPX
 * raze::algorithm::for_each[raze::options::fautovec](v, [](auto& x) {
 *     if (x > 0) x *= 2;
 * });
 * ```
*/
constexpr inline auto fautovec = flag(fautovec_mode{});
struct fstatic_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag enabling static implementation dispatch.
 *
 * Instructs algorithms to disable runtime ISA dynamic dispatch and rely strictly on the
 * compile-time target ISA.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* fstatic;
 * ```
 *
 * ### Example
 * ```cpp
 * // Static dispatch using the compile-time target ISA
 * raze::algorithm::replace[raze::options::fstatic](arr, 0, 1);
 * ```
 */
constexpr inline auto fstatic = flag(fstatic_mode{});

struct par_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag that enables multi-threaded parallel execution.
 *
 * Splits eligible ranges into chunks and executes the algorithm kernel concurrently across
 * multiple worker threads.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* par;
 * ```
 *
 * ### Notes
 * - Orthogonal to vectorization and dispatch options:
 *   - `[par]` — parallel across threads with SIMD / `autovec` inside each chunk (when vectorizable).
 *   - `[par][fscalar]` — parallel across threads, strictly scalar inside each chunk.
 *   - `[par][fautovec]` — parallel across threads with compiler auto-vectorization inside each chunk.
 *   - `[par][fstatic]` — parallel across threads without runtime ISA dynamic dispatch.
 * - Partitioning granularity and concurrency can be tuned with `grain_size<N>` / `grain_size(n)`
 *   and `threads<N>` / `threads(n)`. Specifying any of these options implies `par`.
 * - **Execution contract**: elements and chunks may be processed concurrently in arbitrary order.
 *   User-provided callables, predicates, and projections must be thread-safe and free of data races
 *   and loop-carried dependencies.
 * - In constant-evaluated contexts (`if consteval`), or for ranges too small to split according to
 *   the active grain size, execution runs sequentially on the calling thread.
 *
 * ### Example
 * ```cpp
 * // Parallel vectorized execution with custom grain size and thread limit
 * raze::algorithm::for_each[raze::options::par]
 *                          [raze::options::grain_size<4096>]
 *                          [raze::options::threads<4>](
 *     v, [](auto& x) { x *= 2; });
 * ```
 */
constexpr inline auto par = flag(par_mode{});

struct grain_size_key_t : as_keyword<grain_size_key_t> {
    template <class Value>
    constexpr auto operator=(const Value& v) const noexcept {
        return option<grain_size_key_t, Value>{ v };
    }
};

constexpr inline grain_size_key_t grain_size_key;

/**
 * @ingroup raze_options
 * @brief Option decorator that sets the minimum parallel chunk size (in elements).
 *
 * Controls work partitioning granularity for parallel execution.
 * Specifying `grain_size` implies `raze::options::par` without needing to pass `par` separately.
 * Ranges smaller than the threshold execute on the calling thread to avoid synchronization overhead.
 *
 * ### Declarations
 * ```cpp
 * // Compile-time threshold (N > 0); keeps static .rodata dispatch descriptor
 * template< sizetype N >
 *   requires(N > 0)
 * constexpr *unspecified* grain_size();
 *
 * // Runtime threshold (0 falls back to the default heuristic)
 * constexpr *unspecified* grain_size( sizetype n );
 * ```
 *
 * ### Notes
 * - Both `algo[raze::options::grain_size<4096>]` and `algo[raze::options::grain_size<4096>()]`
 *   are supported for the compile-time form.
 * - Implies `raze::options::par` (consistent with `raze::options::pool(p)`).
 * - Larger values reduce scheduling overhead for lightweight element operations; smaller values
 *   improve load balancing for expensive callables or uneven workloads.
 * - If not specified (or `0` is passed at runtime), `get_grain_size()` returns `0`, instructing
 *   the algorithm to use its default partitioning heuristic.
 *
 * ### Example
 * ```cpp
 * // Compile-time grain size
 * raze::algorithm::transform[raze::options::grain_size<8192>](
 *     src, dst.begin(), [](auto x) { return x + 1; });
 *
 * // Runtime grain size
 * raze::algorithm::transform[raze::options::grain_size(chunk)](
 *     src, dst.begin(), [](auto x) { return x + 1; });
 * ```
 */
template <sizetype N>
    requires (N > 0)
constexpr raze_always_inline auto grain_size() noexcept {
    return (grain_size_key = index<N>);
}

constexpr raze_always_inline auto grain_size(sizetype n) noexcept {
    return (grain_size_key = n);
}

struct threads_key_t : as_keyword<threads_key_t> {
    template <class Value>
    constexpr auto operator=(const Value& v) const noexcept {
        return option<threads_key_t, Value>{ v };
    }
};

constexpr inline threads_key_t threads_key;

/**
 * @ingroup raze_options
 * @brief Option decorator that sets the maximum number of threads for parallel execution.
 *
 * Constrains the degree of concurrency used for parallel execution.
 * Specifying `threads` implies `raze::options::par` without needing to pass `par` separately.
 *
 * ### Declarations
 * ```cpp
 * // Compile-time thread limit (N > 0); keeps static .rodata dispatch descriptor
 * template< sizetype N >
 *   requires(N > 0)
 * constexpr *unspecified* threads();
 *
 * // Runtime thread limit (0 defers to hardware concurrency / pool size)
 * constexpr *unspecified* threads( sizetype n );
 * ```
 *
 * ### Notes
 * - Both `algo[raze::options::threads<4>]` and `algo[raze::options::threads<4>()]`
 *   are supported for the compile-time form.
 * - Implies `raze::options::par` (consistent with `raze::options::pool(p)`).
 * - Fewer than @p N threads may be used if the input size and `grain_size` yield fewer chunks.
 * - Setting `threads<1>` or `threads(1)` restricts execution to a single thread.
 * - If not specified (or `0` is passed at runtime), `get_threads()` returns `0`, deferring the
 *   thread count to the runtime or hardware concurrency.
 *
 * ### Example
 * ```cpp
 * // Parallelize across at most 4 threads (compile-time)
 * raze::algorithm::for_each[raze::options::threads<4>](
 *     v, [](auto& x) { x *= 2; });
 *
 * // Parallelize across at most n threads (runtime)
 * raze::algorithm::for_each[raze::options::threads(n)](
 *     v, [](auto& x) { x *= 2; });
 * ```
 */
template <sizetype N>
    requires (N > 0)
constexpr raze_always_inline auto threads() noexcept {
    return (threads_key = index<N>);
}

constexpr raze_always_inline auto threads(sizetype n) noexcept {
    return (threads_key = n);
}

struct pool_key_t : as_keyword<pool_key_t> {
    template <class Value>
    constexpr auto operator=(const Value& v) const noexcept {
        return option<pool_key_t, Value>{ v };
    }
};

constexpr inline pool_key_t pool_key;

/**
 * @ingroup raze_options
 * @brief Option decorator that binds a custom `raze::concurrency::thread_pool` to parallel execution.
 *
 * Implies `raze::options::par` without needing to specify both flags.
 */
constexpr raze_always_inline auto pool(::raze::concurrency::thread_pool& p) noexcept {
    return (pool_key = &p);
}

struct strict_types_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag that enforces strict input type matching for SIMD vectorization.
 *
 * By default, mixed-type binary algorithms (e.g., `transform`) allow SIMD 
 * vectorization of heterogeneous inputs (such as `int32_t` and `float`) by 
 * promoting both operands to their `std::common_type_t` before invoking the 
 * user-provided function. This mirrors standard scalar usual arithmetic conversions.
 *
 * However, if the user-provided functor inspects the exact static type of its 
 * arguments (e.g., via `decltype`, `sizeof`, or type-specific overloads), this 
 * implicit common-type promotion may alter the intended semantics.
 *
 * Attaching `strict_types` disables this promotion. The algorithm will only 
 * utilize the vectorized SIMD path if both input types are strictly identical. 
 * If the types differ, it safely falls back to the scalar execution path, 
 * guaranteeing 100% scalar-equivalent semantics.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* strict_types;
 * ```
 *
 * ### Example
 * ```cpp
 * // Default: int32_t and float are promoted to float, and then vectorized.
 * raze::algorithm::transform(a_int, b_float, out, [](auto x, auto y) { 
 *     return x + y; 
 * });
 *
 * // Strict: int32_t and float differ, so it falls back to scalar iteration.
 * // Ideal for lambdas that behave differently for int32_t and float.
 * raze::algorithm::transform[raze::options::strict_types](
 *     a_int, b_float, out, [](auto x, auto y) { 
 *         if constexpr (std::is_same_v<decltype(x), int32_t>) return x; 
 *         else return 0.0f; 
 *     });
 * ```
 */
constexpr inline auto strict_types = flag(strict_types_mode{});

struct compact_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag that minimizes loop/unroll footprint for compact code generation.
 *
 * Forces effective unrolling to `1`, caps variable-length vector register grouping
 * (such as RVV `LMUL`) to `1`, and uses a single unified predicated loop on VLA
 * targets instead of splitting aligned and tail loops.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* compact;
 * ```
 *
 * ### Notes
 * - Overrides `raze::options::unroll<N>` when both are present by forcing effective unrolling to `1`.
 * - On `remove_if` and `remove_copy_if`, skips the leading `find_if` prefix scan to keep code size smaller.
 *
 * ### Example
 * ```cpp
 * raze::algorithm::for_each[raze::options::compact](v, [](auto& x) { x += 1; });
 * ```
 */
constexpr inline auto compact = flag(compact_mode{});

struct mid_anchor_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag enabling 3-anchor (begin, middle, end) filtering in subsequence search.
 *
 * In `raze::algorithm::search` and `raze::algorithm::find_end`, vectorized and scalar
 * contiguous paths normally compare only the first and last needle elements as fast
 * anchors before verifying the middle. Attaching `mid_anchor` adds a third anchor at
 * `needle[needle_len / 2]` when `needle_len >= 3`, drastically reducing false-positive
 * verifications on repetitive needles.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* mid_anchor;
 * ```
 *
 * ### Notes
 * - Has no effect when `needle_len < 3`.
 *
 * ### Example
 * ```cpp
 * auto res = raze::algorithm::search[raze::options::mid_anchor](haystack, needle);
 * ```
 */
constexpr inline auto mid_anchor = flag(mid_anchor_mode{});

struct prefetch_key_t : as_keyword<prefetch_key_t> {
    template <class Value>
    constexpr auto operator=(const Value& v) const noexcept {
        return option<prefetch_key_t, Value>{ v };
    }
};

constexpr inline prefetch_key_t prefetch_key;

/**
 * @ingroup raze_options
 * @brief Default software prefetch lookahead distance in bytes (8 cache lines = 512 bytes).
 */
constexpr inline sizetype default_prefetch_distance = 512;

/**
 * @ingroup raze_options
 * @brief Option enabling software prefetching ahead by `default_prefetch_distance` bytes (512 B)
 *        or a custom distance `N` bytes in streaming SIMD loops.
 *
 * ### Declarations
 * ```cpp
 * // Default distance (512 bytes)
 * constexpr *unspecified* prefetch();
 *
 * // Custom distance in bytes (0 disables prefetching)
 * template< sizetype N >
 * constexpr *unspecified* prefetch();
 * ```
 *
 * ### Notes
 * - Supports bare `algo[raze::options::prefetch]`, `algo[raze::options::prefetch()]`,
 *   `algo[raze::options::prefetch<256>]`, and `algo[raze::options::prefetch<256>()]`.
 * - Compiles to a complete no-op when omitted or when `N == 0`.
 * - Emits `__builtin_prefetch` (GCC/Clang), `_mm_prefetch(..., _MM_HINT_T0)` (MSVC x86/x64),
 *   or `__prefetch` (MSVC ARM64).
 *
 * ### Example
 * ```cpp
 * // Default 512-byte read prefetch
 * raze::algorithm::for_each[raze::options::prefetch](v, [](auto& x) { x += 1; });
 *
 * // Custom 256-byte read prefetch
 * raze::algorithm::for_each[raze::options::prefetch<256>](v, [](auto& x) { x += 1; });
 * ```
 */
constexpr raze_always_inline auto prefetch() noexcept {
    return (prefetch_key = index<default_prefetch_distance>);
}

template <sizetype N>
constexpr raze_always_inline auto prefetch() noexcept {
    return (prefetch_key = index<N>);
}

struct restrict_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag promising non-overlapping input and output buffers.
 *
 * Allows algorithms to assume input and output pointers do not alias:
 * - `copy` and `move` select `__raze_memcpy` instead of `__raze_memmove` on native paths.
 * - Parallel `copy` and `transform` skip the runtime `disjoint_or_same` overlap check.
 * - Streaming SIMD loops bind `raze_restrict` pointers for stricter alias analysis.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* restrict;
 * ```
 *
 * ### Notes
 * - Calling with overlapping input and output ranges when `restrict` is set is undefined behavior.
 *
 * ### Example
 * ```cpp
 * raze::algorithm::copy[raze::options::restrict](src, dst.begin());
 * raze::algorithm::copy[raze::options::par][raze::options::restrict](src, dst.begin());
 * ```
 */
constexpr inline auto restrict = flag(restrict_mode{});

struct associative_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag permitting floating-point re-association for SIMD reductions.
 *
 * By default (when `RAZE_FAST_MATH == 0`), floating-point `reduce`, `accumulate`,
 * `inner_product`, and `transform_reduce` preserve strict sequential evaluation order
 * to avoid rounding-order drift. Attaching `associative` explicitly authorizes SIMD
 * lane re-association (and FMA accumulation in dot products) for maximum throughput.
 *
 * When compiled with `-ffast-math` or `/fp:fast` (`RAZE_FAST_MATH == 1`), `associative`
 * is automatically active for all algorithms unless overridden with `raze::options::strict`.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* associative;
 * ```
 *
 * ### Notes
 * - Integral reductions are already exact under re-association and vectorize without this flag.
 * - Combines with `raze::options::par` to run vectorized SIMD reductions inside each worker thread.
 * - Mutually exclusive with `raze::options::strict` (enforced via `static_assert`).
 *
 * ### Example
 * ```cpp
 * float sum = raze::algorithm::accumulate[raze::options::associative](v, 0.0f);
 * float dot = raze::algorithm::inner_product[raze::options::associative](a, b, 0.0f);
 * ```
 */
constexpr inline auto associative = flag(associative_mode{});

struct strict_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag guaranteeing strict IEEE-754 floating-point precision and evaluation order.
 *
 * The opposite of `raze::options::associative`. Even when the translation unit is compiled
 * globally with `-ffast-math` (GCC/Clang) or `/fp:fast` (MSVC):
 * - Disables automatic `associative` activation and SIMD re-association.
 * - Disables FMA contraction and fast-math transformations inside the strict execution barrier
 *   (`no-fast-math` / `fp-contract=off` on GCC, `#pragma float_control(precise, on)` +
 *   `#pragma clang fp contract(off) reassociate(off)` on Clang, `#pragma float_control(precise, on)`
 *   + `#pragma fp_contract(off)` on MSVC, plus zero-cost register barriers).
 * - Under global `-ffast-math` / `/fp:fast`, forces scalar strict execution (`fscalar` + `strict_fp_call`)
 *   and keeps floating-point `reduce` / `transform_reduce` sequential even with `options::par`.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* strict;
 * ```
 *
 * ### Notes
 * - Mutually exclusive with explicit `raze::options::associative` (enforced via `static_assert`).
 * - Safe to combine with global `-ffast-math` / `/fp:fast` (`algo[raze::options::strict]` overrides it).
 * - Preserves `constexpr` evaluation when invoked in constant-evaluated contexts.
 *
 * ### Example
 * ```cpp
 * // Even with -O3 -ffast-math -mavx2 -mfma, preserves exact IEEE-754 left-to-right semantics:
 * float exact_sum = raze::algorithm::accumulate[raze::options::strict](v, 0.0f);
 * float exact_dot = raze::algorithm::inner_product[raze::options::strict](a, b, 0.0f);
 * ```
 */
constexpr inline auto strict = flag(strict_mode{});

struct dense_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag selecting pure branchless SIMD execution in conditional/compaction algorithms.
 *
 * Optimizes for high or unpredictable predicate match rates where branches mispredict:
 * - `replace_if` / `replace` perform unconditional blended stores (`vx::select` + `vx::store`).
 * - `remove_if` / `remove_copy_if` / `copy_if` skip the leading `find_if` prefix scan and execute
 *   branchless `vx::compress_store` on every vector.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* dense;
 * ```
 *
 * ### Notes
 * - Mutually exclusive with `raze::options::sparse` (enforced via `static_assert`).
 *
 * ### Example
 * ```cpp
 * raze::algorithm::remove_if[raze::options::dense](v, [](auto x) { return x < 0; });
 * ```
 */
constexpr inline auto dense = flag(dense_mode{});

struct sparse_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag selecting branch-skipping fast paths for rare predicate matches.
 *
 * Optimizes for very low (or very high) match rates where whole cache lines can be skipped:
 * - `replace_if` / `replace` guard vector stores with `if (vx::any_of(mask))`.
 * - `remove_if` / `remove_copy_if` / `copy_if` fast-path all-kept vectors via direct `vx::store`
 *   and skip all-removed vectors completely without invoking `vx::compress_store`.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* sparse;
 * ```
 *
 * ### Notes
 * - Mutually exclusive with `raze::options::dense` (enforced via `static_assert`).
 *
 * ### Example
 * ```cpp
 * raze::algorithm::replace_if[raze::options::sparse](v, [](auto x) { return x < 0; }, 0);
 * ```
 */
constexpr inline auto sparse = flag(sparse_mode{});

struct small_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag optimizing for small ranges with minimal dispatch and code-size overhead.
 *
 * - Bypasses runtime multi-target indirect dispatch and CPUID branching so the algorithm inlines
 *   directly into the caller on the static baseline ISA.
 * - Disables parallel thread-pool dispatch even if `raze::options::par` is also present.
 * - Forces effective unrolling and VLA `LMUL` to `1`.
 * - Skips leading `find_if` prefix scans in `remove_if` / `remove_copy_if`.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* small;
 * constexpr inline *unspecified* small_range; // alias for small
 * ```
 *
 * ### Example
 * ```cpp
 * raze::algorithm::for_each[raze::options::small](tiny_arr, [](auto& x) { x += 1; });
 * raze::algorithm::find_if[raze::options::small_range](tiny_arr, [](auto x) { return x == 7; });
 * ```
 */
constexpr inline auto small = flag(small_mode{});
constexpr inline auto small_range = small;

struct no_native_mode {};

/**
 * @ingroup raze_options
 * @brief Option flag disabling `native_tag` library fast paths (`memcpy`, `memmove`, `memset`).
 *
 * Forces execution through the explicit `raze::vx` SIMD path (or `fautovec` / `fscalar`),
 * bypassing C library calls such as `memset`/`memmove`/`memcpy`.
 *
 * ### Declarations
 * ```cpp
 * constexpr inline *unspecified* no_native;
 * ```
 *
 * ### Example
 * ```cpp
 * raze::algorithm::fill[raze::options::no_native](bytes, std::uint8_t{0});
 * raze::algorithm::copy[raze::options::no_native](src, dst.begin());
 * ```
 */
constexpr inline auto no_native = flag(no_native_mode{});

struct max_width_key_t : as_keyword<max_width_key_t> {
    template <class Value>
    constexpr auto operator=(const Value&) const noexcept {
        return option<max_width_key_t, Value>{};
    }
};

constexpr inline max_width_key_t max_width_key;

/**
 * @ingroup raze_options
 * @brief Option decorator that caps the maximum SIMD register width (in bits) used at a call site.
 *
 * Allows restricting wide SIMD extensions locally (for example, keeping a cold function at
 * 256-bit `ymm` on AVX-512 Intel processors to avoid frequency down-clocking) without setting
 * global macros such as `RAZE_DISABLE_AVX512`.
 *
 * ### Declarations
 * ```cpp
 * template< sizetype Bits >
 *   requires (Bits >= 128 && (Bits & (Bits - 1)) == 0)
 * constexpr inline *unspecified* max_width;
 * ```
 *
 * ### Notes
 * - @p Bits must be a power of two `>= 128` (e.g., `128`, `256`, `512`).
 * - **x86 / x86-64**:
 *   - Portable multi-target builds prune tiers wider than @p Bits from `multitarget_dispatcher`
 *     (e.g., `max_width<256>` omits `N_AVX512*`; `max_width<128>` omits `N_AVX2*` and `N_AVX512*`).
 *   - Static builds (`-march=skylake-avx512`, `-march=avx2`, `/arch:AVX512`, or `[fstatic]`)
 *     cap the register width inside `SizedSimdDispatcher` (emitting 256-bit EVEX `ymm` or
 *     128-bit EVEX `xmm` instructions when compiled with AVX-512VL).
 * - **ARM64 (SVE / SVE2)**: falls back to 128-bit `NEON` when runtime `SVEVectorBits()` (or fixed
 *   SVE vector width) exceeds @p Bits.
 * - **RISC-V (RVV 1.0)**: caps hardware register grouping (`LMUL`) so `LMUL * min_vlen <= Bits`
 *   (minimum `m1`).
 * - **Autovectorization (`[fautovec]`)**: prunes `invoke_autovec_helper_t` target tiers wider
 *   than @p Bits.
 * - **Override chaining**: repeating `max_width<...>` replaces the previous cap
 *   (`algo[max_width<256>][max_width<128>]` resolves to `128`).
 * - **Parallel forwarding**: preserved across worker chunks when combined with `par`, `threads`,
 *   `grain_size`, or `pool`.
 * - Preserves `constexpr` evaluation when invoked in constant-evaluated contexts.
 *
 * ### Example
 * ```cpp
 * // Stay at 256-bit width on AVX-512 hosts without disabling AVX-512 globally
 * raze::algorithm::for_each[raze::options::max_width<256>](v, [](auto& x) { x += 1.0f; });
 *
 * // Combine with static dispatch or parallel execution
 * raze::algorithm::transform[raze::options::par][raze::options::max_width<128>](
 *     src, dst.begin(), [](auto x) { return x * 2; });
 * ```
 */
template <sizetype Bits>
    requires (Bits >= 128 && (Bits & (Bits - 1)) == 0)
constexpr inline auto max_width = (max_width_key = index<Bits>);

constexpr inline auto no_traits = traits_t<settings<>>();

template <class Traits>
constexpr sizetype get_max_width() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return fetch_t<(max_width_key | index<0>), Raw>{};
}

template <class Traits>
constexpr bool has_max_width() noexcept {
    return get_max_width<Traits>() != 0;
}

template <class Traits>
constexpr sizetype get_unrolling() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    if constexpr (Raw::contains(compact) || Raw::contains(small))
        return 1;
    else
        return fetch_t<(unroll_key | index<1>), Raw>{};
}

template <class Traits>
using alignment_pack_of = fetch_t<(aligned_key | alignment_pack<1>{}),
    std::remove_cvref_t<unwrap_traits_t<Traits>>>;

template <class Traits>
constexpr sizetype get_alignment() noexcept {
    return alignment_pack_of<Traits>::template at<0>();
}

template <class Traits, sizetype Index = 0, sizetype Arity = 1>
consteval sizetype alignment_of() noexcept {
    using pack = alignment_pack_of<Traits>;
    static_assert(pack::count == 1 || pack::count == Arity,
        "raze::options::aligned<Ns...>: argument count must be 1 or match the number of ranges.");
    static_assert(Index < Arity, "Alignment index out of range.");
    return pack::template at<Index>();
}

template <class Traits>
constexpr auto get_strategy() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return fetch_t<(strategy_key | algorithm::strategy{}), Raw>{};
}

template <class Traits>
constexpr bool is_fscalar() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(fscalar);
}

template <class Traits>
constexpr bool is_fautovec() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(fautovec);
}

template <class Traits>
constexpr bool is_fstatic() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(fstatic);
}

template <class Traits>
constexpr bool is_par() noexcept {
#if defined(RAZE_TARGET_NAMESPACE)
    return false;
#else
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(par) || Raw::contains(pool_key) ||
           Raw::contains(threads_key) || Raw::contains(grain_size_key);
#endif
}

template <class T>
struct __is_static_size : std::false_type {};

template <sizetype N>
struct __is_static_size<std::integral_constant<sizetype, N>> : std::true_type {};

template <class Traits>
constexpr bool has_static_grain_size() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return __is_static_size<fetch_t<(grain_size_key | index<0>), Raw>>::value;
}

template <class Traits>
constexpr bool has_static_threads() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return __is_static_size<fetch_t<(threads_key | index<0>), Raw>>::value;
}

template <class Traits>
    requires (has_static_grain_size<Traits>())
constexpr sizetype get_grain_size() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return fetch_t<(grain_size_key | index<0>), Raw>::value;
}

template <class Settings>
raze_nodiscard constexpr raze_always_inline sizetype get_grain_size(
    const traits_t<Settings>& tr) noexcept
{
    if constexpr (traits_t<Settings>::contains(grain_size_key)) {
        if constexpr (has_static_grain_size<traits_t<Settings>>())
            return get_grain_size<traits_t<Settings>>();
        else
            return fetch(grain_size_key, tr);
    }
    else {
        return sizetype{ 0 };
    }
}

template <class Traits>
    requires (has_static_threads<Traits>())
constexpr sizetype get_threads() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return fetch_t<(threads_key | index<0>), Raw>::value;
}

template <class Settings>
raze_nodiscard constexpr raze_always_inline sizetype get_threads(
    const traits_t<Settings>& tr) noexcept
{
    if constexpr (traits_t<Settings>::contains(threads_key)) {
        if constexpr (has_static_threads<traits_t<Settings>>())
            return get_threads<traits_t<Settings>>();
        else
            return fetch(threads_key, tr);
    }
    else {
        return sizetype{ 0 };
    }
}

template <class Traits>
constexpr bool is_static_single_thread() noexcept {
    if constexpr (has_static_threads<Traits>())
        return get_threads<Traits>() == 1;
    else
        return false;
}

template <class Settings>
raze_nodiscard constexpr raze_always_inline ::raze::concurrency::thread_pool* get_pool(
    const traits_t<Settings>& tr) noexcept
{
    if constexpr (traits_t<Settings>::contains(pool_key))
        return fetch(pool_key, tr);
    else
        return nullptr;
}

template <class Traits>
constexpr bool is_strict_types() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(strict_types);
}

template <class Traits>
constexpr bool is_compact() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(compact);
}

template <class Traits>
constexpr bool is_mid_anchor() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(mid_anchor);
}

template <class Traits>
constexpr sizetype get_prefetch_distance() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return fetch_t<(prefetch_key | index<0>), Raw>{};
}

template <class Traits>
constexpr bool is_prefetch() noexcept {
    return get_prefetch_distance<Traits>() > 0;
}

template <class Traits>
constexpr bool is_restrict() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(restrict);
}

template <class Traits>
constexpr bool is_strict() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(strict);
}

template <class Traits>
constexpr bool is_associative() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    if constexpr (Raw::contains(strict))
        return false;
    else
        return Raw::contains(associative) || (RAZE_FAST_MATH != 0);
}

template <class Traits>
constexpr bool is_dense() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(dense);
}

template <class Traits>
constexpr bool is_sparse() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(sparse);
}

template <class Traits>
constexpr bool is_small() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(small);
}

template <class Traits>
constexpr bool is_no_native() noexcept {
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(no_native);
}

template <class Settings>
raze_nodiscard constexpr raze_always_inline auto drop_alignment(const traits_t<Settings>& tr) noexcept {
    if constexpr (traits_t<Settings>::contains(aligned_key)) return traits_t(drop(aligned_key, tr));
    else return tr;
}

template <class Settings>
raze_nodiscard constexpr raze_always_inline auto drop_par(const traits_t<Settings>& tr) noexcept {
    if constexpr (traits_t<Settings>::contains(par))
        return drop_par(traits_t(drop(par, tr)));
    else if constexpr (traits_t<Settings>::contains(grain_size_key))
        return drop_par(traits_t(drop(grain_size_key, tr)));
    else if constexpr (traits_t<Settings>::contains(threads_key))
        return drop_par(traits_t(drop(threads_key, tr)));
    else if constexpr (traits_t<Settings>::contains(pool_key))
        return drop_par(traits_t(drop(pool_key, tr)));
    else
        return tr;
}

template <class ChunkTraits, sizetype DefaultUnroll = 4>
consteval bool is_default_par_traits() noexcept {
    return (get_unrolling<ChunkTraits>() == DefaultUnroll) &&
           alignment_pack_of<ChunkTraits>::is_unaligned() &&
           !is_fscalar<ChunkTraits>() &&
           !is_fautovec<ChunkTraits>() &&
           !is_fstatic<ChunkTraits>() &&
           !is_strict_types<ChunkTraits>() &&
           !is_compact<ChunkTraits>() &&
           !is_mid_anchor<ChunkTraits>() &&
           !is_prefetch<ChunkTraits>() &&
           !is_restrict<ChunkTraits>() &&
           !std::remove_cvref_t<unwrap_traits_t<ChunkTraits>>::contains(associative) &&
           !is_strict<ChunkTraits>() &&
           !is_dense<ChunkTraits>() &&
           !is_sparse<ChunkTraits>() &&
           !is_small<ChunkTraits>() &&
           !is_no_native<ChunkTraits>() &&
           !has_max_width<ChunkTraits>() &&
           std::is_same_v<std::remove_cvref_t<decltype(get_strategy<ChunkTraits>())>, algorithm::strategy<>>;
}

template <class Traits>
    requires (std::default_initializable<std::remove_cvref_t<unwrap_traits_t<Traits>>>)
raze_nodiscard constexpr raze_always_inline auto drop_alignment() noexcept {
    return drop_alignment(std::remove_cvref_t<unwrap_traits_t<Traits>>{});
}

template <sizetype... Ns, class Settings>
raze_nodiscard constexpr raze_always_inline auto rebind_alignment(const traits_t<Settings>& tr) noexcept
    requires (sizeof...(Ns) > 0 && (valid_alignment<Ns> && ...))
{
    if constexpr (!traits_t<Settings>::contains(aligned_key)) return tr;
    else if constexpr (((Ns == 1) && ...)) return traits_t(drop(aligned_key, tr));
    else return traits_t(merge(settings(aligned<Ns...>), tr));
}

template <sizetype Arity, sizetype... Indices, class Settings>
raze_nodiscard constexpr raze_always_inline auto select_alignment(const traits_t<Settings>& tr) noexcept
    requires (sizeof...(Indices) > 0 && ((Indices < Arity) && ...))
{
    return rebind_alignment<alignment_of<traits_t<Settings>, Indices, Arity>()...>(tr);
}

template <sizetype N, class Traits>
    requires (N != 0 && (N & (N - 1)) == 0)
using rebind_unroll_t = traits_t<decltype(merge(settings(unroll<N>), std::declval<std::remove_cvref_t<unwrap_traits_t<Traits>>>()))>;
#endif // !defined(RAZE_TARGET_NAMESPACE)

template <template <class> class F, class Traits>
struct supports_traits {
    using traits_type = Traits;

    raze_always_inline constexpr Traits traits() const {
        return _traits;
    }

    constexpr supports_traits() = default;
    constexpr explicit supports_traits(Traits trs):
        _traits(trs)
    {}

    template <class Settings>
    raze_always_inline constexpr auto operator[](::raze::options::traits_t<Settings> tr) const {
        using SettingsType = decltype(::raze::options::merge(tr, _traits));
        auto sum = ::raze::options::traits_t<SettingsType>(::raze::options::merge(tr, _traits));
        static_assert(!::raze::options::is_dense<decltype(sum)>() || !::raze::options::is_sparse<decltype(sum)>(),
            "raze::options::dense and raze::options::sparse are mutually exclusive.");
        static_assert(!decltype(sum)::contains(::raze::options::associative) || !::raze::options::is_strict<decltype(sum)>(),
            "raze::options::associative and raze::options::strict are mutually exclusive.");

        using ReboundType = supports_traits<F, decltype(sum)>;
        return F<ReboundType>(ReboundType(sum));
    }

    template <::raze::options::concepts::option Trait>
    raze_always_inline constexpr auto operator[](Trait tr) const {
        return operator[](::raze::options::traits_t<::raze::options::settings<Trait>>(tr));
    }

    using __default_prefetch_opt_t = ::raze::options::option<
        ::raze::options::prefetch_key_t,
        std::integral_constant<sizetype, ::raze::options::default_prefetch_distance>>;

    raze_always_inline constexpr auto operator[](__default_prefetch_opt_t(*)() noexcept) const {
        return operator[](__default_prefetch_opt_t{});
    }

    template <class OptFn>
        requires (!::raze::options::concepts::option<OptFn> &&
                  requires(OptFn fn) { { fn() } -> ::raze::options::concepts::option; })
    raze_always_inline constexpr auto operator[](OptFn fn) const {
        using Opt = std::remove_cvref_t<decltype(fn())>;
        if constexpr (::raze::options::concepts::stateless_option<Opt>)
            return operator[](Opt{});
        else
            return operator[](fn());
    }
private:
    raze_no_unique_address Traits _traits;
};

template <template <class> class F>
static inline constexpr auto function_with_traits = F<supports_traits<F, decltype(no_traits)>>();

template <template <class> class F, class Settings>
raze_nodiscard constexpr raze_always_inline auto rebind_algo(const traits_t<Settings>& tr) noexcept {
    using ReboundType = supports_traits<F, traits_t<Settings>>;
    return F<ReboundType>(ReboundType(tr));
}

template <vx::simd_type V, sizetype N>
constexpr inline auto aligned_for = []() consteval {
    constexpr sizetype data_bytes = V::size() * sizeof(typename V::value_type);
    if constexpr (N >= alignof(V) && (data_bytes % alignof(V) == 0)) return vx::aligned;
    else return options<>{};
}();

template <class Traits, sizetype Arity>
struct alignments {
    using pack_type = alignment_pack_of<Traits>;

    static constexpr sizetype arity = Arity;

    static_assert(pack_type::count == 1 || pack_type::count == Arity,
        "raze::options::aligned<Ns...>: argument count must be 1 or match the number of ranges.");

    template <sizetype Index> requires (Index < Arity)
    static constexpr sizetype get = pack_type::template at<Index>();

    template <sizetype Index, class V>
        requires (Index < Arity && (vx::simd_type<V> || vx::vla_tag_type<V>))
    static consteval auto compute_policy_for() noexcept {
        if constexpr (vx::vla_tag_type<V>) {
            if constexpr (get<Index> >= 16) return vx::aligned;
            else return options<>{};
        }
        else {
            return aligned_for<V, get<Index>>;
        }
    }

    template <sizetype Index, class V>
        requires (Index < Arity && (vx::simd_type<V> || vx::vla_tag_type<V>))
    static constexpr auto policy_for = compute_policy_for<Index, V>();

    template <sizetype Index, class T>
    raze_nodiscard static raze_always_inline constexpr T* assume(T* ptr) noexcept
        requires (Index < Arity)
    {
        if constexpr (get<Index> > alignof(T)) return std::assume_aligned<get<Index>>(ptr);
        else return ptr;
    }

    template <sizetype Index, class Arg>
    static raze_always_inline constexpr void verify(const Arg& arg) noexcept
        requires (Index < Arity)
    {
        if (!std::is_constant_evaluated()) {
            if constexpr (get<Index> > 1) {
                if (!is_empty_arg(arg))
                    verify_one<Index>(arg);
            }
        }
    }

    template <class... Args>
    static raze_always_inline constexpr void verify(const Args&... args) noexcept
        requires (sizeof...(Args) == Arity)
    {
        if (!std::is_constant_evaluated()) {
            if constexpr (!pack_type::is_unaligned()) {
                if ((is_empty_arg(args) || ...))
                    return;

                [&]<sizetype... Is>(std::index_sequence<Is...>) {
                    (verify_one<Is>(args), ...);
                }(std::make_index_sequence<Arity>{});
            }
        }
    }

private:
    template <class Arg>
    static raze_always_inline constexpr bool is_empty_arg(const Arg& arg) noexcept {
        using Raw = std::remove_cvref_t<Arg>;
        if constexpr (requires { typename Raw::unchecked_iterator_type; { arg.empty() } -> std::convertible_to<bool>; }) {
            if constexpr (std::forward_iterator<typename Raw::unchecked_iterator_type>)
                return arg.empty();
            else
                return false;
        }
        else if constexpr (std::ranges::forward_range<Raw> && requires { { arg.empty() } -> std::convertible_to<bool>; }) {
            return arg.empty();
        }
        else {
            return false;
        }
    }

    template <sizetype Index, class T>
    static raze_always_inline void verify_ptr(const T* ptr) noexcept {
        if constexpr (get<Index> > 1)
            raze_debug_assert(reinterpret_cast<std::uintptr_t>(ptr) % get<Index> == 0);
    }

    template <sizetype Index, class Arg>
    static raze_always_inline void verify_one(const Arg& arg) noexcept {
        if constexpr (get<Index> > 1) {
            if constexpr (std::is_pointer_v<Arg>) {
                verify_ptr<Index>(arg);
            }
            else if constexpr (std::contiguous_iterator<Arg>) {
                verify_ptr<Index>(std::to_address(arg));
            }
            else if constexpr (requires { std::remove_cvref_t<Arg>::to_raw_range(arg.ubegin(), arg.uend()); }) {
                verify_ptr<Index>(std::remove_cvref_t<Arg>::to_raw_range(arg.ubegin(), arg.uend()).first);
            }
            else if constexpr (requires { arg.ubegin(); }) {
                if constexpr (std::contiguous_iterator<std::remove_cvref_t<decltype(arg.ubegin())>>)
                    verify_ptr<Index>(std::to_address(arg.ubegin()));
            }
        }
    }
};

__RAZE_OPTIONS_NAMESPACE_END
#endif
