#include <src/raze/arch/TargetDispatchCore.h>
#include <src/raze/arch/MultiTargetDispatch.h>

#if RAZE_AUTO_MULTITARGET_ENABLED
#  if !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_ALGO_EXPORT_ONLY)
#    pragma push_macro("RAZE_TARGET_INCLUDE")
#    pragma push_macro("RAZE_TARGET_BODY")
#    undef  RAZE_TARGET_INCLUDE
#    undef  RAZE_TARGET_BODY
#    if defined(RAZE_ALGO_HEADER)
#      define RAZE_TARGET_INCLUDE RAZE_ALGO_HEADER
#    endif
#    include <src/raze/arch/ForEachTarget.h>
#    pragma pop_macro("RAZE_TARGET_BODY")
#    pragma pop_macro("RAZE_TARGET_INCLUDE")
#  endif

#  if (!defined(__RAZE_IN_FOREACH_PASS) || defined(RAZE_ALGO_EXPORT_ONLY)) && defined(RAZE_ALGO_TPL)

namespace raze::algorithm {

#    define __RAZE_MT_ENTRY(NS, Fn, ...) \
        (&NS::algorithm::Fn<NS::algorithm::RAZE_ALGO_TPL, __VA_ARGS__>)

#    if defined(raze_processor_x86) && (__RAZE_RUN_AVX2FASTBMI2_ALWAYS || \
        (__RAZE_CAN_OPT_IN_AVX2FASTBMI2 && (defined(RAZE_ALGO_AVX2FASTBMI2) || defined(RAZE_ENABLE_AVX2FASTBMI2))))
#      define __RAZE_MT_HAS_AVX2FASTBMI2 1
#    else
#      define __RAZE_MT_HAS_AVX2FASTBMI2 0
#    endif

template <class Dependent>
struct multitarget_invoker<::raze::algorithm::RAZE_ALGO_TPL, Dependent> {
    static constexpr bool is_exported = true;
    static constexpr u32 extra_tiers =
#    if __RAZE_MT_HAS_AVX2FASTBMI2 && !__RAZE_RUN_AVX2FASTBMI2_ALWAYS
        (1u << static_cast<u32>(::raze::arch::dispatch_tier::avx2_fastbmi2));
#    else
        0u;
#    endif

    template <class TraitsObj>
    struct stateless_binder {
        template <::raze::arch::dispatch_tier Tier, class... CallArgs>
        static constexpr auto entry() noexcept {
#if defined(raze_processor_power)
            if constexpr (Tier == ::raze::arch::dispatch_tier::vsx_p10)
                return __RAZE_MT_ENTRY(__RAZE_NS_VSX_P10, __run_algo_target_stateless, TraitsObj, CallArgs...);
            else if constexpr (Tier == ::raze::arch::dispatch_tier::vsx_p9)
                return __RAZE_MT_ENTRY(__RAZE_NS_VSX_P9, __run_algo_target_stateless, TraitsObj, CallArgs...);
            else if constexpr (Tier == ::raze::arch::dispatch_tier::vsx_p8)
                return __RAZE_MT_ENTRY(__RAZE_NS_VSX_P8, __run_algo_target_stateless, TraitsObj, CallArgs...);
            else
                return __RAZE_MT_ENTRY(__RAZE_NS_VSX, __run_algo_target_stateless, TraitsObj, CallArgs...);
#elif defined(raze_processor_arm_64)
            if constexpr (Tier == ::raze::arch::dispatch_tier::sve2)
                return __RAZE_MT_ENTRY(__RAZE_NS_SVE2, __run_algo_target_stateless, TraitsObj, CallArgs...);
            else if constexpr (Tier == ::raze::arch::dispatch_tier::sve)
                return __RAZE_MT_ENTRY(__RAZE_NS_SVE, __run_algo_target_stateless, TraitsObj, CallArgs...);
            else
                return __RAZE_MT_ENTRY(__RAZE_NS_NEON, __run_algo_target_stateless, TraitsObj, CallArgs...);
#elif defined(raze_processor_riscv)
            if constexpr (Tier == ::raze::arch::dispatch_tier::rvv10_b)
                return __RAZE_MT_ENTRY(__RAZE_NS_RVV10_B, __run_algo_target_stateless, TraitsObj, CallArgs...);
            else
                return __RAZE_MT_ENTRY(__RAZE_NS_RVV10, __run_algo_target_stateless, TraitsObj, CallArgs...);
#else
            if constexpr (Tier == ::raze::arch::dispatch_tier::avx512_vbmi2)
                return __RAZE_MT_ENTRY(__RAZE_NS_AVX512VBMI2VLDQ, __run_algo_target_stateless, TraitsObj, CallArgs...);
            else if constexpr (Tier == ::raze::arch::dispatch_tier::avx512)
                return __RAZE_MT_ENTRY(__RAZE_NS_AVX512VLBWDQ, __run_algo_target_stateless, TraitsObj, CallArgs...);
#if __RAZE_MT_HAS_AVX2FASTBMI2
            else if constexpr (Tier == ::raze::arch::dispatch_tier::avx2_fastbmi2)
                return __RAZE_MT_ENTRY(::raze::N_AVX2FASTBMI2, __run_algo_target_stateless, TraitsObj, CallArgs...);
#endif
            else if constexpr (Tier == ::raze::arch::dispatch_tier::avx2)
                return __RAZE_MT_ENTRY(__RAZE_NS_AVX2FMA3, __run_algo_target_stateless, TraitsObj, CallArgs...);
            else if constexpr (Tier == ::raze::arch::dispatch_tier::sse42)
                return __RAZE_MT_ENTRY(__RAZE_NS_SSE42, __run_algo_target_stateless, TraitsObj, CallArgs...);
            else
                return __RAZE_MT_ENTRY(__RAZE_NS_SSE2, __run_algo_target_stateless, TraitsObj, CallArgs...);
#endif
        }
    };

    struct stateful_binder {
        template <::raze::arch::dispatch_tier Tier, class TraitsObj, class... CallArgs>
        static constexpr auto entry() noexcept {
#if defined(raze_processor_power)
            if constexpr (Tier == ::raze::arch::dispatch_tier::vsx_p10)
                return __RAZE_MT_ENTRY(__RAZE_NS_VSX_P10, __run_algo_target_stateful, TraitsObj, CallArgs...);
            else if constexpr (Tier == ::raze::arch::dispatch_tier::vsx_p9)
                return __RAZE_MT_ENTRY(__RAZE_NS_VSX_P9, __run_algo_target_stateful, TraitsObj, CallArgs...);
            else if constexpr (Tier == ::raze::arch::dispatch_tier::vsx_p8)
                return __RAZE_MT_ENTRY(__RAZE_NS_VSX_P8, __run_algo_target_stateful, TraitsObj, CallArgs...);
            else
                return __RAZE_MT_ENTRY(__RAZE_NS_VSX, __run_algo_target_stateful, TraitsObj, CallArgs...);
#elif defined(raze_processor_arm_64)
            if constexpr (Tier == ::raze::arch::dispatch_tier::sve2)
                return __RAZE_MT_ENTRY(__RAZE_NS_SVE2, __run_algo_target_stateful, TraitsObj, CallArgs...);
            else if constexpr (Tier == ::raze::arch::dispatch_tier::sve)
                return __RAZE_MT_ENTRY(__RAZE_NS_SVE, __run_algo_target_stateful, TraitsObj, CallArgs...);
            else
                return __RAZE_MT_ENTRY(__RAZE_NS_NEON, __run_algo_target_stateful, TraitsObj, CallArgs...);
#elif defined(raze_processor_riscv)
            if constexpr (Tier == ::raze::arch::dispatch_tier::rvv10_b)
                return __RAZE_MT_ENTRY(__RAZE_NS_RVV10_B, __run_algo_target_stateful, TraitsObj, CallArgs...);
            else
                return __RAZE_MT_ENTRY(__RAZE_NS_RVV10, __run_algo_target_stateful, TraitsObj, CallArgs...);
#else
            if constexpr (Tier == ::raze::arch::dispatch_tier::avx512_vbmi2)
                return __RAZE_MT_ENTRY(__RAZE_NS_AVX512VBMI2VLDQ, __run_algo_target_stateful, TraitsObj, CallArgs...);
            else if constexpr (Tier == ::raze::arch::dispatch_tier::avx512)
                return __RAZE_MT_ENTRY(__RAZE_NS_AVX512VLBWDQ, __run_algo_target_stateful, TraitsObj, CallArgs...);
#if __RAZE_MT_HAS_AVX2FASTBMI2
            else if constexpr (Tier == ::raze::arch::dispatch_tier::avx2_fastbmi2)
                return __RAZE_MT_ENTRY(::raze::N_AVX2FASTBMI2, __run_algo_target_stateful, TraitsObj, CallArgs...);
#endif
            else if constexpr (Tier == ::raze::arch::dispatch_tier::avx2)
                return __RAZE_MT_ENTRY(__RAZE_NS_AVX2FMA3, __run_algo_target_stateful, TraitsObj, CallArgs...);
            else if constexpr (Tier == ::raze::arch::dispatch_tier::sse42)
                return __RAZE_MT_ENTRY(__RAZE_NS_SSE42, __run_algo_target_stateful, TraitsObj, CallArgs...);
            else
                return __RAZE_MT_ENTRY(__RAZE_NS_SSE2, __run_algo_target_stateful, TraitsObj, CallArgs...);
#endif
        }
    };

    template <class TargetPolicy, class Value, sizetype MaxWidth = 0, class TraitsObj, class... CallArgs>
    raze_always_inline static auto call(const TraitsObj& traits_obj, CallArgs&&... args) {
        using CleanTraits = std::remove_cvref_t<TraitsObj>;

        if constexpr (std::is_empty_v<CleanTraits> && std::is_default_constructible_v<CleanTraits>) {
            using D = multitarget_dispatcher<
                stateless_binder<CleanTraits>, TargetPolicy, Value, extra_tiers, MaxWidth, std::remove_cvref_t<CallArgs>...>;
            return D::invoke(args...);
        }
        else {
            using D = multitarget_dispatcher<
                stateful_binder, TargetPolicy, Value, extra_tiers, MaxWidth, CleanTraits, std::remove_cvref_t<CallArgs>...>;
            return D::invoke(traits_obj, args...);
        }
    }
};

#    undef __RAZE_MT_HAS_AVX2FASTBMI2
#    undef __RAZE_MT_ENTRY

} // namespace raze::algorithm

#  endif
#endif

#if defined(RAZE_ALGO_TPL)
#  undef RAZE_ALGO_TPL
#endif
#if defined(RAZE_ALGO_HEADER) && !defined(RAZE_ALGO_EXPORT_ONLY)
#  undef RAZE_ALGO_HEADER
#endif
#if defined(RAZE_ALGO_AVX2FASTBMI2) && !defined(RAZE_ALGO_EXPORT_ONLY)
#  undef RAZE_ALGO_AVX2FASTBMI2
#endif