#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_ALLOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_ALLOF_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline bool all_of_(ppc_tag, M x) noexcept {
    constexpr sizetype total = sizeof(M) / sizeof(T);
    if constexpr (N == 0) {
        return true;
    }
    else if constexpr (N == 1) {
        if constexpr (sizeof(T) == 1)      return vec_extract(ppc_u8(x), 0) != 0;
        else if constexpr (sizeof(T) == 2) return vec_extract(ppc_u16(x), 0) != 0;
        else if constexpr (sizeof(T) == 4) return vec_extract(ppc_u32(x), 0) != 0;
        else {
#if RAZE_HAS_VSX_SUPPORT
            return vec_extract(ppc_u64(x), 0) != 0;
#else
            return false;
#endif
        }
    }
    else if constexpr (N < total) {
        const auto pad = (traits::ppc_u8_t)vec_cmpge(ppc_iota_u8(), vec_splats(static_cast<u8>(N * sizeof(T))));
        const auto padded = vec_or(ppc_u8(x), pad);
        return vec_all_ne(padded, ppc_zero_u8());
    }
    else {
        return vec_all_ne(ppc_u8(x), ppc_zero_u8());
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, ppc_mask_type M, ppc_mask_type ControlMask>
raze_nodiscard raze_always_inline bool all_of_(ppc_tag, M x, ControlMask mask) noexcept {
    return all_of_<ISA, N, T>(ppc_tag{}, as<M>(ppc_orc<ISA>(x, mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

