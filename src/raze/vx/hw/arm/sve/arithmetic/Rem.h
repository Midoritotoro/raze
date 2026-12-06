#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_REM_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_REM_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Rem.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Div.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::integral T, sve_intrin_type V>
raze_nodiscard raze_always_inline V rem_(armsve_tag, V x, V y) noexcept {
    const V q = div_<ISA, T>(armsve_tag{}, x, y);
    if constexpr (sizeof(T) == 1) {
        const svbool_t nz = svcmpne_n_u8(svptrue_b8(), sve_u8(y), 0);
        return sve_ret<V>(svmls_u8_z(nz, sve_u8(x), sve_u8(q), sve_u8(y)));
    }
    else if constexpr (sizeof(T) == 2) {
        const svbool_t nz = svcmpne_n_u16(svptrue_b16(), sve_u16(y), 0);
        return sve_ret<V>(svmls_u16_z(nz, sve_u16(x), sve_u16(q), sve_u16(y)));
    }
    else if constexpr (sizeof(T) == 4) {
        const svbool_t nz = svcmpne_n_u32(svptrue_b32(), sve_u32(y), 0);
        return sve_ret<V>(svmls_u32_z(nz, sve_u32(x), sve_u32(q), sve_u32(y)));
    }
    else {
        const svbool_t nz = svcmpne_n_u64(svptrue_b64(), sve_u64(y), 0);
        return sve_ret<V>(svmls_u64_z(nz, sve_u64(x), sve_u64(q), sve_u64(y)));
    }
}

template <arch::ISA ISA, std::integral T, sve_intrin_type V>
raze_nodiscard raze_always_inline V rem_(armsve_tag, V x, T y) noexcept {
    if (y == T(0)) return sve_ret<V>(svdup_n_u8(0));
    const V q = div_<ISA, T>(armsve_tag{}, x, y);
    if constexpr (sizeof(T) == 1)      return sve_ret<V>(svmls_n_u8_x(svptrue_b8(), sve_u8(x), sve_u8(q), static_cast<u8>(y)));
    else if constexpr (sizeof(T) == 2) return sve_ret<V>(svmls_n_u16_x(svptrue_b16(), sve_u16(x), sve_u16(q), static_cast<u16>(y)));
    else if constexpr (sizeof(T) == 4) return sve_ret<V>(svmls_n_u32_x(svptrue_b32(), sve_u32(x), sve_u32(q), static_cast<u32>(y)));
    else                               return sve_ret<V>(svmls_n_u64_x(svptrue_b64(), sve_u64(x), sve_u64(q), static_cast<u64>(y)));
}

template <arch::ISA ISA, std::integral T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V rem_(armsve_tag, V x, V y, M mask) noexcept {
    return sve_selectz_raw(rem_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, std::integral T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V rem_(armsve_tag, V x, V y, M mask, V src) noexcept {
    return sve_select_raw<T>(rem_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, std::integral T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V rem_(armsve_tag, V x, T y, M mask) noexcept {
    return sve_selectz_raw(rem_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, std::integral T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V rem_(armsve_tag, V x, T y, M mask, V src) noexcept {
    return sve_select_raw<T>(rem_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_REM_H_
