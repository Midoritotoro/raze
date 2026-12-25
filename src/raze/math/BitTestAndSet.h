#ifndef RAZE_GUARD_SRC_RAZE_MATH_BITTESTANDSET_H_
#define RAZE_GUARD_SRC_RAZE_MATH_BITTESTANDSET_H_
#include <raze/Types.h>
#include <src/raze/utility/Assert.h>
#include <src/raze/compatibility/Compatibility.h>
#include <concepts>


__RAZE_MATH_NAMESPACE_BEGIN

template <std::unsigned_integral T>
raze_always_inline bool bit_test_and_set(T& x, sizetype i) noexcept {
    if constexpr (std::same_as<T, bool>) {
        raze_debug_assert(i == 0);
        const bool old = x;
        x = true;
        return old;
    }
    else {
        raze_debug_assert(i < raze_sizeof_in_bits(T));
        T mask = T(1) << i;
        bool old = (x & mask) != T(0);
        x |= mask;
        return old;
    }
}

__RAZE_MATH_NAMESPACE_END
#endif
