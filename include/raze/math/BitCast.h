#ifndef RAZE_GUARD_INCLUDE_RAZE_MATH_BITCAST_H_
#define RAZE_GUARD_INCLUDE_RAZE_MATH_BITCAST_H_
#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/Inline.h>
#include <cstddef>
#include <type_traits>

__RAZE_MATH_NAMESPACE_BEGIN

/**
 * @ingroup raze_math
 * @razeheader{raze/math/BitCast.h}
 * @brief Reinterprets the object representation of @p from as type @p To at compile time or runtime.
 *
 * Equivalent in semantics to `std::bit_cast<To>(from)` and usable in `constexpr` contexts.
 *
 * ### Template parameters
 * - `To` — Destination type with `sizeof(To) == sizeof(From)`.
 * - `From` — Source type (deduced).
 *
 * ### Parameters
 * - `from` — Source value whose bits are copied.
 *
 * ### Return value
 * A value of type `To` holding the same bit pattern as `from`.
 */
template <class To, class From>
raze_always_inline constexpr To bit_cast(const From& from) noexcept
    requires ((sizeof(To) == sizeof(From)))
{
    return __builtin_bit_cast(To, from);
}

/**
 * @ingroup raze_math
 * @razeheader{raze/math/BitCast.h}
 * @brief Converts a pointer or `std::nullptr_t` to `raze::uintptr`, or returns integral values unchanged.
 *
 * ### Parameters
 * - `ptr` — Pointer, `nullptr`, or integral address value.
 *
 * ### Return value
 * `raze::uintptr(0)` for `std::nullptr_t`, `reinterpret_cast<uintptr>(ptr)` for pointers,
 * or `ptr` unchanged for non-pointer values.
 */
template <class T>
raze_always_inline constexpr auto pointer_to_integral(T ptr) noexcept {
    if constexpr (std::is_same_v<std::decay_t<T>, std::nullptr_t>) return static_cast<uintptr>(0);
    else if constexpr (std::is_pointer_v<std::decay_t<T>>) return reinterpret_cast<uintptr>(ptr);
    else return ptr;
}

__RAZE_MATH_NAMESPACE_END
#endif
