#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDLASTNOTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDLASTNOTSET_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskOr.h>
#include <src/raze/vx/hw/riscv/mask/operations/FindLastSet.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_last_not_set_(riscv_tag, M x, std::size_t vl) noexcept {
    if constexpr (rvv_mask_type<M>) {
        if constexpr ((sizeof(M) / sizeof(T)) <= 64) {
            return math::clz_not_n_bits<ISA, N, Unsafe>(rvv_to_bitmask_impl<T>(x));
        }
    }

    return find_last_set_<ISA, N, T, Unsafe>(riscv_tag{}, mask_not_<ISA, N, T>(riscv_tag{}, x, vl), vl);
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_last_not_set_(riscv_tag, M x) noexcept {
    return find_last_not_set_<ISA, N, T, Unsafe>(riscv_tag{}, x, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_last_not_set_(riscv_tag, M x, ControlMask mask, std::size_t vl) noexcept {
    if constexpr (rvv_mask_type<M>) {
        return find_last_not_set_<ISA, N, T, Unsafe>(riscv_tag{}, mask_or_<ISA, T>(riscv_tag{}, x,
            mask_not_<ISA, N, T>(riscv_tag{}, as<M>(mask), vl), vl), vl);
    }
    else {
        return find_last_not_set_<ISA, N, T, Unsafe>(riscv_tag{}, mask_or_<ISA, T>(riscv_tag{}, x,
            mask_not_<ISA, N, T>(riscv_tag{}, mask, vl), vl), vl);
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_last_not_set_(riscv_tag, M x, ControlMask mask) noexcept {
    return find_last_not_set_<ISA, N, T, Unsafe>(riscv_tag{}, x, mask, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
