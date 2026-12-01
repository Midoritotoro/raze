#if !defined(raze_cpp_msvc_only) && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_NO_AUTO_MULTITARGET)
#  pragma push_macro("RAZE_TARGET_INCLUDE")
#  pragma push_macro("RAZE_TARGET_BODY")
#  undef  RAZE_TARGET_INCLUDE
#  undef  RAZE_TARGET_BODY
#  define RAZE_TARGET_INCLUDE RAZE_ALGO_HEADER
#  include <src/raze/arch/ForEachTarget.h>
#  pragma pop_macro("RAZE_TARGET_BODY")
#  pragma pop_macro("RAZE_TARGET_INCLUDE")

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Dummy>
struct multitarget_invoker<RAZE_ALGO_TPL, Dummy> {
    static constexpr bool is_exported = true;

    struct binder {
        template <int Tier, class... CallArgs>
        static constexpr auto entry() noexcept {
            if constexpr (Tier == 0)
                return &__RAZE_NS_AVX512VBMI2VLDQ::algorithm::__run_algo_target<
                    __RAZE_NS_AVX512VBMI2VLDQ::options::function_with_traits<
                        __RAZE_NS_AVX512VBMI2VLDQ::algorithm::RAZE_ALGO_TPL>, CallArgs...>;
            else if constexpr (Tier == 1)
                return &__RAZE_NS_AVX512VLBWDQ::algorithm::__run_algo_target<
                    __RAZE_NS_AVX512VLBWDQ::options::function_with_traits<
                        __RAZE_NS_AVX512VLBWDQ::algorithm::RAZE_ALGO_TPL>, CallArgs...>;
            else if constexpr (Tier == 2)
                return &__RAZE_NS_AVX2FMA3::algorithm::__run_algo_target<
                    __RAZE_NS_AVX2FMA3::options::function_with_traits<
                        __RAZE_NS_AVX2FMA3::algorithm::RAZE_ALGO_TPL>, CallArgs...>;
            else if constexpr (Tier == 3)
                return &__RAZE_NS_SSE42::algorithm::__run_algo_target<
                    __RAZE_NS_SSE42::options::function_with_traits<
                        __RAZE_NS_SSE42::algorithm::RAZE_ALGO_TPL>, CallArgs...>;
            else
                return &__RAZE_NS_SSE2::algorithm::__run_algo_target<
                    __RAZE_NS_SSE2::options::function_with_traits<
                        __RAZE_NS_SSE2::algorithm::RAZE_ALGO_TPL>, CallArgs...>;
        }
    };

    template <class TargetPolicy, class Value, class... CallArgs>
    raze_always_inline static auto call(CallArgs&&... args) {
        using D = multitarget_dispatcher<binder, TargetPolicy, Value, std::remove_cvref_t<CallArgs>...>;
        if constexpr (D::active_count() == 1)
            return binder::template entry<D::lowest_tier(), std::remove_cvref_t<CallArgs>...>()(args...);
        else return D::ptr.load(std::memory_order_relaxed)(args...);
    }
};

__RAZE_ALGORITHM_NAMESPACE_END

#endif

#undef RAZE_ALGO_HEADER
#undef RAZE_ALGO_TPL