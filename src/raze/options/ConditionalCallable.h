#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_)
#    define RAZE_P10_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_)
#    define RAZE_P20_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_)
#    define RAZE_P30_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_)
#    define RAZE_P40_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_)
#    define RAZE_P50_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Callable.h>
#include <src/raze/options/IgnoreNone.h>
#include <src/raze/vx/Concepts.h>
#include <raze/vx/Expr.h>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class T>
concept boolean_condition = std::is_same_v<std::remove_cvref_t<T>, bool>;

template <class T>
concept condition_type = vx::simd_mask_type<T> || boolean_condition<T>;

template <class Condition, class Alternative>
concept alternative_type = (vx::simd_mask_type<Condition> && vx::simd_type<Alternative>) ||
    (boolean_condition<Condition> && vx::arithmetic_type<Alternative>);

struct condition_key_t : as_keyword<condition_key_t> {
    using as_keyword<condition_key_t>::operator=;
};

constexpr inline condition_key_t condition_key = {};

template <template <class> class F, class OptionsValues, class ... Options>
struct conditional_callable_impl:  callable<F, OptionsValues, Options...> {
    using func_t = F<OptionsValues>;
    using base_t = callable<F, OptionsValues, Options...>;

    using base_t::operator[];

    template <class M, class Self>
        requires (::raze::vx::expr_node<M>&&
            requires { typename std::remove_cvref_t<Self>::expr_op; })
    raze_nodiscard raze_always_inline constexpr auto operator[](this const Self&, const M& mask) noexcept {
        using OpTag = typename std::remove_cvref_t<Self>::expr_op;
        return ::raze::vx::lazy_masked_callable_z<OpTag, M>{ mask };
    }

    template <class M, class Alt, class Self>
        requires (::raze::vx::any_expr_node_v<M, Alt> &&
    (!std::is_empty_v<M> || ::raze::vx::expr_node<M>) &&
        (!std::is_empty_v<Alt> || ::raze::vx::expr_node<Alt>) &&
        requires { typename std::remove_cvref_t<Self>::expr_op; })
    raze_nodiscard raze_always_inline constexpr auto operator[](this const Self&, const M& mask, const Alt& alt) noexcept {
        using OpTag = typename std::remove_cvref_t<Self>::expr_op;
        return ::raze::vx::lazy_masked_callable_m<OpTag, M, Alt>{ mask, alt };
    }

    template <condition_type Condition, class Alternative>
    raze_always_inline constexpr auto operator[](const Condition& condition, const Alternative& source) const noexcept
        requires(alternative_type<Condition, Alternative> && requires(const base_t& base) { base[or_(condition, source)]; })
    {
        if constexpr (OptionsValues::size() == 0) {
            using opt_t = option<condition_key_t, or_<Condition, Alternative>>;
            using opts_t = options<settings<opt_t>>;
            return F<opts_t>{ opts_t{ opt_t{ or_<Condition, Alternative>{ condition, source } } } };
        }
        else {
            return base_t::operator[](or_(condition, source));
        }
    }

    template <class Alternative, condition_type Condition>
    raze_always_inline constexpr auto operator[](const Alternative& source, const Condition& condition) const noexcept
        requires(!condition_type<Alternative> && alternative_type<Condition, Alternative> && requires(const base_t& base) { base[or_(condition, source)]; })
    {
        if constexpr (OptionsValues::size() == 0) {
            using opt_t = option<condition_key_t, or_<Condition, Alternative>>;
            using opts_t = options<settings<opt_t>>;
            return F<opts_t>{ opts_t{ opt_t{ or_<Condition, Alternative>{ condition, source } } } };
        }
        else {
            return base_t::operator[](or_(condition, source));
        }
    }

    template <class ... Ts>
    constexpr raze_always_inline auto behavior(callable_options auto const& opts,
        Ts&& ... xs) const
        noexcept(noexcept(func_t::deferred_call(opts, std::forward<Ts>(xs)...)))
    {
        return func_t::deferred_call(opts, std::forward<Ts>(xs)...);
    }
};

template <class T>
concept conditional_expression = requires {
    { T::has_alternative } -> std::convertible_to<bool>;
};

struct conditional_option {
    raze_always_inline constexpr auto process(const auto& base, concepts::exactly<condition_key> auto const& opts) const noexcept {
        return merge_prefer_first(base, make_options(opts));
    }

    raze_always_inline constexpr auto process(const auto& base, vx::simd_mask_type auto const& o) const noexcept {
        return process(base, condition_key = if_(o));
    }

    raze_always_inline constexpr auto process(const auto& base, boolean_condition auto o) const noexcept {
        return process(base, condition_key = if_(o));
    }

    raze_always_inline constexpr auto process(const auto& base, conditional_expression auto const& o) const noexcept {
        return process(base, condition_key = o);
    }

    raze_always_inline constexpr auto default_to(const auto& base) const noexcept {
        if constexpr (std::remove_cvref_t<decltype(base)>::contains(condition_key))
            return base;
        else
            return merge_prefer_first(make_options(condition_key = ignore_none), base);
    }
};

template <template <class> class F, class OptionsValues, class ... Options>
struct conditional_callable: conditional_callable_impl<F, OptionsValues, conditional_option, Options...> {
    using base_t = conditional_callable_impl<F, OptionsValues, conditional_option, Options...>;

    template <class ... Ts>
    constexpr raze_always_inline auto behavior(callable_options auto const& opts, 
        Ts&&... xs) const
        noexcept(noexcept(base_t::behavior(opts, std::forward<Ts>(xs)...)))
    {
        return base_t::behavior(opts, std::forward<Ts>(xs)...);
    }
};

__RAZE_OPTIONS_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
