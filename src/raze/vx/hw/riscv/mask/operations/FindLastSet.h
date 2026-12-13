#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDLASTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDLASTSET_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/riscv/mask/operations/ToBitmask.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskAnd.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_last_set_(riscv_tag, M x, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        return static_cast<i32>(vl - static_cast<std::size_t>(x.vl));
    }
    else {
        if constexpr (rvv_mask_type<M>) {
            if constexpr ((sizeof(M) / sizeof(T)) <= 64) {
                return math::clz_n_bits<ISA, N, Unsafe>(rvv_to_bitmask_impl<T>(x));
            }
        }

        const auto px = rvv_to_pred<T>(x, vl);

        if constexpr (sizeof(T) == 1) {
            if (__riscv_vfirst_m_b8(px, vl) < 0) return static_cast<i32>(vl);
            const auto active_ids = __riscv_vmerge_vvm_u16m2(__riscv_vmv_v_x_u16m2(0, vl), __riscv_vid_v_u16m2(vl), px, vl);
            const std::uint16_t max_id = __riscv_vmv_x_s_u16m1_u16(__riscv_vredmaxu_vs_u16m2_u16m1(active_ids, __riscv_vmv_s_x_u16m1(0, 1), vl));
            return static_cast<i32>((vl - 1u) - max_id);
        }
        else if constexpr (sizeof(T) == 2) {
            if (__riscv_vfirst_m_b16(px, vl) < 0) return static_cast<i32>(vl);
            const auto active_ids = __riscv_vmerge_vvm_u16m1(__riscv_vmv_v_x_u16m1(0, vl), __riscv_vid_v_u16m1(vl), px, vl);
            const std::uint16_t max_id = __riscv_vmv_x_s_u16m1_u16(__riscv_vredmaxu_vs_u16m1_u16m1(active_ids, __riscv_vmv_s_x_u16m1(0, 1), vl));
            return static_cast<i32>((vl - 1u) - max_id);
        }
        else if constexpr (sizeof(T) == 4) {
            if (__riscv_vfirst_m_b32(px, vl) < 0) return static_cast<i32>(vl);
            const auto active_ids = __riscv_vmerge_vvm_u32m1(__riscv_vmv_v_x_u32m1(0, vl), __riscv_vid_v_u32m1(vl), px, vl);
            const std::uint32_t max_id = __riscv_vmv_x_s_u32m1_u32(__riscv_vredmaxu_vs_u32m1_u32m1(active_ids, __riscv_vmv_s_x_u32m1(0u, 1), vl));
            return static_cast<i32>((vl - 1u) - max_id);
        }
        else {
            if (__riscv_vfirst_m_b64(px, vl) < 0) return static_cast<i32>(vl);
            const auto active_ids = __riscv_vmerge_vvm_u64m1(__riscv_vmv_v_x_u64m1(0, vl), __riscv_vid_v_u64m1(vl), px, vl);
            const std::uint64_t max_id = __riscv_vmv_x_s_u64m1_u64(__riscv_vredmaxu_vs_u64m1_u64m1(active_ids, __riscv_vmv_s_x_u64m1(0ull, 1), vl));
            return static_cast<i32>((vl - 1u) - max_id);
        }
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_last_set_(riscv_tag, M x) noexcept {
    return find_last_set_<ISA, N, T, Unsafe>(riscv_tag{}, x, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_last_set_(riscv_tag, M x, ControlMask mask, std::size_t vl) noexcept {
    if constexpr (rvv_mask_type<M>) {
        return find_last_set_<ISA, N, T, Unsafe>(riscv_tag{}, mask_and_<ISA, T>(riscv_tag{}, x, as<M>(mask), vl), vl);
    }
    else {
        return find_last_set_<ISA, N, T, Unsafe>(riscv_tag{}, mask_and_<ISA, T>(riscv_tag{}, x, mask, vl), vl);
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_last_set_(riscv_tag, M x, ControlMask mask) noexcept {
    return find_last_set_<ISA, N, T, Unsafe>(riscv_tag{}, x, mask, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
