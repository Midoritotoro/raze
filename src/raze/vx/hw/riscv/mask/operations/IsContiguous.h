#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_ISCONTIGUOUS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_ISCONTIGUOUS_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/riscv/mask/operations/ToBitmask.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline bool is_contiguous_(riscv_tag, M mask, i32 n, i32 k, std::size_t vl) noexcept {
    if (k <= n) return true;

    if constexpr (vla_pred_type<M>) {
        (void)vl;
        return (n >= 0) && (static_cast<std::size_t>(k) <= mask.vl);
    }
    else {
        if constexpr (rvv_mask_type<M>) {
            if constexpr ((sizeof(M) / sizeof(T)) <= 64) {
                const u64 bits = rvv_to_bitmask_impl<T>(mask);
                const u32 len = static_cast<u32>(k - n);
                const u64 window = (len >= 64) ? ~u64(0) : ((u64(1) << len) - 1ull);
                return ((bits >> static_cast<u32>(n)) & window) == window;
            }
        }

        const auto px = rvv_to_pred<T>(mask, vl);

        if constexpr (sizeof(T) == 1) {
            const auto ids = __riscv_vid_v_u16m2(vl);
            const auto active = __riscv_vmand_mm_b8(px, __riscv_vmand_mm_b8(
                __riscv_vmsgeu_vx_u16m2_b8(ids, static_cast<std::uint16_t>(n), vl),
                __riscv_vmsltu_vx_u16m2_b8(ids, static_cast<std::uint16_t>(k), vl), vl), vl);
            return __riscv_vcpop_m_b8(active, vl) == static_cast<std::size_t>(k - n);
        }
        else if constexpr (sizeof(T) == 2) {
            const auto ids = __riscv_vid_v_u16m1(vl);
            const auto active = __riscv_vmand_mm_b16(px, __riscv_vmand_mm_b16(
                __riscv_vmsgeu_vx_u16m1_b16(ids, static_cast<std::uint16_t>(n), vl),
                __riscv_vmsltu_vx_u16m1_b16(ids, static_cast<std::uint16_t>(k), vl), vl), vl);
            return __riscv_vcpop_m_b16(active, vl) == static_cast<std::size_t>(k - n);
        }
        else if constexpr (sizeof(T) == 4) {
            const auto ids = __riscv_vid_v_u32m1(vl);
            const auto active = __riscv_vmand_mm_b32(px, __riscv_vmand_mm_b32(
                __riscv_vmsgeu_vx_u32m1_b32(ids, static_cast<std::uint32_t>(n), vl),
                __riscv_vmsltu_vx_u32m1_b32(ids, static_cast<std::uint32_t>(k), vl), vl), vl);
            return __riscv_vcpop_m_b32(active, vl) == static_cast<std::size_t>(k - n);
        }
        else {
            const auto ids = __riscv_vid_v_u64m1(vl);
            const auto active = __riscv_vmand_mm_b64(px, __riscv_vmand_mm_b64(
                __riscv_vmsgeu_vx_u64m1_b64(ids, static_cast<std::uint64_t>(n), vl),
                __riscv_vmsltu_vx_u64m1_b64(ids, static_cast<std::uint64_t>(k), vl), vl), vl);
            return __riscv_vcpop_m_b64(active, vl) == static_cast<std::size_t>(k - n);
        }
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline bool is_contiguous_(riscv_tag, M mask, i32 n, i32 k) noexcept {
    return is_contiguous_<ISA, N, T>(riscv_tag{}, mask, n, k, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
