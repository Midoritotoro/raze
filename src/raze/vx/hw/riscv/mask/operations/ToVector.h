#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_TOVECTOR_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_TOVECTOR_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <cstring>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_intrin_type V, arithmetic_type T, rvv_mask_type M>
raze_nodiscard raze_always_inline V to_vector_(riscv_tag, M mask) noexcept {
    return as<V>(mask);
}

template <arch::ISA ISA, rvv_intrin_type V, arithmetic_type T, std::unsigned_integral M>
raze_nodiscard raze_always_inline V to_vector_(riscv_tag, M mask) noexcept
    requires ((sizeof(V) / sizeof(T)) <= 64)
{
    constexpr std::size_t vl = rvv_vl<T>();
    alignas(8) u8 buf[8]{};

    const u64 bits = static_cast<u64>(mask);
    std::memcpy(buf, &bits, sizeof(bits));

    if constexpr (sizeof(T) == 1) return rvv_from_pred<V, T>(__riscv_vlm_v_b8(buf, vl));
    else if constexpr (sizeof(T) == 2) return rvv_from_pred<V, T>(__riscv_vlm_v_b16(buf, vl));
    else if constexpr (sizeof(T) == 4) return rvv_from_pred<V, T>(__riscv_vlm_v_b32(buf, vl));
    else return rvv_from_pred<V, T>(__riscv_vlm_v_b64(buf, vl));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
