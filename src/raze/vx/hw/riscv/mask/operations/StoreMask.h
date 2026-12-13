#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_STOREMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_STOREMASK_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, rvv_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_mask_(riscv_tag, bool* mem, M mask, Policy = Policy{}) noexcept {
    constexpr std::size_t vl = static_cast<std::size_t>(N);
    auto* p = reinterpret_cast<u8*>(mem);

    if constexpr (sizeof(T) == 1) __riscv_vse8_v_u8m1(p, __riscv_vand_vx_u8m1(rvv_u8(mask), 1u, vl), vl);
    else if constexpr (sizeof(T) == 2) __riscv_vse8_v_u8mf2(p, __riscv_vnsrl_wx_u8mf2(__riscv_vand_vx_u16m1(rvv_u16(mask), 1u, vl), 0, vl), vl);
    else if constexpr (sizeof(T) == 4) {
        const auto b16 = __riscv_vnsrl_wx_u16mf2(__riscv_vand_vx_u32m1(rvv_u32(mask), 1u, vl), 0, vl);
        __riscv_vse8_v_u8mf4(p, __riscv_vnsrl_wx_u8mf4(b16, 0, vl), vl);
    }
    else {
        __riscv_vse8_v_u8mf8(p, __riscv_vnsrl_wx_u8mf8(__riscv_vnsrl_wx_u16mf4(__riscv_vnsrl_wx_u32mf2(
            __riscv_vand_vx_u64m1(rvv_u64(mask), 1ull, vl), 0, vl), 0, vl), 0, vl), vl);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
