#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_REVERSE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_REVERSE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> reverse_(riscv_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept 
    requires (rvv_native_simd<pattern_vector_t<Pattern>>)
{
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;

    constexpr std::size_t vl = rvv_vl<T>();

    auto r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;

    if constexpr (sizeof(T) == 1) s = rvv_ret<Intrin>(__riscv_vrgather_vv_u8m1(rvv_u8(s), 
        __riscv_vrsub_vx_u8m1(__riscv_vid_v_u8m1(vl), static_cast<u8>(vl - 1), vl), vl));
    else if constexpr (sizeof(T) == 2) s = rvv_ret<Intrin>(__riscv_vrgather_vv_u16m1(rvv_u16(s),
        __riscv_vrsub_vx_u16m1(__riscv_vid_v_u16m1(vl), static_cast<u16>(vl - 1), vl), vl));
    else if constexpr (sizeof(T) == 4) s = rvv_ret<Intrin>(__riscv_vrgather_vv_u32m1(rvv_u32(s),
        __riscv_vrsub_vx_u32m1(__riscv_vid_v_u32m1(vl), static_cast<u32>(vl - 1), vl), vl));
    else s = rvv_ret<Intrin>(__riscv_vrgather_vv_u64m1(rvv_u64(s), __riscv_vrsub_vx_u64m1(
        __riscv_vid_v_u64m1(vl), static_cast<u64>(vl - 1), vl), vl));
    
    return r;
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V>
raze_nodiscard raze_always_inline V reverse_(riscv_tag, V x, std::size_t vl) noexcept {
    if (vl <= 1) return x;
    constexpr sizetype Lmul = rvv_lmul_v<V>;

    if constexpr (sizeof(T) == 1) {
        static_assert(Lmul <= 4, "8-bit vrgatherei16 reverse requires LMUL <= 4");
        return rvv_ret<V>(__riscv_vrgatherei16(rvv_u8(x),
            __riscv_vrsub(rvv_vid_u<u16, Lmul * 2>(vl), static_cast<std::uint16_t>(vl - 1), vl), vl));
    }
    else if constexpr (sizeof(T) == 2) {
        return rvv_ret<V>(__riscv_vrgather(rvv_u16(x),
            __riscv_vrsub(rvv_vid_u<u16, Lmul>(vl), static_cast<std::uint16_t>(vl - 1), vl), vl));
    }
    else if constexpr (sizeof(T) == 4) {
        return rvv_ret<V>(__riscv_vrgather(rvv_u32(x),
            __riscv_vrsub(rvv_vid_u<u32, Lmul>(vl), static_cast<std::uint32_t>(vl - 1), vl), vl));
    }
    else {
        return rvv_ret<V>(__riscv_vrgather(rvv_u64(x),
            __riscv_vrsub(rvv_vid_u<u64, Lmul>(vl), static_cast<std::uint64_t>(vl - 1), vl), vl));
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V>
raze_nodiscard raze_always_inline V reverse_(riscv_tag, V x) noexcept {
    return reverse_<ISA, T>(riscv_tag{}, x, rvv_vlmax<T, rvv_lmul_v<V>>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
