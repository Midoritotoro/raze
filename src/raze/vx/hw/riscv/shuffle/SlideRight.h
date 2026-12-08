#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SLIDERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SLIDERIGHT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V>
    requires (rvv_native_simd<V>)
raze_nodiscard raze_always_inline V slide_right_(riscv_tag, const V& x, i32 shift) noexcept {
    using T = typename V::value_type;
    constexpr std::size_t vl = rvv_vl<T>();
    if (shift <= 0)
        return x;
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;
    if (static_cast<std::size_t>(shift) >= vl) {
        s = rvv_ret<Intrin>(rvv_zero_u8());
        return r;
    }
    const std::size_t sh = static_cast<std::size_t>(shift);
    if constexpr (sizeof(T) == 1)      s = rvv_ret<Intrin>(__riscv_vslideup_vx_u8m1(rvv_zero_u8(), rvv_u8(s), sh, vl));
    else if constexpr (sizeof(T) == 2) s = rvv_ret<Intrin>(__riscv_vslideup_vx_u16m1(__riscv_vmv_v_x_u16m1(0, vl), rvv_u16(s), sh, vl));
    else if constexpr (sizeof(T) == 4) s = rvv_ret<Intrin>(__riscv_vslideup_vx_u32m1(__riscv_vmv_v_x_u32m1(0, vl), rvv_u32(s), sh, vl));
    else                               s = rvv_ret<Intrin>(__riscv_vslideup_vx_u64m1(__riscv_vmv_v_x_u64m1(0, vl), rvv_u64(s), sh, vl));
    return r;
}

template <class Pattern>
    requires (rvv_native_simd<pattern_vector_t<Pattern>>)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> slide_right_(riscv_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    constexpr sizetype raw_shift = get_slide_right_shift(p);
    constexpr sizetype shift = (raw_shift == shuffle_zero) ? V::size() : raw_shift;
    return slide_right_(riscv_tag{}, x, static_cast<i32>(shift));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
