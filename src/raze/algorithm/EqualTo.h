#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_EQUALTO_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_EQUALTO_H_
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/Compare.h>
#include <src/raze/arch/MultiTargetDispatch.h>

#include <concepts>
#include <functional>
#include <limits>
#include <type_traits>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

#define RAZE_DEFINE_COMPARATOR(name, op, vx_cmp, mt_kind)                           \
    template <class T>                                                              \
    struct name {                                                                   \
        static constexpr bool by_value =                                            \
            !std::is_array_v<T> && std::is_trivially_copyable_v<T> &&               \
            std::is_copy_constructible_v<T> && sizeof(T) <= sizeof(void*) * 2;      \
        static constexpr ::raze::algorithm::mt_cmp_kind __mt_cmp_kind = mt_kind;    \
        using __mt_value_type = T;                                                  \
        using storage_type = std::conditional_t<by_value, T, const T&>;             \
        storage_type _v;                                                            \
                                                                                    \
        constexpr explicit name(const T& v) noexcept(by_value)                      \
            : _v(v)                                                                 \
        {}                                                                          \
                                                                                    \
        template <class Other>                                                      \
            requires((!vx::simd_type<std::remove_cvref_t<Other>> &&                 \
                      !vx::vla_simd_type<std::remove_cvref_t<Other>> &&             \
                      !vx::vla_ref_type<std::remove_cvref_t<Other>>) ||             \
                (vx::simd_type<std::remove_cvref_t<Other>> &&                       \
                 std::same_as<typename std::remove_cvref_t<Other>::value_type, T>) || \
                (vx::vla_simd_type<std::remove_cvref_t<Other>> &&                   \
                 std::same_as<vx::vla_value_type_t<std::remove_cvref_t<Other>>, vx::vla_norm_t<T>>) || \
                (vx::vla_ref_type<std::remove_cvref_t<Other>> &&                    \
                 std::same_as<typename std::remove_cvref_t<Other>::value_type, vx::vla_norm_t<T>>)) \
        raze_always_inline constexpr auto operator()(                               \
            const Other& x) const                                                   \
            noexcept(vx::vla_simd_type<std::remove_cvref_t<Other>> || vx::vla_ref_type<std::remove_cvref_t<Other>> || noexcept(x op _v)) \
        {                                                                           \
            if constexpr (vx::vla_ref_type<std::remove_cvref_t<Other>>) {           \
                if constexpr (vx::is_rvv_vla_active_v)                              \
                    return vx_cmp[x._pg](x._raw, static_cast<vx::vla_norm_t<T>>(_v)); \
                else                                                                \
                    return vx_cmp(x._raw, static_cast<vx::vla_norm_t<T>>(_v));      \
            }                                                                       \
            else if constexpr (vx::vla_simd_type<std::remove_cvref_t<Other>>)       \
                return vx_cmp(x, static_cast<vx::vla_norm_t<T>>(_v));               \
            else                                                                    \
                return x op _v;                                                     \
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
RAZE_DEFINE_COMPARATOR(equal_to, ==, vx::is_equal, ::raze::algorithm::mt_cmp_kind::eq);           ///< Evaluates `x == _v`.
RAZE_DEFINE_COMPARATOR(not_equal_to, !=, vx::is_not_equal, ::raze::algorithm::mt_cmp_kind::ne);       ///< Evaluates `x != _v`.
RAZE_DEFINE_COMPARATOR(less, <, vx::is_less, ::raze::algorithm::mt_cmp_kind::lt);                ///< Evaluates `x < _v`.
RAZE_DEFINE_COMPARATOR(greater, >, vx::is_greater, ::raze::algorithm::mt_cmp_kind::gt);             ///< Evaluates `x > _v`.
RAZE_DEFINE_COMPARATOR(less_equal, <=, vx::is_less_equal, ::raze::algorithm::mt_cmp_kind::le);         ///< Evaluates `x <= _v`.
RAZE_DEFINE_COMPARATOR(greater_equal, >=, vx::is_greater_equal, ::raze::algorithm::mt_cmp_kind::ge);      ///< Evaluates `x >= _v`.
///@}

#undef RAZE_DEFINE_COMPARATOR

template <std::integral Target, std::integral Source>
constexpr bool in_integral_range(Source v) noexcept {
    if constexpr (std::is_signed_v<Target> == std::is_signed_v<Source>)
        return v >= std::numeric_limits<Target>::min() &&
               v <= std::numeric_limits<Target>::max();
    else if constexpr (std::is_signed_v<Source>)
        return v >= 0 &&
               static_cast<std::make_unsigned_t<Source>>(v) <= std::numeric_limits<Target>::max();
    else return v <= static_cast<std::make_unsigned_t<Target>>(std::numeric_limits<Target>::max());
}

template <template <class> class CmpTpl, class ElemT, class Proj, class T, class Fn>
raze_always_inline constexpr decltype(auto) with_bound_cmp(const T& value, Fn&& fn) {
    using DecayedElem = std::remove_cvref_t<ElemT>;
    using DecayedVal = std::decay_t<const T&>;

    if constexpr (std::invocable<Proj&, DecayedElem&>) {
        using ProjectedElem = std::remove_cvref_t<std::invoke_result_t<Proj&, DecayedElem&>>;

        if constexpr (vx::arithmetic_type<ProjectedElem> &&
                      std::is_arithmetic_v<DecayedVal> &&
                      !std::same_as<ProjectedElem, DecayedVal>)
        {
            if constexpr (std::integral<ProjectedElem> && std::integral<DecayedVal> &&
                          !std::same_as<ProjectedElem, bool> && !std::same_as<DecayedVal, bool> &&
                          (std::is_signed_v<ProjectedElem> == std::is_signed_v<DecayedVal> ||
                           (sizeof(ProjectedElem) < sizeof(DecayedVal) && std::is_signed_v<DecayedVal>)))
            {
                if (in_integral_range<ProjectedElem>(value)) return fn(CmpTpl<ProjectedElem>(static_cast<ProjectedElem>(value)));
                return fn(CmpTpl<DecayedVal>(value));
            }
            else if constexpr (std::floating_point<ProjectedElem> && std::floating_point<DecayedVal>) {
                if constexpr (sizeof(ProjectedElem) >= sizeof(DecayedVal)) {
                    return fn(CmpTpl<ProjectedElem>(static_cast<ProjectedElem>(value)));
                }
                else {
                    if (value >= static_cast<DecayedVal>(std::numeric_limits<ProjectedElem>::lowest()) &&
                        value <= static_cast<DecayedVal>(std::numeric_limits<ProjectedElem>::max()))
                    {
                        const auto narrowed = static_cast<ProjectedElem>(value);
                        if (static_cast<DecayedVal>(narrowed) == value) return fn(CmpTpl<ProjectedElem>(narrowed));
                    }
                    return fn(CmpTpl<DecayedVal>(value));
                }
            }
        }
    }

    return fn(CmpTpl<DecayedVal>(value));
}

template <class ElemT, class Proj, class T, class Fn>
raze_always_inline constexpr decltype(auto) with_equal_to(const T& value, Fn&& fn) {
    return algorithm::with_bound_cmp<equal_to, ElemT, Proj>(value, std::forward<Fn>(fn));
}

template <class ElemT, class Proj, class T, class Fn>
raze_always_inline constexpr decltype(auto) with_not_equal_to(const T& value, Fn&& fn) {
    return algorithm::with_bound_cmp<not_equal_to, ElemT, Proj>(value, std::forward<Fn>(fn));
}

template <class P> struct is_algo_equal_to : std::false_type {};
template <class T> struct is_algo_equal_to<equal_to<T>> : std::true_type {};
template <class P> inline constexpr bool is_algo_equal_to_v = is_algo_equal_to<std::remove_cvref_t<P>>::value;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
