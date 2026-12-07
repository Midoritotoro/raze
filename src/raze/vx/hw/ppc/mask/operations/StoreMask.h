#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_STOREMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_STOREMASK_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/ppc/memory/Store.h>
#include <cstring>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, ppc_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_mask_(ppc_tag, bool* mem, M mask, Policy = Policy{}) noexcept {
    if constexpr (sizeof(T) == 1) {
        const auto bits = vec_and(ppc_u8(mask), vec_splats(u8(1)));
        if constexpr (N == 16) {
            store_(ppc_tag{}, mem, bits, Policy{});
        }
        else {
            alignas(16) u8 buf[16];
            storea_(ppc_tag{}, buf, bits);
            std::memcpy(mem, buf, N);
        }
    }
    else if constexpr (sizeof(T) == 2) {
        const auto b16 = vec_and(ppc_u16(mask), vec_splats(u16(1)));
        const auto bits = (traits::ppc_u8_t)vec_pack(b16, b16);
        alignas(16) u8 buf[16];
        storea_(ppc_tag{}, buf, bits);
        std::memcpy(mem, buf, N < 8 ? N : 8);
    }
    else if constexpr (sizeof(T) == 4) {
        const auto b32 = vec_and(ppc_u32(mask), vec_splats(u32(1)));
        const auto b16 = (traits::ppc_u16_t)vec_pack(b32, b32);
        const auto bits = (traits::ppc_u8_t)vec_pack(b16, b16);
        alignas(16) u8 buf[16];
        storea_(ppc_tag{}, buf, bits);
        std::memcpy(mem, buf, N < 4 ? N : 4);
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const auto u = ppc_u64(mask);
        if constexpr (N >= 1) mem[0] = (u[0] != 0);
        if constexpr (N >= 2) mem[1] = (u[1] != 0);
#endif
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

