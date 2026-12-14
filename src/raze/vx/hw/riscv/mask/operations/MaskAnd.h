#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKAND_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKAND_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M1, rvv_any_mask_type M2>
raze_nodiscard raze_always_inline auto mask_and_(riscv_tag, M1 x, M2 y, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M1> && vla_pred_type<M2>) {
        return M1{ (x.vl < y.vl) ? x.vl : y.vl };
    }
    else if constexpr (rvv_bool_type<M1> || rvv_bool_type<M2> || vla_pred_type<M1> || vla_pred_type<M2>) {
        if constexpr (vla_pred_type<M1> && (rvv_bool_type<M2> || rvv_mask_type<M2>)) {
            if (static_cast<std::size_t>(x.vl) >= vl)
                return rvv_to_pred<T>(y, vl);
        }
        else if constexpr (vla_pred_type<M2> && (rvv_bool_type<M1> || rvv_mask_type<M1>)) {
            if (static_cast<std::size_t>(y.vl) >= vl)
                return rvv_to_pred<T>(x, vl);
        }

        const auto px = rvv_to_pred<T>(x, vl);
        const auto py = rvv_to_pred<T>(y, vl);

        if constexpr (sizeof(T) == 1)      return __riscv_vmand_mm_b8(px, py, vl);
        else if constexpr (sizeof(T) == 2) return __riscv_vmand_mm_b16(px, py, vl);
        else if constexpr (sizeof(T) == 4) return __riscv_vmand_mm_b32(px, py, vl);
        else                               return __riscv_vmand_mm_b64(px, py, vl);
    }
    else {
        return rvv_ret<M1>(__riscv_vand_vv_u8m1(rvv_u8(x), rvv_u8(y), vl * sizeof(T)));
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M1, rvv_any_mask_type M2>
raze_nodiscard raze_always_inline auto mask_and_(riscv_tag, M1 x, M2 y) noexcept {
    if constexpr (vla_pred_type<M1> && vla_pred_type<M2>)
        return M1{ (x.vl < y.vl) ? x.vl : y.vl };
    else
        return mask_and_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<M1, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M1, rvv_any_mask_type M2, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_and_(riscv_tag, M1 x, M2 y, ControlMask mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<ControlMask>)
        return mask_and_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(mask_and_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M1, rvv_any_mask_type M2, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_and_(riscv_tag, M1 x, M2 y, ControlMask mask) noexcept {
    if constexpr (vla_pred_type<ControlMask>)
        return mask_and_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return mask_and_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<M1, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M1, rvv_any_mask_type M2, rvv_any_mask_type ControlMask, rvv_any_mask_type S>
raze_nodiscard raze_always_inline auto mask_and_(riscv_tag, M1 x, M2 y, ControlMask mask, S src, std::size_t vl) noexcept {
    const auto res = mask_and_<ISA, T>(riscv_tag{}, x, y, vl);

    if constexpr (rvv_bool_type<decltype(res)> || vla_pred_type<decltype(res)> || rvv_bool_type<S> || vla_pred_type<S>) {
        const auto pr = rvv_to_pred<T>(res, vl);
        const auto ps = rvv_to_pred<T>(src, vl);
        const auto pm = rvv_to_pred<T>(mask, vl);

        if constexpr (sizeof(T) == 1)      return __riscv_vmor_mm_b8(__riscv_vmand_mm_b8(pr, pm, vl), __riscv_vmandn_mm_b8(ps, pm, vl), vl);
        else if constexpr (sizeof(T) == 2) return __riscv_vmor_mm_b16(__riscv_vmand_mm_b16(pr, pm, vl), __riscv_vmandn_mm_b16(ps, pm, vl), vl);
        else if constexpr (sizeof(T) == 4) return __riscv_vmor_mm_b32(__riscv_vmand_mm_b32(pr, pm, vl), __riscv_vmandn_mm_b32(ps, pm, vl), vl);
        else                               return __riscv_vmor_mm_b64(__riscv_vmand_mm_b64(pr, pm, vl), __riscv_vmandn_mm_b64(ps, pm, vl), vl);
    }
    else {
        return rvv_select_raw<T>(res, src, mask, vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M1, rvv_any_mask_type M2, rvv_any_mask_type ControlMask, rvv_any_mask_type S>
raze_nodiscard raze_always_inline auto mask_and_(riscv_tag, M1 x, M2 y, ControlMask mask, S src) noexcept {
    return mask_and_<ISA, T>(riscv_tag{}, x, y, mask, src, rvv_vl_for<M1, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
