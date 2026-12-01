#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_MATH_SIGNBIT_H_)
#    define RAZE_P10_SRC_RAZE_MATH_SIGNBIT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_MATH_SIGNBIT_H_)
#    define RAZE_P20_SRC_RAZE_MATH_SIGNBIT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_MATH_SIGNBIT_H_)
#    define RAZE_P30_SRC_RAZE_MATH_SIGNBIT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_MATH_SIGNBIT_H_)
#    define RAZE_P40_SRC_RAZE_MATH_SIGNBIT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_MATH_SIGNBIT_H_)
#    define RAZE_P50_SRC_RAZE_MATH_SIGNBIT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_MATH_SIGNBIT_H_)
#  define RAZE_GUARD_SRC_RAZE_MATH_SIGNBIT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>
#include <climits>
#include <concepts>
#include <type_traits>

__RAZE_MATH_NAMESPACE_BEGIN

template <std::integral T>
raze_always_inline constexpr auto sign_bit() noexcept {
    if constexpr (std::same_as<T, bool>) {
        return true;
    }
    else {
        using U = std::make_unsigned_t<T>;
        return static_cast<U>(static_cast<U>(1) << (sizeof(T) * CHAR_BIT - 1));
    }
}

__RAZE_MATH_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
