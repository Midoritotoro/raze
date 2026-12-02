#if !defined(raze_cpp_msvc_only) && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_NO_AUTO_MULTITARGET)
#  pragma push_macro("RAZE_TARGET_INCLUDE")
#  pragma push_macro("RAZE_TARGET_BODY")
#  undef  RAZE_TARGET_INCLUDE
#  undef  RAZE_TARGET_BODY
#  define RAZE_TARGET_INCLUDE RAZE_ALGO_HEADER
#  include <src/raze/arch/ForEachTarget.h>
#  pragma pop_macro("RAZE_TARGET_BODY")
#  pragma pop_macro("RAZE_TARGET_INCLUDE")

#if defined(RAZE_ALGO_TPL) 

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Dummy>
struct multitarget_invoker<RAZE_ALGO_TPL, Dummy> {
    static constexpr bool is_exported = true;

    struct binder {
        template <int Tier, class TraitsObj, class... CallArgs>
        static constexpr auto entry() noexcept {
            if constexpr (Tier == 0) return &__RAZE_NS_AVX512VBMI2VLDQ::algorithm::__run_algo_target<__RAZE_NS_AVX512VBMI2VLDQ::algorithm::RAZE_ALGO_TPL, TraitsObj, CallArgs...>;
            else if constexpr (Tier == 1) return &__RAZE_NS_AVX512VLBWDQ::algorithm::__run_algo_target<__RAZE_NS_AVX512VLBWDQ::algorithm::RAZE_ALGO_TPL, TraitsObj, CallArgs...>;
            else if constexpr (Tier == 2) return &__RAZE_NS_AVX2FMA3::algorithm::__run_algo_target<__RAZE_NS_AVX2FMA3::algorithm::RAZE_ALGO_TPL, TraitsObj, CallArgs...>;
            else if constexpr (Tier == 3) return &__RAZE_NS_SSE42::algorithm::__run_algo_target<__RAZE_NS_SSE42::algorithm::RAZE_ALGO_TPL, TraitsObj, CallArgs...>;
            else return &__RAZE_NS_SSE2::algorithm::__run_algo_target<__RAZE_NS_SSE2::algorithm::RAZE_ALGO_TPL, TraitsObj, CallArgs...>;
        }
    };

    template <class TargetPolicy, class Value, class TraitsObj, class... CallArgs>
    raze_always_inline static auto call(const TraitsObj& traits_obj, CallArgs&&... args) {
        using CleanTraits = std::remove_cvref_t<TraitsObj>;
        using D = multitarget_dispatcher<
            binder, TargetPolicy, Value, CleanTraits, std::remove_cvref_t<CallArgs>...>;

        if constexpr (D::active_count() == 1) return binder::template entry<D::lowest_tier(), CleanTraits, 
            std::remove_cvref_t<CallArgs>...>()(traits_obj, args...);
        else return D::ptr.load(std::memory_order_relaxed)(traits_obj, args...);
    }
};

__RAZE_ALGORITHM_NAMESPACE_END

#    undef RAZE_ALGO_TPL
#  endif
#endif

#undef RAZE_ALGO_HEADER