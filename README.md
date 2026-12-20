<p align="center">
  <img src="doc/assets/raze-banner.png" width="200" alt="RAZE logo"/>
</p>

# raze

**Rapid Algorithms & Zero-overhead Abstractions Extension** — a header-only **C++20 / C++23** library combining portable fixed-width and Variable-Length Array (VLA) SIMD (`raze::vx`), vector/scalar math (`raze::math`), compile-time tuples & expression ASTs (`raze::meta`), cross-platform work-stealing concurrency (`raze::concurrency`), and runtime-dispatched STL-compatible algorithms (`raze::algorithm`).

[![Documentation](https://img.shields.io/badge/docs-GitHub%20Pages-blue)](https://midoritotoro.github.io/raze/)

📖 **Online Documentation:** https://midoritotoro.github.io/raze/

## At a Glance

Write one generic lambda and compile with plain `-O3` — no `-mavx2`, no `+sve`, no OpenMP pragmas, and no hand-written thread boilerplate:

```cpp
#include <iostream>
#include <vector>
#include <raze/algorithm/transform/Transform.h>
#include <raze/math/Math.h>

int main() {
    std::vector<float> a{1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
    std::vector<float> b{10.0f, 20.0f, 30.0f, 40.0f, 50.0f};
    std::vector<float> out(a.size());
    const float alpha = 2.0f;

    auto kernel = [alpha](auto x, auto y) noexcept {
        return raze::math::fma(alpha, x, y);
    };

    // 1. Plain -O3: auto-dispatched to AVX-512 / AVX2+FMA3 / SVE2 VLA / RVV 1.0 VLA
    raze::algorithm::transform(a, b, out.data(), kernel);

    // 2. Add [par] for multi-threaded SIMD/VLA across a work-stealing thread pool
    raze::algorithm::transform[raze::options::par](a, b, out.data(), kernel);

    // 3. Tune threads/grain_size at compile time (<N>) or runtime ((n)) — implies par
    //    Also supports custom pools via [raze::options::pool(custom_pool)]
    const raze::sizetype chunk = 2048;
    raze::algorithm::transform[raze::options::threads<4>]
                              [raze::options::grain_size(chunk)](a, b, out.data(), kernel);

    for (float v : out) std::cout << v << ' ';
    std::cout << '\n';
}
```

Possible output:
```text
12 24 36 48 60
```

**One portable `-O3` build →**

| Target | What `raze` runs automatically |
| :--- | :--- |
| **x86-64** | Runtime dispatch across `SSE2` ↔ `SSE4.2` ↔ `AVX2+FMA3` ↔ `AVX-512` (`AVX-512VBMI2`) |
| **ARM64** | Runtime dispatch across `NEON` ↔ `SVE` ↔ `SVE2` hardware VLA |
| **RISC-V** | Width-agnostic `RVV 1.0` VLA (`vsetvli` loop & masked tail; `RVV10_B` dispatch on Clang) |
| **Multi-core** | Just add `[options::par]` — work-stealing `thread_pool` with full SIMD/VLA inside every chunk |

See real emitted assembly in [Real C++ to ASM Codegen Examples](doc/CodegenExamples.dox).

## Key Features

- **Zero-Configuration Runtime ISA Dispatch:** Portable baseline builds automatically select the fastest kernel supported by the host CPU — AVX2+FMA3, AVX-512VBMI2, ARM SVE/SVE2, POWER10 VSX, or RISC-V RVV 1.0+Zba/Zbb.
- **Arbitrary Lambdas on Fixed-Width & VLA:** Pure generic lambdas over `raze::vx` and `raze::math` capture into stateless `meta::ast_pack` ASTs and lower cleanly to both fixed-width SIMD and predicated VLA loops across every ISA pass.
- **One-Bracket Multi-Threading (`raze::concurrency`):** Attach `[options::par]` for `par_unseq` execution, or tune directly with `threads<N>` / `threads(n)`, `grain_size<N>` / `grain_size(n)`, and custom `pool(p)` (all imply `par`; tiny ranges, `constexpr`, and `-DRAZE_NO_THREADS` fall back cleanly to the calling thread).
- **Orthogonal Options (`[...]`):** Compose `unroll<N>`, `aligned<Ns...>`, per-compiler `strategy<...>`, `strict_types`, `fautovec`, `fstatic`, and `fscalar` freely without changing call-site signatures.
- **Explicit Portable SIMD & Math:** `raze::vx::simd<T, fixed_abi<N>>` / `dsimd<T>` / `dmask<T>` with triviality-preserving `{...}` brace initialization, plus SIMD/scalar `raze::math` kernels.

## Supported Architectures & Compilers

| Architecture | Instruction Sets | Dispatch / Execution Model |
| :--- | :--- | :--- |
| **x86 / x86-64** | SSE2–SSE4.2, AVX, AVX2, FMA3, AVX-512 (F/BW/DQ/VL/CD/VBMI/VBMI2) | Runtime Multi-Target (GCC/Clang/ICPX) & Inline CPUID (MSVC) |
| **ARM64 (AArch64)** | NEON, SVE, SVE2 | Runtime NEON ↔ SVE ↔ SVE2 & hardware VLA |
| **RISC-V (RV64/RV32)** | RVV 1.0 (`V`), Zba / Zbb (`RVV10_B`) | Static VLA (GCC) & VLA + Runtime `RVV10` ↔ `RVV10_B` (Clang 17+) |
| **PowerPC (ppc64le)** | AltiVec, VSX (POWER7–POWER10) | Runtime VSX Multi-Target (Clang) / Baseline `-mcpu` (GCC) |
| **WebAssembly** | Wasm SIMD128 | Compile-time (`-msimd128`) |

- **Compilers:** GCC 11+, Clang 12+ (tested up to Clang 21), MSVC VS 2022 (19.30+), Clang-CL 14+, Intel ICPX 2024.0+, AMD AOCC 4.0+, NVIDIA `nvc++` 23.0+, Emscripten 3.1+.
- **C++20 vs C++23:** C++23 enables multi-argument `operator[...]` (e.g., `vx::load<V>[mask, alt](ptr)`); under strict C++20, chain brackets (`vx::load<V>[mask][alt](ptr)`).

## CMake Integration

Requires **CMake 3.28+** and a **C++20** (or **C++23** recommended) compiler. Exposes header-only interface target `raze::raze`.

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

Or via an installed package:

```cmake
find_package(raze REQUIRED)
target_link_libraries(your_target PRIVATE raze::raze)
```

| Category | Umbrella Header | Granular Headers |
| :--- | :--- | :--- |
| **Algorithms** | `<raze/algorithm/Algorithm.h>` | `<raze/algorithm/find/Find.h>`, `<raze/algorithm/transform/Transform.h>`, ... |
| **SIMD (`raze::vx`)** | `<raze/vx/Algorithm.h>` | `<raze/vx/Simd.h>`, `<raze/vx/Mask.h>`, `<raze/vx/DynamicSimd.h>` |
| **Math (`raze::math`)** | `<raze/math/Math.h>` | `<raze/math/BitCast.h>` |
| **Concurrency (`raze::concurrency`)** | `<raze/concurrency/Concurrency.h>` | `<raze/concurrency/ThreadPool.h>`, `<raze/concurrency/Thread.h>`, `<raze/concurrency/SpinLatch.h>` |
| **Metaprogramming** | `<raze/meta/Meta.h>` | `<raze/meta/Tuple.h>`, `<raze/meta/Expr.h>` |
| **Options / Types** | `<raze/options/Options.h>` | `<raze/Types.h>` |

## Building Tests, Benchmarks & Docs

Presets for Windows, Linux, cross-compilation (QEMU ARM64 / RISC-V / ppc64le), and benchmarks are defined in [CMakePresets.json](CMakePresets.json):

```bash
# Clone with Google Benchmark submodule if running benchmarks
git clone --recursive https://github.com/Midoritotoro/raze.git

# Run unit tests (example Linux GCC preset)
cmake --preset Linux-GCC-Release
cmake --build --preset Linux-GCC-Release --target algorithm.order.ReverseTest
ctest --preset Linux-GCC-Release --output-on-failure -R ReverseTest

# Run benchmarks & generate comparison plots vs std
python benchmarks/tools/PlotBenchmarks.py --build --targets FindBenchmark --compilers gcc clang --suffix portable

# Build Doxygen HTML documentation
cd doc && doxygen Doxyfile
```

## Documentation

Online API & User Guide (GitHub Pages): **https://midoritotoro.github.io/raze/**

- [Documentation Entry Point](doc/index.md)
- [Dynamic ISA Dispatch & Execution Tiers](doc/DynamicDispatch.dox)
- [Execution Policies & Vectorization Semantics](doc/VectorizationSemantics.dox)
- [Real C++ to ASM Codegen Examples](doc/CodegenExamples.dox)
- [SIMD Types, ABIs & Triviality](doc/SimdAndAbi.dox)
- [Options, Expression AST & Build Macros](doc/OptionsAndAst.dox)
- [Math Precision, Rounding & Special Values](doc/MathPrecision.dox)
- [Cookbook & Troubleshooting](doc/CookbookAndTroubleshooting.dox)
- [Building, Testing & Benchmarking](doc/BuildingAndBenchmarking.dox)
- [Non-Obvious Behavior, Caveats & Edge Cases](doc/PitfallsAndEdgeCases.dox)
- [Metaprogramming Tuple, Core Types & CPU Detection](doc/MetaAndUtilities.dox)
- [Supported Architectures](doc/SupportedArch.dox) & [Supported Compilers](doc/SupportedCompilers.dox)
