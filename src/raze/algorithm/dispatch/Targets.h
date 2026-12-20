#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_TARGETS_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_TARGETS_H_
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/vx/dispatch/SizedSimdDispatcher.h>
#include <src/raze/algorithm/dispatch/AlgoUnroller.h>
#include <array>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <arch::ISA A, arch::ISA B>
consteval bool same_arch_family() noexcept {
    return (arch::is_x86_isa<A> && arch::is_x86_isa<B>) ||
           (arch::is_arm_isa<A> && arch::is_arm_isa<B>) ||
           (arch::is_ppc_isa<A> && arch::is_ppc_isa<B>) ||
           (arch::is_riscv_isa<A> && arch::is_riscv_isa<B>) ||
           (arch::is_wasm_isa<A> && arch::is_wasm_isa<B>);
}

template <arch::ISA Target>
consteval arch::ISA find_best_isa_for_arch() noexcept {
    return arch::ISA::None;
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

template <arch::ISA Target>
consteval arch::ISA find_best_supported_isa() noexcept {
    return arch::ISA::None;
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
concept best_isa_default =
    !std::same_as<T, void> &&
    ((sizeof(T) >= 4 && vx::has_avx512f<vx::target_isa()>) ||
     vx::has_avx512bw<vx::target_isa()> ||
     vx::has_vsx_p10<vx::target_isa()> ||
     vx::has_sve2<vx::target_isa()> ||
     vx::has_rvv_b<vx::target_isa()>);

template <arch::ISA ... Features>
class targets {
    template <arch::ISA Target>
    static consteval bool has_arch_targets() noexcept {
        return (same_arch_family<Target, Features>() || ...);
    }

    template <arch::ISA TierISA>
    static consteval arch::ISA resolve_tier_impl() noexcept {
        if constexpr (!has_arch_targets<TierISA>()) {
            return (TierISA == arch::ISA::AVX512VBMI2VLDQ) ? arch::ISA::AVX512VLBWDQ
                 : (TierISA == arch::ISA::AVX2FASTBMI2)    ? arch::ISA::AVX2FMA3
                 : TierISA;
        }
        else {
            return find_best_supported_isa<TierISA, Features...>();
        }
    }
public:
    static constexpr std::array<arch::ISA, sizeof...(Features)> features = { Features... };

    template <class T, class Kernel = void>
    static consteval bool have_best_isa() {
        constexpr arch::ISA best_feature = find_best_isa_for_arch<vx::target_isa(), Features...>();
        return !std::same_as<T, void> &&
            (has_arch_targets<vx::target_isa()>()
                ? (best_feature != arch::ISA::None && vx::single_satisfies<best_feature, vx::target_isa()>())
                : best_isa_default<T>);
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
            return (tier == arch::ISA::AVX512VBMI2VLDQ) ? arch::ISA::AVX512VLBWDQ
                 : (tier == arch::ISA::AVX2FASTBMI2)    ? arch::ISA::AVX2FMA3
                 : tier;
        }
        else {
            switch (tier) {
            case arch::ISA::SSE2:            return resolve_tier_impl<arch::ISA::SSE2>();
            case arch::ISA::SSE42:           return resolve_tier_impl<arch::ISA::SSE42>();
            case arch::ISA::AVX2FMA3:        return resolve_tier_impl<arch::ISA::AVX2FMA3>();
            case arch::ISA::AVX2FASTBMI2:    return resolve_tier_impl<arch::ISA::AVX2FASTBMI2>();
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
        constexpr sizetype max_w = options::get_max_width<Traits>();
        if constexpr (IsFstatic) return vx::dispatch_capped<algo_unroller_t<Traits>::template impl, T, max_w, StaticISA>;
        else if constexpr (!has_arch_targets<vx::target_isa()>()) return vx::dispatch_capped<algo_unroller_t<Traits>::template impl, T, max_w, arch::ISA::None>;
        else return vx::dispatch_capped<algo_unroller_t<Traits>::template impl, T, max_w, arch::ISA::None, Features...>;
    }
};

__RAZE_ALGORITHM_NAMESPACE_END
#endif
