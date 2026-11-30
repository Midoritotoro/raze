#if !defined(RAZE_PASS_SRC_RAZE_MATH_BITTESTANDRESET_H_)
#  define RAZE_PASS_SRC_RAZE_MATH_BITTESTANDRESET_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_MATH_BITTESTANDRESET_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_MATH_BITTESTANDRESET_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_MATH_BITTESTANDRESET_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_MATH_BITTESTANDRESET_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_MATH_BITTESTANDRESET_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_MATH_BITTESTANDRESET_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_MATH_BITTESTANDRESET_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_MATH_BITTESTANDRESET_H_)
#  define RAZE_GUARD_SRC_RAZE_MATH_BITTESTANDRESET_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/Types.h>
#include <src/raze/utility/Assert.h>
#include <src/raze/compatibility/Compatibility.h>
#include <concepts>


__RAZE_MATH_NAMESPACE_BEGIN

template <std::unsigned_integral T>
raze_always_inline bool bit_test_and_reset(T& x, sizetype i) noexcept {
    raze_debug_assert(i < raze_sizeof_in_bits(T));
    T mask = T(1) << i;
    bool old = (x & mask) != T(0);
    x &= static_cast<T>(~mask);
    return old;
}

__RAZE_MATH_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
