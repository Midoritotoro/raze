#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDLASTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDLASTSET_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/riscv/mask/operations/ToBitmask.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskAnd.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_mask_type M>
raze_nodiscard raze_always_inline i32 find_last_set_(riscv_tag, M x) noexcept {
    if constexpr ((sizeof(M) / sizeof(T)) <= 64) {
        return math::clz_n_bits<ISA, N, Unsafe>(rvv_to_bitmask_impl<T>(x));
    }
    else {
        constexpr std::size_t vl = static_cast<std::size_t>(N);
        const vbool8_t px = rvv_to_pred<T>(x);
        if (__riscv_vfirst_m_b8(px, vl) < 0)
            return static_cast<i32>(N);
        const vuint8m1_t ids = __riscv_vid_v_u8m1(vl);
        const vuint8m1_t masked = __riscv_vmerge_vxm_u8m1(__riscv_vmv_v_x_u8m1(0, vl), 0, __riscv_vmnot_m_b8(px, vl), vl);
        const vuint8m1_t active_ids = __riscv_vmerge_vvm_u8m1(masked, ids, px, vl);
        const u8 max_id = __riscv_vmv_x_s_u8m1_u8(__riscv_vredmaxu_vs_u8m1_u8m1(active_ids, __riscv_vmv_s_x_u8m1(0, 1), vl));
        return static_cast<i32>((N - 1u) - max_id);
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_mask_type M, rvv_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_last_set_(riscv_tag, M x, ControlMask mask) noexcept {
    return find_last_set_<ISA, N, T, Unsafe>(riscv_tag{}, mask_and_<ISA, T>(riscv_tag{}, x, as<M>(mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
