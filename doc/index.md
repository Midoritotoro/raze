# raze {#mainpage}

**raze** (<b>R</b>apid <b>A</b>lgorithms & <b>Z</b>ero-overhead abstractions <b>E</b>xtension) is a header-only C++20/C++23 library providing portable SIMD vectors (`raze::vx`), elementary & special SIMD/scalar math (`raze::math`), and vectorized STL-compatible algorithms (`raze::algorithm`) with automatic runtime ISA dispatch across fixed-width and Variable-Length Array (VLA) architectures.

---

### Key Capabilities

- **Zero-Configuration Runtime Dispatch:** Portable baseline builds (e.g., x86-64 `-O3` without `-mavx2` or ARMv8-A without `-march=...+sve`) automatically execute AVX2, AVX-512VBMI2, ARM SVE/SVE2, POWER10 VSX, or RISC-V RVV 1.0+Zba/Zbb kernels when supported by the host CPU.
- **Unified Fixed-Width & VLA Model:** Supports both compile-time vector types (`raze::vx::simd<T, fixed_abi<N>>`) and hardware-width-agnostic VLA execution (`ARM SVE`/`SVE2`, `RISC-V RVV 1.0`).
- **Orthogonal Options (`[...]`):** Customize unrolling (`unroll<N>`), buffer alignments (`aligned<N>`), per-compiler execution strategy (`strategy<...>`), type promotion (`strict_types`), maximum SIMD width (`max_width<Bits>`), compact/small-range codegen (`compact`, `small`/`small_range`), native-path bypass (`no_native`), buffer non-aliasing (`restrict`), software prefetching (`prefetch` / `prefetch<N>`), 3-anchor search (`mid_anchor`), branchless vs branch-skipping compaction (`dense`/`sparse`), FP re-association / strict IEEE-754 (`associative` — auto-enabled under `-ffast-math` / `/fp:fast`, overridden by `strict`), compiler auto-vectorization (`fautovec`), static baseline (`fstatic`), scalar sequential fallback (`fscalar`), and multi-threaded parallel execution (`par`, `threads<N>` / `threads(n)`, `grain_size<N>` / `grain_size(n)`, `pool(p)`).

---

### Quick Start & CMake Integration

`raze` is a header-only library requiring **CMake 3.28+** and a **C++20** (or **C++23** recommended) compiler. It exposes a single interface target `raze::raze`:

#### Option 1: `FetchContent`
```cmake
include(FetchContent)

FetchContent_Declare(
    raze
    GIT_REPOSITORY https://github.com/Midoritotoro/raze.git
    GIT_TAG        main
)
FetchContent_MakeAvailable(raze)

target_link_libraries(your_target PRIVATE raze::raze)
```

#### Option 2: Installed Package (`find_package`)
```cmake
find_package(raze REQUIRED)
target_link_libraries(your_target PRIVATE raze::raze)
```

#### Headers & Build Flags

| Category | Umbrella Header | Granular Headers (Faster Builds) |
| :--- | :--- | :--- |
| **Algorithms** | `<raze/algorithm/Algorithm.h>` | e.g. `<raze/algorithm/find/Find.h>`, `<raze/algorithm/transform/Transform.h>` |
| **SIMD (`raze::vx`)** | `<raze/vx/Algorithm.h>` | `<raze/vx/Simd.h>`, `<raze/vx/Mask.h>`, `<raze/vx/DynamicSimd.h>` |
| **Math (`raze::math`)** | `<raze/math/Math.h>` | `<raze/math/BitCast.h>` |
| **Meta (`raze::meta`)** | `<raze/meta/Meta.h>` | `<raze/meta/Tuple.h>`, `<raze/meta/Expr.h>`, `<raze/meta/EvalExpr.h>` |
| **Concurrency (`raze::concurrency`)** | `<raze/concurrency/Concurrency.h>` | `<raze/concurrency/ThreadPool.h>`, `<raze/concurrency/Thread.h>`, `<raze/concurrency/SpinLatch.h>` |
| **Options (`raze::options`)** | `<raze/options/Options.h>` | Included automatically by algorithm/`vx`/`math` headers |

> [!TIP]
> **Choosing compiler flags:** Compile with plain `-std=c++23 -O3` for portable multi-ISA binaries. If you build exclusively for one server (`-march=native`), attach `[raze::options::fstatic]` at hot short-range call sites or define `-DRAZE_NO_AUTO_MULTITARGET` to eliminate indirect dispatch and speed up compilation (see @ref build_macros_guide).

### Example
```cpp
#include <array>
#include <iostream>
#include <raze/algorithm/Algorithm.h>
#include <raze/math/Math.h>
#include <raze/vx/Algorithm.h>

int main() {
    // 1. Fixed-width SIMD vector with brace initialization
    using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
    const V x{1.0f, 2.0f, 3.0f, 4.0f};
    const V y{10.0f, 20.0f, 30.0f, 40.0f};
    const auto r = raze::math::fma(2.0f, x, y);

    std::cout << "vx fma   : ";
    for (int i = 0; i < V::size(); ++i)
        std::cout << r[i] << (i + 1 < V::size() ? ' ' : '\n');

    // 2. Runtime-dispatched algorithm over contiguous ranges
    std::array<int, 5> src{10, 20, 30, 40, 50};
    auto it = raze::algorithm::find(src, 30);
    std::cout << "found idx: " << (it - src.begin()) << '\n';
}
```

Possible output:
```text
vx fma   : 12 24 36 48
found idx: 2
```

---

### Documentation Map

#### Core Guides & Deep Dives
- @ref dynamic_dispatch — execution tiers, multi-pass vs single-pass dispatchers, and runtime ISA selection.
- @ref vectorization_semantics — `unseq` / `fscalar` execution policies, `fautovec`, `native_tag`, and `constexpr` evaluation rules.
- @ref codegen_examples — real C++ to ASM benchmarks on GCC 14, Clang 18, Intel ICPX, and MSVC (x86-64, ARM64 SVE, RISC-V RVV), including option modifier codegen diffs.
- @ref simd_and_abi — `simd`, `simd_mask`, `dsimd`, ABI descriptors (`fixed_abi`, `native_abi`, `runtime_abi`), and `{...}` initialization vs triviality.
- @ref options_and_ast — `aligned`, `strict_types`, `unroll`, `strategy`, parallel scheduling (`par`, `threads`, `grain_size`, `pool`), `meta::ast_pack` capture rules, and compile-time `RAZE_*` macros.
- @ref math_precision — accuracy, rounding modes (`round` vs `nearest`), `math::raw`, FMA fusion, and IEEE-754 special values.
- @ref cookbook_and_troubleshooting — practical end-to-end SIMD/VLA recipes, compile-time vectorizability checks, and troubleshooting FAQ.
- @ref building_and_benchmarking — CMake options, presets, QEMU cross-testing, `PlotBenchmarks.py`, Termux benchmarks, and building Doxygen docs.
- @ref pitfalls_and_edge_cases — non-obvious differences between `math`/`vx`, mask caveats, `safe` loads/stores, FP non-associativity, and VLA rules.
- @ref mask_semantics — vector masks (`[m]`, `[m, src]`) and scalar `bool` conditions (`[cond]`, `[cond, fallback]`).
- @ref meta_and_utilities — `raze::meta::tuple` (ABI, views, algorithms, ASM), core type aliases (`<raze/Types.h>`), and `raze::arch::ProcessorFeatures`.
- @ref concurrency_guide — `raze::concurrency` architecture, `thread_pool`, custom task graphs, latches, affinity, and `RAZE_NO_THREADS`.
- @ref algorithm_matrix — source-verified vectorization, `par`, `aligned<Ns...>`, RVV `LMUL`, and option matrix across all 21 algorithm categories.
- @ref supported_arch & @ref supported_compilers — hardware ISAs, VLA vs fixed-width execution, and toolchain support.

#### Reference Modules
- @ref raze_algo — all STL-compatible vectorized algorithms.
- @ref raze_vx — fixed-width & VLA SIMD operations (construction, arithmetic, bitwise, memory, shuffles, reductions).
- @ref raze_vx_options — compile-time modifiers for `raze::vx` functors (`aligned`, `safe`, `unsafe`, `not_null`, `uniform`, `saturated`, `ignore_unsupported`).
- @ref raze_options — option decorators (`fscalar`, `fstatic`, `fautovec`, `max_width`, `aligned`, `unroll`, `strict_types`, `compact`, `mid_anchor`, `prefetch`, `restrict`, `associative`, `strict`, `dense`/`sparse`, `small`/`small_range`, `no_native`, `strategy`, `par`, `threads`, `grain_size`, `pool`).
- @ref raze_math — SIMD & scalar mathematical functions.
- @ref raze_meta — compile-time utilities, tags, and `raze::meta::tuple`.
- @ref raze_concurrency — `thread_pool`, `thread`, `inline_task`, `work_stealing_deque`, `mpmc_queue`, and latches.

