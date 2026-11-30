#if defined(__RAZE_IN_FOREACH_PASS)
#else

#if !defined(RAZE_TARGET_INCLUDE) && !defined(RAZE_TARGET_BODY)
#  error "RAZE_TARGET_INCLUDE must be defined as a string path (not __FILE__) before including ForEachTarget.h"
#endif

#if !defined(__RAZE_FOREACH_TARGET_CORE_INCLUDED__)
#define __RAZE_FOREACH_TARGET_CORE_INCLUDED__ 1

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

#  if !defined(RAZE_DISABLE_AVX512)
#    define __RAZE_RUN_AVX512VLBWDQ 1
#  else
#    define __RAZE_RUN_AVX512VLBWDQ 0
#  endif

#else
#  error "ForEachTarget.h currently supports x86 / x86-64 only"
#endif

#if (__RAZE_RUN_SSE2 + __RAZE_RUN_SSE42 + __RAZE_RUN_AVX2FMA3 + __RAZE_RUN_AVX512VLBWDQ) == 1
#  define __RAZE_SINGLE_TARGET 1
#else
#  define __RAZE_SINGLE_TARGET 0
#endif

#if __RAZE_RUN_SSE2
#  define __RAZE_CHOOSE_SSE2(fn) &N_SSE2::fn
#else
#  define __RAZE_CHOOSE_SSE2(fn) nullptr
#endif

#if __RAZE_RUN_SSE42
#  define __RAZE_CHOOSE_SSE42(fn) &N_SSE42::fn
#else
#  define __RAZE_CHOOSE_SSE42(fn) nullptr
#endif

#if __RAZE_RUN_AVX2FMA3
#  define __RAZE_CHOOSE_AVX2FMA3(fn) &N_AVX2FMA3::fn
#else
#  define __RAZE_CHOOSE_AVX2FMA3(fn) nullptr
#endif

#if __RAZE_RUN_AVX512VLBWDQ
#  define __RAZE_CHOOSE_AVX512VLBWDQ(fn) &N_AVX512VLBWDQ::fn
#else
#  define __RAZE_CHOOSE_AVX512VLBWDQ(fn) nullptr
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

inline bool has_bmi1_bmi2_lzcnt() noexcept {
    static const bool supported = []() noexcept -> bool {
        u32 regs[4]{};
        ::raze::arch::cpuid(regs, 0);
        if (regs[0] < 7)
            return false;

        ::raze::arch::cpuidex(regs, 7, 0);
        constexpr u32 bmi_mask = (1u << 3) | (1u << 8);
        if ((regs[1] & bmi_mask) != bmi_mask)
            return false;

        ::raze::arch::cpuid(regs, 0x80000000u);
        if (regs[0] < 0x80000001u)
            return false;

        ::raze::arch::cpuidex(regs, 0x80000001u, 0);
        return ((regs[2] >> 5) & 1u) != 0;
    }();
    return supported;
}

inline bool supports_sse42(i32 all) noexcept {
    return ::raze::arch::ProcessorFeatures::has_isa<::raze::arch::ISA::SSE42>(all) &&
           ::raze::arch::ProcessorFeatures::POPCNT();
}

inline bool supports_avx2fma3(i32 all) noexcept {
    return ::raze::arch::ProcessorFeatures::has_isa<::raze::arch::ISA::AVX2FMA3>(all) &&
           ::raze::arch::ProcessorFeatures::POPCNT() &&
           has_bmi1_bmi2_lzcnt();
}

inline bool supports_avx512vlbwdq(i32 all) noexcept {
    return ::raze::arch::ProcessorFeatures::has_isa<::raze::arch::ISA::AVX512VLBWDQ>(all) &&
           ::raze::arch::ProcessorFeatures::POPCNT() &&
           has_bmi1_bmi2_lzcnt();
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

#endif // !defined(__RAZE_FOREACH_TARGET_CORE_INCLUDED__)


#define __RAZE_IN_FOREACH_PASS 1

#undef  RAZE_ONCE
#define RAZE_ONCE 0

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 1

#if __RAZE_RUN_SSE2
#  define RAZE_CURRENT_PASS_ID       10
#  define RAZE_TARGET_NAMESPACE      N_SSE2
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::SSE2
#  define RAZE_TARGET_BMI1_OVERRIDE  0
#  define RAZE_TARGET_BMI2_OVERRIDE  0
   __RAZE_PUSH_TARGET("sse2")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  if defined(RAZE_TARGET_INCLUDE)
#    include RAZE_TARGET_INCLUDE
#  else
       RAZE_TARGET_BODY()
#  endif
   __RAZE_POP_TARGET()
#  undef RAZE_TARGET_BMI2_OVERRIDE
#  undef RAZE_TARGET_BMI1_OVERRIDE
#  undef RAZE_TARGET_ISA_OVERRIDE
#  undef RAZE_TARGET_NAMESPACE
#  undef RAZE_CURRENT_PASS_ID
#endif

#if __RAZE_RUN_SSE42
#  define RAZE_CURRENT_PASS_ID       20
#  define RAZE_TARGET_NAMESPACE      N_SSE42
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::SSE42
#  define RAZE_TARGET_BMI1_OVERRIDE  0
#  define RAZE_TARGET_BMI2_OVERRIDE  0
   __RAZE_PUSH_TARGET("sse4.2,popcnt")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  if defined(RAZE_TARGET_INCLUDE)
#    include RAZE_TARGET_INCLUDE
#  else
       RAZE_TARGET_BODY()
#  endif
   __RAZE_POP_TARGET()
#  undef RAZE_TARGET_BMI2_OVERRIDE
#  undef RAZE_TARGET_BMI1_OVERRIDE
#  undef RAZE_TARGET_ISA_OVERRIDE
#  undef RAZE_TARGET_NAMESPACE
#  undef RAZE_CURRENT_PASS_ID
#endif

#if __RAZE_RUN_AVX2FMA3
#  define RAZE_CURRENT_PASS_ID       30
#  define RAZE_TARGET_NAMESPACE      N_AVX2FMA3
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::AVX2FMA3
#  define RAZE_TARGET_BMI1_OVERRIDE  1
#  define RAZE_TARGET_BMI2_OVERRIDE  1
   __RAZE_PUSH_TARGET("avx2,fma,bmi,bmi2,lzcnt,popcnt")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  if defined(RAZE_TARGET_INCLUDE)
#    include RAZE_TARGET_INCLUDE
#  else
       RAZE_TARGET_BODY()
#  endif
   __RAZE_POP_TARGET()
#  undef RAZE_TARGET_BMI2_OVERRIDE
#  undef RAZE_TARGET_BMI1_OVERRIDE
#  undef RAZE_TARGET_ISA_OVERRIDE
#  undef RAZE_TARGET_NAMESPACE
#  undef RAZE_CURRENT_PASS_ID
#endif

#if __RAZE_RUN_AVX512VLBWDQ
#  define RAZE_CURRENT_PASS_ID       40
#  define RAZE_TARGET_NAMESPACE      N_AVX512VLBWDQ
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::AVX512VLBWDQ
#  define RAZE_TARGET_BMI1_OVERRIDE  1
#  define RAZE_TARGET_BMI2_OVERRIDE  1
   __RAZE_PUSH_TARGET("avx512f,avx512bw,avx512dq,avx512vl,avx512cd,bmi,bmi2,lzcnt,popcnt")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  if defined(RAZE_TARGET_INCLUDE)
#    include RAZE_TARGET_INCLUDE
#  else
       RAZE_TARGET_BODY()
#  endif
   __RAZE_POP_TARGET()
#  undef RAZE_TARGET_BMI2_OVERRIDE
#  undef RAZE_TARGET_BMI1_OVERRIDE
#  undef RAZE_TARGET_ISA_OVERRIDE
#  undef RAZE_TARGET_NAMESPACE
#  undef RAZE_CURRENT_PASS_ID
#endif

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 0
#undef  __RAZE_IN_FOREACH_PASS

#undef  RAZE_ONCE
#define RAZE_ONCE 1

#endif // defined(__RAZE_IN_FOREACH_PASS)