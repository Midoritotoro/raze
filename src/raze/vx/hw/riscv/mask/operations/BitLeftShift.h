#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_BITLEFTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_BITLEFTSHIFT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskBroadcast.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, rvv_mask_type M>
raze_nodiscard raze_always_inline M mask_lshift_(riscv_tag, M x, i32 shift) noexcept {
    if (shift <= 0)
        return x;
    if (static_cast<u32>(shift) >= N)
        return mask_zero_<ISA, M>(riscv_tag{});
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (sizeof(T) == 1)      return rvv_ret<M>(__riscv_vslideup_vx_u8m1(rvv_zero_u8(), rvv_u8(x), static_cast<std::size_t>(shift), vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<M>(__riscv_vslideup_vx_u16m1(__riscv_vmv_v_x_u16m1(0, vl), rvv_u16(x), static_cast<std::size_t>(shift), vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<M>(__riscv_vslideup_vx_u32m1(__riscv_vmv_v_x_u32m1(0, vl), rvv_u32(x), static_cast<std::size_t>(shift), vl));
    else                               return rvv_ret<M>(__riscv_vslideup_vx_u64m1(__riscv_vmv_v_x_u64m1(0, vl), rvv_u64(x), static_cast<std::size_t>(shift), vl));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
