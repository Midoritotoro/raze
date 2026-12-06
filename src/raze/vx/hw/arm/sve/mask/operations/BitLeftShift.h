#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_BITLEFTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_BITLEFTSHIFT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/BitLeftShift.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskBroadcast.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline M mask_lshift_(armsve_tag, M x, i32 shift) noexcept {
    if (shift <= 0) return x;
    if (static_cast<u32>(shift) >= N) return mask_zero_<ISA, M>(armsve_tag{});
    const svbool_t pg = sve_ptrue<T>();
    const svbool_t valid = svnot_b_z(pg, sve_whilelt<T>(0u, static_cast<u32>(shift)));
    if constexpr (sizeof(T) == 1) {
        const auto idx = svsub_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(shift));
        return sve_ret<M>(svsel_u8(valid, svtbl_u8(sve_u8(x), idx), svdup_n_u8(0)));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto idx = svsub_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(shift));
        return sve_ret<M>(svsel_u16(valid, svtbl_u16(sve_u16(x), idx), svdup_n_u16(0)));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto idx = svsub_n_u32_x(pg, svindex_u32(0, 1), static_cast<u32>(shift));
        return sve_ret<M>(svsel_u32(valid, svtbl_u32(sve_u32(x), idx), svdup_n_u32(0)));
    }
    else {
        const auto idx = svsub_n_u64_x(pg, svindex_u64(0, 1), static_cast<u64>(shift));
        return sve_ret<M>(svsel_u64(valid, svtbl_u64(sve_u64(x), idx), svdup_n_u64(0)));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_BITLEFTSHIFT_H_
