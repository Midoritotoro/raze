#pragma once

// Pre-include intrinsics and standard library headers outside __RAZE_PUSH_TARGET
// so std:: entities do not inherit per-target SIMD attributes.
#if defined(raze_processor_x86)
#  include <immintrin.h>
#elif defined(raze_processor_arm_64)
#  if defined(__ARM_NEON) || defined(__ARM_NEON__) || (defined(_M_ARM64) && defined(raze_cpp_msvc_only))
#    include <arm_neon.h>
#  endif
#  if defined(__has_include)
#    if __has_include(<arm_sve.h>)
#      include <arm_sve.h>
#    endif
#  elif defined(__ARM_FEATURE_SVE)
#    include <arm_sve.h>
#  endif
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

#if (defined(raze_cpp_clang) || defined(raze_cpp_gnu)) && (defined(raze_processor_x86) || defined(raze_processor_arm_64)) && !defined(RAZE_NO_AUTO_MULTITARGET)
#  define RAZE_AUTO_MULTITARGET_ENABLED 1
#else
#  define RAZE_AUTO_MULTITARGET_ENABLED 0
#endif

#if defined(raze_processor_arm_64)
#  if defined(raze_cpp_clang)
#    if defined(__ARM_FEATURE_SVE2)
#      define __RAZE_ARM_SVE_TARGET_STR "sve,sve2"
#    else
#      define __RAZE_ARM_SVE_TARGET_STR "sve"
#    endif
#    define __RAZE_ARM_NEON_TARGET_STR "simd"
#  else
#    if defined(__ARM_FEATURE_SVE2)
#      define __RAZE_ARM_SVE_TARGET_STR "+sve,+sve2"
#    else
#      define __RAZE_ARM_SVE_TARGET_STR "+sve"
#    endif
#    define __RAZE_ARM_NEON_TARGET_STR "+simd"
#  endif
#  if defined(__ARM_FEATURE_SVE2)
#    define __RAZE_ARM_SVE2_STATIC 1
#  else
#    define __RAZE_ARM_SVE2_STATIC 0
#  endif
#endif

#if defined(raze_processor_x86)

#  define __RAZE_STATIC_VBMI2  (RAZE_HAS_AVX512VBMI2_SUPPORT && RAZE_HAS_AVX512VL_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT)
#  define __RAZE_STATIC_AVX512 (__RAZE_STATIC_VBMI2 || (RAZE_HAS_AVX512F_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT && RAZE_HAS_AVX512VL_SUPPORT))
#  define __RAZE_STATIC_AVX2   (__RAZE_STATIC_AVX512 || (RAZE_HAS_AVX2_SUPPORT && RAZE_HAS_FMA3_SUPPORT))
#  define __RAZE_STATIC_SSE42  (__RAZE_STATIC_AVX2 || RAZE_HAS_SSE42_SUPPORT)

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

#  if !defined(RAZE_DISABLE_AVX2) && !__RAZE_STATIC_AVX512
#    define __RAZE_RUN_AVX2FMA3 1
#  else
#    define __RAZE_RUN_AVX2FMA3 0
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

#  define __RAZE_RUN_SVE2048         0
#  define __RAZE_RUN_SVE1024         0
#  define __RAZE_RUN_SVE512          0
#  define __RAZE_RUN_SVE256          0
#  define __RAZE_RUN_SVE128          0
#  define __RAZE_RUN_NEON            0

#elif defined(raze_processor_arm_64)
#  define __RAZE_RUN_SSE2            0
#  define __RAZE_RUN_SSE42           0
#  define __RAZE_RUN_AVX2FMA3        0
#  define __RAZE_RUN_AVX512VLBWDQ    0
#  define __RAZE_RUN_AVX512VBMI2VLDQ 0

#  if __RAZE_STATIC_SVE_VECTOR_BITS == 2048
#    define __RAZE_RUN_SVE2048       1
#    define __RAZE_RUN_SVE1024       0
#    define __RAZE_RUN_SVE512        0
#    define __RAZE_RUN_SVE256        0
#    define __RAZE_RUN_SVE128        0
#    define __RAZE_RUN_NEON          0
#  elif __RAZE_STATIC_SVE_VECTOR_BITS == 1024
#    define __RAZE_RUN_SVE2048       0
#    define __RAZE_RUN_SVE1024       1
#    define __RAZE_RUN_SVE512        0
#    define __RAZE_RUN_SVE256        0
#    define __RAZE_RUN_SVE128        0
#    define __RAZE_RUN_NEON          0
#  elif __RAZE_STATIC_SVE_VECTOR_BITS == 512
#    define __RAZE_RUN_SVE2048       0
#    define __RAZE_RUN_SVE1024       0
#    define __RAZE_RUN_SVE512        1
#    define __RAZE_RUN_SVE256        0
#    define __RAZE_RUN_SVE128        0
#    define __RAZE_RUN_NEON          0
#  elif __RAZE_STATIC_SVE_VECTOR_BITS == 256
#    define __RAZE_RUN_SVE2048       0
#    define __RAZE_RUN_SVE1024       0
#    define __RAZE_RUN_SVE512        0
#    define __RAZE_RUN_SVE256        1
#    define __RAZE_RUN_SVE128        0
#    define __RAZE_RUN_NEON          0
#  elif __RAZE_STATIC_SVE_VECTOR_BITS == 128
#    define __RAZE_RUN_SVE2048       0
#    define __RAZE_RUN_SVE1024       0
#    define __RAZE_RUN_SVE512        0
#    define __RAZE_RUN_SVE256        0
#    define __RAZE_RUN_SVE128        1
#    define __RAZE_RUN_NEON          0
#  else
#    if !defined(RAZE_DISABLE_SVE) && !defined(RAZE_DISABLE_SVE2048)
#      define __RAZE_RUN_SVE2048     1
#    else
#      define __RAZE_RUN_SVE2048     0
#    endif
#    if !defined(RAZE_DISABLE_SVE) && !defined(RAZE_DISABLE_SVE1024)
#      define __RAZE_RUN_SVE1024     1
#    else
#      define __RAZE_RUN_SVE1024     0
#    endif
#    if !defined(RAZE_DISABLE_SVE) && !defined(RAZE_DISABLE_SVE512)
#      define __RAZE_RUN_SVE512      1
#    else
#      define __RAZE_RUN_SVE512      0
#    endif
#    if !defined(RAZE_DISABLE_SVE) && !defined(RAZE_DISABLE_SVE256)
#      define __RAZE_RUN_SVE256      1
#    else
#      define __RAZE_RUN_SVE256      0
#    endif
#    if !defined(RAZE_DISABLE_SVE) && !defined(RAZE_DISABLE_SVE128)
#      define __RAZE_RUN_SVE128      1
#    else
#      define __RAZE_RUN_SVE128      0
#    endif
#    if !defined(RAZE_DISABLE_NEON)
#      define __RAZE_RUN_NEON        1
#    else
#      define __RAZE_RUN_NEON        0
#    endif
#  endif

#else
#  define __RAZE_RUN_SSE2            0
#  define __RAZE_RUN_SSE42           0
#  define __RAZE_RUN_AVX2FMA3        0
#  define __RAZE_RUN_AVX512VLBWDQ    0
#  define __RAZE_RUN_AVX512VBMI2VLDQ 0
#  define __RAZE_RUN_SVE2048         0
#  define __RAZE_RUN_SVE1024         0
#  define __RAZE_RUN_SVE512          0
#  define __RAZE_RUN_SVE256          0
#  define __RAZE_RUN_SVE128          0
#  define __RAZE_RUN_NEON            0
#endif

#if ((__RAZE_RUN_SSE2 + __RAZE_RUN_SSE42 + __RAZE_RUN_AVX2FMA3 + __RAZE_RUN_AVX512VLBWDQ + __RAZE_RUN_AVX512VBMI2VLDQ) == 1) || \
    ((__RAZE_RUN_SVE2048 + __RAZE_RUN_SVE1024 + __RAZE_RUN_SVE512 + __RAZE_RUN_SVE256 + __RAZE_RUN_SVE128 + __RAZE_RUN_NEON) == 1)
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

#if __RAZE_RUN_SVE2048
#  define __RAZE_CHOOSE_SVE2048(fn) &N_SVE2048::fn
#  define __RAZE_NS_SVE2048 ::raze::N_SVE2048
#else
#  define __RAZE_CHOOSE_SVE2048(fn) nullptr
#  define __RAZE_NS_SVE2048 ::raze
#endif

#if __RAZE_RUN_SVE1024
#  define __RAZE_CHOOSE_SVE1024(fn) &N_SVE1024::fn
#  define __RAZE_NS_SVE1024 ::raze::N_SVE1024
#else
#  define __RAZE_CHOOSE_SVE1024(fn) nullptr
#  define __RAZE_NS_SVE1024 __RAZE_NS_SVE2048
#endif

#if __RAZE_RUN_SVE512
#  define __RAZE_CHOOSE_SVE512(fn) &N_SVE512::fn
#  define __RAZE_NS_SVE512 ::raze::N_SVE512
#else
#  define __RAZE_CHOOSE_SVE512(fn) nullptr
#  define __RAZE_NS_SVE512 __RAZE_NS_SVE1024
#endif

#if __RAZE_RUN_SVE256
#  define __RAZE_CHOOSE_SVE256(fn) &N_SVE256::fn
#  define __RAZE_NS_SVE256 ::raze::N_SVE256
#else
#  define __RAZE_CHOOSE_SVE256(fn) nullptr
#  define __RAZE_NS_SVE256 __RAZE_NS_SVE512
#endif

#if __RAZE_RUN_SVE128
#  define __RAZE_CHOOSE_SVE128(fn) &N_SVE128::fn
#  define __RAZE_NS_SVE128 ::raze::N_SVE128
#else
#  define __RAZE_CHOOSE_SVE128(fn) nullptr
#  define __RAZE_NS_SVE128 __RAZE_NS_SVE256
#endif

#if __RAZE_RUN_NEON
#  define __RAZE_CHOOSE_NEON(fn) &N_NEON::fn
#  define __RAZE_NS_NEON ::raze::N_NEON
#else
#  define __RAZE_CHOOSE_NEON(fn) nullptr
#  define __RAZE_NS_NEON __RAZE_NS_SVE128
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
    __RAZE_RUN_AVX512VBMI2VLDQ != 0,
    __RAZE_RUN_AVX512VLBWDQ    != 0,
    __RAZE_RUN_AVX2FMA3        != 0,
    __RAZE_RUN_SSE42           != 0,
    __RAZE_RUN_SSE2            != 0
};
#elif defined(raze_processor_arm_64)
constexpr inline std::array<bool, ::raze::arch::dispatch_tier_count> enabled_tiers = {
    __RAZE_RUN_SVE2048 != 0,
    __RAZE_RUN_SVE1024 != 0,
    __RAZE_RUN_SVE512  != 0,
    __RAZE_RUN_SVE256  != 0,
    __RAZE_RUN_SVE128  != 0,
    __RAZE_RUN_NEON    != 0
};
#else
constexpr inline std::array<bool, ::raze::arch::dispatch_tier_count> enabled_tiers = { true };
#endif

template <::raze::arch::ISA Tier>
inline bool supports_tier(i32 all) noexcept {
    constexpr u32 mask = ::raze::arch::tier_feature_mask(Tier);
    return (static_cast<u32>(all) & mask) == mask;
}

inline bool supports_avx512vbmi2vldq(i32 all) noexcept {
    return supports_tier<::raze::arch::ISA::AVX512VBMI2VLDQ>(all);
}

inline bool supports_sse42(i32 all) noexcept {
    return supports_tier<::raze::arch::ISA::SSE42>(all);
}

inline bool supports_avx2fma3(i32 all) noexcept {
    return supports_tier<::raze::arch::ISA::AVX2FMA3>(all);
}

inline bool supports_avx512vlbwdq(i32 all) noexcept {
    return supports_tier<::raze::arch::ISA::AVX512VLBWDQ>(all);
}

inline bool supports_sve2048(i32 all) noexcept {
    return supports_tier<::raze::arch::ISA::SVE2048>(all);
}

inline bool supports_sve1024(i32 all) noexcept {
    return supports_tier<::raze::arch::ISA::SVE1024>(all);
}

inline bool supports_sve512(i32 all) noexcept {
    return supports_tier<::raze::arch::ISA::SVE512>(all);
}

inline bool supports_sve256(i32 all) noexcept {
    return supports_tier<::raze::arch::ISA::SVE256>(all);
}

inline bool supports_sve128(i32 all) noexcept {
    return supports_tier<::raze::arch::ISA::SVE128>(all);
}

inline bool supports_neon(i32 all) noexcept {
    return supports_tier<::raze::arch::ISA::NEON>(all);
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

#if defined(raze_processor_arm_64)
#  define RAZE_EXPORT(fn)                                                                      \
    struct _raze_export_##fn {                                                                 \
        using FnPtr = decltype(                                                                \
            __RAZE_RUN_SVE2048 ? __RAZE_CHOOSE_SVE2048(fn) :                                   \
            __RAZE_RUN_SVE1024 ? __RAZE_CHOOSE_SVE1024(fn) :                                   \
            __RAZE_RUN_SVE512  ? __RAZE_CHOOSE_SVE512(fn)  :                                   \
            __RAZE_RUN_SVE256  ? __RAZE_CHOOSE_SVE256(fn)  :                                   \
            __RAZE_RUN_SVE128  ? __RAZE_CHOOSE_SVE128(fn)  :                                   \
                                 __RAZE_CHOOSE_NEON(fn));                                      \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_SVE2048) return __RAZE_CHOOSE_SVE2048(fn);                \
            else if constexpr (__RAZE_RUN_SVE1024) return __RAZE_CHOOSE_SVE1024(fn);           \
            else if constexpr (__RAZE_RUN_SVE512) return __RAZE_CHOOSE_SVE512(fn);             \
            else if constexpr (__RAZE_RUN_SVE256) return __RAZE_CHOOSE_SVE256(fn);             \
            else if constexpr (__RAZE_RUN_SVE128) return __RAZE_CHOOSE_SVE128(fn);             \
            else return __RAZE_CHOOSE_NEON(fn);                                                \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::i32 all = ::raze::arch::ProcessorFeatures::all();                    \
            if constexpr (__RAZE_RUN_SVE2048) {                                                \
                if (::raze::vx_dispatch_detail::supports_sve2048(all))                         \
                    return __RAZE_CHOOSE_SVE2048(fn);                                          \
            }                                                                                  \
            if constexpr (__RAZE_RUN_SVE1024) {                                                \
                if (::raze::vx_dispatch_detail::supports_sve1024(all))                         \
                    return __RAZE_CHOOSE_SVE1024(fn);                                          \
            }                                                                                  \
            if constexpr (__RAZE_RUN_SVE512) {                                                 \
                if (::raze::vx_dispatch_detail::supports_sve512(all))                          \
                    return __RAZE_CHOOSE_SVE512(fn);                                           \
            }                                                                                  \
            if constexpr (__RAZE_RUN_SVE256) {                                                 \
                if (::raze::vx_dispatch_detail::supports_sve256(all))                          \
                    return __RAZE_CHOOSE_SVE256(fn);                                           \
            }                                                                                  \
            if constexpr (__RAZE_RUN_SVE128) {                                                 \
                if (::raze::vx_dispatch_detail::supports_sve128(all))                          \
                    return __RAZE_CHOOSE_SVE128(fn);                                           \
            }                                                                                  \
            if constexpr (__RAZE_RUN_NEON) {                                                   \
                return __RAZE_CHOOSE_NEON(fn);                                                 \
            }                                                                                  \
            return nullptr;                                                                    \
        }                                                                                      \
    }
#else
#  define RAZE_EXPORT(fn)                                                                      \
    struct _raze_export_##fn {                                                                 \
        using FnPtr = decltype(                                                                \
            __RAZE_RUN_AVX512VBMI2VLDQ ? __RAZE_CHOOSE_AVX512VBMI2VLDQ(fn) :                   \
            __RAZE_RUN_AVX512VLBWDQ    ? __RAZE_CHOOSE_AVX512VLBWDQ(fn) :                      \
            __RAZE_RUN_AVX2FMA3        ? __RAZE_CHOOSE_AVX2FMA3(fn) :                          \
            __RAZE_RUN_SSE42           ? __RAZE_CHOOSE_SSE42(fn) :                             \
                                         __RAZE_CHOOSE_SSE2(fn));                              \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_AVX512VBMI2VLDQ) return __RAZE_CHOOSE_AVX512VBMI2VLDQ(fn); \
            else if constexpr (__RAZE_RUN_AVX512VLBWDQ) return __RAZE_CHOOSE_AVX512VLBWDQ(fn); \
            else if constexpr (__RAZE_RUN_AVX2FMA3) return __RAZE_CHOOSE_AVX2FMA3(fn);         \
            else if constexpr (__RAZE_RUN_SSE42) return __RAZE_CHOOSE_SSE42(fn);               \
            else return __RAZE_CHOOSE_SSE2(fn);                                                \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::i32 all = ::raze::arch::ProcessorFeatures::all();                    \
            if constexpr (__RAZE_RUN_AVX512VBMI2VLDQ) {                                        \
                if (::raze::vx_dispatch_detail::supports_avx512vbmi2vldq(all))                 \
                    return __RAZE_CHOOSE_AVX512VBMI2VLDQ(fn);                                  \
            }                                                                                  \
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
#endif

#if __RAZE_SINGLE_TARGET
#  define RAZE_DYNAMIC_DISPATCH(fn) (*_raze_export_##fn::single())
#else
#  define RAZE_DYNAMIC_DISPATCH(fn) (::raze::vx_dispatch_detail::cached_fn<_raze_export_##fn>{})
#endif