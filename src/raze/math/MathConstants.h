#ifndef RAZE_GUARD_SRC_RAZE_MATH_MATHCONSTANTS_H_
#define RAZE_GUARD_SRC_RAZE_MATH_MATHCONSTANTS_H_
#include <src/raze/RazeNamespace.h>
#include <concepts>
#include <numbers>

__RAZE_MATH_NAMESPACE_BEGIN

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @brief High-precision mathematical constant variable templates (`*_v<T>`) and `double` aliases.
 *
 * Mirrors `<numbers>` and common `boost::math::constants` values (`two_pi`, `half_pi`,
 * `quarter_pi`, `inv_sqrt2`, `inv_sqrt3`, `egamma`, `phi`) for any `std::floating_point` type `T`.
 *
 * ### Constants
 * - `e_v<T>` / `e` — Euler's number `e`
 * - `log2e_v<T>` / `log2e` — `log2(e)`
 * - `log10e_v<T>` / `log10e` — `log10(e)`
 * - `pi_v<T>` / `pi` — `π`
 * - `two_pi_v<T>` / `two_pi` — `2π`
 * - `half_pi_v<T>` / `half_pi` — `π / 2`
 * - `quarter_pi_v<T>` / `quarter_pi` — `π / 4`
 * - `inv_pi_v<T>` / `inv_pi` — `1 / π`
 * - `inv_sqrtpi_v<T>` / `inv_sqrtpi` — `1 / √π`
 * - `ln2_v<T>` / `ln2` — `ln(2)`
 * - `ln10_v<T>` / `ln10` — `ln(10)`
 * - `sqrt2_v<T>` / `sqrt2` — `√2`
 * - `sqrt3_v<T>` / `sqrt3` — `√3`
 * - `inv_sqrt2_v<T>` / `inv_sqrt2` — `1 / √2`
 * - `inv_sqrt3_v<T>` / `inv_sqrt3` — `1 / √3`
 * - `egamma_v<T>` / `egamma` — Euler–Mascheroni constant `γ`
 * - `phi_v<T>` / `phi` — Golden ratio `(1 + √5) / 2`
 */

template <std::floating_point T> inline constexpr T e_v = std::numbers::e_v<T>;
template <std::floating_point T> inline constexpr T log2e_v = std::numbers::log2e_v<T>;
template <std::floating_point T> inline constexpr T log10e_v = std::numbers::log10e_v<T>;
template <std::floating_point T> inline constexpr T pi_v = std::numbers::pi_v<T>;
template <std::floating_point T> inline constexpr T two_pi_v = static_cast<T>(2.0L * std::numbers::pi_v<long double>);
template <std::floating_point T> inline constexpr T half_pi_v = static_cast<T>(0.5L * std::numbers::pi_v<long double>);
template <std::floating_point T> inline constexpr T quarter_pi_v = static_cast<T>(0.25L * std::numbers::pi_v<long double>);
template <std::floating_point T> inline constexpr T inv_pi_v = std::numbers::inv_pi_v<T>;
template <std::floating_point T> inline constexpr T inv_sqrtpi_v = std::numbers::inv_sqrtpi_v<T>;
template <std::floating_point T> inline constexpr T ln2_v = std::numbers::ln2_v<T>;
template <std::floating_point T> inline constexpr T ln10_v = std::numbers::ln10_v<T>;
template <std::floating_point T> inline constexpr T sqrt2_v = std::numbers::sqrt2_v<T>;
template <std::floating_point T> inline constexpr T sqrt3_v = std::numbers::sqrt3_v<T>;
template <std::floating_point T> inline constexpr T inv_sqrt2_v = static_cast<T>(0.5L * std::numbers::sqrt2_v<long double>);
template <std::floating_point T> inline constexpr T inv_sqrt3_v = std::numbers::inv_sqrt3_v<T>;
template <std::floating_point T> inline constexpr T egamma_v = std::numbers::egamma_v<T>;
template <std::floating_point T> inline constexpr T phi_v = std::numbers::phi_v<T>;

inline constexpr double e = e_v<double>;
inline constexpr double log2e = log2e_v<double>;
inline constexpr double log10e = log10e_v<double>;
inline constexpr double pi = pi_v<double>;
inline constexpr double two_pi = two_pi_v<double>;
inline constexpr double half_pi = half_pi_v<double>;
inline constexpr double quarter_pi = quarter_pi_v<double>;
inline constexpr double inv_pi = inv_pi_v<double>;
inline constexpr double inv_sqrtpi = inv_sqrtpi_v<double>;
inline constexpr double ln2 = ln2_v<double>;
inline constexpr double ln10 = ln10_v<double>;
inline constexpr double sqrt2 = sqrt2_v<double>;
inline constexpr double sqrt3 = sqrt3_v<double>;
inline constexpr double inv_sqrt2 = inv_sqrt2_v<double>;
inline constexpr double inv_sqrt3 = inv_sqrt3_v<double>;
inline constexpr double egamma = egamma_v<double>;
inline constexpr double phi = phi_v<double>;

__RAZE_MATH_NAMESPACE_END
#endif
