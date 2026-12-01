#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_INCLUDE_RAZE_MATH_BITCAST_H_)
#    define RAZE_P10_INCLUDE_RAZE_MATH_BITCAST_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_INCLUDE_RAZE_MATH_BITCAST_H_)
#    define RAZE_P20_INCLUDE_RAZE_MATH_BITCAST_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_INCLUDE_RAZE_MATH_BITCAST_H_)
#    define RAZE_P30_INCLUDE_RAZE_MATH_BITCAST_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_INCLUDE_RAZE_MATH_BITCAST_H_)
#    define RAZE_P40_INCLUDE_RAZE_MATH_BITCAST_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_INCLUDE_RAZE_MATH_BITCAST_H_)
#    define RAZE_P50_INCLUDE_RAZE_MATH_BITCAST_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_INCLUDE_RAZE_MATH_BITCAST_H_)
#  define RAZE_GUARD_INCLUDE_RAZE_MATH_BITCAST_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/Inline.h>
#include <cstddef>
#include <type_traits>

__RAZE_MATH_NAMESPACE_BEGIN

template <class To, class From>
raze_always_inline constexpr To bit_cast(const From& from) noexcept
    requires ((sizeof(To) == sizeof(From)))
{
    return __builtin_bit_cast(To, from);
}

template <class T>
raze_always_inline constexpr auto pointer_to_integral(T ptr) noexcept {
    if constexpr (std::is_same_v<std::decay_t<T>, std::nullptr_t>) return static_cast<uintptr>(0);
    else if constexpr (std::is_pointer_v<std::decay_t<T>>) return reinterpret_cast<uintptr>(ptr);
    else return ptr;
}

__RAZE_MATH_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
