#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_REVERSE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_REVERSE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (rvv_native_simd<pattern_vector_t<Pattern>>)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> reverse_(riscv_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr std::size_t vl = rvv_vl<T>();
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;
    if constexpr (sizeof(T) == 1) {
        const vuint8m1_t idx = __riscv_vrsub_vx_u8m1(__riscv_vid_v_u8m1(vl), static_cast<u8>(vl - 1), vl);
        s = rvv_ret<Intrin>(__riscv_vrgather_vv_u8m1(rvv_u8(s), idx, vl));
    }
    else if constexpr (sizeof(T) == 2) {
        const vuint16m1_t idx = __riscv_vrsub_vx_u16m1(__riscv_vid_v_u16m1(vl), static_cast<u16>(vl - 1), vl);
        s = rvv_ret<Intrin>(__riscv_vrgather_vv_u16m1(rvv_u16(s), idx, vl));
    }
    else if constexpr (sizeof(T) == 4) {
        const vuint32m1_t idx = __riscv_vrsub_vx_u32m1(__riscv_vid_v_u32m1(vl), static_cast<u32>(vl - 1), vl);
        s = rvv_ret<Intrin>(__riscv_vrgather_vv_u32m1(rvv_u32(s), idx, vl));
    }
    else {
        const vuint64m1_t idx = __riscv_vrsub_vx_u64m1(__riscv_vid_v_u64m1(vl), static_cast<u64>(vl - 1), vl);
        s = rvv_ret<Intrin>(__riscv_vrgather_vv_u64m1(rvv_u64(s), idx, vl));
    }
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
