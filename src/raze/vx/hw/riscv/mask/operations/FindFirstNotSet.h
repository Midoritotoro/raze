#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDFIRSTNOTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDFIRSTNOTSET_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_mask_type M>
raze_nodiscard raze_always_inline i32 find_first_not_set_(riscv_tag, M x) noexcept {
    constexpr std::size_t vl = static_cast<std::size_t>(N);
    long idx = -1;
    if constexpr (sizeof(T) == 1)      idx = __riscv_vfirst_m_b8(__riscv_vmnot_m_b8(rvv_to_pred<T>(x), vl), vl);
    else if constexpr (sizeof(T) == 2) idx = __riscv_vfirst_m_b16(__riscv_vmnot_m_b16(rvv_to_pred<T>(x), vl), vl);
    else if constexpr (sizeof(T) == 4) idx = __riscv_vfirst_m_b32(__riscv_vmnot_m_b32(rvv_to_pred<T>(x), vl), vl);
    else                               idx = __riscv_vfirst_m_b64(__riscv_vmnot_m_b64(rvv_to_pred<T>(x), vl), vl);
    return (idx < 0) ? static_cast<i32>(N) : static_cast<i32>(idx);
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_mask_type M, rvv_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_first_not_set_(riscv_tag, M x, ControlMask mask) noexcept {
    constexpr std::size_t vl = static_cast<std::size_t>(N);
    long idx = -1;
    if constexpr (sizeof(T) == 1)      idx = __riscv_vfirst_m_b8(__riscv_vmandn_mm_b8(rvv_to_pred<T>(mask), rvv_to_pred<T>(x), vl), vl);
    else if constexpr (sizeof(T) == 2) idx = __riscv_vfirst_m_b16(__riscv_vmandn_mm_b16(rvv_to_pred<T>(mask), rvv_to_pred<T>(x), vl), vl);
    else if constexpr (sizeof(T) == 4) idx = __riscv_vfirst_m_b32(__riscv_vmandn_mm_b32(rvv_to_pred<T>(mask), rvv_to_pred<T>(x), vl), vl);
    else                               idx = __riscv_vfirst_m_b64(__riscv_vmandn_mm_b64(rvv_to_pred<T>(mask), rvv_to_pred<T>(x), vl), vl);
    return (idx < 0) ? static_cast<i32>(N) : static_cast<i32>(idx);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
