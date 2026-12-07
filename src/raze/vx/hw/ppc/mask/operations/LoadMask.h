#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_LOADMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_LOADMASK_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/ppc/memory/Load.h>
#include <cstring>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, ppc_mask_type M, arithmetic_type T, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline M load_mask_(ppc_tag, const bool* mem, Policy = Policy{}) noexcept {
    if constexpr (sizeof(T) == 1) {
        traits::ppc_u8_t raw{};
        if constexpr (N == 16) {
            raw = load_<ISA, traits::ppc_u8_t>(ppc_tag{}, mem, Policy{});
        }
        else {
            alignas(16) u8 buf[16]{};
            for (u32 i = 0; i < N; ++i)
                buf[i] = static_cast<u8>(mem[i]);
            raw = loada_<ISA, traits::ppc_u8_t>(ppc_tag{}, buf);
        }
        const auto eq0 = (traits::ppc_u8_t)vec_cmpeq(raw, ppc_zero_u8());
        return as<M>(vec_nor(eq0, eq0));
    }
    else if constexpr (sizeof(T) == 2) {
        alignas(16) u8 buf[16]{};
        std::memcpy(buf, mem, N < 8 ? N : 8);
        const auto raw8 = loada_<ISA, traits::ppc_u8_t>(ppc_tag{}, buf);
        const auto z = ppc_zero_u8();
#if raze_byte_order == raze_little_endian
        const auto w16 = (traits::ppc_u16_t)vec_mergeh(raw8, z);
#else
        const auto w16 = (traits::ppc_u16_t)vec_mergeh(z, raw8);
#endif
        const auto eq0 = (traits::ppc_u16_t)vec_cmpeq(w16, (traits::ppc_u16_t)z);
        return as<M>(vec_nor(eq0, eq0));
    }
    else if constexpr (sizeof(T) == 4) {
        alignas(16) u8 buf[16]{};
        std::memcpy(buf, mem, N < 4 ? N : 4);
        const auto raw8 = loada_<ISA, traits::ppc_u8_t>(ppc_tag{}, buf);
        const auto z = ppc_zero_u8();
#if raze_byte_order == raze_little_endian
        const auto w16 = (traits::ppc_u16_t)vec_mergeh(raw8, z);
        const auto w32 = (traits::ppc_u32_t)vec_mergeh(w16, (traits::ppc_u16_t)z);
#else
        const auto w16 = (traits::ppc_u16_t)vec_mergeh(z, raw8);
        const auto w32 = (traits::ppc_u32_t)vec_mergeh((traits::ppc_u16_t)z, w16);
#endif
        const auto eq0 = (traits::ppc_u32_t)vec_cmpeq(w32, (traits::ppc_u32_t)z);
        return as<M>(vec_nor(eq0, eq0));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const u64 b0 = (N >= 1 && mem[0]) ? ~u64(0) : 0ull;
        const u64 b1 = (N >= 2 && mem[1]) ? ~u64(0) : 0ull;
        return as<M>(traits::ppc_u64_t{ static_cast<unsigned long long>(b0), static_cast<unsigned long long>(b1) });
#else
        return M{};
#endif
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

