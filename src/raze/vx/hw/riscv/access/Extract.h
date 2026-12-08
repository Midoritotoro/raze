#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ACCESS_EXTRACT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ACCESS_EXTRACT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Access.h>
#include <cstring>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V>
raze_nodiscard raze_always_inline T extract_(riscv_tag, V v, u8 i) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>) {
        const vfloat32m1_t shifted = __riscv_vslidedown_vx_f32m1(rvv_f32(v), i, vl);
        return __riscv_vfmv_f_s_f32m1_f32(shifted);
    }
    else if constexpr (std::is_same_v<T, f64>) {
        const vfloat64m1_t shifted = __riscv_vslidedown_vx_f64m1(rvv_f64(v), i, vl);
        return __riscv_vfmv_f_s_f64m1_f64(shifted);
    }
    else if constexpr (sizeof(T) == 1) {
        const vuint8m1_t shifted = __riscv_vslidedown_vx_u8m1(rvv_u8(v), i, vl);
        return static_cast<T>(__riscv_vmv_x_s_u8m1_u8(shifted));
    }
    else if constexpr (sizeof(T) == 2) {
        const vuint16m1_t shifted = __riscv_vslidedown_vx_u16m1(rvv_u16(v), i, vl);
        return static_cast<T>(__riscv_vmv_x_s_u16m1_u16(shifted));
    }
    else if constexpr (sizeof(T) == 4) {
        const vuint32m1_t shifted = __riscv_vslidedown_vx_u32m1(rvv_u32(v), i, vl);
        return math::bit_cast<T>(__riscv_vmv_x_s_u32m1_u32(shifted));
    }
    else {
        const vuint64m1_t shifted = __riscv_vslidedown_vx_u64m1(rvv_u64(v), i, vl);
        return math::bit_cast<T>(__riscv_vmv_x_s_u64m1_u64(shifted));
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, sizetype I>
raze_nodiscard raze_always_inline T extract_(riscv_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    if constexpr (I == 0) {
        if constexpr (std::is_same_v<T, f32>)      return __riscv_vfmv_f_s_f32m1_f32(rvv_f32(v));
        else if constexpr (std::is_same_v<T, f64>) return __riscv_vfmv_f_s_f64m1_f64(rvv_f64(v));
        else if constexpr (sizeof(T) == 1)         return static_cast<T>(__riscv_vmv_x_s_u8m1_u8(rvv_u8(v)));
        else if constexpr (sizeof(T) == 2)         return static_cast<T>(__riscv_vmv_x_s_u16m1_u16(rvv_u16(v)));
        else if constexpr (sizeof(T) == 4)         return math::bit_cast<T>(__riscv_vmv_x_s_u32m1_u32(rvv_u32(v)));
        else                                       return math::bit_cast<T>(__riscv_vmv_x_s_u64m1_u64(rvv_u64(v)));
    }
    return extract_<ISA, T>(riscv_tag{}, v, static_cast<u8>(I));
}

template <intrin_type Extract, arch::ISA ISA, rvv_intrin_type V, sizetype I>
raze_nodiscard raze_always_inline Extract extract_vector_(riscv_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    if constexpr (sizeof(V) == sizeof(Extract)) {
        return as<Extract>(v);
    }
    else {
        alignas(64) u8 buf[rvv_bytes_vl()];
        __riscv_vse8_v_u8m1(buf, rvv_u8(v), rvv_bytes_vl());
        Extract out{};
        std::memcpy(&out, buf + I * sizeof(Extract), sizeof(Extract));
        return out;
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
