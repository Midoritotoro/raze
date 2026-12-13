#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SLIDERIGHTMERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SLIDERIGHTMERGE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V>
raze_nodiscard raze_always_inline V slide_right_merge_(riscv_tag, const V& x, const V& y, i32 sh) noexcept 
    requires (rvv_native_simd<V>)
{
    using T = typename V::value_type;
    constexpr std::size_t vl = rvv_vl<T>();

    if (sh <= 0) return x;
    if (static_cast<std::size_t>(sh) >= vl) return y;

    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;

    const std::size_t s_sh = static_cast<std::size_t>(sh);
    const std::size_t tail = vl - s_sh;

    if constexpr (sizeof(T) == 1) s = rvv_ret<Intrin>(__riscv_vslideup_vx_u8m1(__riscv_vslidedown_vx_u8m1(rvv_u8(ustorage(meta::get<0>(y))), tail, vl), rvv_u8(s), s_sh, vl));
    else if constexpr (sizeof(T) == 2) s = rvv_ret<Intrin>(__riscv_vslideup_vx_u16m1(__riscv_vslidedown_vx_u16m1(rvv_u16(ustorage(meta::get<0>(y))), tail, vl), rvv_u16(s), s_sh, vl));
    else if constexpr (sizeof(T) == 4) s = rvv_ret<Intrin>(__riscv_vslideup_vx_u32m1(__riscv_vslidedown_vx_u32m1(rvv_u32(ustorage(meta::get<0>(y))), tail, vl), rvv_u32(s), s_sh, vl));
    else s = rvv_ret<Intrin>(__riscv_vslideup_vx_u64m1(__riscv_vslidedown_vx_u64m1(rvv_u64(ustorage(meta::get<0>(y))), tail, vl), rvv_u64(s), s_sh, vl));
    
    return r;
}

template <simd_type V, sizetype Slide>
raze_nodiscard raze_always_inline V slide_right_merge_(riscv_tag, const V& x, const V& y, 
    std::integral_constant<sizetype, Slide>) noexcept requires (rvv_native_simd<V>)
{
    if constexpr (Slide == 0) return x;
    else if constexpr (Slide >= V::size()) return y;
    else return slide_right_merge_(riscv_tag{}, x, y, static_cast<i32>(Slide));
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V>
raze_nodiscard raze_always_inline V slide_right_merge_(riscv_tag, V x, V y, i32 sh, std::size_t vl) noexcept {
    if (sh <= 0) return x;
    const std::size_t s_sh = static_cast<std::size_t>(sh);
    if (s_sh >= vl) return y;

    const std::size_t tail = vl - s_sh;

    if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vslideup_vx_u8m1(__riscv_vslidedown_vx_u8m1(rvv_u8(y), tail, vl), rvv_u8(x), s_sh, vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vslideup_vx_u16m1(__riscv_vslidedown_vx_u16m1(rvv_u16(y), tail, vl), rvv_u16(x), s_sh, vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vslideup_vx_u32m1(__riscv_vslidedown_vx_u32m1(rvv_u32(y), tail, vl), rvv_u32(x), s_sh, vl));
    else return rvv_ret<V>(__riscv_vslideup_vx_u64m1(__riscv_vslidedown_vx_u64m1(rvv_u64(y), tail, vl), rvv_u64(x), s_sh, vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V>
raze_nodiscard raze_always_inline V slide_right_merge_(riscv_tag, V x, V y, i32 sh) noexcept {
    return slide_right_merge_<ISA, T>(riscv_tag{}, x, y, sh, rvv_vlmax<T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V, sizetype Slide>
raze_nodiscard raze_always_inline V slide_right_merge_(riscv_tag, V x, V y, std::integral_constant<sizetype, Slide>) noexcept {
    return slide_right_merge_<ISA, T>(riscv_tag{}, x, y, static_cast<i32>(Slide));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
