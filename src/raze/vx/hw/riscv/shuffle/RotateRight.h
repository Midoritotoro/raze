#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_ROTATERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_ROTATERIGHT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V>
    requires (rvv_native_simd<V>)
raze_nodiscard raze_always_inline V rotate_right_(riscv_tag, const V& x, i32 shift) noexcept {
    using T = typename V::value_type;
    constexpr std::size_t vl = rvv_vl<T>();
    const std::size_t sh = static_cast<std::size_t>(shift) % vl;
    if (sh == 0)
        return x;
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;
    const std::size_t down = vl - sh;
    if constexpr (sizeof(T) == 1) {
        const vuint8m1_t u = rvv_u8(s);
        s = rvv_ret<Intrin>(__riscv_vslideup_vx_u8m1(__riscv_vslidedown_vx_u8m1(u, down, vl), u, sh, vl));
    }
    else if constexpr (sizeof(T) == 2) {
        const vuint16m1_t u = rvv_u16(s);
        s = rvv_ret<Intrin>(__riscv_vslideup_vx_u16m1(__riscv_vslidedown_vx_u16m1(u, down, vl), u, sh, vl));
    }
    else if constexpr (sizeof(T) == 4) {
        const vuint32m1_t u = rvv_u32(s);
        s = rvv_ret<Intrin>(__riscv_vslideup_vx_u32m1(__riscv_vslidedown_vx_u32m1(u, down, vl), u, sh, vl));
    }
    else {
        const vuint64m1_t u = rvv_u64(s);
        s = rvv_ret<Intrin>(__riscv_vslideup_vx_u64m1(__riscv_vslidedown_vx_u64m1(u, down, vl), u, sh, vl));
    }
    return r;
}

template <class Pattern>
    requires (rvv_native_simd<pattern_vector_t<Pattern>>)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> rotate_right_(riscv_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    constexpr sizetype shift = get_rotate_right_shift(p) % V::size();
    if constexpr (shift == 0)
        return x;
    else
        return rotate_right_(riscv_tag{}, x, static_cast<i32>(shift));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
