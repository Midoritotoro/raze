#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_TERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_TERNARYLOGIC_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, u8 Op>
raze_nodiscard raze_always_inline V ternarylogic_(riscv_tag, V x, V y, V z, std::integral_constant<u8, Op> op) noexcept {
    constexpr std::size_t vl = rvv_bytes_vl();
    const vuint8m1_t ux = rvv_u8(x);
    const vuint8m1_t uy = rvv_u8(y);
    const vuint8m1_t uz = rvv_u8(z);
    auto bit_sel = [&](vuint8m1_t sel, vuint8m1_t a, vuint8m1_t b) raze_always_inline_lambda {
        return __riscv_vor_vv_u8m1(__riscv_vand_vv_u8m1(a, sel, vl),
                                   __riscv_vand_vv_u8m1(b, __riscv_vnot_v_u8m1(sel, vl), vl), vl);
    };

    if constexpr (Op == 0xCA)      return rvv_ret<V>(bit_sel(ux, uy, uz));
    else if constexpr (Op == 0xAC) return rvv_ret<V>(bit_sel(ux, uz, uy));
    else if constexpr (Op == 0xE4) return rvv_ret<V>(bit_sel(uz, ux, uy));
    else if constexpr (Op == 0xD8) return rvv_ret<V>(bit_sel(uz, uy, ux));
    else if constexpr (Op == 0xB8) return rvv_ret<V>(bit_sel(uy, uz, ux));
    else if constexpr (Op == 0xE2) return rvv_ret<V>(bit_sel(uy, ux, uz));
    else {
        return rvv_ret<V>(ternarylogic_emulated_(ux, uy, uz, op,
            [&] (vuint8m1_t a, vuint8m1_t b) raze_always_inline_lambda { return __riscv_vor_vv_u8m1(a, b, vl); },
            [&] (vuint8m1_t a, vuint8m1_t b) raze_always_inline_lambda { return __riscv_vxor_vv_u8m1(a, b, vl); },
            [&] (vuint8m1_t a, vuint8m1_t b) raze_always_inline_lambda { return __riscv_vand_vv_u8m1(a, b, vl); },
            [&] (vuint8m1_t a, vuint8m1_t b) raze_always_inline_lambda { return __riscv_vand_vv_u8m1(__riscv_vnot_v_u8m1(a, vl), b, vl); },
            [&] (vuint8m1_t a)              raze_always_inline_lambda { return __riscv_vnot_v_u8m1(a, vl); },
            []  ()                           raze_always_inline_lambda { return rvv_zero_u8(); }));
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, u8 Op, rvv_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(riscv_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask) noexcept {
    return rvv_selectz_raw(ternarylogic_<ISA, T>(riscv_tag{}, x, y, z, op), mask);
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, u8 Op, rvv_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(riscv_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask, V src) noexcept {
    return rvv_select_raw<T>(ternarylogic_<ISA, T>(riscv_tag{}, x, y, z, op), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
