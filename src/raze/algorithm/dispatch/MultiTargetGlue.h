#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_MULTITARGETGLUE_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_MULTITARGETGLUE_H_
#include <src/raze/arch/MultiTargetDispatch.h>
#include <src/raze/algorithm/DataSource.h>
#include <src/raze/algorithm/Destination.h>
#include <src/raze/algorithm/EqualTo.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/options/Traits.h>
#include <raze/vx/Simd.h>
#include <tuple>
#include <type_traits>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <::raze::algorithm::mt_cmp_kind K, class T>
raze_always_inline constexpr auto unpack_mt_bound_cmp(::raze::algorithm::mt_bound_cmp<K, T> c) noexcept {
    if constexpr (K == ::raze::algorithm::mt_cmp_kind::eq)      return equal_to<T>(c.value);
    else if constexpr (K == ::raze::algorithm::mt_cmp_kind::ne) return not_equal_to<T>(c.value);
    else if constexpr (K == ::raze::algorithm::mt_cmp_kind::lt) return less<T>(c.value);
    else if constexpr (K == ::raze::algorithm::mt_cmp_kind::gt) return greater<T>(c.value);
    else if constexpr (K == ::raze::algorithm::mt_cmp_kind::le) return less_equal<T>(c.value);
    else                                                        return greater_equal<T>(c.value);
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
    else if constexpr (::raze::algorithm::is_mt_ptr_iter_trait<Clean>::value) return arg.it;
    else if constexpr (::raze::algorithm::is_mt_bound_cmp_trait<Clean>::value) return algorithm::unpack_mt_bound_cmp(arg);
    else return std::forward<Arg>(arg);
}

template <class Param, class T>
raze_always_inline constexpr decltype(auto) __mt_forward_arg(T& arg) noexcept {
    if constexpr (std::is_lvalue_reference_v<Param>) return static_cast<Param>(arg);
    else return std::move(arg);
}

template <template <class> class AlgoTpl, class TraitsObj, class... CallArgs>
raze_never_inline auto __run_algo_target_stateless(::raze::algorithm::__algo_param_t<CallArgs>... args) {
    using TargetSupports = options::supports_traits<AlgoTpl, const TraitsObj>;
    return AlgoTpl<TargetSupports>{ TargetSupports(TraitsObj{}) }.dispatch(
        algorithm::unpack_mt_arg(algorithm::__mt_forward_arg<::raze::algorithm::__algo_param_t<CallArgs>>(args))...);
}

template <template <class> class AlgoTpl, class TraitsObj, class... CallArgs>
raze_never_inline auto __run_algo_target_stateful(
    ::raze::algorithm::__algo_param_t<TraitsObj> traits_obj,
    ::raze::algorithm::__algo_param_t<CallArgs>... args)
{
    using TargetSupports = options::supports_traits<AlgoTpl, const TraitsObj>;
    return AlgoTpl<TargetSupports>{ TargetSupports(traits_obj) }.dispatch(
        algorithm::unpack_mt_arg(algorithm::__mt_forward_arg<::raze::algorithm::__algo_param_t<CallArgs>>(args))...);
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
    else if constexpr (requires { Clean::__mt_cmp_kind; typename Clean::__mt_value_type; requires Clean::by_value; })
        return ::raze::algorithm::mt_bound_cmp<Clean::__mt_cmp_kind, typename Clean::__mt_value_type>{ arg._v };
    else if constexpr (is_passthrough_multitarget_arg<Clean>()) return std::forward<Arg>(arg);
    else if constexpr (std::invocable<const Unwrapped&, meta::placeholder<0>> ||
                       std::invocable<const Unwrapped&, meta::placeholder<0>, meta::placeholder<1>>)
        return meta::make_ast_pack(std::forward<Arg>(arg));
    else return std::forward<Arg>(arg);
}

template <class Arg>
concept mt_wrapped_arg =
    meta::is_ast_pack<std::remove_cvref_t<decltype(pack_arg_for_multitarget(std::declval<Arg>()))>> ||
    ::raze::algorithm::is_mt_bound_cmp_trait<std::remove_cvref_t<decltype(pack_arg_for_multitarget(std::declval<Arg>()))>>::value;

template <class Value, class Arg>
concept mt_scalar_only_callable =
    !std::invocable<std::remove_cvref_t<traits::function_unwrapped<std::remove_cvref_t<Arg>>>&, vx::simd<Value, vx::default_abi>> &&
    !std::invocable<std::remove_cvref_t<traits::function_unwrapped<std::remove_cvref_t<Arg>>>&, vx::simd<Value, vx::default_abi>&> &&
    !std::invocable<std::remove_cvref_t<traits::function_unwrapped<std::remove_cvref_t<Arg>>>&, vx::simd<Value, vx::default_abi>, vx::simd<Value, vx::default_abi>> &&
    !std::invocable<std::remove_cvref_t<traits::function_unwrapped<std::remove_cvref_t<Arg>>>&, vx::simd<Value, vx::default_abi>&, vx::simd<Value, vx::default_abi>&>;

template <class Value, class Arg>
concept mt_non_passthrough_safe =
    (mt_wrapped_arg<Arg> && std::is_copy_constructible_v<std::remove_cvref_t<decltype(pack_arg_for_multitarget(std::declval<Arg>()))>>) ||
    (!mt_wrapped_arg<Arg> && mt_scalar_only_callable<Value, Arg>);

template <class Value, class Arg>
concept arg_multitarget_safe =
    std::is_copy_constructible_v<std::remove_cvref_t<Arg>> &&
    (is_passthrough_multitarget_arg<std::remove_cvref_t<Arg>>() ||
     std::contiguous_iterator<std::remove_cvref_t<Arg>> ||
     !vectorizable_value_type<Value> ||
     mt_non_passthrough_safe<Value, Arg>);

template <class Value, class Arg>
consteval bool is_arg_multitarget_safe() noexcept {
    return arg_multitarget_safe<Value, Arg>;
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
        if constexpr (TargetIdx == 0) return std::get<I>(t);
        else return nth_matching_arg<TargetIdx - 1, Pred, I + 1>(t);
    }
    else return nth_matching_arg<TargetIdx, Pred, I + 1>(t);
}

template <class Wrapper, class Ptr>
raze_always_inline auto wrap_ptr_to_iter(Wrapper& w, Ptr* ptr) {
    using It = typename std::remove_cvref_t<Wrapper>::iterator_type;
    if constexpr (std::is_pointer_v<It>) return ptr;
    else {
        auto it = w.begin();
        auto* base_p = ::raze::algorithm::to_address(w.ubegin());
        it += (ptr - base_p);
        return it;
    }
}

template <class ExpectedRet, class RawRet, class OrigArgsTuple>
raze_always_inline decltype(auto) rewrap_mt_result(RawRet&& raw, OrigArgsTuple&& orig_args) {
    using RawClean = std::remove_cvref_t<RawRet>;
    if constexpr (std::same_as<ExpectedRet, RawClean>) return std::forward<RawRet>(raw);
    else if constexpr (::raze::algorithm::is_mt_optional_trait<RawClean>::value) {
        if (raw.has_value) return ExpectedRet{ std::in_place, std::move(raw.value) };
        return ExpectedRet{ std::nullopt };
    }
    else if constexpr (::raze::algorithm::is_mt_subrange_trait<RawClean>::value) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_iter(src0, raw.first), wrap_ptr_to_iter(src0, raw.last) };
    }
    else if constexpr (std::is_pointer_v<RawClean>) {
        if constexpr (tuple_has_destination<std::remove_cvref_t<OrigArgsTuple>>::value) {
            auto& dest0 = nth_matching_arg<0, is_destination_trait>(orig_args);
            return wrap_ptr_to_iter(dest0, raw);
        }
        else {
            auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
            return wrap_ptr_to_iter(src0, raw);
        }
    }
    else if constexpr (requires { raw.in; raw.out; raw.ok; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        auto& dest0 = nth_matching_arg<0, is_destination_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_iter(src0, raw.in), wrap_ptr_to_iter(dest0, raw.out), raw.ok };
    }
    else if constexpr (requires { raw.in; raw.out; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        auto& dest0 = nth_matching_arg<0, is_destination_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_iter(src0, raw.in), wrap_ptr_to_iter(dest0, raw.out) };
    }
    else if constexpr (requires { raw.in; raw.out1; raw.out2; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        auto& dest0 = nth_matching_arg<0, is_destination_trait>(orig_args);
        auto& dest1 = nth_matching_arg<1, is_destination_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_iter(src0, raw.in), wrap_ptr_to_iter(dest0, raw.out1), wrap_ptr_to_iter(dest1, raw.out2) };
    }
    else if constexpr (requires { raw.in1; raw.in2; raw.out; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        auto& src1 = nth_matching_arg<1, is_source_trait>(orig_args);
        auto& dest0 = nth_matching_arg<0, is_destination_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_iter(src0, raw.in1), wrap_ptr_to_iter(src1, raw.in2), wrap_ptr_to_iter(dest0, raw.out) };
    }
    else if constexpr (requires { raw.in1; raw.in2; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        auto& src1 = nth_matching_arg<1, is_source_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_iter(src0, raw.in1), wrap_ptr_to_iter(src1, raw.in2) };
    }
    else if constexpr (requires { raw.min; raw.max; requires std::is_pointer_v<std::remove_cvref_t<decltype(raw.min)>>; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_iter(src0, raw.min), wrap_ptr_to_iter(src0, raw.max) };
    }
    else if constexpr (requires { raw.in; raw.fun; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_iter(src0, raw.in), std::move(raw.fun) };
    }
    else if constexpr (requires { raw.out; raw.value; requires std::is_pointer_v<std::remove_cvref_t<decltype(raw.out)>>; }) {
        auto& src0 = nth_matching_arg<0, is_source_trait>(orig_args);
        return ExpectedRet{ wrap_ptr_to_iter(src0, raw.out), std::move(raw.value) };
    }
    else return std::forward<RawRet>(raw);
}
#endif

__RAZE_ALGORITHM_NAMESPACE_END
#endif
