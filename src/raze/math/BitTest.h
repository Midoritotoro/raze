#ifndef RAZE_GUARD_SRC_RAZE_MATH_BITTEST_H_
#define RAZE_GUARD_SRC_RAZE_MATH_BITTEST_H_
#include <raze/Types.h>
#include <src/raze/utility/Assert.h>
#include <src/raze/compatibility/Compatibility.h>
#include <concepts>

__RAZE_MATH_NAMESPACE_BEGIN

template <std::unsigned_integral T>
raze_always_inline constexpr bool bit_test(T x, sizetype i) noexcept {
    if constexpr (std::same_as<T, bool>) {
        raze_debug_assert(i == 0);
        return x;
    }
    else {
        raze_debug_assert(i < raze_sizeof_in_bits(T));
        return ((x >> i) & 1) != 0;
    }
}

__RAZE_MATH_NAMESPACE_END
#endif
