#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SLIDELEFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SLIDELEFT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V>
raze_nodiscard raze_always_inline V slide_left_(riscv_tag, const V& x, i32 shift) noexcept 
    requires (rvv_native_simd<V>)
{
    using T = typename V::value_type;
    constexpr std::size_t vl = rvv_vl<T>();

    if (shift <= 0) return x;
    auto r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;

    if (static_cast<std::size_t>(shift) >= vl) {
        s = rvv_ret<Intrin>(rvv_zero_u8());
        return r;
    }

    const std::size_t sh = static_cast<std::size_t>(shift);
    const std::size_t valid = vl - sh;
    if constexpr (sizeof(T) == 1) s = rvv_ret<Intrin>(__riscv_vslidedown_vx_u8m1_tu(__riscv_vmv_v_x_u8m1(0, vl), rvv_u8(s), sh, valid));
    else if constexpr (sizeof(T) == 2) s = rvv_ret<Intrin>(__riscv_vslidedown_vx_u16m1_tu(__riscv_vmv_v_x_u16m1(0, vl), rvv_u16(s), sh, valid));
    else if constexpr (sizeof(T) == 4) s = rvv_ret<Intrin>(__riscv_vslidedown_vx_u32m1_tu(__riscv_vmv_v_x_u32m1(0, vl), rvv_u32(s), sh, valid));
    else s = rvv_ret<Intrin>(__riscv_vslidedown_vx_u64m1_tu(__riscv_vmv_v_x_u64m1(0, vl), rvv_u64(s), sh, valid));

    return r;
}

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> slide_left_(riscv_tag,
    const pattern_vector_t<Pattern>& x, Pattern p) noexcept
        requires (rvv_native_simd<pattern_vector_t<Pattern>>)
{
    using V = pattern_vector_t<Pattern>;
    constexpr sizetype raw_shift = get_slide_left_shift(p);
    constexpr sizetype shift = (raw_shift == shuffle_zero) ? V::size() : raw_shift;

    return slide_left_(riscv_tag{}, x, static_cast<i32>(shift));
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V>
raze_nodiscard raze_always_inline V slide_left_(riscv_tag, V x, i32 shift, std::size_t vl) noexcept {
    if (shift <= 0) return x;
    const std::size_t sh = static_cast<std::size_t>(shift);
    if (sh >= vl) return rvv_ret<V>(rvv_zero_u8(vl * sizeof(T)));

    const std::size_t valid = vl - sh;
    if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vslidedown_vx_u8m1_tu(__riscv_vmv_v_x_u8m1(0, vl), rvv_u8(x), sh, valid));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vslidedown_vx_u16m1_tu(__riscv_vmv_v_x_u16m1(0, vl), rvv_u16(x), sh, valid));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vslidedown_vx_u32m1_tu(__riscv_vmv_v_x_u32m1(0, vl), rvv_u32(x), sh, valid));
    else return rvv_ret<V>(__riscv_vslidedown_vx_u64m1_tu(__riscv_vmv_v_x_u64m1(0, vl), rvv_u64(x), sh, valid));
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V>
raze_nodiscard raze_always_inline V slide_left_(riscv_tag, V x, i32 shift) noexcept {
    return slide_left_<ISA, T>(riscv_tag{}, x, shift, rvv_vlmax<T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V, sizetype Elements>
raze_nodiscard raze_always_inline V slide_left_(riscv_tag, V x, std::integral_constant<sizetype, Elements>) noexcept {
    return slide_left_<ISA, T>(riscv_tag{}, x, static_cast<i32>(Elements));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
