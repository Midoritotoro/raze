#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_UNCHECKEDALGORITHMS_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_UNCHECKEDALGORITHMS_H_
#include <src/raze/arch/MultiTargetDispatch.h>
#include <src/raze/algorithm/Autovectorizable.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/algorithm/DataSource.h>
#include <src/raze/algorithm/Destination.h>
#include <src/raze/options/Unroller.h>
#include <src/raze/vx/dispatch/SizedSimdDispatcher.h>
#include <raze/vx/DynamicSimd.h>
#include <src/raze/vx/VlaRef.h>
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/vx/hw/configurable/mask/FirstN.h>
#include <src/raze/vx/hw/configurable/mask/FindLastSet.h>
#include <src/raze/algorithm/EqualTo.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(off)
#endif

template <class T>
raze_always_inline constexpr auto unpack_mt_bound_cmp(::raze::algorithm::mt_bound_cmp<::raze::algorithm::mt_cmp_kind::eq, T> c) noexcept {
    return equal_to<T>(c.value);
}
template <class T>
raze_always_inline constexpr auto unpack_mt_bound_cmp(::raze::algorithm::mt_bound_cmp<::raze::algorithm::mt_cmp_kind::ne, T> c) noexcept {
    return not_equal_to<T>(c.value);
}
template <class T>
raze_always_inline constexpr auto unpack_mt_bound_cmp(::raze::algorithm::mt_bound_cmp<::raze::algorithm::mt_cmp_kind::lt, T> c) noexcept {
    return less<T>(c.value);
}
template <class T>
raze_always_inline constexpr auto unpack_mt_bound_cmp(::raze::algorithm::mt_bound_cmp<::raze::algorithm::mt_cmp_kind::gt, T> c) noexcept {
    return greater<T>(c.value);
}
template <class T>
raze_always_inline constexpr auto unpack_mt_bound_cmp(::raze::algorithm::mt_bound_cmp<::raze::algorithm::mt_cmp_kind::le, T> c) noexcept {
    return less_equal<T>(c.value);
}
template <class T>
raze_always_inline constexpr auto unpack_mt_bound_cmp(::raze::algorithm::mt_bound_cmp<::raze::algorithm::mt_cmp_kind::ge, T> c) noexcept {
    return greater_equal<T>(c.value);
}

template <class Arg>
raze_always_inline constexpr decltype(auto) unpack_mt_arg(Arg&& arg) {
    using Clean = std::remove_cvref_t<Arg>;
    if constexpr (::raze::algorithm::is_mt_ptr_range_trait<Clean>::value) {
        using Ptr = decltype(arg.first);
        return iter_data_source<Ptr, Ptr>(arg.first, arg.last);
    }
    else if constexpr (::raze::algorithm::is_mt_ptr_dest_trait<Clean>::value) {
        using Ptr = decltype(arg.out);
        return data_destination<Ptr>(arg.out);
    }
    else if constexpr (::raze::algorithm::is_mt_ptr_iter_trait<Clean>::value) {
        return arg.it;
    }
    else if constexpr (::raze::algorithm::is_mt_bound_cmp_trait<Clean>::value) {
        return __RAZE_ALGORITHM_NS::unpack_mt_bound_cmp(arg);
    }
    else {
        return std::forward<Arg>(arg);
    }
}

template <template <class> class AlgoTpl, class TraitsObj, class... CallArgs>
raze_never_inline auto __run_algo_target_stateless(::raze::algorithm::__algo_param_t<CallArgs>... args) {
    using TargetSupports = options::supports_traits<AlgoTpl, const TraitsObj>;
    return AlgoTpl<TargetSupports>{ TargetSupports(TraitsObj{}) }.dispatch(__RAZE_ALGORITHM_NS::unpack_mt_arg(std::decay_t<decltype(args)>(args))...);
}

template <template <class> class AlgoTpl, class TraitsObj, class... CallArgs>
raze_never_inline auto __run_algo_target_stateful(
    ::raze::algorithm::__algo_param_t<TraitsObj> traits_obj,
    ::raze::algorithm::__algo_param_t<CallArgs>... args)
{
    using TargetSupports = options::supports_traits<AlgoTpl, const TraitsObj>;
    return AlgoTpl<TargetSupports>{ TargetSupports(traits_obj) }.dispatch(__RAZE_ALGORITHM_NS::unpack_mt_arg(std::decay_t<decltype(args)>(args))...);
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

    if constexpr (source<Clean> && contiguous_source<Clean> && !constexpr_sized_source<Clean> &&
                  requires { Clean::to_raw_range(arg.ubegin(), arg.uend()); })
    {
        auto [p0, p1] = Clean::to_raw_range(arg.ubegin(), arg.uend());
        return ::raze::algorithm::mt_ptr_range<decltype(p0)>{ p0, p1 };
    }
    else if constexpr (!source<Clean> && destination<Clean> &&
                       requires { typename Clean::unchecked_iterator_type; requires std::contiguous_iterator<typename Clean::unchecked_iterator_type>; })
    {
        auto* p = ::raze::algorithm::to_address(arg.ubegin());
        return ::raze::algorithm::mt_ptr_dest<decltype(p)>{ p };
    }
    else if constexpr (!source<Clean> && !destination<Clean> && !std::is_pointer_v<Clean> &&
                       std::contiguous_iterator<Clean>)
    {
        auto* p = ::raze::algorithm::to_address(arg);
        return ::raze::algorithm::mt_ptr_iter<decltype(p)>{ p };
    }
    else if constexpr (requires { Clean::__mt_cmp_kind; typename Clean::__mt_value_type; requires Clean::by_value; }) {
        return ::raze::algorithm::mt_bound_cmp<Clean::__mt_cmp_kind, typename Clean::__mt_value_type>{ arg._v };
    }
    else if constexpr (is_passthrough_multitarget_arg<Clean>()) {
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
    else if constexpr (is_passthrough_multitarget_arg<Clean>() ||
                       std::contiguous_iterator<Clean> ||
                       !vectorizable_value_type<Value>)
    {
        return true;
    }
    else {
        using Packed = std::remove_cvref_t<decltype(pack_arg_for_multitarget(std::declval<Arg>()))>;
        if constexpr (meta::is_ast_pack<Packed> || ::raze::algorithm::is_mt_bound_cmp_trait<Packed>::value) {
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

template <class T> struct is_source_trait : std::bool_constant<source<std::remove_cvref_t<T>>> {};
template <class T> struct is_destination_trait : std::bool_constant<!source<std::remove_cvref_t<T>> && destination<std::remove_cvref_t<T>>> {};

template <class Tuple> struct tuple_has_destination : std::false_type {};
template <class... Ts> struct tuple_has_destination<std::tuple<Ts...>>
    : std::bool_constant<(is_destination_trait<Ts>::value || ...)> {};

template <sizetype TargetIdx, template <class> class Pred, sizetype I = 0, class Tuple>
raze_always_inline constexpr decltype(auto) nth_matching_arg(Tuple&& t) noexcept {
    using Elem = std::remove_cvref_t<std::tuple_element_t<I, std::remove_cvref_t<Tuple>>>;
    if constexpr (Pred<Elem>::value) {
        if constexpr (TargetIdx == 0)
            return std::get<I>(t);
        else
            return nth_matching_arg<TargetIdx - 1, Pred, I + 1>(t);
    }
    else {
        return nth_matching_arg<TargetIdx, Pred, I + 1>(t);
    }
}

template <class Src, class Ptr>
raze_always_inline auto wrap_ptr_to_it(Src& src, Ptr* ptr) {
    using It = typename std::remove_cvref_t<Src>::iterator_type;
    if constexpr (std::is_pointer_v<It>) {
        return ptr;
    }
    else {
        auto it = src.begin();
        auto* base_p = ::raze::algorithm::to_address(src.ubegin());
        it += (ptr - base_p);
        return it;
    }
}

template <class Dest, class Ptr>
raze_always_inline auto wrap_ptr_to_dest(Dest& dest, Ptr* ptr) {
    using It = typename std::remove_cvref_t<Dest>::iterator_type;
    if constexpr (std::is_pointer_v<It>) {
        return ptr;
    }
    else {
        auto it = dest.begin();
        auto* base_p = ::raze::algorithm::to_address(dest.ubegin());
        it += (ptr - base_p);
        return it;
    }
}

template <class ExpectedRet, class RawRet, class OrigArgsTuple>
raze_always_inline decltype(auto) rewrap_mt_result(RawRet&& raw, OrigArgsTuple&& orig_args) {
    using RawClean = std::remove_cvref_t<RawRet>;
    if constexpr (std::same_as<ExpectedRet, RawClean>) {
        return std::forward<RawRet>(raw);
    }
    else if constexpr (::raze::algorithm::is_mt_optional_trait<RawClean>::value) {
        if (raw.has_value)
            return ExpectedRet{ std::in_place, std::move(raw.value) };
        return ExpectedRet{ std::nullopt };
    }
    else if constexpr (::raze::algorithm::is_mt_subrange_trait<RawClean>::value) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_it(src0, raw.first), wrap_ptr_to_it(src0, raw.last) };
    }
    else if constexpr (std::is_pointer_v<RawClean>) {
        if constexpr (tuple_has_destination<std::remove_cvref_t<OrigArgsTuple>>::value) {
            auto& dest0 = nth_matching_arg<0, is_destination_trait>(orig_args);
            return wrap_ptr_to_dest(dest0, raw);
        }
        else {
            auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
            return wrap_ptr_to_it(src0, raw);
        }
    }
    else if constexpr (requires { raw.in; raw.out; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        auto& dest0 = nth_matching_arg<0, is_destination_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_it(src0, raw.in), wrap_ptr_to_dest(dest0, raw.out) };
    }
    else if constexpr (requires { raw.in1; raw.in2; raw.out; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        auto& src1 = nth_matching_arg<1, is_source_trait>(orig_args);
        auto& dest0 = nth_matching_arg<0, is_destination_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_it(src0, raw.in1), wrap_ptr_to_it(src1, raw.in2), wrap_ptr_to_dest(dest0, raw.out) };
    }
    else if constexpr (requires { raw.in1; raw.in2; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        auto& src1 = nth_matching_arg<1, is_source_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_it(src0, raw.in1), wrap_ptr_to_it(src1, raw.in2) };
    }
    else if constexpr (requires { raw.min; raw.max; } && std::is_pointer_v<std::remove_cvref_t<decltype(raw.min)>>) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_it(src0, raw.min), wrap_ptr_to_it(src0, raw.max) };
    }
    else if constexpr (requires { raw.in; raw.fun; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_it(src0, raw.in), std::move(raw.fun) };
    }
    else {
        return std::forward<RawRet>(raw);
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

template <class Tag, class Fn>
raze_always_inline bool for_each_predicated(sizetype count, Fn&& fn) {
    if (count == 0) return true;
    sizetype offset = 0;
    if constexpr (vx::vla_tag_type<Tag>) {
#if __RAZE_SVE_VLA_ACTIVE
        const sizetype lanes = vx::size<Tag>();
        raze_disable_unrolling
        do {
            const auto raw_pg = vx::vla_whilelt<Tag>(offset, count);
            const typename Tag::mask_type pg{ raw_pg };
            if constexpr (std::same_as<decltype(fn(offset, pg)), bool>) {
                if (!fn(offset, pg)) return false;
            }
            else {
                fn(offset, pg);
            }
            offset += lanes;
        } while (offset < count);
#elif __RAZE_RVV_VLA_ACTIVE
        const sizetype vlmax = vx::size<Tag>();
        const sizetype aligned = count & ~(vlmax - 1);
        if (aligned != 0) {
            const typename Tag::mask_type full_pg{ vlmax };
            raze_disable_unrolling
            do {
                if constexpr (std::same_as<decltype(fn(offset, full_pg)), bool>) {
                    if (!fn(offset, full_pg)) return false;
                }
                else {
                    fn(offset, full_pg);
                }
                offset += vlmax;
            } while (offset < aligned);
        }
        if (offset < count) {
            const typename Tag::mask_type tail_pg{ count - offset };
            if constexpr (std::same_as<decltype(fn(offset, tail_pg)), bool>) {
                if (!fn(offset, tail_pg)) return false;
            }
            else {
                fn(offset, tail_pg);
            }
        }
#else
        raze_disable_unrolling
        do {
            const sizetype rem = count - offset;
            const auto raw_pg = vx::vla_first_n<Tag>(rem);
            const typename Tag::mask_type pg{ raw_pg };
            const sizetype step = vx::size(pg);
            if constexpr (std::same_as<decltype(fn(offset, pg)), bool>) {
                if (!fn(offset, pg)) return false;
            }
            else {
                fn(offset, pg);
            }
            offset += step;
        } while (offset < count);
#endif
    }
    else {
        raze_disable_unrolling
        do {
            const sizetype rem = count - offset;
            constexpr sizetype lanes = Tag::size();
            const typename Tag::mask_type pg = vx::first_n(rem, options::as<typename Tag::mask_type>());
            if constexpr (std::same_as<decltype(fn(offset, pg)), bool>) {
                if (!fn(offset, pg)) return false;
            }
            else {
                fn(offset, pg);
            }
            offset += lanes;
        } while (offset < count);
    }
    return true;
}

template <class Tag, class Fn>
raze_always_inline void for_each_predicated_backward(sizetype count, Fn&& fn) {
    if (count == 0) return;
    sizetype rem = count;
    if constexpr (vx::vla_tag_type<Tag>) {
#if __RAZE_SVE_VLA_ACTIVE
        const sizetype lanes = vx::size<Tag>();
        raze_disable_unrolling
        do {
            const sizetype active = rem > lanes ? lanes : rem;
            const auto raw_pg = vx::vla_first_n<Tag>(active);
            const typename Tag::mask_type pg{ raw_pg };
            rem -= active;
            if constexpr (std::same_as<decltype(fn(rem, pg, active)), bool>) {
                if (!fn(rem, pg, active)) return;
            }
            else {
                fn(rem, pg, active);
            }
        } while (rem != 0);
#elif __RAZE_RVV_VLA_ACTIVE
        const sizetype vlmax = vx::size<Tag>();
        if (rem >= vlmax) {
            const typename Tag::mask_type full_pg{ vlmax };
            raze_disable_unrolling
            do {
                rem -= vlmax;
                if constexpr (std::same_as<decltype(fn(rem, full_pg, vlmax)), bool>) {
                    if (!fn(rem, full_pg, vlmax)) return;
                }
                else {
                    fn(rem, full_pg, vlmax);
                }
            } while (rem >= vlmax);
        }
        if (rem != 0) {
            const typename Tag::mask_type tail_pg{ rem };
            fn(0, tail_pg, rem);
        }
#else
        raze_disable_unrolling
        do {
            const auto raw_pg = vx::vla_first_n<Tag>(rem);
            const typename Tag::mask_type pg{ raw_pg };
            const sizetype active = vx::size(pg);
            rem -= active;
            if constexpr (std::same_as<decltype(fn(rem, pg, active)), bool>) {
                if (!fn(rem, pg, active)) return;
            }
            else {
                fn(rem, pg, active);
            }
        } while (rem != 0);
#endif
    }
    else {
        raze_disable_unrolling
        do {
            constexpr sizetype lanes = Tag::size();
            const sizetype active = rem > lanes ? lanes : rem;
            rem -= active;
            const auto pg = vx::first_n(active, options::as<typename Tag::mask_type>());
            if constexpr (std::same_as<decltype(fn(rem, pg, active)), bool>) {
                if (!fn(rem, pg, active)) return;
            }
            else {
                fn(rem, pg, active);
            }
        } while (rem != 0);
    }
}

template <class Tag, class Mask, class Pred>
raze_nodiscard raze_always_inline sizetype last_set_in_pg(const Mask& mask, const Pred& pg, sizetype active) noexcept {
    if constexpr (vx::vla_tag_type<Tag>)
        return active - 1 - static_cast<sizetype>(vx::find_last_set[vx::not_null][pg](mask));
    else
        return Tag::size() - 1 - static_cast<sizetype>(vx::find_last_set[vx::not_null](mask & pg));
}

template <class F, class... Args>
raze_nodiscard raze_always_inline decltype(auto) invoke_pred(F& fn, Args&&... args) noexcept {
    using CleanF = std::remove_cvref_t<F>;
    constexpr bool has_vla = ((vx::vla_simd_or_mask_type<std::remove_cvref_t<Args>> || vx::vla_ref_type<std::remove_cvref_t<Args>>) || ...);
    constexpr bool has_ref = (vx::vla_ref_type<std::remove_cvref_t<Args>> || ...);

    if constexpr (sizeof...(Args) == 1 && meta::target_identity_like<CleanF>) {
        return meta::target_identity{}(std::forward<Args>(args)...);
    }
    else if constexpr (!has_vla || meta::target_identity_like<CleanF>) {
        return fn(std::forward<Args>(args)...);
    }
    else if constexpr (meta::is_lazy_callable<CleanF>) {
        return fn(std::forward<Args>(args)...);
    }
    else if constexpr (sizeof...(Args) == 1 && std::invocable<const CleanF&, meta::placeholder<0>>) {
        using Probe = std::remove_cvref_t<decltype(fn(meta::placeholder<0>{}))>;
        if constexpr (meta::expr_node<Probe>) {
            if constexpr (has_ref && vx::is_rvv_vla_active_v)
                return meta::eval_expr_pred(vx::vla_extract_pg(args...), fn(meta::placeholder<0>{}), vx::vla_unwrap(std::forward<Args>(args))...);
            else
                return meta::eval_expr(fn(meta::placeholder<0>{}), vx::vla_unwrap(std::forward<Args>(args))...);
        }
        else if constexpr (!has_ref || std::invocable<F&, Args...>) {
            return fn(std::forward<Args>(args)...);
        }
        else {
            return fn(vx::vla_unwrap(std::forward<Args>(args))...);
        }
    }
    else if constexpr (sizeof...(Args) == 2 && std::invocable<const CleanF&, meta::placeholder<0>, meta::placeholder<1>>) {
        using Probe = std::remove_cvref_t<decltype(fn(meta::placeholder<0>{}, meta::placeholder<1>{}))>;
        if constexpr (meta::expr_node<Probe>) {
            if constexpr (has_ref && vx::is_rvv_vla_active_v)
                return meta::eval_expr_pred(vx::vla_extract_pg(args...), fn(meta::placeholder<0>{}, meta::placeholder<1>{}), vx::vla_unwrap(std::forward<Args>(args))...);
            else
                return meta::eval_expr(fn(meta::placeholder<0>{}, meta::placeholder<1>{}), vx::vla_unwrap(std::forward<Args>(args))...);
        }
        else if constexpr (!has_ref || std::invocable<F&, Args...>) {
            return fn(std::forward<Args>(args)...);
        }
        else {
            return fn(vx::vla_unwrap(std::forward<Args>(args))...);
        }
    }
    else if constexpr (!has_ref || std::invocable<F&, Args...>) {
        return fn(std::forward<Args>(args)...);
    }
    else {
        return fn(vx::vla_unwrap(std::forward<Args>(args))...);
    }
}

template <class Kernel>
raze_always_inline constexpr decltype(auto) kernel_result(Kernel& work) {
#if defined(RAZE_TARGET_NAMESPACE)
    if constexpr (requires { work.mt_result(); }) return work.mt_result();
    else
#endif
    return work.result();
}

template <class Kernel>
raze_always_inline constexpr decltype(auto) kernel_default_result(Kernel& work) {
#if defined(RAZE_TARGET_NAMESPACE)
    if constexpr (requires { work.mt_default_result(); }) return work.mt_default_result();
    else
#endif
    return work.default_result();
}

template <class K>
consteval auto deduce_expected_kernel_ret() {
    if constexpr (requires(K& w) { w.result(); })
        return std::type_identity<decltype(std::declval<K&>().result())>{};
    else
        return std::type_identity<void>{};
}

template <class PredTag, class Kernel>
raze_always_inline decltype(auto) run_predicated(Kernel& work) {
    using Value = typename PredTag::value_type;
    using Mask = typename PredTag::mask_type;
    const sizetype count = work.size() / sizeof(Value);

    constexpr bool has_early_exit = std::same_as<
        decltype(work(predicated_tag{}, PredTag{}, sizetype{}, std::declval<const Mask&>())),
        bool>;

    const bool completed = for_each_predicated<PredTag>(count, [&](sizetype offset, const Mask& pg) raze_always_inline_lambda {
        if constexpr (vx::vla_tag_type<PredTag>) {
            if constexpr (has_early_exit) return work(predicated_tag{}, PredTag{}, offset, pg);
            else                          work(predicated_tag{}, PredTag{}, offset, pg);
        }
        else {
            if constexpr (has_early_exit) return work(predicated_tag{}, PredTag{ ::raze::uninitialized }, offset, pg);
            else                          work(predicated_tag{}, PredTag{ ::raze::uninitialized }, offset, pg);
        }
    });

    if (completed) {
        if constexpr (requires { work(predicated_tag{}); })
            work(predicated_tag{});
    }

    if constexpr (requires { work.result(); }) return __RAZE_ALGORITHM_NS::kernel_result(work);
}

template <class F, class... Args>
raze_always_inline constexpr auto make_kernel(Args&&... args) {
#if defined(raze_cpp_clang) && raze_cpp_clang < 1800
    if constexpr (requires { typename F::kernel(std::forward<Args>(args)...); }) {
        return typename F::kernel(std::forward<Args>(args)...);
    }
    else if constexpr (requires { typename F::template kernel<Args...>(std::forward<Args>(args)...); }) {
        return typename F::template kernel<Args...>(std::forward<Args>(args)...);
    }
    else {
        return typename F::template kernel<std::remove_cvref_t<Args>...>(std::forward<Args>(args)...);
    }
#else
    return typename F::kernel(std::forward<Args>(args)...);
#endif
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
#if !defined(RAZE_TARGET_NAMESPACE) && RAZE_AUTO_MULTITARGET_ENABLED
        using Kernel = decltype(__RAZE_ALGORITHM_NS::make_kernel<F>(__RAZE_META_NS::unpack_ast_arg(std::declval<Args>())...));
#elif defined(raze_cpp_nvhpc) || defined(raze_cpp_msvc_only)
        auto work = __RAZE_ALGORITHM_NS::make_kernel<F>(std::forward<Args>(args)...);
        using Kernel = std::remove_cvref_t<decltype(work)>;
#else
        auto work = __RAZE_ALGORITHM_NS::make_kernel<F>(__RAZE_META_NS::unpack_ast_arg(std::forward<Args>(args))...);
        using Kernel = std::remove_cvref_t<decltype(work)>;
#endif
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
        auto work = __RAZE_ALGORITHM_NS::make_kernel<F>(__RAZE_META_NS::unpack_ast_arg(std::forward<Args>(args))...);
#endif

        if constexpr (requires { work.exit(); } && requires { work.default_result(); }) {
            if (work.exit()) return __RAZE_ALGORITHM_NS::kernel_default_result(work);
        }

        if constexpr (requires { work.expects(); } && raze::is_debug) work.expects();

        if (!std::is_constant_evaluated()) {
            if constexpr (use_native) {
                work(native_tag{});
                if constexpr (requires { work.result(); }) return __RAZE_ALGORITHM_NS::kernel_result(work);
                else return;
            }
        }

        if constexpr (can_manual_vectorize) {
            if (!std::is_constant_evaluated()) {
                constexpr arch::ISA static_isa = target_policy.template resolve_static_isa<Value>();
                constexpr bool has_supported_isa = (static_isa != arch::ISA::None);

                if constexpr (!has_supported_isa && (in_target_pass || options::is_fstatic<Traits>())) {
                    return options::unroller<Traits, vx::scalar_tag>(work);
                }
                else {
                    constexpr bool is_fstatic = in_target_pass ||
                        (is_gcc_or_clang && has_supported_isa) ||
                        has_best || options::is_fstatic<Traits>();

                    constexpr bool is_vla_eligible = is_fstatic && has_supported_isa &&
                        ((vx::has_sve<static_isa> && !RAZE_SVE_FIXED_VLEN) ||
                         (vx::has_rvv<static_isa> && !RAZE_RVV_FIXED_VLEN)) &&
                        !std::is_void_v<vx::vla_norm_t<Value>>;

                    constexpr bool use_vla_2arg = []<class Val, bool Elig, arch::ISA Isa, class K>() consteval {
                        if constexpr (Elig) {
                            using VlaTag = vx::vla_tag<Val, Isa>;
                            return requires(K& w, VlaTag tag) { w(predicated_tag{}, tag); };
                        }
                        return false;
                    }.template operator()<Value, is_vla_eligible, static_isa, Kernel>();

                    constexpr bool use_vla_4arg = []<class Val, bool Elig, arch::ISA Isa, class K>() consteval {
                        if constexpr (Elig) {
                            using VlaTag = vx::vla_tag<Val, Isa>;
                            using VlaPred = typename VlaTag::mask_type;
                            return requires(K& w, VlaTag tag, sizetype off, const VlaPred& pg) {
                                w(predicated_tag{}, tag, off, pg);
                            };
                        }
                        return false;
                    }.template operator()<Value, is_vla_eligible, static_isa, Kernel>();

                    if constexpr (use_vla_2arg) {
                        using VlaTag = vx::vla_tag<Value, static_isa>;
                        work(predicated_tag{}, VlaTag{});
                        if constexpr (requires { work.result(); }) return __RAZE_ALGORITHM_NS::kernel_result(work);
                        else return;
                    }
                    else if constexpr (use_vla_4arg) {
                        using VlaTag = vx::vla_tag<Value, static_isa>;
                        return __RAZE_ALGORITHM_NS::run_predicated<VlaTag>(work);
                    }
                    else if constexpr (is_fstatic && has_supported_isa && (vx::has_sve<static_isa> || vx::has_rvv<static_isa>)) {
                        constexpr sizetype lanes = vx::default_width<static_isa> / (8 * sizeof(Value));
                        using PredTag = vx::simd<Value, vx::runtime_abi<static_isa, lanes>>;
                        using PredMask = typename PredTag::mask_type;
                        if constexpr (requires(Kernel& w, PredTag tag) {
                            w(predicated_tag{}, tag);
                        }) {
                            work(predicated_tag{}, PredTag{ ::raze::uninitialized });
                            if constexpr (requires { work.result(); }) return __RAZE_ALGORITHM_NS::kernel_result(work);
                            else return;
                        }
                        else if constexpr (requires(Kernel& w, PredTag tag, sizetype off, const PredMask& pg) {
                            w(predicated_tag{}, tag, off, pg);
                        }) {
                            return __RAZE_ALGORITHM_NS::run_predicated<PredTag>(work);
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
concept predicated_vector_tag = vectorizable_tag<T> || vx::vla_tag_type<T>;

template <class Proj, class It, class VecVal>
concept same_width_proj = sizeof(std::decay_t<std::invoke_result_t<Proj&, std::iter_reference_t<It>>>) == sizeof(VecVal);

template <class Tag, class Proj, class It, class VecVal>
concept vla_same_width_tag = !vx::vla_tag_type<Tag> || same_width_proj<Proj, It, VecVal>;

template <class T>
concept scalar_tag = std::same_as<T, vx::scalar_tag>;

template <class T>
concept tail_tag = requires { typename T::original_type; } && !vx::simd_type<T>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
