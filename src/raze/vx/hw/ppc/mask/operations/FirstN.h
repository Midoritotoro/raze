#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_FIRSTN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_FIRSTN_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/ppc/compare/Less.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, ppc_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M first_n_(ppc_tag, u64 elements) noexcept {
    const u32 c = (elements > N) ? N : static_cast<u32>(elements);
    if constexpr (sizeof(T) == 1)      return as<M>(vec_cmplt(ppc_iota_u8(), vec_splats(static_cast<u8>(c))));
    else if constexpr (sizeof(T) == 2) return as<M>(vec_cmplt(ppc_iota_u16(), vec_splats(static_cast<u16>(c))));
    else if constexpr (sizeof(T) == 4) return as<M>(vec_cmplt(ppc_iota_u32(), vec_splats(c)));
    else {
#if RAZE_HAS_VSX_SUPPORT
        return as<M>(less_<ISA, u64>(ppc_tag{}, ppc_iota_u64(), vec_splats(static_cast<unsigned long long>(c))));
#else
        return M{};
#endif
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

