#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_CONSTRUCT_BROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_CONSTRUCT_BROADCAST_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/construct/Broadcast.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(armsve_tag, T value) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return sve_ret<V>(svdup_n_f32(value));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svdup_n_f64(value));
    else if constexpr (sizeof(T) == 1)         return sve_ret<V>(svdup_n_u8(static_cast<u8>(value)));
    else if constexpr (sizeof(T) == 2)         return sve_ret<V>(svdup_n_u16(static_cast<u16>(value)));
    else if constexpr (sizeof(T) == 4)         return sve_ret<V>(svdup_n_u32(static_cast<u32>(value)));
    else                                       return sve_ret<V>(svdup_n_u64(static_cast<u64>(value)));
}

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline V broadcast_(armsve_tag, T value, M mask) noexcept {
    const svbool_t pg = sve_to_pred<T>(mask);
    if constexpr (std::is_same_v<T, f32>)      return sve_ret<V>(svdup_n_f32_z(pg, value));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svdup_n_f64_z(pg, value));
    else if constexpr (sizeof(T) == 1)         return sve_ret<V>(svdup_n_u8_z(pg, static_cast<u8>(value)));
    else if constexpr (sizeof(T) == 2)         return sve_ret<V>(svdup_n_u16_z(pg, static_cast<u16>(value)));
    else if constexpr (sizeof(T) == 4)         return sve_ret<V>(svdup_n_u32_z(pg, static_cast<u32>(value)));
    else                                       return sve_ret<V>(svdup_n_u64_z(pg, static_cast<u64>(value)));
}

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline V broadcast_(armsve_tag, T value, M mask, V src) noexcept {
    const svbool_t pg = sve_to_pred<T>(mask);
    if constexpr (std::is_same_v<T, f32>)      return sve_ret<V>(svdup_n_f32_m(sve_f32(src), pg, value));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svdup_n_f64_m(sve_f64(src), pg, value));
    else if constexpr (sizeof(T) == 1)         return sve_ret<V>(svdup_n_u8_m(sve_u8(src), pg, static_cast<u8>(value)));
    else if constexpr (sizeof(T) == 2)         return sve_ret<V>(svdup_n_u16_m(sve_u16(src), pg, static_cast<u16>(value)));
    else if constexpr (sizeof(T) == 4)         return sve_ret<V>(svdup_n_u32_m(sve_u32(src), pg, static_cast<u32>(value)));
    else                                       return sve_ret<V>(svdup_n_u64_m(sve_u64(src), pg, static_cast<u64>(value)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_CONSTRUCT_BROADCAST_H_
