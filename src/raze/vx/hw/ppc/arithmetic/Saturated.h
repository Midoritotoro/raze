#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_SATURATED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_SATURATED_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V add_sat_(ppc_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vec_add(ppc_f32(x), ppc_f32(y)));
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vec_add(ppc_f64(x), ppc_f64(y)));
#endif
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return as<V>(vec_adds(ppc_s8(x), ppc_s8(y)));
    else if constexpr (sizeof(T) == 1) return as<V>(vec_adds(ppc_u8(x), ppc_u8(y)));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return as<V>(vec_adds(ppc_s16(x), ppc_s16(y)));
    else if constexpr (sizeof(T) == 2) return as<V>(vec_adds(ppc_u16(x), ppc_u16(y)));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return as<V>(vec_adds(ppc_s32(x), ppc_s32(y)));
    else if constexpr (sizeof(T) == 4) return as<V>(vec_adds(ppc_u32(x), ppc_u32(y)));
    else return add_sat_<ISA, T>(cpu_tag{}, x, y);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V sub_sat_(ppc_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vec_sub(ppc_f32(x), ppc_f32(y)));
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vec_sub(ppc_f64(x), ppc_f64(y)));
#endif
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return as<V>(vec_subs(ppc_s8(x), ppc_s8(y)));
    else if constexpr (sizeof(T) == 1) return as<V>(vec_subs(ppc_u8(x), ppc_u8(y)));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return as<V>(vec_subs(ppc_s16(x), ppc_s16(y)));
    else if constexpr (sizeof(T) == 2) return as<V>(vec_subs(ppc_u16(x), ppc_u16(y)));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return as<V>(vec_subs(ppc_s32(x), ppc_s32(y)));
    else if constexpr (sizeof(T) == 4) return as<V>(vec_subs(ppc_u32(x), ppc_u32(y)));
    else return sub_sat_<ISA, T>(cpu_tag{}, x, y);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V mul_sat_(ppc_tag, V x, V y) noexcept {
    return mul_sat_<ISA, T>(cpu_tag{}, x, y);
}
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V div_sat_(ppc_tag, V x, V y) noexcept {
    return div_sat_<ISA, T>(cpu_tag{}, x, y);
}
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V div_sat_(ppc_tag, V x, T y) noexcept {
    return div_sat_<ISA, T>(cpu_tag{}, x, y);
}
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V negate_sat_(ppc_tag, V x) noexcept {
    if constexpr (std::is_integral_v<T> && sizeof(T) <= 4) return sub_sat_<ISA, T>(ppc_tag{}, as<V>(ppc_zero_u8()), x);
    else return negate_sat_<ISA, T>(cpu_tag{}, x);
}
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V abs_sat_(ppc_tag, V x) noexcept {
    if constexpr (std::is_unsigned_v<T>) return x;
    else if constexpr (std::is_integral_v<T> && sizeof(T) <= 4) {
        const V n = negate_sat_<ISA, T>(ppc_tag{}, x);
        if constexpr (sizeof(T) == 1) return as<V>(vec_max(ppc_s8(x), ppc_s8(n)));
        else if constexpr (sizeof(T) == 2) return as<V>(vec_max(ppc_s16(x), ppc_s16(n)));
        else return as<V>(vec_max(ppc_s32(x), ppc_s32(n)));
    }
    else return abs_sat_<ISA, T>(cpu_tag{}, x);
}
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V fma_sat_(ppc_tag, V x, V y, V z) noexcept { return fma_sat_<ISA, T>(cpu_tag{}, x, y, z); }
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V fms_sat_(ppc_tag, V x, V y, V z) noexcept { return fms_sat_<ISA, T>(cpu_tag{}, x, y, z); }
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_sat_(ppc_tag, V x, u32 shift) noexcept { return left_shift_sat_<ISA, T>(cpu_tag{}, x, shift); }

#define RAZE_PPC_SAT_MASK_B(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>                               \
raze_nodiscard raze_always_inline V NAME(ppc_tag, V x, V y, M mask) noexcept {                                \
    return ppc_selectz_raw(NAME<ISA, T>(ppc_tag{}, x, y), mask);                                              \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>                               \
raze_nodiscard raze_always_inline V NAME(ppc_tag, V x, V y, M mask, V src) noexcept {                         \
    return ppc_select_raw(NAME<ISA, T>(ppc_tag{}, x, y), src, mask);                                          \
}
#define RAZE_PPC_SAT_MASK_U(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>                               \
raze_nodiscard raze_always_inline V NAME(ppc_tag, V x, M mask) noexcept {                                     \
    return ppc_selectz_raw(NAME<ISA, T>(ppc_tag{}, x), mask);                                                 \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>                               \
raze_nodiscard raze_always_inline V NAME(ppc_tag, V x, M mask, V src) noexcept {                              \
    return ppc_select_raw(NAME<ISA, T>(ppc_tag{}, x), src, mask);                                             \
}
#define RAZE_PPC_SAT_MASK_T(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>                               \
raze_nodiscard raze_always_inline V NAME(ppc_tag, V x, V y, V z, M mask) noexcept {                           \
    return ppc_selectz_raw(NAME<ISA, T>(ppc_tag{}, x, y, z), mask);                                           \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>                               \
raze_nodiscard raze_always_inline V NAME(ppc_tag, V x, V y, V z, M mask, V src) noexcept {                    \
    return ppc_select_raw(NAME<ISA, T>(ppc_tag{}, x, y, z), src, mask);                                       \
}

RAZE_PPC_SAT_MASK_B(add_sat_) RAZE_PPC_SAT_MASK_B(sub_sat_) RAZE_PPC_SAT_MASK_B(mul_sat_) RAZE_PPC_SAT_MASK_B(div_sat_)
RAZE_PPC_SAT_MASK_U(negate_sat_) RAZE_PPC_SAT_MASK_U(abs_sat_)
RAZE_PPC_SAT_MASK_T(fma_sat_) RAZE_PPC_SAT_MASK_T(fms_sat_)
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V div_sat_(ppc_tag, V x, T y, M mask) noexcept { return ppc_selectz_raw(div_sat_<ISA, T>(ppc_tag{}, x, y), mask); }
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V div_sat_(ppc_tag, V x, T y, M mask, V src) noexcept { return ppc_select_raw(div_sat_<ISA, T>(ppc_tag{}, x, y), src, mask); }
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(ppc_tag, V x, u32 shift, M mask) noexcept { return ppc_selectz_raw(left_shift_sat_<ISA, T>(ppc_tag{}, x, shift), mask); }
template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(ppc_tag, V x, u32 shift, M mask, V src) noexcept { return ppc_select_raw(left_shift_sat_<ISA, T>(ppc_tag{}, x, shift), src, mask); }

#undef RAZE_PPC_SAT_MASK_B
#undef RAZE_PPC_SAT_MASK_U
#undef RAZE_PPC_SAT_MASK_T

__RAZE_VX_NAMESPACE_END
#endif
#endif
