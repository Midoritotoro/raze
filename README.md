<p align="center">
  <img src="doc/assets/raze-banner.png" width="200" alt="RAZE logo"/>
</p>

# raze

**Rapid Algorithms & Zero-overhead Abstractions Extension** — a header-only **C++20 / C++23** library providing portable fixed-width and Variable-Length Array (VLA) SIMD vectors (`raze::vx`), scalar/vector mathematics (`raze::math`), compile-time aggregate tuple utilities (`raze::meta`), and runtime-dispatched STL-compatible algorithms (`raze::algorithm`).

[![Documentation](https://img.shields.io/badge/docs-GitHub%20Pages-blue)](https://midoritotoro.github.io/raze/)

📖 **Online Documentation:** https://midoritotoro.github.io/raze/

## Key Features

- **Zero-Configuration Runtime ISA Dispatch:** Portable baseline builds (such as `x86-64 -O3` without `-mavx2` or ARMv8-A without `+sve`) automatically execute AVX2+FMA3, AVX-512VBMI2, ARM SVE/SVE2, POWER10 VSX, or RISC-V RVV 1.0+Zba/Zbb kernels when supported by the host CPU.
- **Unified Fixed-Width & VLA Model:** Expressive `raze::vx::simd<T, fixed_abi<N>>` and width-agnostic `raze::vx::dsimd<T>` / `dmask<T>` behind one interface.
- **Orthogonal Compile-Time Options (`[...]`):** Attach `unroll<N>`, `aligned<Ns...>`, per-compiler `strategy<...>`, `strict_types`, `fautovec`, `fstatic`, or `fscalar` without changing call-site signatures.
- **Expression AST Capture:** Pure generic lambdas over `raze::vx` and `raze::math` primitives lower into stateless `meta::ast_pack` ASTs for multi-target dispatch across ISAs.

## Quick Example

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
