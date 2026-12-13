#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SWAPADJACENT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SWAPADJACENT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V>
raze_nodiscard raze_always_inline V swap_adjacent_(riscv_tag, V x, sizetype group_size, std::size_t vl) noexcept {
    if (group_size == 0 || group_size >= vl)
        return x;

    const std::size_t mask_bits = vl - 1u;

    if constexpr (sizeof(T) == 1) {
        const auto idx = __riscv_vand_vx_u16m2(
            __riscv_vxor_vx_u16m2(__riscv_vid_v_u16m2(vl), static_cast<std::uint16_t>(group_size), vl),
            static_cast<std::uint16_t>(mask_bits), vl);
        return rvv_ret<V>(__riscv_vrgatherei16_vv_u8m1(rvv_u8(x), idx, vl));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto idx = __riscv_vand_vx_u16m1(
            __riscv_vxor_vx_u16m1(__riscv_vid_v_u16m1(vl), static_cast<std::uint16_t>(group_size), vl),
            static_cast<std::uint16_t>(mask_bits), vl);
        return rvv_ret<V>(__riscv_vrgather_vv_u16m1(rvv_u16(x), idx, vl));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto idx = __riscv_vand_vx_u32m1(
            __riscv_vxor_vx_u32m1(__riscv_vid_v_u32m1(vl), static_cast<std::uint32_t>(group_size), vl),
            static_cast<std::uint32_t>(mask_bits), vl);
        return rvv_ret<V>(__riscv_vrgather_vv_u32m1(rvv_u32(x), idx, vl));
    }
    else {
        const auto idx = __riscv_vand_vx_u64m1(
            __riscv_vxor_vx_u64m1(__riscv_vid_v_u64m1(vl), static_cast<std::uint64_t>(group_size), vl),
            static_cast<std::uint64_t>(mask_bits), vl);
        return rvv_ret<V>(__riscv_vrgather_vv_u64m1(rvv_u64(x), idx, vl));
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V>
raze_nodiscard raze_always_inline V swap_adjacent_(riscv_tag, V x, sizetype group_size) noexcept {
    return swap_adjacent_<ISA, T>(riscv_tag{}, x, group_size, rvv_vlmax<T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_sizeless_type V, sizetype GroupSize>
raze_nodiscard raze_always_inline V swap_adjacent_(riscv_tag, V x, std::integral_constant<sizetype, GroupSize>) noexcept {
    return swap_adjacent_<ISA, T>(riscv_tag{}, x, GroupSize);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
