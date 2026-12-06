#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_MASKLOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_MASKLOAD_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/memory/MaskLoad.h>
#include <src/raze/vx/hw/arm/sve/memory/Load.h>
#include <src/raze/vx/hw/arm/sve/memory/MaskzLoad.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T, bool Safe, sve_mask_type M>
raze_nodiscard raze_always_inline V mask_loadu_(armsve_tag, const void* mem, M mask, V src) noexcept {
    const svbool_t pg8 = svcmplt_n_s8(svptrue_b8(), sve_s8(mask), 0);
    return sve_ret<V>(svsel_u8(pg8, svld1_u8(pg8, static_cast<const uint8_t*>(mem)), sve_u8(src)));
}

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T, bool Safe, sve_mask_type M>
raze_nodiscard raze_always_inline V mask_loada_(armsve_tag, const void* mem, M mask, V src) noexcept {
    return mask_loadu_<ISA, V, T, Safe>(armsve_tag{}, std::assume_aligned<16>(mem), mask, src);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_MASKLOAD_H_
