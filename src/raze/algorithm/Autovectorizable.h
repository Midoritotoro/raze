#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_AUTOVECTORIZABLE_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_AUTOVECTORIZABLE_H_
#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/CompilerDetection.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/compatibility/Unroll.h>
#include <src/raze/compatibility/Warnings.h>
#include <src/raze/vx/Config.h>
#include <src/raze/vx/hw/SimdIntegralTypesCheck.h>
#include <src/raze/math/MinMax.h>
#include <src/raze/arch/ProcessorFeatures.h>
#include <src/raze/arch/TargetDispatchCore.h>
#include <atomic>
#include <concepts>
#include <iterator>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(off)
#endif

/**
 * @ingroup raze_algo_dispatch
 * @brief Tag type passed to `kernel::operator()` to select the compiler auto-vectorizable (`for_noalias`) path.
*/
struct autovectorizable_tag {};

/**
 * @ingroup raze_algo_dispatch
 * @brief Tag type passed to `kernel::operator()` to select a custom native/library fast path (e.g., `memcpy`).
*/
struct native_tag {};

/**
 * @ingroup raze_algo_dispatch
 * @brief Tag type passed to `kernel::operator()` for single-step predicated SIMD loops (SVE / RVV).
*/
struct predicated_tag {};

/**
 * @ingroup raze_algo_dispatch
 * @brief Tag type passed to `kernel::operator()` for two-ended symmetric SIMD loops (e.g., `reverse`).
*/
struct symmetric_tag {};

/**
 * @ingroup raze_algo_dispatch
 * @brief Tag type passed to `kernel::operator()` for backward SIMD loops (e.g., `copy_backward`, `reverse_copy`, `find_last_if`).
*/
struct backward_tag {
    struct load {};
    struct store {};
};

/**
 * @ingroup raze_algo_dispatch
 * @brief Tag type passed to `kernel::operator()` to execute the algorithm in parallel across threads.
*/
struct parallel_tag {};

template <class Work>
concept autovectorizable_kernel = requires(Work& w) { w(autovectorizable_tag{}); };

template <class Work>
concept native_kernel = requires(Work & w) { w(native_tag{}); };

template <std::contiguous_iterator It, std::sentinel_for<It> Sent, class Func>
raze_always_inline constexpr void for_noalias(It& first, Sent last, Func func) {
    auto sz = last - first;

    raze_vectorize for (decltype(sz) i = 0; i < sz; ++i)
        func(i);
    first += sz;
}

template <std::contiguous_iterator It1, std::sentinel_for<It1> Sent1,
    std::contiguous_iterator It2, std::sentinel_for<It2> Sent2, class Func>
raze_always_inline constexpr void for_noalias2(It1& first1, Sent1 last1,
    It2& first2, Sent2 last2, Func func)
{
    auto sz = math::min(last1 - first1, last2 - first2);
 
    raze_vectorize for (decltype(sz) i = 0; i < sz; ++i)
        func(i);
    first1 += sz;
    first2 += sz;
}

#if defined(raze_cpp_msvc_only)
#define raze_novec_loop(header, body)   \
    if (!std::is_constant_evaluated()) { \
        raze_do_pragma(loop(no_vector)) \
        for header body                 \
    }                                   \
    else {                              \
        raze_disable_unrolling          \
        for header body                 \
    }
#else
#define raze_novec_loop(header, body)   \
    raze_disable_unrolling              \
    for header body
#endif

#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)

#if !defined(RAZE_TARGET_NAMESPACE)

#if defined(raze_cpp_gnu) && !defined(raze_cpp_clang)
#  define RAZE_AUTOVEC_TARGET(isa_str) __attribute__((target(isa_str), optimize("vect-cost-model=cheap"), noinline))
#else
#  define RAZE_AUTOVEC_TARGET(isa_str) __attribute__((target(isa_str), noinline))
#endif

template <class Work, sizetype MaxWidth = 0>
struct invoke_autovec_helper_t {
    using FnPtr = void(*)(Work&);

    static void run_baseline(Work& w) {
        w(autovectorizable_tag{});
    }

#if defined(raze_processor_x86) && RAZE_AUTO_MULTITARGET_ENABLED
    static consteval bool compile_has_avx512() noexcept {
        return vx::has_avx512f<vx::target_isa()> &&
               vx::has_avx512bw<vx::target_isa()> &&
               vx::has_avx512dq<vx::target_isa()> &&
               vx::has_avx512vl<vx::target_isa()>;
    }
    static consteval bool compile_has_avx2() noexcept {
        return compile_has_avx512() ||
               (vx::has_avx2<vx::target_isa()> && vx::has_fma3<vx::target_isa()>);
    }
    static consteval bool compile_has_sse42() noexcept {
        return compile_has_avx2() || vx::has_sse42<vx::target_isa()>;
    }

    static constexpr bool allow_avx512 =
#  if !defined(RAZE_DISABLE_AVX512)
        !compile_has_avx512() && (MaxWidth == 0 || MaxWidth >= 512);
#  else
        false;
#  endif
    static constexpr bool allow_avx2 =
#  if !defined(RAZE_DISABLE_AVX2)
        !compile_has_avx2() && (MaxWidth == 0 || MaxWidth >= 256);
#  else
        false;
#  endif
    static constexpr bool allow_sse42 =
#  if !defined(RAZE_DISABLE_SSE42)
        !compile_has_sse42();
#  else
        false;
#  endif
    static constexpr bool needs_dispatch = allow_avx512 || allow_avx2 || allow_sse42;

    RAZE_AUTOVEC_TARGET("avx512f,avx512bw,avx512dq,avx512vl,avx512cd,fma,bmi,bmi2,lzcnt,popcnt")
    static void run_avx512(Work& w) { w(autovectorizable_tag{}); }
    RAZE_AUTOVEC_TARGET("avx2,fma,bmi,bmi2,lzcnt,popcnt")
    static void run_avx2(Work& w) { w(autovectorizable_tag{}); }
    RAZE_AUTOVEC_TARGET("sse4.2,popcnt")
    static void run_sse42(Work& w) { w(autovectorizable_tag{}); }

    static FnPtr resolve() noexcept {
        const u32 mask = arch::ProcessorFeatures::tier_mask();
        if constexpr (allow_avx512)
            if (mask & (1u << static_cast<u8>(arch::dispatch_tier::avx512))) return &run_avx512;
        if constexpr (allow_avx2)
            if (mask & (1u << static_cast<u8>(arch::dispatch_tier::avx2))) return &run_avx2;
        if constexpr (allow_sse42)
            if (mask & (1u << static_cast<u8>(arch::dispatch_tier::sse42))) return &run_sse42;
        return &run_baseline;
    }
#elif defined(raze_processor_arm_64) && !defined(RAZE_NO_AUTO_MULTITARGET)
    static constexpr bool allow_sve =
#  if !defined(RAZE_DISABLE_SVE) && !defined(__ARM_FEATURE_SVE)
        true;
#  else
        false;
#  endif
    static constexpr bool needs_dispatch = allow_sve;

#  if defined(raze_cpp_clang)
    RAZE_AUTOVEC_TARGET("sve") static void run_sve(Work& w) { w(autovectorizable_tag{}); }
#  else
    RAZE_AUTOVEC_TARGET("+sve") static void run_sve(Work& w) { w(autovectorizable_tag{}); }
#  endif

    static FnPtr resolve() noexcept {
        if constexpr (allow_sve) {
            if (arch::ProcessorFeatures::SVE() &&
                (MaxWidth == 0 || arch::ProcessorFeatures::SVEVectorBits() <= MaxWidth))
                return &run_sve;
        }
        return &run_baseline;
    }
#elif defined(raze_processor_power) && RAZE_AUTO_MULTITARGET_ENABLED
    static constexpr bool allow_vsx_p10 =
#  if !defined(RAZE_DISABLE_VSX_P10) && !RAZE_HAS_VSX_P10_SUPPORT
        true;
#  else
        false;
#  endif
    static constexpr bool allow_vsx_p9 =
#  if !defined(RAZE_DISABLE_VSX_P9) && !RAZE_HAS_VSX_P9_SUPPORT
        true;
#  else
        false;
#  endif
    static constexpr bool allow_vsx_p8 =
#  if !defined(RAZE_DISABLE_VSX_P8) && !RAZE_HAS_VSX_P8_SUPPORT
        true;
#  else
        false;
#  endif
    static constexpr bool needs_dispatch = allow_vsx_p10 || allow_vsx_p9 || allow_vsx_p8;

#  if defined(raze_cpp_clang)
    RAZE_AUTOVEC_TARGET("altivec,vsx,power8-vector,power9-vector,isa-v30-instructions,power10-vector,isa-v31-instructions")
    static void run_vsx_p10(Work& w) { w(autovectorizable_tag{}); }
    RAZE_AUTOVEC_TARGET("altivec,vsx,power8-vector,power9-vector,isa-v30-instructions")
    static void run_vsx_p9(Work& w) { w(autovectorizable_tag{}); }
    RAZE_AUTOVEC_TARGET("altivec,vsx,power8-vector")
    static void run_vsx_p8(Work& w) { w(autovectorizable_tag{}); }
#  else
    RAZE_AUTOVEC_TARGET("cpu=power10") static void run_vsx_p10(Work& w) { w(autovectorizable_tag{}); }
    RAZE_AUTOVEC_TARGET("cpu=power9")  static void run_vsx_p9(Work& w)  { w(autovectorizable_tag{}); }
    RAZE_AUTOVEC_TARGET("cpu=power8")  static void run_vsx_p8(Work& w)  { w(autovectorizable_tag{}); }
#  endif

    static FnPtr resolve() noexcept {
        const u32 mask = arch::ProcessorFeatures::tier_mask();
        if constexpr (allow_vsx_p10)
            if (mask & (1u << static_cast<u8>(arch::dispatch_tier::vsx_p10))) return &run_vsx_p10;
        if constexpr (allow_vsx_p9)
            if (mask & (1u << static_cast<u8>(arch::dispatch_tier::vsx_p9))) return &run_vsx_p9;
        if constexpr (allow_vsx_p8)
            if (mask & (1u << static_cast<u8>(arch::dispatch_tier::vsx_p8))) return &run_vsx_p8;
        return &run_baseline;
    }
#else
    static constexpr bool needs_dispatch = false;
    static FnPtr resolve() noexcept { return &run_baseline; }
#endif

    static constexpr bool is_single = !needs_dispatch;
    static constexpr FnPtr single() noexcept { return &run_baseline; }

    raze_always_inline static void call(Work& w) {
        if constexpr (needs_dispatch) {
            vx_dispatch_detail::cached_fn<invoke_autovec_helper_t>{}(w);
        }
        else w(autovectorizable_tag{});
    }
};

#undef RAZE_AUTOVEC_TARGET

#endif // !defined(RAZE_TARGET_NAMESPACE)

template <bool IsFstatic = false, sizetype MaxWidth = 0, class Work>
raze_always_inline constexpr auto invoke_scalar_autovec(Work&& w) {
    if (!std::is_constant_evaluated()) {
#if defined(RAZE_TARGET_NAMESPACE)
        w(autovectorizable_tag{});
#else
        if constexpr (IsFstatic) w(autovectorizable_tag{});
        else {
            invoke_autovec_helper_t<std::remove_cvref_t<Work>, MaxWidth>::call(w);
        }
#endif
    }
    else w();

    if constexpr (requires { w.result(); }) return w.result();
}

#endif

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(on)
#endif

__RAZE_ALGORITHM_NAMESPACE_END
#endif
