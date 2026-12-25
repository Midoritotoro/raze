#pragma once

// Pre-include intrinsics and standard library headers outside __RAZE_PUSH_TARGET
// so std:: entities do not inherit per-target SIMD attributes.
#if defined(raze_processor_x86)
#  include <immintrin.h>
#elif defined(raze_processor_arm_64)
#  if defined(__ARM_NEON) || defined(__ARM_NEON__) || (defined(_M_ARM64) && defined(raze_cpp_msvc_only))
#    include <arm_neon.h>
#  endif
#  if (defined(raze_cpp_gnu) || defined(raze_cpp_clang)) && __has_include(<arm_sve.h>)
#    include <arm_sve.h>
#    if __has_include(<arm_neon_sve_bridge.h>)
#      include <arm_neon_sve_bridge.h>
#    endif
#  endif
#elif defined(raze_processor_power) && defined(__ALTIVEC__)
#  include <altivec.h>
#  undef vector
#  undef pixel
#  undef bool
#elif defined(raze_processor_riscv) && defined(__riscv_vector)
#  include <riscv_vector.h>
#elif defined(raze_processor_wasm) && defined(__wasm_simd128__)
#  include <wasm_simd128.h>
#endif
#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <climits>
#include <cmath>
#include <compare>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <initializer_list>
#include <iosfwd>
#include <iterator>
#include <limits>
#include <memory>
#include <numeric>
#include <optional>
#include <ranges>
#include <span>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/arch/CpuId.h>
#include <src/raze/arch/ProcessorFeatures.h>
#include <src/raze/vx/Config.h>

#if (defined(raze_cpp_clang) || defined(raze_cpp_gnu)) && \
    (defined(raze_processor_x86) || \
     (defined(raze_processor_power) && RAZE_HAS_VSX_SUPPORT) || \
     (defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT && !RAZE_SVE_FIXED_VLEN && __has_include(<arm_sve.h>) && __has_include(<arm_neon_sve_bridge.h>)) || \
     (defined(raze_processor_riscv) && defined(raze_cpp_clang) && RAZE_HAS_RVV_SUPPORT)) && \
    !defined(RAZE_NO_AUTO_MULTITARGET)
#  define RAZE_AUTO_MULTITARGET_ENABLED 1
#else
#  define RAZE_AUTO_MULTITARGET_ENABLED 0
#endif

#if defined(raze_processor_x86)

#  if defined(__BMI__) && defined(__BMI2__) && defined(__LZCNT__) && defined(__POPCNT__)
#    define __RAZE_STATIC_BITMANIP 1
#  else
#    define __RAZE_STATIC_BITMANIP 0
#  endif
#  if defined(__POPCNT__)
#    define __RAZE_STATIC_POPCNT 1
#  else
#    define __RAZE_STATIC_POPCNT 0
#  endif
#  define __RAZE_STATIC_VBMI2           (RAZE_HAS_AVX512VBMI2_SUPPORT && RAZE_HAS_AVX512VL_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT && RAZE_HAS_AVX512CD_SUPPORT && RAZE_HAS_FMA3_SUPPORT && __RAZE_STATIC_BITMANIP)
#  define __RAZE_STATIC_AVX512          (__RAZE_STATIC_VBMI2 || (RAZE_HAS_AVX512F_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT && RAZE_HAS_AVX512VL_SUPPORT && RAZE_HAS_AVX512CD_SUPPORT && RAZE_HAS_FMA3_SUPPORT && __RAZE_STATIC_BITMANIP))
#  define __RAZE_STATIC_AVX2_FAST_BMI2  (__RAZE_STATIC_AVX512 || (RAZE_HAS_AVX2_SUPPORT && RAZE_HAS_FMA3_SUPPORT && RAZE_HAS_FAST_BMI2_SUPPORT && __RAZE_STATIC_BITMANIP))
#  define __RAZE_STATIC_AVX2            (__RAZE_STATIC_AVX2_FAST_BMI2 || (RAZE_HAS_AVX2_SUPPORT && RAZE_HAS_FMA3_SUPPORT && __RAZE_STATIC_BITMANIP))
#  define __RAZE_STATIC_SSE42           (__RAZE_STATIC_AVX2 || (RAZE_HAS_SSE42_SUPPORT && __RAZE_STATIC_POPCNT))

#  if !defined(RAZE_DISABLE_SSE2) && !__RAZE_STATIC_SSE42
#    define __RAZE_RUN_SSE2 1
#  else
#    define __RAZE_RUN_SSE2 0
#  endif

#  if !defined(RAZE_DISABLE_SSE42) && !__RAZE_STATIC_AVX2
#    define __RAZE_RUN_SSE42 1
#  else
#    define __RAZE_RUN_SSE42 0
#  endif

#  if !defined(RAZE_DISABLE_AVX2) && !__RAZE_STATIC_AVX2_FAST_BMI2
#    define __RAZE_RUN_AVX2FMA3 1
#  else
#    define __RAZE_RUN_AVX2FMA3 0
#  endif

#  if !defined(RAZE_DISABLE_AVX2) && !defined(RAZE_DISABLE_AVX2FASTBMI2) && !__RAZE_STATIC_AVX512
#    if __RAZE_STATIC_AVX2_FAST_BMI2 || defined(RAZE_ENABLE_AVX2FASTBMI2)
#      define __RAZE_RUN_AVX2FASTBMI2_ALWAYS 1
#      define __RAZE_CAN_OPT_IN_AVX2FASTBMI2 0
#    else
#      define __RAZE_RUN_AVX2FASTBMI2_ALWAYS 0
#      define __RAZE_CAN_OPT_IN_AVX2FASTBMI2 1
#    endif
#  else
#    define __RAZE_RUN_AVX2FASTBMI2_ALWAYS 0
#    define __RAZE_CAN_OPT_IN_AVX2FASTBMI2 0
#  endif

#  if !defined(RAZE_DISABLE_AVX512) && !__RAZE_STATIC_VBMI2
#    define __RAZE_RUN_AVX512VLBWDQ 1
#  else
#    define __RAZE_RUN_AVX512VLBWDQ 0
#  endif

#  if !defined(RAZE_DISABLE_AVX512) && !defined(RAZE_DISABLE_AVX512VBMI2)
#    define __RAZE_RUN_AVX512VBMI2VLDQ 1
#  else
#    define __RAZE_RUN_AVX512VBMI2VLDQ 0
#  endif

#else
#  define __RAZE_RUN_SSE2                0
#  define __RAZE_RUN_SSE42               0
#  define __RAZE_RUN_AVX2FMA3            0
#  define __RAZE_RUN_AVX2FASTBMI2_ALWAYS 0
#  define __RAZE_CAN_OPT_IN_AVX2FASTBMI2 0
#  define __RAZE_RUN_AVX512VLBWDQ        0
#  define __RAZE_RUN_AVX512VBMI2VLDQ     0
#endif

#if defined(raze_processor_power) && RAZE_HAS_VSX_SUPPORT
#  define __RAZE_STATIC_VSX_P10  (RAZE_HAS_VSX_P10_SUPPORT)
#  define __RAZE_STATIC_VSX_P9   (__RAZE_STATIC_VSX_P10 || RAZE_HAS_VSX_P9_SUPPORT)
#  define __RAZE_STATIC_VSX_P8   (__RAZE_STATIC_VSX_P9  || RAZE_HAS_VSX_P8_SUPPORT)

#  if !defined(RAZE_DISABLE_VSX) && !__RAZE_STATIC_VSX_P8
#    define __RAZE_RUN_VSX 1
#  else
#    define __RAZE_RUN_VSX 0
#  endif

#  if !defined(RAZE_DISABLE_VSX_P8) && !__RAZE_STATIC_VSX_P9
#    define __RAZE_RUN_VSX_P8 1
#  else
#    define __RAZE_RUN_VSX_P8 0
#  endif

#  if !defined(RAZE_DISABLE_VSX_P9) && !__RAZE_STATIC_VSX_P10
#    define __RAZE_RUN_VSX_P9 1
#  else
#    define __RAZE_RUN_VSX_P9 0
#  endif

#  if !defined(RAZE_DISABLE_VSX_P10)
#    define __RAZE_RUN_VSX_P10 1
#  else
#    define __RAZE_RUN_VSX_P10 0
#  endif
#else
#  define __RAZE_RUN_VSX     0
#  define __RAZE_RUN_VSX_P8  0
#  define __RAZE_RUN_VSX_P9  0
#  define __RAZE_RUN_VSX_P10 0
#endif

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT && !RAZE_SVE_FIXED_VLEN && \
    __has_include(<arm_sve.h>) && __has_include(<arm_neon_sve_bridge.h>)
#  define __RAZE_STATIC_SVE2 (RAZE_HAS_SVE2_SUPPORT)
#  define __RAZE_STATIC_SVE  (__RAZE_STATIC_SVE2 || RAZE_HAS_SVE_SUPPORT)

#  if !defined(RAZE_DISABLE_NEON) && !__RAZE_STATIC_SVE
#    define __RAZE_RUN_NEON 1
#  else
#    define __RAZE_RUN_NEON 0
#  endif

#  if !defined(RAZE_DISABLE_SVE) && !__RAZE_STATIC_SVE2
#    define __RAZE_RUN_SVE 1
#  else
#    define __RAZE_RUN_SVE 0
#  endif

#  if !defined(RAZE_DISABLE_SVE2)
#    define __RAZE_RUN_SVE2 1
#  else
#    define __RAZE_RUN_SVE2 0
#  endif
#else
#  define __RAZE_RUN_NEON 0
#  define __RAZE_RUN_SVE  0
#  define __RAZE_RUN_SVE2 0
#endif

#if defined(raze_processor_riscv) && defined(raze_cpp_clang) && RAZE_HAS_RVV_SUPPORT
#  define __RAZE_STATIC_RVV10_B (RAZE_HAS_RVV_B_SUPPORT)

#  if !defined(RAZE_DISABLE_RVV10) && !__RAZE_STATIC_RVV10_B
#    define __RAZE_RUN_RVV10 1
#  else
#    define __RAZE_RUN_RVV10 0
#  endif

#  if !defined(RAZE_DISABLE_RVV10_B)
#    define __RAZE_RUN_RVV10_B 1
#  else
#    define __RAZE_RUN_RVV10_B 0
#  endif
#else
#  define __RAZE_RUN_RVV10   0
#  define __RAZE_RUN_RVV10_B 0
#endif

#if defined(raze_processor_x86)
#  if (__RAZE_RUN_SSE2 + __RAZE_RUN_SSE42 + __RAZE_RUN_AVX2FMA3 + __RAZE_RUN_AVX2FASTBMI2_ALWAYS + __RAZE_RUN_AVX512VLBWDQ + __RAZE_RUN_AVX512VBMI2VLDQ) == 1 && !__RAZE_CAN_OPT_IN_AVX2FASTBMI2
#    define __RAZE_SINGLE_TARGET 1
#  else
#    define __RAZE_SINGLE_TARGET 0
#  endif
#elif defined(raze_processor_arm_64) && (__RAZE_RUN_NEON + __RAZE_RUN_SVE + __RAZE_RUN_SVE2) > 0
#  if (__RAZE_RUN_NEON + __RAZE_RUN_SVE + __RAZE_RUN_SVE2) == 1
#    define __RAZE_SINGLE_TARGET 1
#  else
#    define __RAZE_SINGLE_TARGET 0
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VSX_SUPPORT
#  if (__RAZE_RUN_VSX + __RAZE_RUN_VSX_P8 + __RAZE_RUN_VSX_P9 + __RAZE_RUN_VSX_P10) == 1
#    define __RAZE_SINGLE_TARGET 1
#  else
#    define __RAZE_SINGLE_TARGET 0
#  endif
#elif defined(raze_processor_riscv) && (__RAZE_RUN_RVV10 + __RAZE_RUN_RVV10_B) > 0
#  if (__RAZE_RUN_RVV10 + __RAZE_RUN_RVV10_B) == 1
#    define __RAZE_SINGLE_TARGET 1
#  else
#    define __RAZE_SINGLE_TARGET 0
#  endif
#else
#  define __RAZE_SINGLE_TARGET 1
#endif

#if __RAZE_RUN_AVX512VBMI2VLDQ
#  define __RAZE_CHOOSE_AVX512VBMI2VLDQ(fn) &N_AVX512VBMI2VLDQ::fn
#  define __RAZE_NS_AVX512VBMI2VLDQ ::raze::N_AVX512VBMI2VLDQ
#else
#  define __RAZE_CHOOSE_AVX512VBMI2VLDQ(fn) nullptr
#  define __RAZE_NS_AVX512VBMI2VLDQ ::raze
#endif

#if __RAZE_RUN_AVX512VLBWDQ
#  define __RAZE_CHOOSE_AVX512VLBWDQ(fn) &N_AVX512VLBWDQ::fn
#  define __RAZE_NS_AVX512VLBWDQ ::raze::N_AVX512VLBWDQ
#else
#  define __RAZE_CHOOSE_AVX512VLBWDQ(fn) nullptr
#  define __RAZE_NS_AVX512VLBWDQ __RAZE_NS_AVX512VBMI2VLDQ
#endif

#if __RAZE_RUN_AVX2FASTBMI2_ALWAYS
#  define __RAZE_LAST_RUN_AVX2FASTBMI2 1
#  define __RAZE_CHOOSE_AVX2FASTBMI2(fn) &N_AVX2FASTBMI2::fn
#  define __RAZE_NS_AVX2FASTBMI2_BASE ::raze::N_AVX2FASTBMI2
#else
#  define __RAZE_LAST_RUN_AVX2FASTBMI2 0
#  define __RAZE_CHOOSE_AVX2FASTBMI2(fn) nullptr
#  define __RAZE_NS_AVX2FASTBMI2_BASE __RAZE_NS_AVX512VLBWDQ
#endif

#if __RAZE_RUN_AVX2FMA3
#  define __RAZE_CHOOSE_AVX2FMA3(fn) &N_AVX2FMA3::fn
#  define __RAZE_NS_AVX2FMA3 ::raze::N_AVX2FMA3
#else
#  define __RAZE_CHOOSE_AVX2FMA3(fn) nullptr
#  define __RAZE_NS_AVX2FMA3 __RAZE_NS_AVX2FASTBMI2_BASE
#endif

#if __RAZE_RUN_SSE42
#  define __RAZE_CHOOSE_SSE42(fn) &N_SSE42::fn
#  define __RAZE_NS_SSE42 ::raze::N_SSE42
#else
#  define __RAZE_CHOOSE_SSE42(fn) nullptr
#  define __RAZE_NS_SSE42 __RAZE_NS_AVX2FMA3
#endif

#if __RAZE_RUN_SSE2
#  define __RAZE_CHOOSE_SSE2(fn) &N_SSE2::fn
#  define __RAZE_NS_SSE2 ::raze::N_SSE2
#else
#  define __RAZE_CHOOSE_SSE2(fn) nullptr
#  define __RAZE_NS_SSE2 __RAZE_NS_SSE42
#endif

#if __RAZE_RUN_VSX_P10
#  define __RAZE_CHOOSE_VSX_P10(fn) &N_VSX_P10::fn
#  define __RAZE_NS_VSX_P10 ::raze::N_VSX_P10
#else
#  define __RAZE_CHOOSE_VSX_P10(fn) nullptr
#  define __RAZE_NS_VSX_P10 ::raze
#endif

#if __RAZE_RUN_VSX_P9
#  define __RAZE_CHOOSE_VSX_P9(fn) &N_VSX_P9::fn
#  define __RAZE_NS_VSX_P9 ::raze::N_VSX_P9
#else
#  define __RAZE_CHOOSE_VSX_P9(fn) nullptr
#  define __RAZE_NS_VSX_P9 __RAZE_NS_VSX_P10
#endif

#if __RAZE_RUN_VSX_P8
#  define __RAZE_CHOOSE_VSX_P8(fn) &N_VSX_P8::fn
#  define __RAZE_NS_VSX_P8 ::raze::N_VSX_P8
#else
#  define __RAZE_CHOOSE_VSX_P8(fn) nullptr
#  define __RAZE_NS_VSX_P8 __RAZE_NS_VSX_P9
#endif

#if __RAZE_RUN_VSX
#  define __RAZE_CHOOSE_VSX(fn) &N_VSX::fn
#  define __RAZE_NS_VSX ::raze::N_VSX
#else
#  define __RAZE_CHOOSE_VSX(fn) nullptr
#  define __RAZE_NS_VSX __RAZE_NS_VSX_P8
#endif

#if __RAZE_RUN_SVE2
#  define __RAZE_CHOOSE_SVE2(fn) &N_SVE2::fn
#  define __RAZE_NS_SVE2 ::raze::N_SVE2
#else
#  define __RAZE_CHOOSE_SVE2(fn) nullptr
#  define __RAZE_NS_SVE2 ::raze
#endif

#if __RAZE_RUN_SVE
#  define __RAZE_CHOOSE_SVE(fn) &N_SVE::fn
#  define __RAZE_NS_SVE ::raze::N_SVE
#else
#  define __RAZE_CHOOSE_SVE(fn) nullptr
#  define __RAZE_NS_SVE __RAZE_NS_SVE2
#endif

#if __RAZE_RUN_NEON
#  define __RAZE_CHOOSE_NEON(fn) &N_NEON::fn
#  define __RAZE_NS_NEON ::raze::N_NEON
#else
#  define __RAZE_CHOOSE_NEON(fn) nullptr
#  define __RAZE_NS_NEON __RAZE_NS_SVE
#endif

#if __RAZE_RUN_RVV10_B
#  define __RAZE_CHOOSE_RVV10_B(fn) &N_RVV10_B::fn
#  define __RAZE_NS_RVV10_B ::raze::N_RVV10_B
#else
#  define __RAZE_CHOOSE_RVV10_B(fn) nullptr
#  define __RAZE_NS_RVV10_B ::raze
#endif

#if __RAZE_RUN_RVV10
#  define __RAZE_CHOOSE_RVV10(fn) &N_RVV10::fn
#  define __RAZE_NS_RVV10 ::raze::N_RVV10
#else
#  define __RAZE_CHOOSE_RVV10(fn) nullptr
#  define __RAZE_NS_RVV10 __RAZE_NS_RVV10_B
#endif

#define __RAZE_TARGET_PRAGMA_IMPL(x) _Pragma(#x)
#if defined(raze_cpp_clang)
#  define __RAZE_PUSH_TARGET(s) __RAZE_TARGET_PRAGMA_IMPL(clang attribute push(__attribute__((target(s))), apply_to = function))
#  define __RAZE_POP_TARGET()   _Pragma("clang attribute pop")
#elif defined(raze_cpp_gnu)
#  define __RAZE_PUSH_TARGET(s) _Pragma("GCC push_options") __RAZE_TARGET_PRAGMA_IMPL(GCC target(s))
#  define __RAZE_POP_TARGET()   _Pragma("GCC pop_options")
#else
#  define __RAZE_PUSH_TARGET(s)
#  define __RAZE_POP_TARGET()
#endif

namespace raze::vx_dispatch_detail {

#if defined(raze_processor_x86)
constexpr inline std::array<bool, ::raze::arch::dispatch_tier_count> enabled_tiers = {
    __RAZE_RUN_AVX512VBMI2VLDQ     != 0,
    __RAZE_RUN_AVX512VLBWDQ        != 0,
    __RAZE_RUN_AVX2FASTBMI2_ALWAYS != 0,
    __RAZE_RUN_AVX2FMA3            != 0,
    __RAZE_RUN_SSE42               != 0,
    __RAZE_RUN_SSE2                != 0
};
#elif defined(raze_processor_arm_64)
constexpr inline std::array<bool, ::raze::arch::dispatch_tier_count> enabled_tiers = {
    __RAZE_RUN_SVE2 != 0,
    __RAZE_RUN_SVE  != 0,
    __RAZE_RUN_NEON != 0
};
#elif defined(raze_processor_power)
constexpr inline std::array<bool, ::raze::arch::dispatch_tier_count> enabled_tiers = {
    __RAZE_RUN_VSX_P10 != 0,
    __RAZE_RUN_VSX_P9  != 0,
    __RAZE_RUN_VSX_P8  != 0,
    __RAZE_RUN_VSX     != 0
};
#elif defined(raze_processor_riscv)
#  if defined(raze_cpp_clang) && defined(__riscv_vector)
constexpr inline std::array<bool, ::raze::arch::dispatch_tier_count> enabled_tiers = {
    __RAZE_RUN_RVV10_B != 0,
    __RAZE_RUN_RVV10   != 0
};
#  else
constexpr inline std::array<bool, ::raze::arch::dispatch_tier_count> enabled_tiers = { true };
#  endif
#else
constexpr inline std::array<bool, ::raze::arch::dispatch_tier_count> enabled_tiers = { true };
#endif

template <::raze::arch::ISA Tier>
inline bool supports_tier(u64 all) noexcept {
    constexpr u64 mask = ::raze::arch::tier_feature_mask(Tier);
    return (all & mask) == mask;
}

inline bool supports_avx512vbmi2vldq(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::AVX512VBMI2VLDQ>(all);
}

inline bool supports_sse42(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::SSE42>(all);
}

inline bool supports_avx2fma3(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::AVX2FMA3>(all);
}

inline bool supports_avx2fastbmi2(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::AVX2FASTBMI2>(all);
}

inline bool supports_avx512vlbwdq(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::AVX512VLBWDQ>(all);
}

inline bool supports_vsx_p10(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::VSX_P10>(all);
}

inline bool supports_vsx_p9(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::VSX_P9>(all);
}

inline bool supports_vsx_p8(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::VSX_P8>(all);
}

inline bool supports_vsx(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::VSX>(all);
}

inline bool supports_sve2(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::SVE2>(all);
}

inline bool supports_sve(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::SVE>(all);
}

inline bool supports_neon(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::NEON>(all);
}

inline bool supports_rvv10_b(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::RVV10_B>(all);
}

inline bool supports_rvv10(u64 all) noexcept {
    return supports_tier<::raze::arch::ISA::RVV10>(all);
}

template <class ExportTag, class Fn = typename ExportTag::FnPtr>
struct cached_fn;

template <class ExportTag, class R, class... Args>
struct cached_fn<ExportTag, R(*)(Args...) noexcept> {
    using Fn = R(*)(Args...) noexcept;
    static R init_and_call(Args... args) noexcept;

    static inline std::atomic<Fn> ptr{ &init_and_call };

    raze_always_inline R operator()(Args... args) const noexcept {
        if constexpr (ExportTag::is_single)
            return ExportTag::single()(static_cast<Args&&>(args)...);
        else
            return ptr.load(std::memory_order_relaxed)(static_cast<Args&&>(args)...);
    }
};

template <class ExportTag, class R, class... Args>
R cached_fn<ExportTag, R(*)(Args...) noexcept>::init_and_call(Args... args) noexcept {
    Fn chosen = ExportTag::resolve();
    ptr.store(chosen, std::memory_order_relaxed);
    return chosen(static_cast<Args&&>(args)...);
}

template <class ExportTag, class R, class... Args>
struct cached_fn<ExportTag, R(*)(Args...)> {
    using Fn = R(*)(Args...);
    static R init_and_call(Args... args);

    static inline std::atomic<Fn> ptr{ &init_and_call };

    raze_always_inline R operator()(Args... args) const {
        if constexpr (ExportTag::is_single)
            return ExportTag::single()(static_cast<Args&&>(args)...);
        else
            return ptr.load(std::memory_order_relaxed)(static_cast<Args&&>(args)...);
    }
};

template <class ExportTag, class R, class... Args>
R cached_fn<ExportTag, R(*)(Args...)>::init_and_call(Args... args) {
    Fn chosen = ExportTag::resolve();
    ptr.store(chosen, std::memory_order_relaxed);
    return chosen(static_cast<Args&&>(args)...);
}

} // namespace raze::vx_dispatch_detail

#define RAZE_BEFORE_NAMESPACE()
#define RAZE_AFTER_NAMESPACE()

#define RAZE_IMPORT_TARGET()                                    \
    namespace meta      = __RAZE_META_NS;                       \
    namespace options   = __RAZE_OPTIONS_NS;                    \
    namespace vx        = __RAZE_VX_NS;                         \
    namespace math      = __RAZE_MATH_NS;                       \
    namespace algorithm = __RAZE_ALGORITHM_NS

#if defined(raze_processor_power)
#  define RAZE_EXPORT(fn)                                                                      \
    struct _raze_export_##fn {                                                                 \
        static constexpr bool is_single = (__RAZE_SINGLE_TARGET != 0);                         \
        using FnPtr = decltype(                                                                \
            __RAZE_RUN_VSX_P10 ? __RAZE_CHOOSE_VSX_P10(fn) :                                   \
            __RAZE_RUN_VSX_P9  ? __RAZE_CHOOSE_VSX_P9(fn) :                                    \
            __RAZE_RUN_VSX_P8  ? __RAZE_CHOOSE_VSX_P8(fn) :                                    \
                                 __RAZE_CHOOSE_VSX(fn));                                       \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_VSX_P10) return __RAZE_CHOOSE_VSX_P10(fn);                \
            else if constexpr (__RAZE_RUN_VSX_P9) return __RAZE_CHOOSE_VSX_P9(fn);             \
            else if constexpr (__RAZE_RUN_VSX_P8) return __RAZE_CHOOSE_VSX_P8(fn);             \
            else return __RAZE_CHOOSE_VSX(fn);                                                 \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::u64 all = ::raze::arch::ProcessorFeatures::all();                    \
            if constexpr (__RAZE_RUN_VSX_P10) {                                                \
                if (::raze::vx_dispatch_detail::supports_vsx_p10(all))                         \
                    return __RAZE_CHOOSE_VSX_P10(fn);                                          \
            }                                                                                  \
            if constexpr (__RAZE_RUN_VSX_P9) {                                                 \
                if (::raze::vx_dispatch_detail::supports_vsx_p9(all))                          \
                    return __RAZE_CHOOSE_VSX_P9(fn);                                           \
            }                                                                                  \
            if constexpr (__RAZE_RUN_VSX_P8) {                                                 \
                if (::raze::vx_dispatch_detail::supports_vsx_p8(all))                          \
                    return __RAZE_CHOOSE_VSX_P8(fn);                                           \
            }                                                                                  \
            if constexpr (__RAZE_RUN_VSX) {                                                    \
                return __RAZE_CHOOSE_VSX(fn);                                                  \
            }                                                                                  \
            return single();                                                                   \
        }                                                                                      \
    }
#elif defined(raze_processor_arm_64)
#  define RAZE_EXPORT(fn)                                                                      \
    struct _raze_export_##fn {                                                                 \
        static constexpr bool is_single = (__RAZE_SINGLE_TARGET != 0);                         \
        using FnPtr = decltype(                                                                \
            __RAZE_RUN_SVE2 ? __RAZE_CHOOSE_SVE2(fn) :                                         \
            __RAZE_RUN_SVE  ? __RAZE_CHOOSE_SVE(fn) :                                          \
                              __RAZE_CHOOSE_NEON(fn));                                         \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_SVE2) return __RAZE_CHOOSE_SVE2(fn);                      \
            else if constexpr (__RAZE_RUN_SVE) return __RAZE_CHOOSE_SVE(fn);                   \
            else return __RAZE_CHOOSE_NEON(fn);                                                \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::u64 all = ::raze::arch::ProcessorFeatures::all();                    \
            if constexpr (__RAZE_RUN_SVE2) {                                                   \
                if (::raze::vx_dispatch_detail::supports_sve2(all))                            \
                    return __RAZE_CHOOSE_SVE2(fn);                                             \
            }                                                                                  \
            if constexpr (__RAZE_RUN_SVE) {                                                    \
                if (::raze::vx_dispatch_detail::supports_sve(all))                             \
                    return __RAZE_CHOOSE_SVE(fn);                                              \
            }                                                                                  \
            if constexpr (__RAZE_RUN_NEON) {                                                   \
                return __RAZE_CHOOSE_NEON(fn);                                                 \
            }                                                                                  \
            return single();                                                                   \
        }                                                                                      \
    }
#elif defined(raze_processor_riscv)
#  define RAZE_EXPORT(fn)                                                                      \
    struct _raze_export_##fn {                                                                 \
        static constexpr bool is_single = (__RAZE_SINGLE_TARGET != 0);                         \
        using FnPtr = decltype(                                                                \
            __RAZE_RUN_RVV10_B ? __RAZE_CHOOSE_RVV10_B(fn) :                                   \
                                 __RAZE_CHOOSE_RVV10(fn));                                     \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_RVV10_B) return __RAZE_CHOOSE_RVV10_B(fn);                \
            else return __RAZE_CHOOSE_RVV10(fn);                                               \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::u64 all = ::raze::arch::ProcessorFeatures::all();                    \
            if constexpr (__RAZE_RUN_RVV10_B) {                                                \
                if (::raze::vx_dispatch_detail::supports_rvv10_b(all))                         \
                    return __RAZE_CHOOSE_RVV10_B(fn);                                          \
            }                                                                                  \
            if constexpr (__RAZE_RUN_RVV10) {                                                  \
                return __RAZE_CHOOSE_RVV10(fn);                                                \
            }                                                                                  \
            return single();                                                                   \
        }                                                                                      \
    }
#else
#  define RAZE_EXPORT(fn)                                                                      \
    struct _raze_export_##fn {                                                                 \
        static constexpr bool is_single =                                                      \
            ((__RAZE_RUN_SSE2 + __RAZE_RUN_SSE42 + __RAZE_RUN_AVX2FMA3 +                       \
              __RAZE_LAST_RUN_AVX2FASTBMI2 + __RAZE_RUN_AVX512VLBWDQ +                         \
              __RAZE_RUN_AVX512VBMI2VLDQ) == 1);                                               \
        using FnPtr = decltype(                                                                \
            __RAZE_RUN_AVX512VBMI2VLDQ   ? __RAZE_CHOOSE_AVX512VBMI2VLDQ(fn) :                 \
            __RAZE_RUN_AVX512VLBWDQ      ? __RAZE_CHOOSE_AVX512VLBWDQ(fn) :                    \
            __RAZE_LAST_RUN_AVX2FASTBMI2 ? __RAZE_CHOOSE_AVX2FASTBMI2(fn) :                    \
            __RAZE_RUN_AVX2FMA3          ? __RAZE_CHOOSE_AVX2FMA3(fn) :                        \
            __RAZE_RUN_SSE42             ? __RAZE_CHOOSE_SSE42(fn) :                           \
                                           __RAZE_CHOOSE_SSE2(fn));                            \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_AVX512VBMI2VLDQ) return __RAZE_CHOOSE_AVX512VBMI2VLDQ(fn); \
            else if constexpr (__RAZE_RUN_AVX512VLBWDQ) return __RAZE_CHOOSE_AVX512VLBWDQ(fn); \
            else if constexpr (__RAZE_LAST_RUN_AVX2FASTBMI2) return __RAZE_CHOOSE_AVX2FASTBMI2(fn); \
            else if constexpr (__RAZE_RUN_AVX2FMA3) return __RAZE_CHOOSE_AVX2FMA3(fn);         \
            else if constexpr (__RAZE_RUN_SSE42) return __RAZE_CHOOSE_SSE42(fn);               \
            else return __RAZE_CHOOSE_SSE2(fn);                                                \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::u64 all = ::raze::arch::ProcessorFeatures::all();                    \
            if constexpr (__RAZE_RUN_AVX512VBMI2VLDQ) {                                        \
                if (::raze::vx_dispatch_detail::supports_avx512vbmi2vldq(all))                 \
                    return __RAZE_CHOOSE_AVX512VBMI2VLDQ(fn);                                  \
            }                                                                                  \
            if constexpr (__RAZE_RUN_AVX512VLBWDQ) {                                           \
                if (::raze::vx_dispatch_detail::supports_avx512vlbwdq(all))                    \
                    return __RAZE_CHOOSE_AVX512VLBWDQ(fn);                                     \
            }                                                                                  \
            if constexpr (__RAZE_LAST_RUN_AVX2FASTBMI2) {                                      \
                if (::raze::vx_dispatch_detail::supports_avx2fastbmi2(all))                    \
                    return __RAZE_CHOOSE_AVX2FASTBMI2(fn);                                     \
            }                                                                                  \
            if constexpr (__RAZE_RUN_AVX2FMA3) {                                               \
                if (::raze::vx_dispatch_detail::supports_avx2fma3(all))                        \
                    return __RAZE_CHOOSE_AVX2FMA3(fn);                                         \
            }                                                                                  \
            if constexpr (__RAZE_RUN_SSE42) {                                                  \
                if (::raze::vx_dispatch_detail::supports_sse42(all))                           \
                    return __RAZE_CHOOSE_SSE42(fn);                                            \
            }                                                                                  \
            if constexpr (__RAZE_RUN_SSE2) {                                                   \
                return __RAZE_CHOOSE_SSE2(fn);                                                 \
            }                                                                                  \
            return single();                                                                   \
        }                                                                                      \
    }
#endif

#if __RAZE_SINGLE_TARGET
#  define RAZE_DYNAMIC_DISPATCH(fn) (*_raze_export_##fn::single())
#else
#  define RAZE_DYNAMIC_DISPATCH(fn) (::raze::vx_dispatch_detail::cached_fn<_raze_export_##fn>{})
#endif