#ifndef RAZE_GUARD_SRC_RAZE_MATH_MINMAX_H_
#define RAZE_GUARD_SRC_RAZE_MATH_MINMAX_H_
#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/Inline.h>

#include <concepts>
#include <type_traits>
#include <utility>

__RAZE_MATH_NAMESPACE_BEGIN

template <class T>
concept __strict_integer = std::integral<T> &&
	!std::same_as<T, bool> && !std::same_as<T, char> && !std::same_as<T, wchar_t> &&
	!std::same_as<T, char8_t> && !std::same_as<T, char16_t> && !std::same_as<T, char32_t>;

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @brief Returns the greater of two scalar arithmetic values without signed/unsigned wraparound bugs.
 *
 * ### Declarations
 * ```cpp
 * template <class T1, class T2>
 *     requires (std::is_arithmetic_v<T1> && std::is_arithmetic_v<T2>)
 * constexpr auto max(const T1& x, const T2& y) noexcept;
 * ```
 *
 * ### Template parameters
 * - `T1` — First arithmetic operand type (deduced).
 * - `T2` — Second arithmetic operand type (deduced).
 *
 * ### Parameters
 * - `x` — Left operand.
 * - `y` — Right operand.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * The larger of `x` and `y`, converted to `std::common_type_t<T1, T2>`.
 *
 * ### Notes
 * When both operands are strict integer types (`std::integral` excluding `bool` and character types)
 * with differing signedness, `max` compares via `std::cmp_less` so negative signed values never
 * wrap to large unsigned values during comparison. For SIMD element-wise maximum, use
 * `raze::vx::vertical_max` / `raze::vx::vmax`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 *
 * int main() {
 *     std::cout << raze::math::max(-5, 3u) << ' '
 *               << raze::math::max(2.5, -1.5) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * 3 2.5
 * ```
 *
 * ### See also
 * `raze::math::min`, `raze::math::clamp`, `raze::vx::vertical_max`
*/
template <class T1, class T2>
	requires (std::is_arithmetic_v<T1> && std::is_arithmetic_v<T2>)
raze_always_inline constexpr auto max(const T1& x, const T2& y) noexcept {
	if constexpr (__strict_integer<T1> && __strict_integer<T2> && std::is_signed_v<T1> != std::is_signed_v<T2>) {
		using U = std::common_type_t<T1, T2>;
		return std::cmp_less(x, y) ? static_cast<U>(y) : static_cast<U>(x);
	}
	else {
		return (x < y) ? y : x;
	}
}

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @brief Returns the lesser of two scalar arithmetic values without signed/unsigned wraparound bugs.
 *
 * ### Declarations
 * ```cpp
 * template <class T1, class T2>
 *     requires (std::is_arithmetic_v<T1> && std::is_arithmetic_v<T2>)
 * constexpr auto min(const T1& x, const T2& y) noexcept;
 * ```
 *
 * ### Template parameters
 * - `T1` — First arithmetic operand type (deduced).
 * - `T2` — Second arithmetic operand type (deduced).
 *
 * ### Parameters
 * - `x` — Left operand.
 * - `y` — Right operand.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * The smaller of `x` and `y`. For mixed signed/unsigned strict integers, returns a signed type
 * wide enough to represent negative values (`S` if `sizeof(S) > sizeof(U)`, `raze::i64` if
 * `sizeof(U) < sizeof(raze::i64)`, otherwise `S`); for all other pairs, returns the common type
 * of `(x > y) ? y : x`.
 *
 * ### Notes
 * When both operands are strict integer types with differing signedness, `min` compares via
 * `std::cmp_greater` and returns a signed result so negative values are preserved instead of
 * wrapping to unsigned. For SIMD element-wise minimum, use `raze::vx::vertical_min` / `raze::vx::vmin`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 *
 * int main() {
 *     std::cout << raze::math::min(-5, 3u) << ' '
 *               << raze::math::min(2.5, -1.5) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * -5 -1.5
 * ```
 *
 * ### See also
 * `raze::math::max`, `raze::math::clamp`, `raze::vx::vertical_min`
*/
template <class T1, class T2>
	requires (std::is_arithmetic_v<T1> && std::is_arithmetic_v<T2>)
raze_always_inline constexpr auto min(const T1& x, const T2& y) noexcept {
	if constexpr (__strict_integer<T1> && __strict_integer<T2> && std::is_signed_v<T1> != std::is_signed_v<T2>) {
		using S = std::conditional_t<std::is_signed_v<T1>, T1, T2>;
		using U = std::conditional_t<std::is_unsigned_v<T1>, T1, T2>;
		using R = std::conditional_t<(sizeof(S) > sizeof(U)), S,
			std::conditional_t<(sizeof(U) < sizeof(i64)), i64, S>>;
		return std::cmp_greater(x, y) ? static_cast<R>(y) : static_cast<R>(x);
	}
	else {
		return (x > y) ? y : x;
	}
}

__RAZE_MATH_NAMESPACE_END
#endif
