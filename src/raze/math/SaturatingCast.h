#ifndef RAZE_GUARD_SRC_RAZE_MATH_SATURATINGCAST_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SATURATINGCAST_H_
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <concepts>
#include <limits>
#include <type_traits>

__RAZE_MATH_NAMESPACE_BEGIN

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @brief Converts a scalar arithmetic value to `R`, clamping out-of-range values to `R`'s representable bounds.
 *
 * ### Declarations
 * ```cpp
 * template <vx::arithmetic_type R, vx::arithmetic_type T>
 * constexpr R saturating_cast(T x) noexcept;
 * ```
 *
 * ### Template parameters
 * - `R` — Destination scalar arithmetic type (`vx::arithmetic_type`).
 * - `T` — Source scalar arithmetic type (`vx::arithmetic_type`, deduced from `x`).
 *
 * ### Parameters
 * - `x` — Source scalar value to convert.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * `x` converted to `R`, clamped to `[std::numeric_limits<R>::min(), std::numeric_limits<R>::max()]`
 * for integral `R` or `[std::numeric_limits<R>::lowest(), std::numeric_limits<R>::max()]` for
 * floating-point `R` when out of range.
 *
 * ### Notes
 * - **Floating-point to integral**: `NaN` returns `0`; values `>= max` or `<= min` saturate to
 *   `max` or `min`; in-range values truncate toward zero via `static_cast<R>(x)`.
 * - **Narrowing floating-point (`sizeof(R) < sizeof(T)`)**: `NaN` produces
 *   `std::numeric_limits<R>::quiet_NaN()`; values outside `[lowest, max]` clamp to `lowest` or `max`.
 * - **Integral to integral**: Handles narrowing and mixed signedness without wraparound
 *   (negative signed values clamp to `0` when `R` is unsigned).
 *
 * ### Example
 * ```cpp
 * #include <cstdint>
 * #include <iostream>
 * #include <limits>
 * #include <raze/math/Math.h>
 *
 * int main() {
 *     const float qnan = std::numeric_limits<float>::quiet_NaN();
 *     std::cout << static_cast<int>(raze::math::saturating_cast<std::uint8_t>(-10)) << ' '
 *               << static_cast<int>(raze::math::saturating_cast<std::uint8_t>(300)) << ' '
 *               << raze::math::saturating_cast<std::int16_t>(100000.0f) << ' '
 *               << raze::math::saturating_cast<std::int32_t>(qnan) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * 0 255 32767 0
 * ```
 *
 * ### See also
 * `raze::math::clamp`
*/
template <vx::scalar_arithmetic_type R, vx::scalar_arithmetic_type T>
raze_always_inline constexpr R saturating_cast(T x) noexcept {
	constexpr int digits_r = std::numeric_limits<R>::digits;
	constexpr int digits_t = std::numeric_limits<T>::digits;

	constexpr R max_out = std::numeric_limits<R>::max();
	constexpr R min_out = std::integral<R> ? std::numeric_limits<R>::min() : std::numeric_limits<R>::lowest();

	if constexpr (std::floating_point<T> && std::floating_point<R>) {
		if constexpr (sizeof(R) < sizeof(T)) {
			if (x != x) return std::numeric_limits<R>::quiet_NaN();
			if (x > static_cast<T>(max_out)) return max_out;
			if (x < static_cast<T>(min_out)) return min_out;
		}
	}
	else if constexpr (std::floating_point<T>) {
		if (x != x) return 0;
		if (x >= static_cast<T>(max_out)) return max_out;
		if (x <= static_cast<T>(min_out)) return min_out;
		return static_cast<R>(x);
	}
	else if constexpr (std::integral<R> && std::integral<T> && std::signed_integral<R> == std::signed_integral<T>) {
		if constexpr (digits_r < digits_t) {
			if (x < static_cast<T>(min_out)) return min_out;
			else if (x > static_cast<T>(max_out)) return max_out;
		}
	}
	else if constexpr (std::signed_integral<T> && std::unsigned_integral<R>) {
		if (x < 0) return 0;
		else if (std::make_unsigned_t<T>(x) > max_out) return max_out;
	}
	else if constexpr (std::unsigned_integral<T> && std::signed_integral<R>) {
		if (x > std::make_unsigned_t<R>(max_out)) return max_out;
	}

	return static_cast<R>(x);
}

__RAZE_MATH_NAMESPACE_END
#endif
