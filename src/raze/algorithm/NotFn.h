#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_ALGORITHM_NOTFN_H_)
#    define RAZE_P10_SRC_RAZE_ALGORITHM_NOTFN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_ALGORITHM_NOTFN_H_)
#    define RAZE_P20_SRC_RAZE_ALGORITHM_NOTFN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_ALGORITHM_NOTFN_H_)
#    define RAZE_P30_SRC_RAZE_ALGORITHM_NOTFN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_ALGORITHM_NOTFN_H_)
#    define RAZE_P40_SRC_RAZE_ALGORITHM_NOTFN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_ALGORITHM_NOTFN_H_)
#    define RAZE_P50_SRC_RAZE_ALGORITHM_NOTFN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_NOTFN_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_NOTFN_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/traits/FunctionPass.h>
#include <concepts>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Fn>
struct not_fn {
    static constexpr bool by_value = traits::lightweight_callable<Fn>;
    using storage_type = std::conditional_t<by_value, Fn, Fn&>;
    raze_no_unique_address storage_type _fn;
    using function_unwrapped_type = Fn;

    constexpr raze_always_inline explicit not_fn(Fn& fn) noexcept
        : _fn(fn)
    {}

    constexpr raze_always_inline operator Fn& () noexcept {
        return _fn;
    }

    template <class ... Args>
    raze_always_inline constexpr decltype(auto) operator()(Args&& ... args)
        noexcept(noexcept(!std::invoke(_fn, std::forward<Args>(args)...)))
            requires (std::invocable<Fn&, Args...>)
    {
        return !std::invoke(_fn, std::forward<Args>(args)...);
    }

    template <class ... Args>
    raze_always_inline constexpr decltype(auto) operator()(Args&& ... args) const 
        noexcept(noexcept(!std::invoke(_fn, std::forward<Args>(args)...)))
            requires (std::invocable<const storage_type&, Args...>)
    {
        return !std::invoke(_fn, std::forward<Args>(args)...); 
    }
};

template <class Fn>
constexpr raze_always_inline decltype(auto) make_not_fn(Fn& fn) noexcept(noexcept(not_fn<Fn>(fn))) {
    return not_fn<Fn>(fn);
}

__RAZE_ALGORITHM_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
