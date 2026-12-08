#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ACCESS_INSERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ACCESS_INSERT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Access.h>
#include <cstring>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_intrin_type V, arithmetic_type T>
raze_always_inline void insert_(riscv_tag, V& v, u8 i, T x) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (sizeof(T) == 1) {
        const vbool8_t mask = __riscv_vmseq_vx_u8m1_b8(__riscv_vid_v_u8m1(vl), i, vl);
        v = rvv_ret<V>(__riscv_vmerge_vxm_u8m1(rvv_u8(v), static_cast<u8>(x), mask, vl));
    }
    else if constexpr (sizeof(T) == 2) {
        const vbool16_t mask = __riscv_vmseq_vx_u16m1_b16(__riscv_vid_v_u16m1(vl), static_cast<u16>(i), vl);
        v = rvv_ret<V>(__riscv_vmerge_vxm_u16m1(rvv_u16(v), math::bit_cast<u16>(x), mask, vl));
    }
    else if constexpr (sizeof(T) == 4) {
        const vbool32_t mask = __riscv_vmseq_vx_u32m1_b32(__riscv_vid_v_u32m1(vl), static_cast<u32>(i), vl);
        if constexpr (std::is_same_v<T, f32>)
            v = rvv_ret<V>(__riscv_vfmerge_vfm_f32m1(rvv_f32(v), x, mask, vl));
        else
            v = rvv_ret<V>(__riscv_vmerge_vxm_u32m1(rvv_u32(v), math::bit_cast<u32>(x), mask, vl));
    }
    else {
        const vbool64_t mask = __riscv_vmseq_vx_u64m1_b64(__riscv_vid_v_u64m1(vl), static_cast<u64>(i), vl);
        if constexpr (std::is_same_v<T, f64>)
            v = rvv_ret<V>(__riscv_vfmerge_vfm_f64m1(rvv_f64(v), x, mask, vl));
        else
            v = rvv_ret<V>(__riscv_vmerge_vxm_u64m1(rvv_u64(v), math::bit_cast<u64>(x), mask, vl));
    }
}

template <arch::ISA ISA, rvv_intrin_type V, sizetype I, intrin_type Insert>
raze_always_inline void insert_vector_(riscv_tag, V& v, std::integral_constant<sizetype, I>, Insert ins) noexcept {
    if constexpr (sizeof(V) == sizeof(Insert)) {
        v = as<V>(ins);
    }
    else {
        constexpr u32 offset_bytes = static_cast<u32>(I * sizeof(Insert));
        alignas(64) u8 buf[rvv_bytes_vl()];
        __riscv_vse8_v_u8m1(buf, rvv_u8(v), rvv_bytes_vl());
        std::memcpy(buf + offset_bytes, &ins, sizeof(Insert));
        v = rvv_ret<V>(__riscv_vle8_v_u8m1(buf, rvv_bytes_vl()));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
