#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_UNCHECKEDALGORITHMS_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_UNCHECKEDALGORITHMS_H_
#include <src/raze/algorithm/Autovectorizable.h>
#include <src/raze/algorithm/DataSource.h>
#include <src/raze/algorithm/Destination.h>
#include <src/raze/algorithm/EqualTo.h>
#include <src/raze/algorithm/Localize.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/algorithm/dispatch/AlgoUnroller.h>
#include <src/raze/algorithm/dispatch/BackwardDriver.h>
#include <src/raze/algorithm/dispatch/KernelTraits.h>
#include <src/raze/algorithm/dispatch/MultiTargetGlue.h>
#include <src/raze/algorithm/dispatch/PredicatedDriver.h>
#include <src/raze/algorithm/dispatch/SymmetricDriver.h>
#include <src/raze/algorithm/dispatch/Targets.h>
#include <src/raze/options/Unroller.h>
#include <raze/meta/EvalExpr.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(off)
#endif

template <bool Elig, class Value, arch::ISA Isa, sizetype Lmul, class Kernel>
concept vla_symmetric_ok = Elig && symmetric_kernel_for<Kernel, vx::vla_tag<Value, Isa, Lmul>>;

template <bool Elig, class Value, arch::ISA Isa, sizetype Lmul, class Kernel>
concept vla_backward_ok = Elig && backward_kernel_for<Kernel, vx::vla_tag<Value, Isa, Lmul>>;

template <bool Elig, class Value, arch::ISA Isa, sizetype Lmul, class Kernel>
concept vla_pred_2arg_ok = Elig && requires(Kernel& w, vx::vla_tag<Value, Isa, Lmul> tag) {
    w(predicated_tag{}, tag);
};

template <bool Elig, class Value, arch::ISA Isa, sizetype Lmul, class Kernel>
concept vla_pred_4arg_ok = Elig && requires(
    Kernel& w, vx::vla_tag<Value, Isa, Lmul> tag, sizetype off, const typename vx::vla_tag<Value, Isa, Lmul>::mask_type& pg)
{
    w(predicated_tag{}, tag, off, pg);
};

template <class Kernel>
consteval sizetype kernel_rvv_max_lmul() noexcept {
    if constexpr (requires { Kernel::rvv_max_lmul(); }) return Kernel::rvv_max_lmul();
    else return 1;
}

template <class Traits, arch::ISA Isa, class Kernel>
consteval sizetype select_vla_lmul() noexcept {
    if constexpr (vx::has_rvv<Isa> && !RAZE_RVV_FIXED_VLEN) {
        constexpr sizetype max_lmul = kernel_rvv_max_lmul<Kernel>();
        constexpr sizetype u = options::get_unrolling<Traits>();
        constexpr sizetype capped = (u < max_lmul) ? u : max_lmul;
        if constexpr (capped >= 8)      return 8;
        else if constexpr (capped >= 4) return 4;
        else if constexpr (capped >= 2) return 2;
        else                            return 1;
    }
    else {
        return 1;
    }
}

template <class Kernel>
concept kernel_has_native = requires(Kernel& w) {
    w(native_tag{});
    requires Kernel::native();
};

template <bool Allowed, class Kernel>
concept kernel_manual_vectorizable = Allowed && Kernel::vectorizable();

template <class Kernel>
concept kernel_has_custom_autovec = requires { Kernel::autovectorizable(); };

template <class Kernel>
concept kernel_allows_autovec =
    !kernel_has_custom_autovec<Kernel> ||
    Kernel::autovectorizable();

template <bool Allowed, class Kernel>
concept autovectorizable_kernel_ok =
    Allowed &&
    autovectorizable_kernel<Kernel> &&
    kernel_allows_autovec<Kernel>;

template <class F>
class dispatchable {
    template <class Kernel>
    static consteval auto get_targets() {
        if constexpr (requires { Kernel::targets(); }) return Kernel::targets();
        else return targets<>{};
    }

    template <class Traits, class Value, bool InTargetPass, bool IsGccOrClang, bool HasBest, class TargetPolicy, class Kernel>
    static raze_always_inline auto dispatch_manual_vectorized(TargetPolicy target_policy, Kernel& work) {
        constexpr arch::ISA static_isa = target_policy.template resolve_static_isa<Value>();
        constexpr bool has_supported_isa = (static_isa != arch::ISA::None);

        if constexpr (!has_supported_isa && (InTargetPass || options::is_fstatic<Traits>())) {
            return options::unroller<Traits, vx::scalar_tag>(work);
        }
        else {
            constexpr bool is_fstatic = InTargetPass ||
                (IsGccOrClang && has_supported_isa) ||
                HasBest || options::is_fstatic<Traits>();

            constexpr bool is_vla_eligible = is_fstatic && has_supported_isa &&
                ((vx::has_sve<static_isa> && !RAZE_SVE_FIXED_VLEN) ||
                 (vx::has_rvv<static_isa> && !RAZE_RVV_FIXED_VLEN)) &&
                !std::is_void_v<vx::vla_norm_t<Value>>;

            constexpr sizetype vla_lmul = select_vla_lmul<Traits, static_isa, Kernel>();
            constexpr bool use_vla_symmetric = vla_symmetric_ok<is_vla_eligible, Value, static_isa, vla_lmul, Kernel>;
            constexpr bool use_vla_backward  = vla_backward_ok<is_vla_eligible, Value, static_isa, vla_lmul, Kernel>;
            constexpr bool use_vla_2arg      = vla_pred_2arg_ok<is_vla_eligible, Value, static_isa, vla_lmul, Kernel>;
            constexpr bool use_vla_4arg      = vla_pred_4arg_ok<is_vla_eligible, Value, static_isa, vla_lmul, Kernel>;

            using VlaTag = vx::vla_tag<Value, static_isa, vla_lmul>;
            using EffTraits = std::conditional_t<(vla_lmul > 1),
                options::rebind_unroll_t<(options::get_unrolling<Traits>() / vla_lmul), Traits>, Traits>;

            if constexpr (use_vla_symmetric) {
                return algorithm::run_symmetric<EffTraits, VlaTag>(work);
            }
            else if constexpr (use_vla_backward) {
                return algorithm::run_backward<EffTraits, VlaTag>(work);
            }
            else if constexpr (use_vla_2arg) {
                work(predicated_tag{}, VlaTag{});
                if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
                else return;
            }
            else if constexpr (use_vla_4arg) {
                return algorithm::run_predicated<VlaTag>(work);
            }
            else if constexpr (is_fstatic && has_supported_isa && (vx::has_sve<static_isa> || vx::has_rvv<static_isa>)) {
                constexpr sizetype lanes = vx::default_width<static_isa> / (8 * sizeof(Value));
                using PredTag = vx::simd<Value, vx::runtime_abi<static_isa, lanes>>;
                using PredMask = typename PredTag::mask_type;
                if constexpr (symmetric_kernel_for<Kernel, PredTag>) {
                    return algorithm::run_symmetric<Traits, PredTag>(work);
                }
                else if constexpr (backward_kernel_for<Kernel, PredTag>) {
                    return algorithm::run_backward<Traits, PredTag>(work);
                }
                else if constexpr (requires(Kernel& w, PredTag tag) { w(predicated_tag{}, tag); }) {
                    work(predicated_tag{}, PredTag{ ::raze::uninitialized });
                    if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
                    else return;
                }
                else if constexpr (requires(Kernel& w, PredTag tag, sizetype off, const PredMask& pg) { w(predicated_tag{}, tag, off, pg); }) {
                    return algorithm::run_predicated<PredTag>(work);
                }
                else {
                    constexpr auto dispatcher = target_policy.template make_dispatcher<Value, Traits, Kernel, is_fstatic, static_isa>();
                    return dispatcher(work.size(), work);
                }
            }
            else {
                constexpr auto dispatcher = target_policy.template make_dispatcher<Value, Traits, Kernel, is_fstatic, static_isa>();
                return dispatcher(work.size(), work);
            }
        }
    }
public:
    template <class ... Args>
    constexpr raze_always_inline auto dispatch(Args&& ... args) const {
        using Traits = decltype(static_cast<const F*>(this)->traits());
#if !defined(RAZE_TARGET_NAMESPACE) && RAZE_AUTO_MULTITARGET_ENABLED
        using Kernel = decltype(algorithm::make_kernel<F>(__RAZE_META_NS::unpack_ast_arg(std::declval<Args>())...));
#elif defined(raze_cpp_nvhpc) || defined(raze_cpp_msvc_only)
        auto work = algorithm::make_kernel<F>(std::forward<Args>(args)...);
        using Kernel = std::remove_cvref_t<decltype(work)>;
#else
        auto work = algorithm::make_kernel<F>(__RAZE_META_NS::unpack_ast_arg(std::forward<Args>(args))...);
        using Kernel = std::remove_cvref_t<decltype(work)>;
#endif
        using Value = typename Kernel::vector_value_type;

        constexpr bool can_use_native = kernel_has_native<Kernel>;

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

        constexpr bool can_manual_vectorize = kernel_manual_vectorizable<!force_scalar && !force_autovec, Kernel>;

#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
        constexpr bool can_auto_vectorize = autovectorizable_kernel_ok<!force_scalar && !can_manual_vectorize, Kernel>;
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
                        if (!std::is_constant_evaluated()) {
                            using ExpectedRet = typename decltype(deduce_expected_kernel_ret<Kernel>())::type;
                            if constexpr (std::is_void_v<ExpectedRet>) {
                                Invoker::template call<decltype(target_policy), Value>(
                                    static_cast<const F*>(this)->traits(),
                                    pack_arg_for_multitarget(std::forward<Args>(args))...);
                                return;
                            }
                            else {
                                auto orig_refs = std::forward_as_tuple(args...);
                                return rewrap_mt_result<ExpectedRet>(
                                    Invoker::template call<decltype(target_policy), Value>(
                                        static_cast<const F*>(this)->traits(),
                                        pack_arg_for_multitarget(std::forward<Args>(args))...),
                                    orig_refs);
                            }
                        }
                    }
                }
            }
        }
#endif

#if !defined(RAZE_TARGET_NAMESPACE) && RAZE_AUTO_MULTITARGET_ENABLED
        auto work = algorithm::make_kernel<F>(__RAZE_META_NS::unpack_ast_arg(std::forward<Args>(args))...);
#endif

        if constexpr (requires { work.exit(); } && requires { work.default_result(); }) {
            if (work.exit()) return algorithm::kernel_default_result(work);
        }

        if constexpr (requires { work.expects(); } && raze::is_debug) work.expects();

        if (!std::is_constant_evaluated()) {
            if constexpr (use_native) {
                work(native_tag{});
                if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
                else return;
            }
        }

        if constexpr (can_manual_vectorize) {
            if (!std::is_constant_evaluated()) {
                return dispatch_manual_vectorized<Traits, Value, in_target_pass, is_gcc_or_clang, has_best>(target_policy, work);
            }
        }
#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
        else if constexpr (can_auto_vectorize) return algorithm::invoke_scalar_autovec<in_target_pass || options::is_fstatic<Traits>()>(work);
#endif

        return options::unroller<Traits, vx::scalar_tag>(work);
    }
};

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(on)
#endif

__RAZE_ALGORITHM_NAMESPACE_END
#endif
