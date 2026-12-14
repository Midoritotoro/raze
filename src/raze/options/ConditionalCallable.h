#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_CONDITIONALCALLABLE_H_
#include <src/raze/options/Callable.h>
#include <src/raze/options/IgnoreNone.h>
#include <src/raze/vx/Concepts.h>
#include <raze/meta/Expr.h>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class T>
concept boolean_condition = std::is_same_v<std::remove_cvref_t<T>, bool>;

template <class T>
concept condition_type = vx::simd_mask_type<T> || vx::vla_mask_or_pred_type<T> || boolean_condition<T>;

template <class Condition, class Alternative>
concept alternative_type =
    (vx::simd_mask_type<Condition> && vx::simd_type<Alternative>) ||
    (vx::vla_mask_or_pred_type<Condition> && (vx::vla_simd_type<Alternative> || vx::vla_mask_or_pred_type<Alternative> || vx::arithmetic_type<Alternative>)) ||
    (boolean_condition<Condition> && vx::arithmetic_type<Alternative>);

struct condition_key_t : as_keyword<condition_key_t> {
    using as_keyword<condition_key_t>::operator=;
};

constexpr inline condition_key_t condition_key = {};

template <class T>
struct is_if_condition : std::false_type {};

template <class C>
struct is_if_condition<if_<C>> : std::true_type {};

template <class T>
inline constexpr bool is_if_condition_v = is_if_condition<std::remove_cvref_t<T>>::value;

template <template <class> class F, class OptionsValues, class ... Options>
struct conditional_callable_impl:  callable<F, OptionsValues, Options...> {
    using func_t = F<OptionsValues>;
    using base_t = callable<F, OptionsValues, Options...>;

    template <class T>
        requires (!::raze::meta::expr_node<T> && requires(const base_t& base, const T& t) { base[t]; })
    raze_always_inline constexpr auto operator[](const T& t) const noexcept {
        return base_t::operator[](t);
    }

    template <class T>
        requires (!::raze::meta::expr_node<T> && !requires(const base_t& base, const T& t) { base[t]; })
    raze_always_inline void operator[](const T&) const noexcept = delete;

    template <class M, class Derived = func_t>
        requires (::raze::meta::expr_node<M> &&
            requires { typename Derived::expr_op; })
    raze_nodiscard raze_always_inline constexpr auto operator[](const M& mask) const noexcept {
        using OpTag = typename Derived::expr_op;
        if constexpr (OptionsValues::contains(condition_key)) {
            using Cond = fetch_t<condition_key, OptionsValues>;
            if constexpr (is_if_condition_v<Cond>) {
                return ::raze::meta::lazy_masked_callable_m<OpTag, typename Cond::condition_type, M>{
                    this->options()[condition_key].mask(), mask
                };
            }
            else {
                return ::raze::meta::lazy_masked_callable_z<OpTag, M>{ mask };
            }
        }
        else {
            return ::raze::meta::lazy_masked_callable_z<OpTag, M>{ mask };
        }
    }

#if raze_has_cxx23 && defined(__cpp_multidimensional_subscript) && __cpp_multidimensional_subscript >= 202110L
    template <class M, class Alt, class Derived = func_t>
        requires (::raze::meta::any_expr_node_v<M, Alt> &&
    (!std::is_empty_v<M> || ::raze::meta::expr_node<M>) &&
        (!std::is_empty_v<Alt> || ::raze::meta::expr_node<Alt>) &&
        requires { typename Derived::expr_op; })
    raze_nodiscard raze_always_inline constexpr auto operator[](const M& mask, const Alt& alt) const noexcept {
        using OpTag = typename Derived::expr_op;
        return ::raze::meta::lazy_masked_callable_m<OpTag, M, Alt>{ mask, alt };
    }

    template <condition_type Condition, class Alternative>
    raze_always_inline constexpr auto operator[](const Condition& condition, const Alternative& source) const noexcept
        requires(alternative_type<Condition, Alternative> && requires(const base_t& base) { base[or_(condition, source)]; })
    {
        return make_or(condition, source);
    }

    template <class Alternative, condition_type Condition>
    raze_always_inline constexpr auto operator[](const Alternative& source, const Condition& condition) const noexcept
        requires(!condition_type<Alternative> && alternative_type<Condition, Alternative> && requires(const base_t& base) { base[or_(condition, source)]; })
    {
        return make_or(condition, source);
    }
#endif

    template <class ... Ts>
    constexpr raze_always_inline auto behavior(callable_options auto const& opts,
        Ts&& ... xs) const
        noexcept(noexcept(func_t::deferred_call(opts, std::forward<Ts>(xs)...)))
    {
        return func_t::deferred_call(opts, std::forward<Ts>(xs)...);
    }

#if raze_has_cxx23 && defined(__cpp_multidimensional_subscript) && __cpp_multidimensional_subscript >= 202110L
private:
    template <class Condition, class Alternative>
    raze_always_inline constexpr auto make_or(const Condition& condition, const Alternative& source) const noexcept {
        if constexpr (OptionsValues::size() == 0) {
            using C = std::remove_cvref_t<Condition>;
            using A = std::remove_cvref_t<Alternative>;
            using opt_t = option<condition_key_t, or_<C, A>>;
            using opts_t = options<settings<opt_t>>;
            return F<opts_t>{ opts_t{ opt_t{ or_<C, A>{ condition, source } } } };
        }
        else {
            return base_t::operator[](or_(condition, source));
        }
    }
#endif
};

template <class T>
concept conditional_expression = requires {
    { T::has_alternative } -> std::convertible_to<bool>;
};

struct conditional_option {
    raze_always_inline constexpr auto process(const auto& base, concepts::exactly<condition_key> auto const& opts) const noexcept {
        return __RAZE_OPTIONS_NS::merge_prefer_first(base, make_options(opts));
    }

    raze_always_inline constexpr auto process(const auto& base, vx::simd_mask_type auto const& o) const noexcept {
        return process(base, condition_key = if_<std::remove_cvref_t<decltype(o)>>(o));
    }

    raze_always_inline constexpr auto process(const auto& base, vx::vla_mask_or_pred_type auto const& o) const noexcept {
        return process(base, condition_key = if_<std::remove_cvref_t<decltype(o)>>(o));
    }

    template <class Base, boolean_condition Bool>
        requires (!std::remove_cvref_t<Base>::contains(condition_key))
    raze_always_inline constexpr auto process(const Base& base, Bool o) const noexcept {
        return process(base, condition_key = if_(o));
    }

    template <class Base, class Alternative>
        requires (std::remove_cvref_t<Base>::contains(condition_key) &&
            is_if_condition_v<fetch_t<condition_key, std::remove_cvref_t<Base>>> &&
            alternative_type<typename fetch_t<condition_key, std::remove_cvref_t<Base>>::condition_type, Alternative>)
    raze_always_inline constexpr auto process(const Base& base, const Alternative& alt) const noexcept {
        const auto& cond = base[condition_key];
        return process(base, condition_key = or_(cond.mask(), alt));
    }

    raze_always_inline constexpr auto process(const auto& base, conditional_expression auto const& o) const noexcept {
        return process(base, condition_key = o);
    }

    raze_always_inline constexpr auto default_to(const auto& base) const noexcept {
        if constexpr (std::remove_cvref_t<decltype(base)>::contains(condition_key))
            return base;
        else
            return __RAZE_OPTIONS_NS::merge_prefer_first(make_options(condition_key = ignore_none), base);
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
#endif
