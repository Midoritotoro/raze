#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_)
#    define RAZE_P10_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_)
#    define RAZE_P20_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_)
#    define RAZE_P30_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_)
#    define RAZE_P40_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_)
#    define RAZE_P50_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/traits/FunctionPass.h>
#include <src/raze/traits/SimdTypeCheck.h>
#include <raze/vx/EvalExpr.h>
#include <src/raze/vx/Concepts.h>
#include <raze/vx/Abi.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class It>
using simd_value_t = vx::simd<std::iter_value_t<It>, vx::default_abi>;

template <class It>
using simd_mask_value_t = vx::simd_mask<std::iter_value_t<It>, vx::default_abi>;

struct lazy_callable_base {};

template <class OrigFn, class Ast>
struct lazy_unary_callable {
    raze_no_unique_address OrigFn _orig;
    raze_no_unique_address Ast    _ast;

    template <vx::simd_or_mask_type V>
    constexpr auto operator()(const V& v) const noexcept {
        return vx::eval_expr(_ast, v);
    }

    template <class X>
        requires (!vx::simd_or_mask_type<std::remove_cvref_t<X>> &&
                  !vx::expr_node<std::remove_cvref_t<X>>)
    constexpr decltype(auto) operator()(X&& x) const {
        return _orig(std::forward<X>(x));
    }
};

template <class OrigFn, class Ast>
struct lazy_binary_callable {
    raze_no_unique_address OrigFn _orig;
    raze_no_unique_address Ast    _ast;

    template <class V1, class V2>
        requires (vx::simd_or_mask_type<std::remove_cvref_t<V1>> ||
                  vx::simd_or_mask_type<std::remove_cvref_t<V2>>)
    constexpr auto operator()(const V1& v1, const V2& v2) const noexcept {
        return vx::eval_expr(_ast, v1, v2);
    }

    template <class X, class Y>
        requires (!vx::simd_or_mask_type<std::remove_cvref_t<X>> &&
                  !vx::simd_or_mask_type<std::remove_cvref_t<Y>> &&
                  !vx::expr_node<std::remove_cvref_t<X>> &&
                  !vx::expr_node<std::remove_cvref_t<Y>>)
    constexpr decltype(auto) operator()(X&& x, Y&& y) const {
        return _orig(std::forward<X>(x), std::forward<Y>(y));
    }
};

template <class OrigFn, class Ast1, class Ast2>
struct lazy_dual_callable {
    raze_no_unique_address OrigFn _orig;
    raze_no_unique_address Ast1   _ast1;
    raze_no_unique_address Ast2   _ast2;

    template <vx::simd_or_mask_type V>
    constexpr auto operator()(const V& v) const noexcept {
        return vx::eval_expr(_ast1, v);
    }

    template <class V1, class V2>
        requires (vx::simd_or_mask_type<std::remove_cvref_t<V1>> ||
                  vx::simd_or_mask_type<std::remove_cvref_t<V2>>)
    constexpr auto operator()(const V1& v1, const V2& v2) const noexcept {
        return vx::eval_expr(_ast2, v1, v2);
    }

    template <class... Xs>
        requires (!(vx::simd_or_mask_type<std::remove_cvref_t<Xs>> || ...) &&
                  !(vx::expr_node<std::remove_cvref_t<Xs>> || ...))
    constexpr decltype(auto) operator()(Xs&&... xs) const {
        return _orig(std::forward<Xs>(xs)...);
    }
};

template <class T> struct is_lazy_callable_trait : std::false_type {};
template <class O, class A> struct is_lazy_callable_trait<lazy_unary_callable<O, A>> : std::true_type {};
template <class O, class A> struct is_lazy_callable_trait<lazy_binary_callable<O, A>> : std::true_type {};
template <class O, class A1, class A2> struct is_lazy_callable_trait<lazy_dual_callable<O, A1, A2>> : std::true_type {};

template <class T>
concept is_lazy_callable = is_lazy_callable_trait<std::remove_cvref_t<T>>::value;

template <class Arg>
raze_always_inline constexpr decltype(auto) wrap_lazy_arg(Arg&& arg) noexcept {
#if defined(raze_cpp_msvc_only)
    return std::forward<Arg>(arg);
#else
    using Clean = std::remove_cvref_t<Arg>;

    if constexpr (vx::is_ast_pack<Clean>) {
        using Orig = decltype(std::declval<Clean>()._orig);
        using Ast1 = decltype(std::declval<Clean>()._ast1);
        using Ast2 = decltype(std::declval<Clean>()._ast2);

        if constexpr (!std::same_as<Ast1, vx::no_ast> && !std::same_as<Ast2, vx::no_ast>)
            return lazy_dual_callable<Orig, Ast1, Ast2>{ arg._orig, arg._ast1, arg._ast2 };
        else if constexpr (!std::same_as<Ast1, vx::no_ast>)
            return lazy_unary_callable<Orig, Ast1>{ arg._orig, arg._ast1 };
        else
            return lazy_binary_callable<Orig, Ast2>{ arg._orig, arg._ast2 };
    }
    else if constexpr (is_lazy_callable<Clean> ||
                       std::is_same_v<Clean, std::identity> ||
                       std::is_arithmetic_v<Clean> ||
                       std::is_pointer_v<Clean> ||
                       vx::simd_or_mask_type<Clean>)
    {
        return std::forward<Arg>(arg);
    }
    else {
        auto packed = vx::make_ast_pack(std::forward<Arg>(arg));
        if constexpr (vx::is_ast_pack<decltype(packed)>)
            return wrap_lazy_arg(std::move(packed));
        else
            return std::forward<Arg>(arg);
    }
#endif
}

template <class Pred, class Proj, class Value>
consteval bool is_lazy_simd_predicate() noexcept {
    if constexpr (std::invocable<Proj&, vx::placeholder<0>> &&
                  std::invocable<Pred&, decltype(std::declval<Proj&>()(vx::placeholder<0>{}))>)
    {
        using Ast = std::remove_cvref_t<decltype(
            std::declval<Pred&>()(std::declval<Proj&>()(vx::placeholder<0>{})))>;

        if constexpr (vx::expr_node<Ast>) {
            using ProbeV = vx::simd<Value, vx::runtime_abi<arch::ISA::SSE2, 16 / sizeof(Value)>>;
            using EvalR  = std::remove_cvref_t<decltype(
                vx::eval_expr(std::declval<const Ast&>(), std::declval<const ProbeV&>()))>;
            return vx::simd_mask_type<EvalR>;
        }
    }
    return false;
}

 /**
  * @brief Checks if decayed type `T` is supported as a SIMD element type (arithmetic except `bool`,
  *        pointers, or `std::nullptr_t`).
*/
template <class T>
concept vectorizable_value_type = traits::is_vector_type_supported_v<std::decay_t<T>> &&
    std::is_arithmetic_v<std::decay_t<T>>;

/**
 * @brief Checks if unary predicate `Pred` cannot be vectorized (either not invocable with `simd_value_t<It>`
 *        or returns a scalar `bool`-convertible result instead of a `simd_mask`).
*/
template <class Pred, class It>
concept always_scalar_unary = vectorizable_value_type<std::iter_value_t<It>> && (
    !std::invocable<std::remove_cvref_t<Pred>, simd_value_t<It>> ||
    requires { { std::invoke(std::declval<std::remove_cvref_t<Pred>>(), std::declval<simd_value_t<It>>()) } -> std::convertible_to<bool>; });

/**
 * @brief Checks if binary predicate `Pred` cannot be vectorized.
 * @see always_scalar_unary
*/
template <class Pred, class It1, class It2 = It1>
concept always_scalar_binary = vectorizable_value_type<std::iter_value_t<It1>> && 
    vectorizable_value_type<std::iter_value_t<It2>> && (
    !std::invocable<std::remove_cvref_t<Pred>, simd_value_t<It1>, simd_value_t<It2>> ||
        requires { { std::invoke(std::declval<std::remove_cvref_t<Pred>>(), 
            std::declval<simd_value_t<It1>>(), std::declval<simd_value_t<It2>>()) } -> std::convertible_to<bool>; });


/**
 * @brief Checks if unary predicate `Pred` is invocable with `simd_value_t<It>` and yields a
 *        `simd_mask_value_t<It>` (not implicitly convertible to `bool`).
*/
template <class Pred, class It>
concept vectorizable_unary_predicate = !always_scalar_unary<Pred, It> && 
    vectorizable_value_type<std::iter_value_t<It>> && requires {
        { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<Pred>>>(), std::declval<simd_value_t<It>>()) }
            -> std::convertible_to<simd_mask_value_t<It>>;
};


/**
 * @brief Checks if binary predicate `Pred` is invocable with two `simd_value_t` arguments and
 *        yields a `simd_mask_value_t<It1>`.
*/
template <class Pred, class It1, class It2 = It1>
concept vectorizable_binary_predicate = !always_scalar_binary<Pred, It1, It2> && 
    vectorizable_value_type<std::iter_value_t<It1>> && 
    vectorizable_value_type<std::iter_value_t<It2>> && requires {
        { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<Pred>>>(), 
            std::declval<simd_value_t<It1>>(),
            std::declval<simd_value_t<It2>>()) } -> std::convertible_to<simd_mask_value_t<It1>>;
};


/**
 * @brief Checks if unary callable `F` can be invoked with `simd_value_t<It>&`.
*/
template <class F, class It>
concept vectorizable_unary_function = vectorizable_value_type<std::iter_value_t<It>> && requires {
    { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<F>>>(), std::declval<simd_value_t<It>&>()) };
};

/**
 * @brief Checks if binary callable `F` can be invoked with two `simd_value_t` references of matching element type.
*/
template <class F, class It1, class It2 = It1>
concept vectorizable_binary_function = vectorizable_value_type<std::iter_value_t<It1>> && 
    vectorizable_value_type<std::iter_value_t<It2>> && std::same_as<std::iter_value_t<It1>, std::iter_value_t<It2>> && requires {
        { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<F>>>(),
            std::declval<simd_value_t<It1>&>(), std::declval<simd_value_t<It2>&>()) };
};

/**
 * @brief Checks if projection `Proj` can be lowered in vectorized loops (currently requires `std::identity`).
*/
template <class Proj, class It>
concept vectorizable_projection =
    std::is_same_v<std::remove_cvref_t<traits::function_unwrapped<Proj>>, std::identity> ||
    (is_lazy_callable<traits::function_unwrapped<Proj>> &&
     vx::simd_type<std::remove_cvref_t<decltype(
         std::invoke(std::declval<traits::function_unwrapped<Proj>>(), std::declval<simd_value_t<It>>()))>>);

template <class Comp, class T = void>
struct is_std_equal : std::false_type {};

template <>
struct is_std_equal<std::equal_to<void>, void> : std::true_type {};

template <class T>
struct is_std_equal<std::equal_to<void>, T> : std::true_type {};

template <class T>
struct is_std_equal<std::equal_to<T>, T> : std::true_type {};

template <class T>
struct is_std_equal<std::ranges::equal_to, T> : std::true_type {};

template <class Comp, class T = void>
concept is_equal_comparator = is_std_equal<std::remove_cvref_t<traits::function_unwrapped<Comp>>, T>::value;

template <class Comp, class T = void>
struct is_std_less : std::false_type {};

template <>
struct is_std_less<std::less<void>, void> : std::true_type {};

template <class T>
struct is_std_less<std::less<void>, T> : std::true_type {};

template <class T>
struct is_std_less<std::less<T>, T> : std::true_type {};

template <class T>
struct is_std_less<std::ranges::less, T> : std::true_type {};

template <class Comp, class T = void>
struct is_std_greater : std::false_type {};

template <>
struct is_std_greater<std::greater<void>, void> : std::true_type {};

template <class T>
struct is_std_greater<std::greater<void>, T> : std::true_type {};

template <class T>
struct is_std_greater<std::greater<T>, T> : std::true_type {};

template <class T>
struct is_std_greater<std::ranges::greater, T> : std::true_type {};

template <class Comp, class T = void>
concept is_less_comparator = is_std_less<std::remove_cvref_t<traits::function_unwrapped<Comp>>, T>::value;

template <class Comp, class T = void>
concept is_greater_comparator = is_std_greater<std::remove_cvref_t<traits::function_unwrapped<Comp>>, T>::value;

template <vx::simd_type Tag>
consteval bool has_native_vertical_minmax() noexcept {
    using T = typename Tag::value_type;
    constexpr auto ISA = vx::abi_t<Tag>::isa;
    constexpr auto reg_bytes = sizeof(Tag) / meta::size_v<Tag>;

    if constexpr (std::floating_point<T>) return true;
    else if constexpr (reg_bytes == 64) return sizeof(T) >= 4 || vx::has_avx512bw<ISA>;
    else if constexpr (reg_bytes == 32) return sizeof(T) <= 4 ? vx::has_avx2<ISA> : vx::has_avx512vl<ISA>;
    else if constexpr (reg_bytes == 16) {
        if constexpr (std::same_as<T, i16> || std::same_as<T, u8>) return true;
        else if constexpr (sizeof(T) <= 4) return vx::has_sse41<ISA>;
        else return vx::has_avx512vl<ISA>;
    }
    else return false;
}

template <class T, class U>
concept has_common_type = requires { typename std::common_type<T, U>::type; };

template <class T, class U, bool HasCommon = has_common_type<T, U>>
struct common_type_or_void;

template <class T, class U>
struct common_type_or_void<T, U, false> { 
    using type = void;
};

template <class T, class U>
struct common_type_or_void<T, U, true> {
    using type = std::common_type_t<T, U>;
};

template <class T, class U>
using common_type_or_void_t = typename common_type_or_void<T, U>::type;

template <class It1, class It2>
concept has_common_iter_value = has_common_type<
    std::iter_value_t<It1>, std::iter_value_t<It2>>;

template <class It1, class It2>
using simd_common_value_t = vx::simd<
    common_type_or_void_t<std::iter_value_t<It1>, std::iter_value_t<It2>>,
    vx::default_abi>;

template <class It1, class It2>
using simd_common_mask_t = vx::simd_mask<
    common_type_or_void_t<std::iter_value_t<It1>, std::iter_value_t<It2>>,
    vx::default_abi>;


/**
 * @brief Variants of @ref vectorizable_binary_predicate and @ref vectorizable_binary_function
 *        operating on the `std::common_type_t` of two iterator value types.
 */
 ///@{
template <class Pred, class It1, class It2 = It1>
concept vectorizable_binary_common_predicate = 
    has_common_iter_value<It1, It2> &&
    vectorizable_value_type<std::iter_value_t<It1>> && 
    vectorizable_value_type<std::iter_value_t<It2>> && requires {
        { std::invoke(
            std::declval<traits::function_unwrapped<std::remove_cvref_t<Pred>>>(),
            std::declval<simd_common_value_t<It1, It2>&>(),
            std::declval<simd_common_value_t<It1, It2>&>()) }
            -> std::convertible_to<simd_common_mask_t<It1, It2>>;
    };

template <class F, class It1, class It2 = It1>
concept vectorizable_binary_common_function = 
    has_common_iter_value<It1, It2> &&
    vectorizable_value_type<std::iter_value_t<It1>> && 
    vectorizable_value_type<std::iter_value_t<It2>> && requires {
        { std::invoke(
            std::declval<traits::function_unwrapped<std::remove_cvref_t<F>>>(),
            std::declval<simd_common_value_t<It1, It2>&>(),
            std::declval<simd_common_value_t<It1, It2>&>()) };
    };
///@}

__RAZE_ALGORITHM_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
