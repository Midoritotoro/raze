#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SPLAT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SPLAT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> splat_(riscv_tag, 
    const pattern_vector_t<Pattern>& x, Pattern) noexcept
        requires (rvv_native_simd<pattern_vector_t<Pattern>>)
{
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;

    constexpr sizetype idx = Pattern::idxs[0];
    constexpr std::size_t vl = rvv_vl<T>();

    auto r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;

    if constexpr (sizeof(T) == 1) s = rvv_ret<Intrin>(__riscv_vrgather_vx_u8m1(rvv_u8(s), static_cast<std::size_t>(idx), vl));
    else if constexpr (sizeof(T) == 2) s = rvv_ret<Intrin>(__riscv_vrgather_vx_u16m1(rvv_u16(s), static_cast<std::size_t>(idx), vl));
    else if constexpr (sizeof(T) == 4) s = rvv_ret<Intrin>(__riscv_vrgather_vx_u32m1(rvv_u32(s), static_cast<std::size_t>(idx), vl));
    else s = rvv_ret<Intrin>(__riscv_vrgather_vx_u64m1(rvv_u64(s), static_cast<std::size_t>(idx), vl));

    return r;
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V, sizetype Index>
raze_nodiscard raze_always_inline V splat_(riscv_tag, V x, std::integral_constant<sizetype, Index>, std::size_t vl) noexcept {
    if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vrgather_vx_u8m1(rvv_u8(x), static_cast<std::size_t>(Index), vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vrgather_vx_u16m1(rvv_u16(x), static_cast<std::size_t>(Index), vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vrgather_vx_u32m1(rvv_u32(x), static_cast<std::size_t>(Index), vl));
    else return rvv_ret<V>(__riscv_vrgather_vx_u64m1(rvv_u64(x), static_cast<std::size_t>(Index), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V, sizetype Index>
raze_nodiscard raze_always_inline V splat_(riscv_tag, V x, std::integral_constant<sizetype, Index> idx) noexcept {
    return splat_<ISA, T>(riscv_tag{}, x, idx, rvv_vlmax<T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
