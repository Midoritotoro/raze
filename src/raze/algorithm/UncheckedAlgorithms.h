#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_UNCHECKEDALGORITHMS_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_UNCHECKEDALGORITHMS_H_
#include <src/raze/arch/TargetDispatchCore.h>
#include <src/raze/algorithm/Autovectorizable.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/algorithm/DataSource.h>
#include <src/raze/options/Unroller.h>
#include <src/raze/vx/dispatch/SizedSimdDispatcher.h>
#include <src/raze/arch/CpuFeature.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(off)
#endif

template <template <class> class AlgoTpl, class Dummy = void>
struct multitarget_invoker;

template <class F, class Dummy = void>
struct extract_algo_invoker { using type = void; };

template <template <class> class AlgoTpl, class SupportsTraits, class Dummy>
struct extract_algo_invoker<AlgoTpl<SupportsTraits>, Dummy> {
    using type = multitarget_invoker<AlgoTpl, Dummy>;
};

template <class F, class Dummy = void>
using extract_algo_invoker_t = typename extract_algo_invoker<std::remove_cvref_t<F>, Dummy>::type;

#if defined(_WIN32)
constexpr inline sizetype __algo_reg_limit = sizeof(void*);
#else
constexpr inline sizetype __algo_reg_limit = 2 * sizeof(void*);
#endif

template <class T>
using __algo_param_t = std::conditional_t<
    (sizeof(std::remove_cvref_t<T>) <= __algo_reg_limit &&
     std::is_trivially_copyable_v<std::remove_cvref_t<T>>),
    std::remove_cvref_t<T>,
    const std::remove_cvref_t<T>&>;

template <template <class> class AlgoTpl, class TraitsObj, class... CallArgs>
raze_never_inline auto __run_algo_target(__algo_param_t<TraitsObj> traits_obj, __algo_param_t<CallArgs>... args) {
    using TargetSupports = options::supports_traits<AlgoTpl, const TraitsObj>;
    return AlgoTpl<TargetSupports>{ TargetSupports(traits_obj) }.dispatch(auto(args)...);
}

template <class Value, class Arg>
consteval bool is_arg_multitarget_safe() noexcept {
    using Unwrapped = std::remove_cvref_t<traits::function_unwrapped<std::remove_cvref_t<Arg>>>;
    using Wrapped = std::remove_cvref_t<decltype(__RAZE_ALGORITHM_NS::wrap_lazy_arg(std::declval<Arg>()))>;

    if constexpr (is_lazy_callable<Wrapped> || std::same_as<Unwrapped, std::identity>) {
        return true;
    }
    else if constexpr (!vectorizable_value_type<Value>) {
        return true;
    }
    else {
        using ProbeV = vx::simd<Value, vx::default_abi>;
        return !std::invocable<Unwrapped, ProbeV> &&
            !std::invocable<Unwrapped, ProbeV&> &&
            !std::invocable<Unwrapped, ProbeV, ProbeV> &&
            !std::invocable<Unwrapped, ProbeV&, ProbeV&>;
    }
}

template <class Pred, class Proj, class It>
consteval bool is_multitarget_safe_unary() noexcept {
    constexpr bool pred_ok = vx::is_ast_pack<std::remove_cvref_t<Pred>> ||
                             always_scalar_unary<Pred, It>;
    constexpr bool proj_ok = vx::is_ast_pack<std::remove_cvref_t<Proj>> ||
                             std::is_same_v<std::remove_cvref_t<traits::function_unwrapped<Proj>>, std::identity> ||
                             !std::invocable<traits::function_unwrapped<Proj>, simd_value_t<It>>;
    return pred_ok && proj_ok;
}

template <class Pred, class It1, class It2 = It1>
consteval bool is_multitarget_safe_binary() noexcept {
    return vx::is_ast_pack<std::remove_cvref_t<Pred>> ||
           always_scalar_binary<Pred, It1, It2>;
}

template <arch::ISA First, arch::ISA ... Rest>
consteval arch::ISA find_best_isa() {
    if constexpr (sizeof...(Rest) == 0) return First;
    else {
        constexpr arch::ISA best_rest = find_best_isa<Rest...>();
        if constexpr (vx::to_feature_mask<First>() >= vx::to_feature_mask<best_rest>()) return First;
        else return best_rest;
    }
}

template <arch::ISA Target, arch::ISA First, arch::ISA ... Rest>
consteval arch::ISA find_best_supported_isa() {
    if constexpr (sizeof...(Rest) == 0) return vx::single_satisfies<First, Target>() ? First : arch::ISA::None;
    else {
        constexpr arch::ISA rest_supported = find_best_supported_isa<Target, Rest...>();

        if constexpr (!vx::single_satisfies<First, Target>()) return rest_supported;
        else if constexpr (rest_supported == arch::ISA::None) return First;
        else {
            if constexpr (vx::to_feature_mask<First>() >= vx::to_feature_mask<rest_supported>()) return First;
            else return rest_supported;
        }
    }
}

template <class T>
static consteval auto is_best_isa_default() {
    return (sizeof(T) >= 4 && vx::has_avx512f<vx::target_isa()>) || (vx::has_avx512bw<vx::target_isa()>);
}

template <arch::ISA ... Features>
class targets {
public:
    static constexpr std::array<arch::ISA, sizeof...(Features)> features = { Features... };

    template <class T, class Kernel = void>
    static consteval bool have_best_isa() {
        if constexpr (std::same_as<T, void>) return false;
        else if constexpr (sizeof...(Features) == 0) return is_best_isa_default<T>();
        else {
            constexpr arch::ISA best_feature = find_best_isa<Features...>();
            return vx::single_satisfies<best_feature, vx::target_isa()>();
        }
    }

    template <class T>
    static consteval arch::ISA resolve_static_isa() {
        if constexpr (std::same_as<T, void>) return arch::ISA::None;
        if constexpr (sizeof...(Features) == 0) return vx::target_isa();
        else return find_best_supported_isa<vx::target_isa(), Features...>();
    }

    template <class T>
    static consteval arch::ISA resolve_for_tier(arch::ISA tier) noexcept {
        if constexpr (std::same_as<T, void>) return arch::ISA::None;
        else if constexpr (sizeof...(Features) == 0) {
            return (tier == arch::ISA::AVX512VBMI2VLDQ) ? arch::ISA::AVX512VLBWDQ : tier;
        }
        else {
            switch (tier) {
            case arch::ISA::SSE2:            return find_best_supported_isa<arch::ISA::SSE2, Features...>();
            case arch::ISA::SSE42:           return find_best_supported_isa<arch::ISA::SSE42, Features...>();
            case arch::ISA::AVX2FMA3:        return find_best_supported_isa<arch::ISA::AVX2FMA3, Features...>();
            case arch::ISA::AVX512VLBWDQ:    return find_best_supported_isa<arch::ISA::AVX512VLBWDQ, Features...>();
            case arch::ISA::AVX512VBMI2VLDQ: return find_best_supported_isa<arch::ISA::AVX512VBMI2VLDQ, Features...>();
            default:                         return arch::ISA::None;
            }
        }
    }

    template <class T, class Traits, class Kernel, bool IsFstatic, arch::ISA StaticISA>
    static consteval auto make_dispatcher() {
        if constexpr (IsFstatic) return vx::dispatch<options::unroller_t<Traits>::template impl, T, StaticISA>;
        else return vx::dispatch<options::unroller_t<Traits>::template impl, T, arch::ISA::None, Features...>;
    }
};

struct tier_desc {
    arch::ISA isa;
    bool      enabled;
    bool    (*supports)(i32) noexcept;
};

constexpr inline std::array<tier_desc, 5> __all_tiers = {{
    { arch::ISA::AVX512VBMI2VLDQ, __RAZE_RUN_AVX512VBMI2VLDQ != 0, &vx_dispatch_detail::supports_avx512vbmi2vldq },
    { arch::ISA::AVX512VLBWDQ,    __RAZE_RUN_AVX512VLBWDQ    != 0, &vx_dispatch_detail::supports_avx512vlbwdq    },
    { arch::ISA::AVX2FMA3,        __RAZE_RUN_AVX2FMA3        != 0, &vx_dispatch_detail::supports_avx2fma3        },
    { arch::ISA::SSE42,           __RAZE_RUN_SSE42           != 0, &vx_dispatch_detail::supports_sse42           },
    { arch::ISA::SSE2,            __RAZE_RUN_SSE2            != 0, nullptr                                        },
}};

template <class TargetPolicy, class Value>
consteval std::array<bool, 5> make_tier_mask() noexcept {
    std::array<bool, 5> active{};
    arch::ISA prev = arch::ISA::None;
    bool has_any = false;

    for (int i = 4; i >= 0; --i) {
        if (!__all_tiers[i].enabled)
            continue;
        const arch::ISA resolved = TargetPolicy::template resolve_for_tier<Value>(__all_tiers[i].isa);
        if (!has_any || resolved != prev) {
            active[i] = true;
            prev = resolved;
            has_any = true;
        }
    }
    return active;
}

template <class Binder, class TargetPolicy, class Value, class... CallArgs>
struct multitarget_dispatcher {
    static constexpr auto mask = make_tier_mask<TargetPolicy, Value>();

    static consteval int lowest_tier() noexcept {
        for (int i = 4; i >= 0; --i)
            if (mask[i]) return i;
        return 4;
    }

    static consteval int active_count() noexcept {
        int n = 0;
        for (bool b : mask) n += b;
        return n;
    }

    static consteval u32 allowed_tier_bits() noexcept {
        u32 bits = 0;
        for (int i = 0; i < 5; ++i)
            if (mask[i]) bits |= (1u << i);
        return bits;
    }

    using FnPtr = decltype(Binder::template entry<lowest_tier(), CallArgs...>());
    using Ret   = std::invoke_result_t<FnPtr, __algo_param_t<CallArgs>...>;

    template <int I>
    static constexpr FnPtr entry_or_null() noexcept {
        if constexpr (mask[I])
            return Binder::template entry<I, CallArgs...>();
        else
            return nullptr;
    }

    template <int... Is>
    static constexpr std::array<FnPtr, 5> make_table(std::integer_sequence<int, Is...>) noexcept {
        return { entry_or_null<Is>()... };
    }

    static Ret init_and_call(__algo_param_t<CallArgs>... args) {
        static constexpr auto table = make_table(std::make_integer_sequence<int, 5>{});
        const u32 hits = (::raze::arch::ProcessorFeatures::tier_mask() & allowed_tier_bits()) |
                         (1u << lowest_tier());
        FnPtr chosen = table[static_cast<sizetype>(std::countr_zero(hits))];
        ptr.store(chosen, std::memory_order_relaxed);
        return chosen(args...);
    }

    static inline std::atomic<FnPtr> ptr{ &init_and_call };
};

template <class F>
class dispatchable {
    template <class Kernel>
    static consteval auto get_targets() {
        if constexpr (requires { Kernel::targets(); }) return Kernel::targets();
        else return targets<>{};
    }
public:
    template <class ... Args>
    constexpr raze_always_inline auto dispatch(Args&& ... args) const {
        auto work = typename F::kernel(__RAZE_ALGORITHM_NS::wrap_lazy_arg(auto(args))...);

        using Traits = decltype(static_cast<const F*>(this)->traits());
        using Kernel = decltype(work);
        using Value = typename Kernel::vector_value_type;

        if constexpr (requires { work.exit(); } && requires { work.default_result(); }) {
            if (work.exit()) return work.default_result();
        }

        if constexpr (requires { work.expects(); } && raze::is_debug) work.expects();

        if !consteval {
            constexpr bool can_use_native = requires { work(native_tag{}); } && []() constexpr {
                if constexpr (requires { Kernel::native(); }) return Kernel::native();
                else return false;
            }();
            if constexpr (can_use_native && !options::is_fscalar<Traits>()) {
                work(native_tag{});
                return work.result();
            }
        }

        constexpr auto target_policy = get_targets<Kernel>();
        constexpr bool has_best = target_policy.template have_best_isa<Value, Kernel>();

#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
        constexpr bool is_gcc_or_clang = true;
#else
        constexpr bool is_gcc_or_clang = false;
#endif

        constexpr bool force_scalar = options::is_fscalar<Traits>() || options::get_strategy<Traits>().is_scalar();

#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
        constexpr bool can_auto_vectorize = []() consteval {
            if constexpr (force_scalar) return false;
            else if constexpr (!options::get_strategy<Traits>().is_autovec() && !options::is_fautovec<Traits>()) return false;
            else return autovectorizable_kernel<Kernel>;
        }();
#else
        constexpr bool can_auto_vectorize = false;
#endif

        constexpr bool can_manual_vectorize = []() consteval {
            if constexpr (force_scalar || options::is_fautovec<Traits>()) return false;
            else if constexpr (!has_best && can_auto_vectorize) return false;
            else return Kernel::vectorizable();
        }();

        if constexpr (can_manual_vectorize) {
            if !consteval {
                constexpr arch::ISA static_isa = target_policy.template resolve_static_isa<Value>();
                constexpr bool has_supported_isa = (static_isa != arch::ISA::None);

#if defined(RAZE_TARGET_NAMESPACE)
                constexpr bool in_target_pass = true;
#else
                constexpr bool in_target_pass = false;
#endif

                if constexpr (!has_supported_isa && (in_target_pass || options::is_fstatic<Traits>())) {
                    return options::unroller<Traits, vx::scalar_tag>(work);
                }
                else {
#if !defined(RAZE_TARGET_NAMESPACE) && !defined(raze_cpp_msvc_only) && !defined(RAZE_NO_AUTO_MULTITARGET)
                    using Invoker = extract_algo_invoker_t<F, Value>;
                    constexpr bool all_args_safe = (is_arg_multitarget_safe<Value, Args>() && ...);

                    if constexpr (!has_best && !options::is_fstatic<Traits>() &&
                        all_args_safe && requires { Invoker::is_exported; })
                    {
                        return Invoker::template call<decltype(target_policy), Value>(
                            static_cast<const F*>(this)->traits(),
                            vx::make_ast_pack(std::forward<Args>(args))...);
                    }
#endif
                    constexpr bool is_fstatic = (is_gcc_or_clang && has_supported_isa && (
                        !options::get_strategy<Traits>().is_autovec() || !autovectorizable_kernel<Kernel>))
                        || (has_best || options::is_fstatic<Traits>());

                    constexpr auto dispatcher = target_policy.template make_dispatcher<Value, Traits, Kernel, is_fstatic, static_isa>();
                    return dispatcher(work.size(), work);
                }
            }
        }
        else if constexpr (can_auto_vectorize) return invoke_scalar_autovec<options::is_fstatic<Traits>()>(work);

        return options::unroller<Traits, vx::scalar_tag>(work);
    }
};

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(on)
#endif

template <class T>
concept vectorizable_tag = !std::same_as<T, vx::scalar_tag> && vx::simd_type<T>;

template <class T>
concept scalar_tag = std::same_as<T, vx::scalar_tag>;

template <class T>
concept tail_tag = requires(T) { typename T::original_type; } && !vx::simd_type<T>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
