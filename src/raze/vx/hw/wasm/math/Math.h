#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MATH_MATH_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MATH_MATH_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Math.h>
#include <cmath>
#include <limits>
#include <utility>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

#define RAZE_WASM_MATH_DELEGATE_UF(NAME)                                                                      \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V>                        \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x) noexcept { return NAME<ISA, T, Fast>(cpu_tag{}, x); } \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V, wasm_mask_type M>      \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, M mask) noexcept { return wasm_selectz_raw(NAME<ISA, T, Fast>(wasm_tag{}, x), mask); } \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V, wasm_mask_type M>      \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, M mask, V src) noexcept { return wasm_select_raw(NAME<ISA, T, Fast>(wasm_tag{}, x), src, mask); }

#define RAZE_WASM_MATH_DELEGATE_U(NAME)                                                                       \
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>                                           \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x) noexcept { return NAME<ISA, T>(cpu_tag{}, x); }       \
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>                         \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, M mask) noexcept { return wasm_selectz_raw(NAME<ISA, T>(wasm_tag{}, x), mask); } \
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>                         \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, M mask, V src) noexcept { return wasm_select_raw(NAME<ISA, T>(wasm_tag{}, x), src, mask); }

#define RAZE_WASM_MATH_DELEGATE_BF(NAME)                                                                      \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V>                        \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, V y) noexcept { return NAME<ISA, T, Fast>(cpu_tag{}, x, y); } \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V, wasm_mask_type M>      \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, V y, M mask) noexcept { return wasm_selectz_raw(NAME<ISA, T, Fast>(wasm_tag{}, x, y), mask); } \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V, wasm_mask_type M>      \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, V y, M mask, V src) noexcept { return wasm_select_raw(NAME<ISA, T, Fast>(wasm_tag{}, x, y), src, mask); }

#define RAZE_WASM_MATH_DELEGATE_B(NAME)                                                                       \
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>                                           \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, V y) noexcept { return NAME<ISA, T>(cpu_tag{}, x, y); } \
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>                         \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, V y, M mask) noexcept { return wasm_selectz_raw(NAME<ISA, T>(wasm_tag{}, x, y), mask); } \
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>                         \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, V y, M mask, V src) noexcept { return wasm_select_raw(NAME<ISA, T>(wasm_tag{}, x, y), src, mask); }

RAZE_WASM_MATH_DELEGATE_UF(sin_) RAZE_WASM_MATH_DELEGATE_UF(cos_) RAZE_WASM_MATH_DELEGATE_UF(tan_) RAZE_WASM_MATH_DELEGATE_UF(cot_)
RAZE_WASM_MATH_DELEGATE_UF(sinpi_) RAZE_WASM_MATH_DELEGATE_UF(cospi_) RAZE_WASM_MATH_DELEGATE_UF(tanpi_) RAZE_WASM_MATH_DELEGATE_UF(sinc_) RAZE_WASM_MATH_DELEGATE_UF(sinc_pi_)
RAZE_WASM_MATH_DELEGATE_UF(asin_) RAZE_WASM_MATH_DELEGATE_UF(acos_) RAZE_WASM_MATH_DELEGATE_UF(atan_)
RAZE_WASM_MATH_DELEGATE_UF(exp_) RAZE_WASM_MATH_DELEGATE_UF(exp2_) RAZE_WASM_MATH_DELEGATE_UF(exp10_) RAZE_WASM_MATH_DELEGATE_UF(expm1_)
RAZE_WASM_MATH_DELEGATE_UF(log_) RAZE_WASM_MATH_DELEGATE_UF(log2_) RAZE_WASM_MATH_DELEGATE_UF(log10_) RAZE_WASM_MATH_DELEGATE_UF(log1p_)
RAZE_WASM_MATH_DELEGATE_UF(sinh_) RAZE_WASM_MATH_DELEGATE_UF(cosh_) RAZE_WASM_MATH_DELEGATE_UF(tanh_) RAZE_WASM_MATH_DELEGATE_UF(cbrt_)
RAZE_WASM_MATH_DELEGATE_UF(erf_) RAZE_WASM_MATH_DELEGATE_UF(erfc_)
RAZE_WASM_MATH_DELEGATE_U(asinh_) RAZE_WASM_MATH_DELEGATE_U(acosh_) RAZE_WASM_MATH_DELEGATE_U(atanh_)
RAZE_WASM_MATH_DELEGATE_U(lgamma_) RAZE_WASM_MATH_DELEGATE_U(tgamma_)
RAZE_WASM_MATH_DELEGATE_U(deg2rad_) RAZE_WASM_MATH_DELEGATE_U(rad2deg_)
RAZE_WASM_MATH_DELEGATE_U(logb_) RAZE_WASM_MATH_DELEGATE_U(fract_) RAZE_WASM_MATH_DELEGATE_U(log1pmx_) RAZE_WASM_MATH_DELEGATE_U(sqrt1pm1_)
RAZE_WASM_MATH_DELEGATE_BF(atan2_) RAZE_WASM_MATH_DELEGATE_BF(pow_)
RAZE_WASM_MATH_DELEGATE_B(hypot_) RAZE_WASM_MATH_DELEGATE_B(fmod_) RAZE_WASM_MATH_DELEGATE_B(remainder_) RAZE_WASM_MATH_DELEGATE_B(fdim_)
RAZE_WASM_MATH_DELEGATE_B(nextafter_) RAZE_WASM_MATH_DELEGATE_B(powm1_)

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_intrin_type IV>
raze_nodiscard raze_always_inline V ldexp_(wasm_tag, V x, IV n) noexcept { return ldexp_<ISA, T>(cpu_tag{}, x, n); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_intrin_type IV, wasm_mask_type M>
raze_nodiscard raze_always_inline V ldexp_(wasm_tag, V x, IV n, M mask) noexcept { return wasm_selectz_raw(ldexp_<ISA, T>(wasm_tag{}, x, n), mask); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_intrin_type IV, wasm_mask_type M>
raze_nodiscard raze_always_inline V ldexp_(wasm_tag, V x, IV n, M mask, V src) noexcept { return wasm_select_raw(ldexp_<ISA, T>(wasm_tag{}, x, n), src, mask); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_intrin_type IV>
raze_nodiscard raze_always_inline V ipow_(wasm_tag, V x, IV n) noexcept { return ipow_<ISA, T>(cpu_tag{}, x, n); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_intrin_type IV, wasm_mask_type M>
raze_nodiscard raze_always_inline V ipow_(wasm_tag, V x, IV n, M mask) noexcept { return wasm_selectz_raw(ipow_<ISA, T>(wasm_tag{}, x, n), mask); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_intrin_type IV, wasm_mask_type M>
raze_nodiscard raze_always_inline V ipow_(wasm_tag, V x, IV n, M mask, V src) noexcept { return wasm_select_raw(ipow_<ISA, T>(wasm_tag{}, x, n), src, mask); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_intrin_type IV>
raze_always_inline void frexp_out_(wasm_tag, V x, V& out_m, IV& out_e) noexcept { frexp_out_<ISA, T>(cpu_tag{}, x, out_m, out_e); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_intrin_type IV>
raze_nodiscard raze_always_inline IV ilogb_(wasm_tag, V x) noexcept { return ilogb_<ISA, T, V, IV>(cpu_tag{}, x); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_always_inline void modf_out_(wasm_tag, V x, V& out_f, V& out_i) noexcept { modf_out_<ISA, T>(cpu_tag{}, x, out_f, out_i); }

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V hypot_(wasm_tag, V x, V y, V z) noexcept { return hypot_<ISA, T>(cpu_tag{}, x, y, z); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V hypot_(wasm_tag, V x, V y, V z, M mask) noexcept { return wasm_selectz_raw(hypot_<ISA, T>(wasm_tag{}, x, y, z), mask); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V hypot_(wasm_tag, V x, V y, V z, M mask, V src) noexcept { return wasm_select_raw(hypot_<ISA, T>(wasm_tag{}, x, y, z), src, mask); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V lerp_(wasm_tag, V a, V b, V t) noexcept { return lerp_<ISA, T>(cpu_tag{}, a, b, t); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V lerp_(wasm_tag, V a, V b, V t, M mask) noexcept { return wasm_selectz_raw(lerp_<ISA, T>(wasm_tag{}, a, b, t), mask); }
template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V lerp_(wasm_tag, V a, V b, V t, M mask, V src) noexcept { return wasm_select_raw(lerp_<ISA, T>(wasm_tag{}, a, b, t), src, mask); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V midpoint_(wasm_tag, V a, V b) noexcept { return midpoint_<ISA, T>(cpu_tag{}, a, b); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(wasm_tag, V a, V b, M mask) noexcept { return wasm_selectz_raw(midpoint_<ISA, T>(wasm_tag{}, a, b), mask); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(wasm_tag, V a, V b, M mask, V src) noexcept { return wasm_select_raw(midpoint_<ISA, T>(wasm_tag{}, a, b), src, mask); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V sign_(wasm_tag, V x) noexcept { return sign_<ISA, T>(cpu_tag{}, x); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V sign_(wasm_tag, V x, M mask) noexcept { return wasm_selectz_raw(sign_<ISA, T>(wasm_tag{}, x), mask); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V sign_(wasm_tag, V x, M mask, V src) noexcept { return wasm_select_raw(sign_<ISA, T>(wasm_tag{}, x), src, mask); }

template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(wasm_tag, V x) noexcept { return sincos_<ISA, T, Fast>(cpu_tag{}, x); }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(wasm_tag, V x, M mask) noexcept { auto [s, c] = sincos_<ISA, T, Fast>(wasm_tag{}, x); return { wasm_selectz_raw(s, mask), wasm_selectz_raw(c, mask) }; }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(wasm_tag, V x, M mask, V ss, V sc) noexcept { auto [s, c] = sincos_<ISA, T, Fast>(wasm_tag{}, x); return { wasm_select_raw(s, ss, mask), wasm_select_raw(c, sc, mask) }; }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(wasm_tag, V x) noexcept { return sincospi_<ISA, T, Fast>(cpu_tag{}, x); }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(wasm_tag, V x, M mask) noexcept { auto [s, c] = sincospi_<ISA, T, Fast>(wasm_tag{}, x); return { wasm_selectz_raw(s, mask), wasm_selectz_raw(c, mask) }; }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(wasm_tag, V x, M mask, V ss, V sc) noexcept { auto [s, c] = sincospi_<ISA, T, Fast>(wasm_tag{}, x); return { wasm_select_raw(s, ss, mask), wasm_select_raw(c, sc, mask) }; }

#undef RAZE_WASM_MATH_DELEGATE_UF
#undef RAZE_WASM_MATH_DELEGATE_U
#undef RAZE_WASM_MATH_DELEGATE_BF
#undef RAZE_WASM_MATH_DELEGATE_B

__RAZE_VX_NAMESPACE_END
#endif
#endif
