#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_BITAND_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_BITAND_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/bitwise/BitAnd.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V bit_and_(armsve_tag, V x, V y) noexcept {
    return sve_ret<V>(svand_u8_x(sve_ptrue_for<V, u8>(), sve_u8(x), sve_u8(y)));
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V bit_and_(armsve_tag, V x, T y) noexcept {
    if constexpr (sizeof(T) == 1) return sve_ret<V>(svand_n_u8_x(sve_ptrue_for<V, u8>(), sve_u8(x), std::bit_cast<std::uint8_t>(y)));
    else if constexpr (sizeof(T) == 2) return sve_ret<V>(svand_n_u16_x(sve_ptrue_for<V, u16>(), sve_u16(x), std::bit_cast<std::uint16_t>(y)));
    else if constexpr (sizeof(T) == 4) return sve_ret<V>(svand_n_u32_x(sve_ptrue_for<V, u32>(), sve_u32(x), std::bit_cast<std::uint32_t>(y)));
    else return sve_ret<V>(svand_n_u64_x(sve_ptrue_for<V, u64>(), sve_u64(x), std::bit_cast<std::uint64_t>(y)));
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V bit_and_(armsve_tag, T x, V y) noexcept {
    return bit_and_<ISA, T>(armsve_tag{}, y, x);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V bit_and_(armsve_tag, V x, V y, M mask) noexcept {
    return sve_selectz_raw<T>(bit_and_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V bit_and_(armsve_tag, V x, T y, M mask) noexcept {
    return sve_selectz_raw<T>(bit_and_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V bit_and_(armsve_tag, T x, V y, M mask) noexcept {
    return bit_and_<ISA, T>(armsve_tag{}, y, x, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V bit_and_(armsve_tag, V x, V y, M mask, V src) noexcept {
    return sve_select_raw<T>(bit_and_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V bit_and_(armsve_tag, V x, T y, M mask, V src) noexcept {
    return sve_select_raw<T>(bit_and_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V bit_and_(armsve_tag, T x, V y, M mask, V src) noexcept {
    return bit_and_<ISA, T>(armsve_tag{}, y, x, mask, src);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
