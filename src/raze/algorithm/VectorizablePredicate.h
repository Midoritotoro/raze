#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_VECTORIZABLEPREDICATE_H_
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/traits/FunctionPass.h>
#include <src/raze/traits/SimdTypeCheck.h>
#include <raze/meta/EvalExpr.h>
#include <src/raze/vx/Concepts.h>
#include <raze/vx/Abi.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class It>
using simd_value_t = vx::simd<std::iter_value_t<It>, vx::default_abi>;

template <class It>
using simd_mask_value_t = vx::simd_mask<std::iter_value_t<It>, vx::default_abi>;

/**
 * @brief Checks if decayed type `T` is supported as a SIMD element type (arithmetic except `bool`).
 */
template <class T>
concept vectorizable_value_type = traits::is_vector_type_supported_v<std::decay_t<T>> &&
    std::is_arithmetic_v<std::decay_t<T>>;

template <class Value, class VecValue, class It, class T>
concept vectorizable_fill_target =
    !std::is_void_v<Value> &&
    !std::is_void_v<VecValue> &&
    std::is_trivially_copyable_v<Value> &&
    std::is_trivially_assignable_v<std::iter_reference_t<It>, const T&> &&
    std::convertible_to<const T&, Value> &&
    (sizeof(Value) <= 8) && (sizeof(Value) != 0) &&
    ((sizeof(Value) & (sizeof(Value) - 1)) == 0);

/**
 * @brief Checks if projection `Proj` can be lowered in vectorized loops for iterator `It`.
 */
template <class Proj, class It>
concept vectorizable_projection =
    vectorizable_value_type<std::iter_value_t<It>> && requires {
        { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<Proj>>>(),
                      std::declval<simd_value_t<It>>()) } -> vx::simd_type;
    };

/**
 * @brief Yields the `vx::simd` type produced by applying `Proj` to `simd_value_t<It>`,
 *        or `void` if `Proj` is not vectorizable for `It`.
 */
template <class It, class Proj, bool Valid = vectorizable_projection<Proj, It>>
struct projected_simd {
    using type = void;
};

template <class It, class Proj>
struct projected_simd<It, Proj, true> {
    using type = std::remove_cvref_t<std::invoke_result_t<
        traits::function_unwrapped<std::remove_cvref_t<Proj>>, simd_value_t<It>>>;
};

template <class It, class Proj>
using projected_simd_t = typename projected_simd<It, Proj>::type;

/**
 * @brief Maps either a `vx::simd_type` (such as `projected_simd_t`) or a vectorizable iterator
 *        `It` to its corresponding `vx::simd` vector type, or `void` if not vectorizable.
 */
template <class T>
struct simd_target {
    using type = void;
};

template <vx::simd_type V>
struct simd_target<V> {
    using type = std::remove_cvref_t<V>;
};

template <std::indirectly_readable It>
    requires (!vx::simd_type<It> && vectorizable_value_type<std::iter_value_t<It>>)
struct simd_target<It> {
    using type = simd_value_t<It>;
};

template <class T>
using simd_target_t = typename simd_target<std::remove_cvref_t<T>>::type;

template <class T>
concept valid_simd_target = vx::simd_type<simd_target_t<T>>;

template <class T>
using simd_target_mask_t = typename simd_target_t<T>::mask_type;

template <class T, bool Valid = valid_simd_target<T>>
struct simd_element_or_void {
    using type = void;
};

template <class T>
struct simd_element_or_void<T, true> {
    using type = typename simd_target_t<T>::value_type;
};

template <class T>
using simd_element_or_void_t = typename simd_element_or_void<T>::type;

/**
 * @brief Checks if unary predicate `Pred` cannot be vectorized (either not invocable with `simd_target_t<T>`
 *        or returns a scalar `bool`-convertible result instead of a `simd_mask`).
 */
template <class Pred, class T>
concept always_scalar_unary = valid_simd_target<T> && (
    !std::invocable<traits::function_unwrapped<std::remove_cvref_t<Pred>>, simd_target_t<T>> ||
    requires { { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<Pred>>>(),
        std::declval<simd_target_t<T>>()) } -> std::convertible_to<bool>; });

/**
 * @brief Checks if binary predicate `Pred` cannot be vectorized.
 * @see always_scalar_unary
 */
template <class Pred, class T1, class T2 = T1>
concept always_scalar_binary = valid_simd_target<T1> && valid_simd_target<T2> && (
    !std::invocable<traits::function_unwrapped<std::remove_cvref_t<Pred>>,
        simd_target_t<T1>, simd_target_t<T2>> ||
    requires { { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<Pred>>>(),
        std::declval<simd_target_t<T1>>(),
        std::declval<simd_target_t<T2>>()) } -> std::convertible_to<bool>; });

/**
 * @brief Checks if unary predicate `Pred` is invocable with `simd_target_t<T>` and yields a
 *        `simd_mask` (not implicitly convertible to `bool`).
 */
template <class Pred, class T>
concept vectorizable_unary_predicate = valid_simd_target<T> &&
    !always_scalar_unary<Pred, T> && requires {
        { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<Pred>>>(),
            std::declval<simd_target_t<T>>()) }
            -> std::convertible_to<simd_target_mask_t<T>>;
    };

/**
 * @brief Checks if binary predicate `Pred` is invocable with two `simd_target_t` arguments and
 *        yields a `simd_mask`.
 */
template <class Pred, class T1, class T2 = T1>
concept vectorizable_binary_predicate = valid_simd_target<T1> && valid_simd_target<T2> &&
    !always_scalar_binary<Pred, T1, T2> && requires {
        { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<Pred>>>(),
            std::declval<simd_target_t<T1>>(),
            std::declval<simd_target_t<T2>>()) }
            -> std::convertible_to<simd_target_mask_t<T1>>;
    };

/**
 * @brief Checks if unary callable `F` can be invoked with `simd_target_t<T>&`.
 */
template <class F, class T>
concept vectorizable_unary_function = valid_simd_target<T> && requires {
    { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<F>>>(),
        std::declval<simd_target_t<T>&>()) };
};

/**
 * @brief Checks if binary callable `F` can be invoked with two `simd_target_t` references of matching element type.
 */
template <class F, class T1, class T2 = T1>
concept vectorizable_binary_function = valid_simd_target<T1> && valid_simd_target<T2> &&
    std::same_as<simd_element_or_void_t<T1>, simd_element_or_void_t<T2>> && requires {
        { std::invoke(std::declval<traits::function_unwrapped<std::remove_cvref_t<F>>>(),
            std::declval<simd_target_t<T1>&>(),
            std::declval<simd_target_t<T2>&>()) };
    };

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

template <class T>
struct is_std_equal<meta::target_equal_to, T> : std::true_type {};

template <class Comp, class T = void>
concept is_equal_comparator = is_std_equal<std::remove_cvref_t<traits::function_unwrapped<meta::unwrap_lazy_callable_t<Comp>>>, T>::value;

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

template <class T>
struct is_std_less<meta::target_less, T> : std::true_type {};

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

template <class T>
struct is_std_greater<meta::target_greater, T> : std::true_type {};

template <class Comp, class T = void>
concept is_less_comparator = is_std_less<std::remove_cvref_t<traits::function_unwrapped<meta::unwrap_lazy_callable_t<Comp>>>, T>::value;

template <class Comp, class T = void>
concept is_greater_comparator = is_std_greater<std::remove_cvref_t<traits::function_unwrapped<meta::unwrap_lazy_callable_t<Comp>>>, T>::value;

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

template <class T1, class T2>
concept has_common_simd_value = valid_simd_target<T1> && valid_simd_target<T2> &&
    has_common_type<simd_element_or_void_t<T1>, simd_element_or_void_t<T2>>;

template <class T1, class T2>
using simd_common_value_t = vx::simd<
    common_type_or_void_t<simd_element_or_void_t<T1>, simd_element_or_void_t<T2>>,
    vx::default_abi>;

template <class T1, class T2>
using simd_common_mask_t = vx::simd_mask<
    common_type_or_void_t<simd_element_or_void_t<T1>, simd_element_or_void_t<T2>>,
    vx::default_abi>;

/**
 * @brief Variants of `vectorizable_binary_predicate` and `vectorizable_binary_function`
 *        operating on the `std::common_type_t` of two `simd_target_t` element types.
 */
///@{
template <class Pred, class T1, class T2 = T1>
concept vectorizable_binary_common_predicate =
    has_common_simd_value<T1, T2> && requires {
        { std::invoke(
            std::declval<traits::function_unwrapped<std::remove_cvref_t<Pred>>>(),
            std::declval<simd_common_value_t<T1, T2>&>(),
            std::declval<simd_common_value_t<T1, T2>&>()) }
            -> std::convertible_to<simd_common_mask_t<T1, T2>>;
    };

template <class F, class T1, class T2 = T1>
concept vectorizable_binary_common_function =
    has_common_simd_value<T1, T2> && requires {
        { std::invoke(
            std::declval<traits::function_unwrapped<std::remove_cvref_t<F>>>(),
            std::declval<simd_common_value_t<T1, T2>&>(),
            std::declval<simd_common_value_t<T1, T2>&>()) };
    };
///@}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
