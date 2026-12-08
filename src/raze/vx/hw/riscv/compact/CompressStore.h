#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPACT_COMPRESSSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPACT_COMPRESSSTORE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstdint>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, bool Unsafe, rvv_intrin_type V, rvv_mask_type M, class Policy = unaligned_policy>
raze_always_inline void* compress_store_(riscv_tag, void* dst, V x, M mask, Policy = Policy{}) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (sizeof(T) == 1) {
        const vbool8_t keep = __riscv_vmnot_m_b8(rvv_to_pred<T>(mask), vl);
        const std::size_t count = __riscv_vcpop_m_b8(keep, vl);
        const vuint8m1_t packed = __riscv_vcompress_vm_u8m1(rvv_u8(x), keep, vl);
        __riscv_vse8_v_u8m1(static_cast<std::uint8_t*>(dst), packed, Unsafe ? vl : count);
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * sizeof(T)));
    }
    else if constexpr (sizeof(T) == 2) {
        const vbool16_t keep = __riscv_vmnot_m_b16(rvv_to_pred<T>(mask), vl);
        const std::size_t count = __riscv_vcpop_m_b16(keep, vl);
        const vuint16m1_t packed = __riscv_vcompress_vm_u16m1(rvv_u16(x), keep, vl);
        __riscv_vse16_v_u16m1(static_cast<std::uint16_t*>(dst), packed, Unsafe ? vl : count);
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * sizeof(T)));
    }
    else if constexpr (sizeof(T) == 4) {
        const vbool32_t keep = __riscv_vmnot_m_b32(rvv_to_pred<T>(mask), vl);
        const std::size_t count = __riscv_vcpop_m_b32(keep, vl);
        const vuint32m1_t packed = __riscv_vcompress_vm_u32m1(rvv_u32(x), keep, vl);
        __riscv_vse32_v_u32m1(static_cast<std::uint32_t*>(dst), packed, Unsafe ? vl : count);
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * sizeof(T)));
    }
    else {
        const vbool64_t keep = __riscv_vmnot_m_b64(rvv_to_pred<T>(mask), vl);
        const std::size_t count = __riscv_vcpop_m_b64(keep, vl);
        const vuint64m1_t packed = __riscv_vcompress_vm_u64m1(rvv_u64(x), keep, vl);
        __riscv_vse64_v_u64m1(static_cast<std::uint64_t*>(dst), packed, Unsafe ? vl : count);
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * sizeof(T)));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
