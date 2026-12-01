#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_ALGORITHM_EQUALTO_H_)
#    define RAZE_P10_SRC_RAZE_ALGORITHM_EQUALTO_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_ALGORITHM_EQUALTO_H_)
#    define RAZE_P20_SRC_RAZE_ALGORITHM_EQUALTO_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_ALGORITHM_EQUALTO_H_)
#    define RAZE_P30_SRC_RAZE_ALGORITHM_EQUALTO_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_ALGORITHM_EQUALTO_H_)
#    define RAZE_P40_SRC_RAZE_ALGORITHM_EQUALTO_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_ALGORITHM_EQUALTO_H_)
#    define RAZE_P50_SRC_RAZE_ALGORITHM_EQUALTO_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_EQUALTO_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_EQUALTO_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/vx/Concepts.h>

#include <concepts>
#include <functional>
#include <limits>
#include <type_traits>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

#define RAZE_DEFINE_COMPARATOR(name, op)                                            \
    template <class T>                                                              \
    struct name {                                                                   \
        static constexpr bool by_value =                                            \
            !std::is_array_v<T> && std::is_trivially_copyable_v<T> &&               \
            std::is_copy_constructible_v<T> && sizeof(T) <= sizeof(void*) * 2;      \
        using storage_type = std::conditional_t<by_value, T, const T&>;             \
        storage_type _v;                                                            \
                                                                                    \
        constexpr explicit name(const T& v) noexcept(by_value)                      \
            : _v(v)                                                                 \
        {}                                                                          \
                                                                                    \
        template <class Other>                                                      \
            requires(!vx::simd_type<std::remove_cvref_t<Other>> ||                  \
                std::same_as<typename std::remove_cvref_t<Other>::value_type, T>)   \
        raze_always_inline constexpr auto operator()(                               \
            const Other& x) const                                                   \
            noexcept(noexcept(x op _v))                                             \
        {                                                                           \
            return x op _v;                                                         \
        }                                                                           \
    }

/**
 * @ingroup raze_algo
 * @brief Transparent unary comparison functors capturing a bound right-hand value `_v`.
 *
 * Used internally by value-based algorithms (such as `replace`, `find`, `count`) to delegate
 * to their predicate counterparts (`replace_if`, `find_if`, etc.) while preserving vectorizability
 * when `_v` matches the SIMD element type without lossy narrowing.
 */
///@{
RAZE_DEFINE_COMPARATOR(equal_to, == );       ///< Evaluates `x == _v`.
RAZE_DEFINE_COMPARATOR(not_equal_to, != );   ///< Evaluates `x != _v`.
RAZE_DEFINE_COMPARATOR(less, < );            ///< Evaluates `x < _v`.
RAZE_DEFINE_COMPARATOR(greater, > );         ///< Evaluates `x > _v`.
RAZE_DEFINE_COMPARATOR(less_equal, <= );     ///< Evaluates `x <= _v`.
RAZE_DEFINE_COMPARATOR(greater_equal, >= );  ///< Evaluates `x >= _v`.
///@}

#undef RAZE_DEFINE_COMPARATOR

template <std::integral Target, std::integral Source>
constexpr bool in_integral_range(Source v) noexcept {
    if constexpr (std::is_signed_v<Target> == std::is_signed_v<Source>) {
        return v >= std::numeric_limits<Target>::min() &&
               v <= std::numeric_limits<Target>::max();
    }
    else if constexpr (std::is_signed_v<Source>) {
        return v >= 0 &&
               static_cast<std::make_unsigned_t<Source>>(v) <= std::numeric_limits<Target>::max();
    }
    else {
        return v <= static_cast<std::make_unsigned_t<Target>>(std::numeric_limits<Target>::max());
    }
}

template <class ElemT, class Proj, class T, class Fn>
raze_always_inline constexpr decltype(auto) with_equal_to(const T& value, Fn&& fn) {
    using DecayedElem = std::remove_cvref_t<ElemT>;
    using DecayedVal = std::decay_t<const T&>;

    if constexpr (std::same_as<std::remove_cvref_t<Proj>, std::identity> &&
                  vx::arithmetic_type<DecayedElem> &&
                  std::is_arithmetic_v<DecayedVal> &&
                  !std::same_as<DecayedElem, DecayedVal>)
    {
        if constexpr (std::integral<DecayedElem> && std::integral<DecayedVal> &&
                      !std::same_as<DecayedElem, bool> && !std::same_as<DecayedVal, bool> &&
                      (std::is_signed_v<DecayedElem> == std::is_signed_v<DecayedVal> ||
                       (sizeof(DecayedElem) < sizeof(DecayedVal) && std::is_signed_v<DecayedVal>)))
        {
            if (in_integral_range<DecayedElem>(value))
                return fn(equal_to<DecayedElem>(static_cast<DecayedElem>(value)));
            return fn(equal_to<DecayedVal>(value));
        }
        else if constexpr (std::floating_point<DecayedElem> && std::floating_point<DecayedVal>) {
            if (value >= static_cast<DecayedVal>(std::numeric_limits<DecayedElem>::lowest()) &&
                value <= static_cast<DecayedVal>(std::numeric_limits<DecayedElem>::max()))
            {
                const auto narrowed = static_cast<DecayedElem>(value);
                if (static_cast<DecayedVal>(narrowed) == value)
                    return fn(equal_to<DecayedElem>(narrowed));
            }
            return fn(equal_to<DecayedVal>(value));
        }
    }

    return fn(equal_to<DecayedVal>(value));
}

__RAZE_ALGORITHM_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
