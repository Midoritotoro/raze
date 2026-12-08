#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_UNCHECKEDALGORITHMS_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_UNCHECKEDALGORITHMS_H_
#include <src/raze/arch/MultiTargetDispatch.h>
#include <src/raze/algorithm/Autovectorizable.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/algorithm/DataSource.h>
#include <src/raze/algorithm/Destination.h>
#include <src/raze/options/Unroller.h>
#include <src/raze/vx/dispatch/SizedSimdDispatcher.h>
#include <src/raze/arch/CpuFeature.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(off)
#endif

template <template <class> class AlgoTpl, class TraitsObj, class... CallArgs>
raze_never_inline auto __run_algo_target_stateless(::raze::algorithm::__algo_param_t<CallArgs>... args) {
    using TargetSupports = options::supports_traits<AlgoTpl, const TraitsObj>;
    return AlgoTpl<TargetSupports>{ TargetSupports(TraitsObj{}) }.dispatch(auto(args)...);
}

template <template <class> class AlgoTpl, class TraitsObj, class... CallArgs>
raze_never_inline auto __run_algo_target_stateful(
    ::raze::algorithm::__algo_param_t<TraitsObj> traits_obj,
    ::raze::algorithm::__algo_param_t<CallArgs>... args)
{
    using TargetSupports = options::supports_traits<AlgoTpl, const TraitsObj>;
    return AlgoTpl<TargetSupports>{ TargetSupports(traits_obj) }.dispatch(auto(args)...);
}

#if !defined(RAZE_TARGET_NAMESPACE) && RAZE_AUTO_MULTITARGET_ENABLED
template <class Arg>
consteval bool is_passthrough_multitarget_arg() noexcept {
    using Clean = std::remove_cvref_t<Arg>;
    using Unwrapped = std::remove_cvref_t<traits::function_unwrapped<Clean>>;

    return source<Clean> ||
           destination<Clean> ||
           std::is_arithmetic_v<Clean> ||
           std::is_enum_v<Clean> ||
           std::is_pointer_v<Clean> ||
           std::is_member_pointer_v<Clean> ||
           std::same_as<Unwrapped, std::identity> ||
           meta::is_ast_pack<Clean> ||
           meta::is_lazy_callable<Clean> ||
           vx::simd_or_mask_type<Clean>;
}

template <class Arg>
raze_always_inline constexpr decltype(auto) pack_arg_for_multitarget(Arg&& arg) {
    using Clean = std::remove_cvref_t<Arg>;
    using Unwrapped = std::remove_cvref_t<traits::function_unwrapped<Clean>>;

    if constexpr (is_passthrough_multitarget_arg<Clean>()) {
        return std::forward<Arg>(arg);
    }
    else if constexpr (std::invocable<const Unwrapped&, meta::placeholder<0>> ||
                       std::invocable<const Unwrapped&, meta::placeholder<0>, meta::placeholder<1>>)
    {
        return meta::make_ast_pack(std::forward<Arg>(arg));
    }
    else {
        return std::forward<Arg>(arg);
    }
}

template <class Value, class Arg>
consteval bool is_arg_multitarget_safe() noexcept {
    using Clean = std::remove_cvref_t<Arg>;
    if constexpr (!std::is_copy_constructible_v<Clean>) {
        return false;
    }
    else if constexpr (is_passthrough_multitarget_arg<Clean>() || !vectorizable_value_type<Value>) {
        return true;
    }
    else {
        using Packed = std::remove_cvref_t<decltype(pack_arg_for_multitarget(std::declval<Arg>()))>;
        if constexpr (meta::is_ast_pack<Packed>) {
            return std::is_copy_constructible_v<Packed>;
        }
        else {
            using Unwrapped = std::remove_cvref_t<traits::function_unwrapped<Clean>>;
            using ProbeV = vx::simd<Value, vx::default_abi>;
            return !std::invocable<Unwrapped&, ProbeV> &&
                   !std::invocable<Unwrapped&, ProbeV&> &&
                   !std::invocable<Unwrapped&, ProbeV, ProbeV> &&
                   !std::invocable<Unwrapped&, ProbeV&, ProbeV&>;
        }
    }
}
#endif

template <arch::ISA A, arch::ISA B>
consteval bool same_arch_family() noexcept {
    return (arch::is_x86_isa<A> && arch::is_x86_isa<B>) ||
           (arch::is_arm_isa<A> && arch::is_arm_isa<B>) ||
           (arch::is_ppc_isa<A> && arch::is_ppc_isa<B>) ||
           (arch::is_riscv_isa<A> && arch::is_riscv_isa<B>) ||
           (arch::is_wasm_isa<A> && arch::is_wasm_isa<B>);
}

template <arch::ISA Target, arch::ISA First, arch::ISA ... Rest>
consteval arch::ISA find_best_isa_for_arch() {
    if constexpr (sizeof...(Rest) == 0) return same_arch_family<Target, First>() ? First : arch::ISA::None;
    else {
        constexpr arch::ISA best_rest = find_best_isa_for_arch<Target, Rest...>();
        if constexpr (!same_arch_family<Target, First>()) return best_rest;
        else if constexpr (best_rest == arch::ISA::None) return First;
        else if constexpr (vx::to_feature_mask<First>() >= vx::to_feature_mask<best_rest>()) return First;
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
    return (sizeof(T) >= 4 && vx::has_avx512f<vx::target_isa()>) ||
           vx::has_avx512bw<vx::target_isa()> ||
           vx::has_vsx_p10<vx::target_isa()> ||
           vx::has_sve2<vx::target_isa()> ||
           vx::has_rvv_b<vx::target_isa()>;
}

template <arch::ISA ... Features>
class targets {
    template <arch::ISA Target>
    static consteval bool has_arch_targets() noexcept {
        if constexpr (sizeof...(Features) == 0) return false;
        else return (same_arch_family<Target, Features>() || ...);
    }

    template <arch::ISA TierISA>
    static consteval arch::ISA resolve_tier_impl() noexcept {
        if constexpr (!has_arch_targets<TierISA>()) {
            return (TierISA == arch::ISA::AVX512VBMI2VLDQ) ? arch::ISA::AVX512VLBWDQ : TierISA;
        }
        else {
            return find_best_supported_isa<TierISA, Features...>();
        }
    }
public:
    static constexpr std::array<arch::ISA, sizeof...(Features)> features = { Features... };

    template <class T, class Kernel = void>
    static consteval bool have_best_isa() {
        if constexpr (std::same_as<T, void>) return false;
        else if constexpr (!has_arch_targets<vx::target_isa()>()) return is_best_isa_default<T>();
        else {
            constexpr arch::ISA best_feature = find_best_isa_for_arch<vx::target_isa(), Features...>();
            return best_feature != arch::ISA::None && vx::single_satisfies<best_feature, vx::target_isa()>();
        }
    }

    template <class T>
    static consteval arch::ISA resolve_static_isa() {
        if constexpr (std::same_as<T, void>) return arch::ISA::None;
        else if constexpr (!has_arch_targets<vx::target_isa()>()) return vx::target_isa();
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
            case arch::ISA::SSE2:            return resolve_tier_impl<arch::ISA::SSE2>();
            case arch::ISA::SSE42:           return resolve_tier_impl<arch::ISA::SSE42>();
            case arch::ISA::AVX2FMA3:        return resolve_tier_impl<arch::ISA::AVX2FMA3>();
            case arch::ISA::AVX512VLBWDQ:    return resolve_tier_impl<arch::ISA::AVX512VLBWDQ>();
            case arch::ISA::AVX512VBMI2VLDQ: return resolve_tier_impl<arch::ISA::AVX512VBMI2VLDQ>();
            case arch::ISA::NEON:            return resolve_tier_impl<arch::ISA::NEON>();
            case arch::ISA::SVE:             return resolve_tier_impl<arch::ISA::SVE>();
            case arch::ISA::SVE2:            return resolve_tier_impl<arch::ISA::SVE2>();
            case arch::ISA::VMX:             return resolve_tier_impl<arch::ISA::VMX>();
            case arch::ISA::VSX:             return resolve_tier_impl<arch::ISA::VSX>();
            case arch::ISA::VSX_P8:          return resolve_tier_impl<arch::ISA::VSX_P8>();
            case arch::ISA::VSX_P9:          return resolve_tier_impl<arch::ISA::VSX_P9>();
            case arch::ISA::VSX_P10:         return resolve_tier_impl<arch::ISA::VSX_P10>();
            case arch::ISA::RVV10:           return resolve_tier_impl<arch::ISA::RVV10>();
            case arch::ISA::RVV10_B:         return resolve_tier_impl<arch::ISA::RVV10_B>();
            case arch::ISA::WASM_SIMD128:    return resolve_tier_impl<arch::ISA::WASM_SIMD128>();
            case arch::ISA::WASM_RELAXED_SIMD: return resolve_tier_impl<arch::ISA::WASM_RELAXED_SIMD>();
            default:                         return arch::ISA::None;
            }
        }
    }

    template <class T, class Traits, class Kernel, bool IsFstatic, arch::ISA StaticISA>
    static consteval auto make_dispatcher() {
        if constexpr (IsFstatic) return vx::dispatch<options::unroller_t<Traits>::template impl, T, StaticISA>;
        else if constexpr (!has_arch_targets<vx::target_isa()>()) return vx::dispatch<options::unroller_t<Traits>::template impl, T, arch::ISA::None>;
        else return vx::dispatch<options::unroller_t<Traits>::template impl, T, arch::ISA::None, Features...>;
    }
};

template <class PredTag, class Kernel>
raze_always_inline decltype(auto) run_predicated(Kernel& work) {
    using Value = typename PredTag::value_type;
    using Mask = typename PredTag::mask_type;
    constexpr sizetype lanes = PredTag::size();
    const sizetype count = work.size() / sizeof(Value);

    constexpr bool has_early_exit = std::same_as<
        decltype(work(predicated_tag{}, PredTag{ ::raze::uninitialized }, sizetype{}, std::declval<const Mask&>())),
        bool>;

    if (count != 0) {
        sizetype offset = 0;
        raze_disable_unrolling
        do {
            const Mask pg = vx::first_n(count - offset, options::as<Mask>());

            if constexpr (has_early_exit) {
                if (!work(predicated_tag{}, PredTag{ ::raze::uninitialized }, offset, pg)) {
                    if constexpr (requires { work.result(); }) return work.result();
                    else return;
                }
            }
            else {
                work(predicated_tag{}, PredTag{ ::raze::uninitialized }, offset, pg);
            }
            offset += lanes;
        } while (offset < count);
    }

    if constexpr (requires { work(predicated_tag{}); })
        work(predicated_tag{});

    if constexpr (requires { work.result(); }) return work.result();
}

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
        using Traits = decltype(static_cast<const F*>(this)->traits());
        using Kernel = decltype(typename F::kernel(__RAZE_META_NS::unpack_ast_arg(std::declval<Args>())...));
        using Value = typename Kernel::vector_value_type;

        constexpr bool can_use_native = requires(Kernel& w) { w(native_tag{}); } && []() consteval {
            if constexpr (requires { Kernel::native(); }) return Kernel::native();
            else return false;
        }();

        constexpr auto target_policy = get_targets<Kernel>();
        constexpr bool has_best = target_policy.template have_best_isa<Value, Kernel>();

#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
        constexpr bool is_gcc_or_clang = true;
#else
        constexpr bool is_gcc_or_clang = false;
#endif

        constexpr bool force_scalar = options::is_fscalar<Traits>() || options::get_strategy<Traits>().is_scalar();
        constexpr bool force_autovec = options::is_fautovec<Traits>() || options::get_strategy<Traits>().is_autovec();
        constexpr bool use_native = can_use_native && !force_scalar && !force_autovec;

        constexpr bool can_manual_vectorize = []() consteval {
            if constexpr (force_scalar || force_autovec) return false;
            else return Kernel::vectorizable();
        }();

#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
        constexpr bool can_auto_vectorize = (!force_scalar && !can_manual_vectorize && autovectorizable_kernel<Kernel>) && []() consteval {
            if constexpr (requires { Kernel::autovectorizable(); }) return Kernel::autovectorizable();
            else return true;
        }();
#else
        constexpr bool can_auto_vectorize = false;
#endif

#if defined(RAZE_TARGET_NAMESPACE)
        constexpr bool in_target_pass = true;
#else
        constexpr bool in_target_pass = false;
#endif

#if !defined(RAZE_TARGET_NAMESPACE) && RAZE_AUTO_MULTITARGET_ENABLED
        if constexpr (can_manual_vectorize && !use_native &&
                      !has_best && !options::is_fstatic<Traits>())
        {
            using Invoker = ::raze::algorithm::extract_algo_invoker_t<F, Value>;
            if constexpr (!std::is_void_v<Invoker>) {
                if constexpr (Invoker::is_exported) {
                    using Plan = ::raze::algorithm::tier_plan<decltype(target_policy), Value>;
                    constexpr arch::ISA static_isa = target_policy.template resolve_static_isa<Value>();
                    constexpr bool need_mt = (Plan::active_count() > 1) ||
                        (Plan::active_count() == 1 &&
                         !(target_policy.template resolve_for_tier<Value>(Plan::lowest_tier_isa) == static_isa &&
                           vx::single_satisfies<Plan::lowest_tier_isa, vx::target_isa()>()));

                    if constexpr (need_mt && (is_arg_multitarget_safe<Value, Args>() && ...)) {
                        if !consteval {
                            return Invoker::template call<decltype(target_policy), Value>(
                                static_cast<const F*>(this)->traits(),
                                pack_arg_for_multitarget(std::forward<Args>(args))...);
                        }
                    }
                }
            }
        }
#endif

        auto work = typename F::kernel(__RAZE_META_NS::unpack_ast_arg(std::forward<Args>(args))...);

        if constexpr (requires { work.exit(); } && requires { work.default_result(); }) {
            if (work.exit()) return work.default_result();
        }

        if constexpr (requires { work.expects(); } && raze::is_debug) work.expects();

        if !consteval {
            if constexpr (use_native) {
                work(native_tag{});
                return work.result();
            }
        }

        if constexpr (can_manual_vectorize) {
            if !consteval {
                constexpr arch::ISA static_isa = target_policy.template resolve_static_isa<Value>();
                constexpr bool has_supported_isa = (static_isa != arch::ISA::None);

                if constexpr (!has_supported_isa && (in_target_pass || options::is_fstatic<Traits>())) {
                    return options::unroller<Traits, vx::scalar_tag>(work);
                }
                else {
                    constexpr bool is_fstatic = in_target_pass ||
                        (is_gcc_or_clang && has_supported_isa) ||
                        has_best || options::is_fstatic<Traits>();

                    if constexpr (is_fstatic && has_supported_isa && (vx::has_sve<static_isa> || vx::has_rvv<static_isa>)) {
                        constexpr sizetype lanes = vx::default_width<static_isa> / (8 * sizeof(Value));
                        using PredTag = vx::simd<Value, vx::runtime_abi<static_isa, lanes>>;
                        using PredMask = typename PredTag::mask_type;
                        if constexpr (requires(Kernel& w, PredTag tag) {
                            w(predicated_tag{}, tag);
                        }) {
                            work(predicated_tag{}, PredTag{ ::raze::uninitialized });
                            if constexpr (requires { work.result(); }) return work.result();
                            else return;
                        }
                        else if constexpr (requires(Kernel& w, PredTag tag, sizetype off, const PredMask& pg) {
                            w(predicated_tag{}, tag, off, pg);
                        }) {
                            return __RAZE_ALGORITHM_NS::run_predicated<PredTag>(work);
                        }
                    }

                    constexpr auto dispatcher = target_policy.template make_dispatcher<Value, Traits, Kernel, is_fstatic, static_isa>();
                    return dispatcher(work.size(), work);
                }
            }
        }
#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
        else if constexpr (can_auto_vectorize) return __RAZE_ALGORITHM_NS::invoke_scalar_autovec<in_target_pass || options::is_fstatic<Traits>()>(work);
#endif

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
