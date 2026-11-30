#if !defined(RAZE_PASS_SRC_RAZE_OPTIONS_FOLDABLE_H_)
#  define RAZE_PASS_SRC_RAZE_OPTIONS_FOLDABLE_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_OPTIONS_FOLDABLE_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_OPTIONS_FOLDABLE_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_OPTIONS_FOLDABLE_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_OPTIONS_FOLDABLE_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_OPTIONS_FOLDABLE_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_OPTIONS_FOLDABLE_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_OPTIONS_FOLDABLE_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_FOLDABLE_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_FOLDABLE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/traits/TypeTraits.h>

__RAZE_OPTIONS_NAMESPACE_BEGIN

struct accumulate_decorations {
    raze_always_inline constexpr auto operator()(const auto& acc, const auto& m) const noexcept {
        return m.default_to(acc); 
    }
};

template <class F, class T> 
struct foldable {
    F _function;
    T _value;

    template <class T2>
    friend constexpr raze_always_inline auto operator>>(foldable&& x,  foldable<F, T2>&& y) noexcept {
        using ReturnType = decltype(std::invoke(x._function, x._value, y._value));
        return foldable<F, std::decay_t<ReturnType>>{x._function,
            std::invoke(x._function, x._value, y._value)};
    }
};

template <class F, class T, class Value>
constexpr raze_always_inline auto fold_left(F f, T&& tuple, const Value& init) noexcept {
    return [&] <std::size_t... I> (std::index_sequence<I...>) raze_always_inline_lambda {
        return (foldable{ f, init } >> ... >> foldable { f, std::get<I>(std::forward<T>(tuple))})._value;
    }(std::make_index_sequence<std::tuple_size_v<std::remove_reference_t<T>>>());
}

__RAZE_OPTIONS_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
