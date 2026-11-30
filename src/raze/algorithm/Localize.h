#if !defined(RAZE_PASS_SRC_RAZE_ALGORITHM_LOCALIZE_H_)
#  define RAZE_PASS_SRC_RAZE_ALGORITHM_LOCALIZE_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_ALGORITHM_LOCALIZE_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_ALGORITHM_LOCALIZE_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_ALGORITHM_LOCALIZE_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_ALGORITHM_LOCALIZE_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_ALGORITHM_LOCALIZE_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_ALGORITHM_LOCALIZE_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_ALGORITHM_LOCALIZE_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_LOCALIZE_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_LOCALIZE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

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
#else
#  undef __RAZE_HDR_ENTER__
#endif
