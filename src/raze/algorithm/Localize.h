#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_LOCALIZE_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_LOCALIZE_H_
#include <raze/meta/Meta.h>
#include <src/raze/traits/FunctionPass.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class T>
using local_callable_t = std::conditional_t<traits::lightweight_callable<std::remove_cv_t<T>>, std::remove_cv_t<T>, T&>;

template <class T>
concept nothrow_localizable = !traits::lightweight_callable<std::remove_cv_t<T>> ||
    std::is_nothrow_copy_constructible_v<std::remove_cv_t<T>>;

template <class T>
raze_nodiscard constexpr raze_always_inline auto localize(T& callable)
    noexcept(nothrow_localizable<T>) -> local_callable_t<T>
{
    return callable;
}

template <class... Ts>
raze_nodiscard constexpr raze_always_inline auto localize(Ts&... callables)
    noexcept((nothrow_localizable<Ts> && ...)) requires(sizeof...(Ts) > 1)
{
    return meta::make_tuple_exact<local_callable_t<Ts>...>(callables...);
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
