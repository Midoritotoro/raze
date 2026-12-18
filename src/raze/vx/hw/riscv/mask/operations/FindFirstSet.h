#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDFIRSTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDFIRSTSET_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_first_set_(riscv_tag, M x, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        return (x.vl > 0 && vl > 0) ? 0 : static_cast<i32>(vl);
    }
    else {
        const long idx = __riscv_vfirst(rvv_to_pred<T>(x, vl), vl);
        return (idx < 0) ? static_cast<i32>(vl) : static_cast<i32>(idx);
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_first_set_(riscv_tag, M x) noexcept {
    return find_first_set_<ISA, N, T, Unsafe>(riscv_tag{}, x, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_first_set_(riscv_tag, M x, ControlMask mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M> && vla_pred_type<ControlMask>) {
        if constexpr (Unsafe) {
            (void)vl;
            return 0;
        }
        else {
            return (x.vl > 0 && mask.vl > 0 && vl > 0) ? 0 : static_cast<i32>(vl);
        }
    }
    else if constexpr (vla_pred_type<ControlMask>) {
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);
        if constexpr (Unsafe) {
            (void)vl;
            return static_cast<i32>(__riscv_vfirst(rvv_to_pred<T>(x, mvl), mvl));
        }
        else {
            const i32 res = find_first_set_<ISA, N, T, Unsafe>(riscv_tag{}, x, mvl);
            return (res >= static_cast<i32>(mvl)) ? static_cast<i32>(vl) : res;
        }
    }
    else {
        const long idx = __riscv_vfirst(__riscv_vmand(rvv_to_pred<T>(x, vl), rvv_to_pred<T>(mask, vl), vl), vl);
        return (idx < 0) ? static_cast<i32>(vl) : static_cast<i32>(idx);
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_first_set_(riscv_tag, M x, ControlMask mask) noexcept {
    if constexpr (Unsafe && vla_pred_type<ControlMask>)
        return find_first_set_<ISA, N, T, Unsafe>(riscv_tag{}, x, mask, static_cast<std::size_t>(mask.vl));
    else
        return find_first_set_<ISA, N, T, Unsafe>(riscv_tag{}, x, mask, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
