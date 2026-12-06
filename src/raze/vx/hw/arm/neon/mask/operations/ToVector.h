#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_TOVECTOR_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_TOVECTOR_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline V to_vector_(armneon_tag, M mask) noexcept {
    return as<V>(mask);
}

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, std::unsigned_integral M>
raze_nodiscard raze_always_inline V to_vector_(armneon_tag, M mask) noexcept {
    if constexpr (sizeof(T) == 1) {
        alignas(16) static constexpr u8 split[16] = { 0,0,0,0,0,0,0,0, 1,1,1,1,1,1,1,1 };
        const auto bytes = vqtbl1q_u8(vreinterpretq_u8_u16(vdupq_n_u16(static_cast<u16>(mask))), vld1q_u8(split));
        const auto weights = vreinterpretq_u8_u64(vdupq_n_u64(0x8040201008040201ull));
        return as<V>(vtstq_u8(bytes, weights));
    }
    else if constexpr (sizeof(T) == 2) {
        alignas(16) static constexpr u16 weights[8] = { 1,2,4,8,16,32,64,128 };
        return as<V>(vtstq_u16(vdupq_n_u16(static_cast<u16>(mask)), vld1q_u16(weights)));
    }
    else if constexpr (sizeof(T) == 4) {
        alignas(16) static constexpr u32 weights[4] = { 1,2,4,8 };
        return as<V>(vtstq_u32(vdupq_n_u32(static_cast<u32>(mask)), vld1q_u32(weights)));
    }
    else {
        alignas(16) static constexpr uint64_t weights[2] = { 1,2 };
        return as<V>(vtstq_u64(vdupq_n_u64(static_cast<uint64_t>(mask)), vld1q_u64(weights)));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_TOVECTOR_H_
