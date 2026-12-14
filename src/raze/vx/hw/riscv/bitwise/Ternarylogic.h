#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_TERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_TERNARYLOGIC_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, u8 Op>
raze_nodiscard raze_always_inline V ternarylogic_(riscv_tag, V x, V y, V z, std::integral_constant<u8, Op> op, std::size_t vl) noexcept {
    auto eval = [&](auto ux, auto uy, auto uz, auto fn_or, auto fn_xor, auto fn_and, auto fn_andnot, auto fn_not, auto fn_zero) raze_always_inline_lambda {
        if constexpr (Op == 0xCA) return rvv_ret<V>(fn_or(fn_and(uy, ux), fn_andnot(ux, uz)));
        else if constexpr (Op == 0xAC) return rvv_ret<V>(fn_or(fn_and(uz, ux), fn_andnot(ux, uy)));
        else if constexpr (Op == 0xE4) return rvv_ret<V>(fn_or(fn_and(ux, uz), fn_andnot(uz, uy)));
        else if constexpr (Op == 0xD8) return rvv_ret<V>(fn_or(fn_and(uy, uz), fn_andnot(uz, ux)));
        else if constexpr (Op == 0xB8) return rvv_ret<V>(fn_or(fn_and(uz, uy), fn_andnot(uy, ux)));
        else if constexpr (Op == 0xE2) return rvv_ret<V>(fn_or(fn_and(ux, uy), fn_andnot(uy, uz)));
        else return rvv_ret<V>(ternarylogic_emulated_(ux, uy, uz, op, fn_or, fn_xor, fn_and, fn_andnot, fn_not, fn_zero));
    };

    if constexpr (sizeof(T) == 1) {
        return eval(rvv_u8(x), rvv_u8(y), rvv_u8(z),
            [&] (vuint8m1_t a, vuint8m1_t b) raze_always_inline_lambda { return __riscv_vor_vv_u8m1(a, b, vl); },
            [&] (vuint8m1_t a, vuint8m1_t b) raze_always_inline_lambda { return __riscv_vxor_vv_u8m1(a, b, vl); },
            [&] (vuint8m1_t a, vuint8m1_t b) raze_always_inline_lambda { return __riscv_vand_vv_u8m1(a, b, vl); },
            [&] (vuint8m1_t a, vuint8m1_t b) raze_always_inline_lambda { return __riscv_vand_vv_u8m1(__riscv_vnot_v_u8m1(a, vl), b, vl); },
            [&] (vuint8m1_t a) raze_always_inline_lambda { return __riscv_vnot_v_u8m1(a, vl); },
            [&] () raze_always_inline_lambda { return __riscv_vmv_v_x_u8m1(0, vl); });
    }
    else if constexpr (sizeof(T) == 2) {
        return eval(rvv_u16(x), rvv_u16(y), rvv_u16(z),
            [&] (vuint16m1_t a, vuint16m1_t b) raze_always_inline_lambda { return __riscv_vor_vv_u16m1(a, b, vl); },
            [&] (vuint16m1_t a, vuint16m1_t b) raze_always_inline_lambda { return __riscv_vxor_vv_u16m1(a, b, vl); },
            [&] (vuint16m1_t a, vuint16m1_t b) raze_always_inline_lambda { return __riscv_vand_vv_u16m1(a, b, vl); },
            [&] (vuint16m1_t a, vuint16m1_t b) raze_always_inline_lambda { return __riscv_vand_vv_u16m1(__riscv_vnot_v_u16m1(a, vl), b, vl); },
            [&] (vuint16m1_t a) raze_always_inline_lambda { return __riscv_vnot_v_u16m1(a, vl); },
            [&] () raze_always_inline_lambda { return __riscv_vmv_v_x_u16m1(0, vl); });
    }
    else if constexpr (sizeof(T) == 4) {
        return eval(rvv_u32(x), rvv_u32(y), rvv_u32(z),
            [&] (vuint32m1_t a, vuint32m1_t b) raze_always_inline_lambda { return __riscv_vor_vv_u32m1(a, b, vl); },
            [&] (vuint32m1_t a, vuint32m1_t b) raze_always_inline_lambda { return __riscv_vxor_vv_u32m1(a, b, vl); },
            [&] (vuint32m1_t a, vuint32m1_t b) raze_always_inline_lambda { return __riscv_vand_vv_u32m1(a, b, vl); },
            [&] (vuint32m1_t a, vuint32m1_t b) raze_always_inline_lambda { return __riscv_vand_vv_u32m1(__riscv_vnot_v_u32m1(a, vl), b, vl); },
            [&] (vuint32m1_t a) raze_always_inline_lambda { return __riscv_vnot_v_u32m1(a, vl); },
            [&] () raze_always_inline_lambda { return __riscv_vmv_v_x_u32m1(0, vl); });
    }
    else {
        return eval(rvv_u64(x), rvv_u64(y), rvv_u64(z),
            [&] (vuint64m1_t a, vuint64m1_t b) raze_always_inline_lambda { return __riscv_vor_vv_u64m1(a, b, vl); },
            [&] (vuint64m1_t a, vuint64m1_t b) raze_always_inline_lambda { return __riscv_vxor_vv_u64m1(a, b, vl); },
            [&] (vuint64m1_t a, vuint64m1_t b) raze_always_inline_lambda { return __riscv_vand_vv_u64m1(a, b, vl); },
            [&] (vuint64m1_t a, vuint64m1_t b) raze_always_inline_lambda { return __riscv_vand_vv_u64m1(__riscv_vnot_v_u64m1(a, vl), b, vl); },
            [&] (vuint64m1_t a) raze_always_inline_lambda { return __riscv_vnot_v_u64m1(a, vl); },
            [&] () raze_always_inline_lambda { return __riscv_vmv_v_x_u64m1(0, vl); });
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, u8 Op>
raze_nodiscard raze_always_inline V ternarylogic_(riscv_tag, V x, V y, V z, std::integral_constant<u8, Op> op) noexcept {
    return ternarylogic_<ISA, T>(riscv_tag{}, x, y, z, op, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, u8 Op, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(riscv_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_selectz_raw<T>(ternarylogic_<ISA, T>(riscv_tag{}, x, y, z, op, static_cast<std::size_t>(mask.vl)), mask, vl);
    else
        return rvv_selectz_raw<T>(ternarylogic_<ISA, T>(riscv_tag{}, x, y, z, op, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, u8 Op, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(riscv_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return ternarylogic_<ISA, T>(riscv_tag{}, x, y, z, op, static_cast<std::size_t>(mask.vl));
    else
        return ternarylogic_<ISA, T>(riscv_tag{}, x, y, z, op, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, u8 Op, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(riscv_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(ternarylogic_<ISA, T>(riscv_tag{}, x, y, z, op, static_cast<std::size_t>(mask.vl)), src, mask, vl);
    else
        return rvv_select_raw<T>(ternarylogic_<ISA, T>(riscv_tag{}, x, y, z, op, vl), src, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, u8 Op, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(riscv_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask, V src) noexcept {
    return ternarylogic_<ISA, T>(riscv_tag{}, x, y, z, op, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
