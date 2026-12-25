#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_NOTFN_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_NOTFN_H_
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/traits/FunctionPass.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/vx/hw/configurable/bitwise/Not.h>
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
        noexcept(noexcept(algorithm::invoke(_fn, std::forward<Args>(args)...)))
            requires (std::invocable<Fn&, Args...>)
    {
        auto r = algorithm::invoke(_fn, std::forward<Args>(args)...);
        if constexpr (vx::vla_mask_or_pred_type<std::remove_cvref_t<decltype(r)>>)
            return vx::bit_not(r);
        else
            return !r;
    }

    template <class ... Args>
    raze_always_inline constexpr decltype(auto) operator()(Args&& ... args) const 
        noexcept(noexcept(algorithm::invoke(_fn, std::forward<Args>(args)...)))
            requires (std::invocable<const storage_type&, Args...>)
    {
        auto r = algorithm::invoke(_fn, std::forward<Args>(args)...);
        if constexpr (vx::vla_mask_or_pred_type<std::remove_cvref_t<decltype(r)>>)
            return vx::bit_not(r);
        else
            return !r;
    }
};

template <class Fn>
constexpr raze_always_inline decltype(auto) make_not_fn(Fn& fn) noexcept(noexcept(not_fn<Fn>(fn))) {
    return not_fn<Fn>(fn);
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
