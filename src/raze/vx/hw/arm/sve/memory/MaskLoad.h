#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_MASKLOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_MASKLOAD_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/memory/MaskLoad.h>
#include <src/raze/vx/hw/arm/sve/memory/Load.h>
#include <src/raze/vx/hw/arm/sve/memory/MaskzLoad.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sve_any_vec_type V, arithmetic_type T, bool Safe, sve_any_mask_type M>
raze_nodiscard raze_always_inline V mask_loadu_(armsve_tag, const void* mem, M mask, V src) noexcept {
    const svbool_t pg = sve_to_pred<T>(mask);

    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svsel_f32(pg, svld1_f32(pg, static_cast<const float*>(mem)), sve_f32(src)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svsel_f64(pg, svld1_f64(pg, static_cast<const double*>(mem)), sve_f64(src)));
    else if constexpr (sizeof(T) == 1) return sve_ret<V>(svsel_u8(pg, svld1_u8(pg, static_cast<const uint8_t*>(mem)), sve_u8(src)));
    else if constexpr (sizeof(T) == 2) return sve_ret<V>(svsel_u16(pg, svld1_u16(pg, static_cast<const uint16_t*>(mem)), sve_u16(src)));
    else if constexpr (sizeof(T) == 4) return sve_ret<V>(svsel_u32(pg, svld1_u32(pg, static_cast<const uint32_t*>(mem)), sve_u32(src)));
    else return sve_ret<V>(svsel_u64(pg, svld1_u64(pg, static_cast<const uint64_t*>(mem)), sve_u64(src)));
}

template <arch::ISA ISA, sve_any_vec_type V, arithmetic_type T, bool Safe, sve_any_mask_type M>
raze_nodiscard raze_always_inline V mask_loada_(armsve_tag, const void* mem, M mask, V src) noexcept {
    return mask_loadu_<ISA, V, T, Safe>(armsve_tag{}, std::assume_aligned<16>(mem), mask, src);
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, sve_any_vec_type V, sve_any_mask_type M, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(armsve_tag, const void* mem, M mask, V src, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>) return mask_loada_<ISA, V, T, Safe>(armsve_tag{}, mem, mask, src);
    else return mask_loadu_<ISA, V, T, Safe>(armsve_tag{}, mem, mask, src);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
