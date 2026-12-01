#pragma once

#include <immintrin.h>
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
#include <iterator>
#include <limits>
#include <memory>
#include <numeric>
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

#if defined(raze_processor_x86)

#  if !defined(RAZE_DISABLE_SSE2) && !RAZE_HAS_SSE42_SUPPORT
#    define __RAZE_RUN_SSE2 1
#  else
#    define __RAZE_RUN_SSE2 0
#  endif

#  if !defined(RAZE_DISABLE_SSE42) && !(RAZE_HAS_AVX2_SUPPORT && RAZE_HAS_FMA3_SUPPORT)
#    define __RAZE_RUN_SSE42 1
#  else
#    define __RAZE_RUN_SSE42 0
#  endif

#  if !defined(RAZE_DISABLE_AVX2) && !(RAZE_HAS_AVX512F_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT && RAZE_HAS_AVX512VL_SUPPORT)
#    define __RAZE_RUN_AVX2FMA3 1
#  else
#    define __RAZE_RUN_AVX2FMA3 0
#  endif
 
#if !defined(RAZE_DISABLE_AVX512) && !(RAZE_HAS_AVX512VBMI2_SUPPORT && RAZE_HAS_AVX512VL_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT)
#  define __RAZE_RUN_AVX512VLBWDQ 1
#else
#  define __RAZE_RUN_AVX512VLBWDQ 0
#endif

#if !defined(RAZE_DISABLE_AVX512) && !defined(RAZE_DISABLE_AVX512VBMI2)
#  define __RAZE_RUN_AVX512VBMI2VLDQ 1
#else
#  define __RAZE_RUN_AVX512VBMI2VLDQ 0
#endif

#else
#  error "TargetDispatchCore.h currently supports x86 / x86-64 only"
#endif

#if (__RAZE_RUN_SSE2 + __RAZE_RUN_SSE42 + __RAZE_RUN_AVX2FMA3 + __RAZE_RUN_AVX512VLBWDQ) == 1
#  define __RAZE_SINGLE_TARGET 1
#else
#  define __RAZE_SINGLE_TARGET 0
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

#if __RAZE_RUN_AVX2FMA3
#  define __RAZE_CHOOSE_AVX2FMA3(fn) &N_AVX2FMA3::fn
#  define __RAZE_NS_AVX2FMA3 ::raze::N_AVX2FMA3
#else
#  define __RAZE_CHOOSE_AVX2FMA3(fn) nullptr
#  define __RAZE_NS_AVX2FMA3 __RAZE_NS_AVX512VLBWDQ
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

inline bool supports_avx512vbmi2vldq(i32 all) noexcept {
    constexpr u32 mask = ::raze::arch::feature_mask_of(::raze::arch::ISA::AVX512VBMI2VLDQ) |
        (1u << static_cast<u32>(::raze::arch::features::POPCNT)) |
        (1u << static_cast<u32>(::raze::arch::features::BMI1)) |
        (1u << static_cast<u32>(::raze::arch::features::BMI2)) |
        (1u << static_cast<u32>(::raze::arch::features::LZCNT));
    return (static_cast<u32>(all) & mask) == mask;
}

inline bool supports_sse42(i32 all) noexcept {
    constexpr u32 mask = ::raze::arch::feature_mask_of(::raze::arch::ISA::SSE42) |
        (1u << static_cast<u32>(::raze::arch::features::POPCNT));
    return (static_cast<u32>(all) & mask) == mask;
}

inline bool supports_avx2fma3(i32 all) noexcept {
    constexpr u32 mask = ::raze::arch::feature_mask_of(::raze::arch::ISA::AVX2FMA3) |
        (1u << static_cast<u32>(::raze::arch::features::POPCNT)) |
        (1u << static_cast<u32>(::raze::arch::features::BMI1)) |
        (1u << static_cast<u32>(::raze::arch::features::BMI2)) |
        (1u << static_cast<u32>(::raze::arch::features::LZCNT));
    return (static_cast<u32>(all) & mask) == mask;
}

inline bool supports_avx512vlbwdq(i32 all) noexcept {
    constexpr u32 mask = ::raze::arch::feature_mask_of(::raze::arch::ISA::AVX512VLBWDQ) |
        (1u << static_cast<u32>(::raze::arch::features::POPCNT)) |
        (1u << static_cast<u32>(::raze::arch::features::BMI1)) |
        (1u << static_cast<u32>(::raze::arch::features::BMI2)) |
        (1u << static_cast<u32>(::raze::arch::features::LZCNT));
    return (static_cast<u32>(all) & mask) == mask;
}

template <class ExportTag, class Fn = typename ExportTag::FnPtr>
struct cached_fn;

template <class ExportTag, class R, class... Args>
struct cached_fn<ExportTag, R(*)(Args...) noexcept> {
    using Fn = R(*)(Args...) noexcept;
    static R init_and_call(Args... args) noexcept;

    static inline std::atomic<Fn> ptr{ &init_and_call };

    raze_always_inline R operator()(Args... args) const noexcept {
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

#define RAZE_EXPORT(fn)                                                                        \
    struct _raze_export_##fn {                                                                 \
        using FnPtr = decltype(                                                                \
            __RAZE_RUN_AVX512VLBWDQ ? __RAZE_CHOOSE_AVX512VLBWDQ(fn) :                         \
            __RAZE_RUN_AVX2FMA3     ? __RAZE_CHOOSE_AVX2FMA3(fn) :                             \
            __RAZE_RUN_SSE42        ? __RAZE_CHOOSE_SSE42(fn) :                                \
                                      __RAZE_CHOOSE_SSE2(fn));                                 \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_AVX512VLBWDQ) return __RAZE_CHOOSE_AVX512VLBWDQ(fn);      \
            else if constexpr (__RAZE_RUN_AVX2FMA3) return __RAZE_CHOOSE_AVX2FMA3(fn);         \
            else if constexpr (__RAZE_RUN_SSE42) return __RAZE_CHOOSE_SSE42(fn);               \
            else return __RAZE_CHOOSE_SSE2(fn);                                                \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::i32 all = ::raze::arch::ProcessorFeatures::all();                    \
            if constexpr (__RAZE_RUN_AVX512VLBWDQ) {                                           \
                if (::raze::vx_dispatch_detail::supports_avx512vlbwdq(all))                    \
                    return __RAZE_CHOOSE_AVX512VLBWDQ(fn);                                     \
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
            return nullptr;                                                                    \
        }                                                                                      \
    }

#if __RAZE_SINGLE_TARGET
#  define RAZE_DYNAMIC_DISPATCH(fn) (*_raze_export_##fn::single())
#else
#  define RAZE_DYNAMIC_DISPATCH(fn) (::raze::vx_dispatch_detail::cached_fn<_raze_export_##fn>{})
#endif