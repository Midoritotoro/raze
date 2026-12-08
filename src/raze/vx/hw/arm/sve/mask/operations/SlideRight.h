#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_SLIDERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_SLIDERIGHT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/SlideRight.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskBroadcast.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/BitLeftShift.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline M slide_right_(armsve_tag, M x, i32 shift) noexcept {
    return mask_lshift_<ISA, static_cast<u32>(sizeof(V) / sizeof(T)), T>(armsve_tag{}, x, shift);
}

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T, sve_mask_type M, i32 Shift>
raze_nodiscard raze_always_inline M slide_right_(armsve_tag, M x, std::integral_constant<i32, Shift> sh_c) noexcept {
    if constexpr (!RAZE_SVE_FIXED_VLEN) {
        return slide_right_<ISA, V, T>(armneon_tag{}, x, sh_c);
    }
    constexpr i32 N = static_cast<i32>(sizeof(V) / sizeof(T));
    if constexpr (Shift <= 0) return x;
    else if constexpr (Shift >= N) return mask_zero_<ISA, M>(armsve_tag{});
    else return sve_ret<M>(svext_u8(svdup_n_u8(0), sve_u8(x), static_cast<u64>(sizeof(V) - Shift * sizeof(T))));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
