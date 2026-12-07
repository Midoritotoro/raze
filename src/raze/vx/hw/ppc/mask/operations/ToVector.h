#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_TOVECTOR_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_TOVECTOR_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline V to_vector_(ppc_tag, M mask) noexcept {
    return as<V>(mask);
}

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, std::unsigned_integral M>
raze_nodiscard raze_always_inline V to_vector_(ppc_tag, M mask) noexcept {
    if constexpr (sizeof(T) == 1) {
#if raze_byte_order == raze_little_endian
        const traits::ppc_u8_t split = { 0,0,0,0,0,0,0,0, 1,1,1,1,1,1,1,1 };
#else
        const traits::ppc_u8_t split = { 1,1,1,1,1,1,1,1, 0,0,0,0,0,0,0,0 };
#endif
        const auto mvec = ppc_u8(vec_splats(static_cast<u16>(mask)));
        const auto bytes = vec_perm(mvec, mvec, split);
        const traits::ppc_u8_t weights = {
            0x01,0x02,0x04,0x08, 0x10,0x20,0x40,0x80,
            0x01,0x02,0x04,0x08, 0x10,0x20,0x40,0x80
        };
        return as<V>(vec_cmpeq(vec_and(bytes, weights), weights));
    }
    else if constexpr (sizeof(T) == 2) {
        const traits::ppc_u16_t weights = { 1,2,4,8,16,32,64,128 };
        return as<V>(vec_cmpeq(vec_and(vec_splats(static_cast<u16>(mask)), weights), weights));
    }
    else if constexpr (sizeof(T) == 4) {
        const traits::ppc_u32_t weights = { 1,2,4,8 };
        return as<V>(vec_cmpeq(vec_and(vec_splats(static_cast<u32>(mask)), weights), weights));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const u64 b0 = (static_cast<u64>(mask) & 1ull) ? ~u64(0) : 0ull;
        const u64 b1 = (static_cast<u64>(mask) & 2ull) ? ~u64(0) : 0ull;
        return as<V>(traits::ppc_u64_t{ static_cast<unsigned long long>(b0), static_cast<unsigned long long>(b1) });
#else
        return V{};
#endif
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

