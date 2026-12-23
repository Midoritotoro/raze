#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_LOCALIZE_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_LOCALIZE_H_
#include <src/raze/meta/tuple/storage/Tuple.h>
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

template <class T>
struct localized_mut {
    static constexpr bool by_value =
        std::is_empty_v<T> ||
        (traits::lightweight_callable<T> && std::is_copy_assignable_v<T>);

    T& _orig;
    raze_no_unique_address std::conditional_t<by_value, T, T&> _local;

    raze_always_inline constexpr explicit localized_mut(T& orig)
        noexcept(!by_value || std::is_nothrow_copy_constructible_v<T>)
        : _orig(orig), _local(orig)
    {}

    raze_always_inline constexpr ~localized_mut()
        noexcept(!by_value || std::is_empty_v<T> || std::is_nothrow_copy_assignable_v<T>)
    {
        if constexpr (by_value && !std::is_empty_v<T>) _orig = _local;
    }

    localized_mut(const localized_mut&) = delete;
    localized_mut& operator=(const localized_mut&) = delete;

    raze_nodiscard raze_always_inline constexpr T& get() noexcept { return _local; }
};

template <class T>
raze_nodiscard constexpr raze_always_inline auto localize_mut(T& callable)
    noexcept(!localized_mut<T>::by_value || std::is_nothrow_copy_constructible_v<T>)
{
    return localized_mut<T>(callable);
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
