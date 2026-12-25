#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_LOADMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_LOADMASK_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstring>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, neon_mask_type M, arithmetic_type T, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline M load_mask_(armneon_tag, const bool* mem, Policy = Policy{}) noexcept {
    if constexpr (sizeof(T) == 1) {
        if constexpr (N == 16) return as<M>(vmvnq_u8(vceqzq_u8(vld1q_u8(reinterpret_cast<const u8*>(mem)))));
        else {
            alignas(16) u8 buf[16]{};
            for (u32 i = 0; i < N; ++i)
                buf[i] = static_cast<u8>(mem[i]);
            return as<M>(vmvnq_u8(vceqzq_u8(vld1q_u8(buf))));
        }
    }
    else if constexpr (sizeof(T) == 2) {
        if constexpr (N == 8) return as<M>(vmvnq_u16(vceqzq_u16(vmovl_u8(vld1_u8(reinterpret_cast<const u8*>(mem))))));
        else {
            alignas(8) u8 buf[8]{};
            for (u32 i = 0; i < N; ++i)
                buf[i] = static_cast<u8>(mem[i]);
            return as<M>(vmvnq_u16(vceqzq_u16(vmovl_u8(vld1_u8(buf)))));
        }
    }
    else if constexpr (sizeof(T) == 4) {
        u32 raw32 = 0;
        std::memcpy(&raw32, mem, N < 4 ? N : 4);
        return as<M>(vmvnq_u32(vceqzq_u32(vmovl_u16(vget_low_u16(vmovl_u8(vreinterpret_u8_u32(vdup_n_u32(raw32))))))));
    }
    else {
        auto v = vdupq_n_u64(0);
        if constexpr (N >= 1)
            if (mem[0]) v = vsetq_lane_u64(~u64(0), v, 0);
        if constexpr (N >= 2)
            if (mem[1]) v = vsetq_lane_u64(~u64(0), v, 1);

        return as<M>(v);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif
