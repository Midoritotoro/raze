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
    if constexpr (sizeof(T) == 1) {
        const vuint8m1_t b = __riscv_vand_vx_u8m1(rvv_u8(mask), 1u, vl);
        __riscv_vse8_v_u8m1(p, b, vl);
    }
    else if constexpr (sizeof(T) == 2) {
        const vuint16m1_t b16 = __riscv_vand_vx_u16m1(rvv_u16(mask), 1u, vl);
        const vuint8mf2_t b8  = __riscv_vnsrl_wx_u8mf2(b16, 0, vl);
        __riscv_vse8_v_u8mf2(p, b8, vl);
    }
    else if constexpr (sizeof(T) == 4) {
        const vuint32m1_t b32 = __riscv_vand_vx_u32m1(rvv_u32(mask), 1u, vl);
        const vuint16mf2_t b16 = __riscv_vnsrl_wx_u16mf2(b32, 0, vl);
        const vuint8mf4_t b8   = __riscv_vnsrl_wx_u8mf4(b16, 0, vl);
        __riscv_vse8_v_u8mf4(p, b8, vl);
    }
    else {
        const vuint64m1_t b64  = __riscv_vand_vx_u64m1(rvv_u64(mask), 1ull, vl);
        const vuint32mf2_t b32 = __riscv_vnsrl_wx_u32mf2(b64, 0, vl);
        const vuint16mf4_t b16 = __riscv_vnsrl_wx_u16mf4(b32, 0, vl);
        const vuint8mf8_t b8   = __riscv_vnsrl_wx_u8mf8(b16, 0, vl);
        __riscv_vse8_v_u8mf8(p, b8, vl);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
