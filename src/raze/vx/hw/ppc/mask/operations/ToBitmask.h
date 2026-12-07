#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_TOBITMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_TOBITMASK_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline auto ppc_to_bitmask_impl(M m) noexcept {
    constexpr sizetype N = 16 / sizeof(T);
    using MaskType = mmask_for_elements_t<N>;

#if RAZE_HAS_VSX_SUPPORT
    if constexpr (has_vsx_p10<ISA>) {
        if constexpr (sizeof(T) == 1)      return static_cast<MaskType>(ppc_extractm_u8(m));
        else if constexpr (sizeof(T) == 2) return static_cast<MaskType>(ppc_extractm_u16(m));
        else if constexpr (sizeof(T) == 4) return static_cast<MaskType>(ppc_extractm_u32(m));
        else                               return static_cast<MaskType>(ppc_extractm_u64(m));
    }
    else if constexpr (has_vsx_p8<ISA>) {
        return static_cast<MaskType>(ppc_vbpermq_mask<T>(m));
    }
    else
#endif
    {
        if constexpr (sizeof(T) == 1) {
            const traits::ppc_u8_t weights = {
                0x01,0x02,0x04,0x08, 0x10,0x20,0x40,0x80,
                0x01,0x02,0x04,0x08, 0x10,0x20,0x40,0x80
            };
            const auto t = vec_and(ppc_u8(m), weights);
            const auto s4 = vec_sums((traits::ppc_s32_t)vec_sum4s(t, as<traits::ppc_u32_t>(ppc_zero_u8())), vec_splat_s32(0));
            (void)s4;
            u32 lo = static_cast<u32>(t[0]) + t[1] + t[2] + t[3] + t[4] + t[5] + t[6] + t[7];
            u32 hi = static_cast<u32>(t[8]) + t[9] + t[10] + t[11] + t[12] + t[13] + t[14] + t[15];
            return static_cast<MaskType>((hi << 8) | lo);
        }
        else if constexpr (sizeof(T) == 2) {
            const auto u = ppc_u16(m);
            u32 bits = 0;
            for (u32 i = 0; i < 8; ++i)
                bits |= (static_cast<u32>(u[i] != 0) << i);
            return static_cast<MaskType>(bits);
        }
        else if constexpr (sizeof(T) == 4) {
            const auto u = ppc_u32(m);
            u32 bits = 0;
            for (u32 i = 0; i < 4; ++i)
                bits |= (static_cast<u32>(u[i] != 0) << i);
            return static_cast<MaskType>(bits);
        }
        else {
#if RAZE_HAS_VSX_SUPPORT
            const auto u = ppc_u64(m);
            return static_cast<MaskType>((static_cast<u32>(u[0] != 0)) | (static_cast<u32>(u[1] != 0) << 1));
#else
            return MaskType{};
#endif
        }
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline auto to_bitmask_(ppc_tag, M x) noexcept {
    return ppc_to_bitmask_impl<ISA, T>(x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

