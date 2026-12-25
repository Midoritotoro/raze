#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_ROTATERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_ROTATERIGHT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V>
raze_nodiscard raze_always_inline V rotate_right_(riscv_tag, const V& x, i32 shift) noexcept 
    requires (rvv_native_simd<V>)
{
    using T = typename V::value_type;
    constexpr std::size_t vl = rvv_vl<T>();
    const std::size_t sh = (shift >= 0)
        ? (static_cast<std::size_t>(shift) % vl)
        : ((vl - (static_cast<std::size_t>(-static_cast<std::int64_t>(shift)) % vl)) % vl);

    if (sh == 0) return x;
    auto r = x;
    auto& s = ustorage(meta::get<0>(r));

    using Intrin = std::remove_cvref_t<decltype(s)>;
    const std::size_t down = vl - sh;

    if constexpr (sizeof(T) == 1) s = rvv_ret<Intrin>(__riscv_vslideup_vx_u8m1(__riscv_vslidedown_vx_u8m1(rvv_u8(s), down, vl), rvv_u8(s), sh, vl));
    else if constexpr (sizeof(T) == 2) s = rvv_ret<Intrin>(__riscv_vslideup_vx_u16m1(__riscv_vslidedown_vx_u16m1(rvv_u16(s), down, vl), rvv_u16(s), sh, vl));
    else if constexpr (sizeof(T) == 4) s = rvv_ret<Intrin>(__riscv_vslideup_vx_u32m1(__riscv_vslidedown_vx_u32m1(rvv_u32(s), down, vl), rvv_u32(s), sh, vl));
    else s = rvv_ret<Intrin>(__riscv_vslideup_vx_u64m1(__riscv_vslidedown_vx_u64m1(rvv_u64(s), down, vl), rvv_u64(s), sh, vl));
    
    return r;
}

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> rotate_right_(riscv_tag,
    const pattern_vector_t<Pattern>& x, Pattern p) noexcept
        requires (rvv_native_simd<pattern_vector_t<Pattern>>)
{
    using V = pattern_vector_t<Pattern>;
    constexpr sizetype shift = get_rotate_right_shift(p) % V::size();

    if constexpr (shift == 0) return x;
    else return rotate_right_(riscv_tag{}, x, static_cast<i32>(shift));
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V>
raze_nodiscard raze_always_inline V rotate_right_(riscv_tag, V x, i32 shift, std::size_t vl) noexcept {
    if (vl <= 1) return x;
    const std::size_t sh = (shift >= 0)
        ? (static_cast<std::size_t>(shift) % vl)
        : ((vl - (static_cast<std::size_t>(-static_cast<std::int64_t>(shift)) % vl)) % vl);
    if (sh == 0) return x;

    const std::size_t down = vl - sh;

    if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vslideup_vx_u8m1(__riscv_vslidedown_vx_u8m1(rvv_u8(x), down, vl), rvv_u8(x), sh, vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vslideup_vx_u16m1(__riscv_vslidedown_vx_u16m1(rvv_u16(x), down, vl), rvv_u16(x), sh, vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vslideup_vx_u32m1(__riscv_vslidedown_vx_u32m1(rvv_u32(x), down, vl), rvv_u32(x), sh, vl));
    else return rvv_ret<V>(__riscv_vslideup_vx_u64m1(__riscv_vslidedown_vx_u64m1(rvv_u64(x), down, vl), rvv_u64(x), sh, vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V>
raze_nodiscard raze_always_inline V rotate_right_(riscv_tag, V x, i32 shift) noexcept {
    return rotate_right_<ISA, T>(riscv_tag{}, x, shift, rvv_vlmax<T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V, sizetype Elements>
raze_nodiscard raze_always_inline V rotate_right_(riscv_tag, V x, std::integral_constant<sizetype, Elements>) noexcept {
    return rotate_right_<ISA, T>(riscv_tag{}, x, static_cast<i32>(Elements));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
