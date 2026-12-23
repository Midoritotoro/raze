#pragma once

#include <src/raze/arch/TargetDispatchCore.h>

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_MT_MEMORY_EXPORTED)
#  define __RAZE_MT_MEMORY_EXPORTED 1

namespace raze::algorithm::memory_detail {

template <class OpTag>
struct mt_mem_export;

#  if defined(raze_processor_x86)
#    if __RAZE_LAST_RUN_AVX2FASTBMI2
#      define __RAZE_MEM_NS_AVX2FASTBMI2 ::raze::N_AVX2FASTBMI2
#    else
#      define __RAZE_MEM_NS_AVX2FASTBMI2 __RAZE_NS_AVX512VLBWDQ
#    endif
#    define __RAZE_DEFINE_MEM_MT_EXPORT(OpTag, KernelName, FnSig)                              \
    template <>                                                                                \
    struct mt_mem_export<OpTag> {                                                              \
        using FnPtr = FnSig;                                                                   \
        static constexpr bool is_single = false;                                               \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_SSE2) return &__RAZE_NS_SSE2::algorithm::memory_detail::KernelName<false>; \
            else if constexpr (__RAZE_RUN_SSE42) return &__RAZE_NS_SSE42::algorithm::memory_detail::KernelName<false>; \
            else if constexpr (__RAZE_RUN_AVX2FMA3) return &__RAZE_NS_AVX2FMA3::algorithm::memory_detail::KernelName<false>; \
            else if constexpr (__RAZE_LAST_RUN_AVX2FASTBMI2) return &__RAZE_MEM_NS_AVX2FASTBMI2::algorithm::memory_detail::KernelName<false>; \
            else if constexpr (__RAZE_RUN_AVX512VLBWDQ) return &__RAZE_NS_AVX512VLBWDQ::algorithm::memory_detail::KernelName<true>; \
            else return &__RAZE_NS_AVX512VBMI2VLDQ::algorithm::memory_detail::KernelName<true>; \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::u64 all = ::raze::arch::ProcessorFeatures::all();                    \
            const bool has_erms = ::raze::arch::ProcessorFeatures::has<::raze::arch::features::ERMS>(all); \
            if constexpr (__RAZE_RUN_AVX512VLBWDQ) {                                           \
                if (has_erms && ::raze::vx_dispatch_detail::supports_avx512vlbwdq(all))        \
                    return &__RAZE_NS_AVX512VLBWDQ::algorithm::memory_detail::KernelName<true>; \
            }                                                                                  \
            else if constexpr (__RAZE_RUN_AVX512VBMI2VLDQ) {                                   \
                if (has_erms && ::raze::vx_dispatch_detail::supports_avx512vbmi2vldq(all))     \
                    return &__RAZE_NS_AVX512VBMI2VLDQ::algorithm::memory_detail::KernelName<true>; \
            }                                                                                  \
            if constexpr (__RAZE_RUN_AVX2FMA3) {                                               \
                if (::raze::vx_dispatch_detail::supports_avx2fma3(all))                        \
                    return has_erms                                                            \
                        ? &__RAZE_NS_AVX2FMA3::algorithm::memory_detail::KernelName<true>      \
                        : &__RAZE_NS_AVX2FMA3::algorithm::memory_detail::KernelName<false>;    \
            }                                                                                  \
            else if constexpr (__RAZE_LAST_RUN_AVX2FASTBMI2) {                                 \
                if (::raze::vx_dispatch_detail::supports_avx2fastbmi2(all))                    \
                    return has_erms                                                            \
                        ? &__RAZE_MEM_NS_AVX2FASTBMI2::algorithm::memory_detail::KernelName<true>  \
                        : &__RAZE_MEM_NS_AVX2FASTBMI2::algorithm::memory_detail::KernelName<false>; \
            }                                                                                  \
            if constexpr (__RAZE_RUN_SSE2) {                                                   \
                return has_erms                                                                \
                    ? &__RAZE_NS_SSE2::algorithm::memory_detail::KernelName<true>              \
                    : &__RAZE_NS_SSE2::algorithm::memory_detail::KernelName<false>;            \
            }                                                                                  \
            else if constexpr (__RAZE_RUN_SSE42) {                                             \
                return has_erms                                                                \
                    ? &__RAZE_NS_SSE42::algorithm::memory_detail::KernelName<true>             \
                    : &__RAZE_NS_SSE42::algorithm::memory_detail::KernelName<false>;           \
            }                                                                                  \
            return single();                                                                   \
        }                                                                                      \
    };
#  elif defined(raze_processor_arm_64)
#    define __RAZE_DEFINE_MEM_MT_EXPORT(OpTag, KernelName, FnSig)                              \
    template <>                                                                                \
    struct mt_mem_export<OpTag> {                                                              \
        using FnPtr = FnSig;                                                                   \
        static constexpr bool is_single = ((__RAZE_RUN_NEON + __RAZE_RUN_SVE + __RAZE_RUN_SVE2) == 1); \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_SVE2) return &__RAZE_NS_SVE2::algorithm::memory_detail::KernelName<false>; \
            else if constexpr (__RAZE_RUN_SVE) return &__RAZE_NS_SVE::algorithm::memory_detail::KernelName<false>; \
            else return &__RAZE_NS_NEON::algorithm::memory_detail::KernelName<false>;          \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::u64 all = ::raze::arch::ProcessorFeatures::all();                    \
            if constexpr (__RAZE_RUN_SVE2) {                                                   \
                if (::raze::vx_dispatch_detail::supports_sve2(all))                            \
                    return &__RAZE_NS_SVE2::algorithm::memory_detail::KernelName<false>;       \
            }                                                                                  \
            if constexpr (__RAZE_RUN_SVE) {                                                    \
                if (::raze::vx_dispatch_detail::supports_sve(all))                             \
                    return &__RAZE_NS_SVE::algorithm::memory_detail::KernelName<false>;        \
            }                                                                                  \
            return &__RAZE_NS_NEON::algorithm::memory_detail::KernelName<false>;               \
        }                                                                                      \
    };
#  elif defined(raze_processor_power)
#    define __RAZE_DEFINE_MEM_MT_EXPORT(OpTag, KernelName, FnSig)                              \
    template <>                                                                                \
    struct mt_mem_export<OpTag> {                                                              \
        using FnPtr = FnSig;                                                                   \
        static constexpr bool is_single = ((__RAZE_RUN_VSX + __RAZE_RUN_VSX_P8 + __RAZE_RUN_VSX_P9 + __RAZE_RUN_VSX_P10) == 1); \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_VSX_P10) return &__RAZE_NS_VSX_P10::algorithm::memory_detail::KernelName<false>; \
            else if constexpr (__RAZE_RUN_VSX_P9) return &__RAZE_NS_VSX_P9::algorithm::memory_detail::KernelName<false>; \
            else if constexpr (__RAZE_RUN_VSX_P8) return &__RAZE_NS_VSX_P8::algorithm::memory_detail::KernelName<false>; \
            else return &__RAZE_NS_VSX::algorithm::memory_detail::KernelName<false>;           \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::u64 all = ::raze::arch::ProcessorFeatures::all();                    \
            if constexpr (__RAZE_RUN_VSX_P10) {                                                \
                if (::raze::vx_dispatch_detail::supports_vsx_p10(all))                         \
                    return &__RAZE_NS_VSX_P10::algorithm::memory_detail::KernelName<false>;    \
            }                                                                                  \
            if constexpr (__RAZE_RUN_VSX_P9) {                                                 \
                if (::raze::vx_dispatch_detail::supports_vsx_p9(all))                          \
                    return &__RAZE_NS_VSX_P9::algorithm::memory_detail::KernelName<false>;     \
            }                                                                                  \
            if constexpr (__RAZE_RUN_VSX_P8) {                                                 \
                if (::raze::vx_dispatch_detail::supports_vsx_p8(all))                          \
                    return &__RAZE_NS_VSX_P8::algorithm::memory_detail::KernelName<false>;     \
            }                                                                                  \
            return &__RAZE_NS_VSX::algorithm::memory_detail::KernelName<false>;                \
        }                                                                                      \
    };
#  elif defined(raze_processor_riscv)
#    define __RAZE_DEFINE_MEM_MT_EXPORT(OpTag, KernelName, FnSig)                              \
    template <>                                                                                \
    struct mt_mem_export<OpTag> {                                                              \
        using FnPtr = FnSig;                                                                   \
        static constexpr bool is_single = ((__RAZE_RUN_RVV10 + __RAZE_RUN_RVV10_B) == 1);      \
        static constexpr FnPtr single() noexcept {                                             \
            if constexpr (__RAZE_RUN_RVV10_B) return &__RAZE_NS_RVV10_B::algorithm::memory_detail::KernelName<false>; \
            else return &__RAZE_NS_RVV10::algorithm::memory_detail::KernelName<false>;         \
        }                                                                                      \
        static FnPtr resolve() noexcept {                                                      \
            const ::raze::u64 all = ::raze::arch::ProcessorFeatures::all();                    \
            if constexpr (__RAZE_RUN_RVV10_B) {                                                \
                if (::raze::vx_dispatch_detail::supports_rvv10_b(all))                         \
                    return &__RAZE_NS_RVV10_B::algorithm::memory_detail::KernelName<false>;    \
            }                                                                                  \
            return &__RAZE_NS_RVV10::algorithm::memory_detail::KernelName<false>;              \
        }                                                                                      \
    };
#  else
#    define __RAZE_DEFINE_MEM_MT_EXPORT(OpTag, KernelName, FnSig)                              \
    template <>                                                                                \
    struct mt_mem_export<OpTag> : local_mem_export<OpTag> {};
#  endif

__RAZE_DEFINE_MEM_MT_EXPORT(memcpy_op,  memcpy_kernel,  void* (*)(void*, const void*, sizetype) noexcept)
__RAZE_DEFINE_MEM_MT_EXPORT(memmove_op, memmove_kernel, void* (*)(void*, const void*, sizetype) noexcept)
__RAZE_DEFINE_MEM_MT_EXPORT(memset_op,  memset_kernel,  void* (*)(void*, int, sizetype) noexcept)

#  undef __RAZE_DEFINE_MEM_MT_EXPORT
#  if defined(raze_processor_x86)
#    undef __RAZE_MEM_NS_AVX2FASTBMI2
#  endif

} // namespace raze::algorithm::memory_detail

namespace raze::algorithm {

template <class OpTag, class Dependent>
    requires requires { typename memory_detail::mt_mem_export<OpTag>::FnPtr; }
struct mem_mt_dispatcher<OpTag, Dependent> {
    static constexpr bool is_exported = true;
    template <class... Args>
    raze_always_inline static void* invoke(Args... args) noexcept {
        return ::raze::vx_dispatch_detail::cached_fn<memory_detail::mt_mem_export<OpTag>>{}(args...);
    }
};

} // namespace raze::algorithm

#endif // RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_MT_MEMORY_EXPORTED)
