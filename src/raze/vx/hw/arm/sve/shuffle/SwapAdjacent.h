#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SWAPADJACENT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SWAPADJACENT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V>
raze_nodiscard raze_always_inline V swap_adjacent_(armsve_tag, V x, sizetype group_size) noexcept {
    const std::size_t vl = static_cast<std::size_t>(sve_vl_for<V, T>());
    if (group_size == 0 || group_size >= vl) return x;

    const svbool_t pg = sve_vla_ptrue<T>();
    const std::size_t mask_bits = vl - 1u;

    if constexpr (sizeof(T) == 1) {
        const auto idx = svand_n_u8_x(pg, sveor_n_u8_x(pg, svindex_u8(0, 1), static_cast<std::uint8_t>(group_size)), static_cast<std::uint8_t>(mask_bits));
        return sve_ret<V>(svtbl_u8(sve_u8(x), idx));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto idx = svand_n_u16_x(pg, sveor_n_u16_x(pg, svindex_u16(0, 1), static_cast<std::uint16_t>(group_size)), static_cast<std::uint16_t>(mask_bits));
        return sve_ret<V>(svtbl_u16(sve_u16(x), idx));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto idx = svand_n_u32_x(pg, sveor_n_u32_x(pg, svindex_u32(0, 1), static_cast<std::uint32_t>(group_size)), static_cast<std::uint32_t>(mask_bits));
        return sve_ret<V>(svtbl_u32(sve_u32(x), idx));
    }
    else {
        const auto idx = svand_n_u64_x(pg, sveor_n_u64_x(pg, svindex_u64(0, 1), static_cast<std::uint64_t>(group_size)), static_cast<std::uint64_t>(mask_bits));
        return sve_ret<V>(svtbl_u64(sve_u64(x), idx));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V, sizetype GroupSize>
raze_nodiscard raze_always_inline V swap_adjacent_(armsve_tag, V x, std::integral_constant<sizetype, GroupSize>) noexcept {
    return swap_adjacent_<ISA, T>(armsve_tag{}, x, GroupSize);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
