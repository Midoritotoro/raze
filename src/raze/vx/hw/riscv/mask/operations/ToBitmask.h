#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_TOBITMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_TOBITMASK_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <cstring>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arithmetic_type T, rvv_mask_type M>
    requires ((sizeof(M) / sizeof(T)) <= 64)
raze_nodiscard raze_always_inline auto rvv_to_bitmask_impl(M m) noexcept {
    constexpr sizetype N = sizeof(M) / sizeof(T);
    constexpr std::size_t vl = rvv_vl<T>();
    using MaskType = mmask_for_elements_t<N>;

    alignas(8) u8 buf[8]{};
    if constexpr (sizeof(T) == 1)      __riscv_vsm_v_b8(buf, rvv_to_pred<T>(m), vl);
    else if constexpr (sizeof(T) == 2) __riscv_vsm_v_b16(buf, rvv_to_pred<T>(m), vl);
    else if constexpr (sizeof(T) == 4) __riscv_vsm_v_b32(buf, rvv_to_pred<T>(m), vl);
    else                               __riscv_vsm_v_b64(buf, rvv_to_pred<T>(m), vl);

    u64 bits = 0;
    std::memcpy(&bits, buf, sizeof(bits));
    if constexpr (N < 64)
        bits &= ((u64(1) << N) - 1ull);
    return static_cast<MaskType>(bits);
}

template <arch::ISA ISA, arithmetic_type T, rvv_mask_type M>
    requires ((sizeof(M) / sizeof(T)) <= 64)
raze_nodiscard raze_always_inline auto to_bitmask_(riscv_tag, M x) noexcept {
    return rvv_to_bitmask_impl<T>(x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
