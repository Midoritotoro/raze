#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_MUL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_MUL_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V mul_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return as<V>(vmulq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vmulq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (sizeof(T) == 1)         return as<V>(vmulq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (sizeof(T) == 2)         return as<V>(vmulq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (sizeof(T) == 4)         return as<V>(vmulq_u32(neon_u32(x), neon_u32(y)));
    else {
        const auto ax = neon_u64(x);
        const auto ay = neon_u64(y);
        const uint32x2_t xlo = vmovn_u64(ax);
        const uint32x2_t ylo = vmovn_u64(ay);
        const uint32x2_t xhi = vshrn_n_u64(ax, 32);
        const uint32x2_t yhi = vshrn_n_u64(ay, 32);
        const uint32x2_t hi  = vmla_u32(vmul_u32(xlo, yhi), xhi, ylo);
        return as<V>(vaddq_u64(vmull_u32(xlo, ylo), vshlq_n_u64(vmovl_u32(hi), 32)));
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V mul_(armneon_tag, V x, V y, M mask) noexcept {
    return neon_selectz_raw(mul_<ISA, T>(armneon_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V mul_(armneon_tag, V x, V y, M mask, V src) noexcept {
    return neon_select_raw(mul_<ISA, T>(armneon_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_MUL_H_
