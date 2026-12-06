#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_NEONCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_NEONCOMMON_H_
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Cast.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class V>
concept neon_intrin_type = is_neon_intrin_type<std::remove_cvref_t<V>>::value;

template <class V>
concept neon_mask_type = neon_intrin_type<V>;

template <arithmetic_type T>
using neon_mask_vec_t = std::conditional_t<sizeof(T) == 1, uint8x16_t,
    std::conditional_t<sizeof(T) == 2, uint16x8_t,
    std::conditional_t<sizeof(T) == 4, uint32x4_t,
    std::conditional_t<sizeof(T) == 8, uint64x2_t, void>>>>;

template <class V> raze_always_inline int8x16_t neon_s8(V v) noexcept { return as<int8x16_t>(v); }
template <class V> raze_always_inline uint8x16_t neon_u8(V v) noexcept { return as<uint8x16_t>(v); }
template <class V> raze_always_inline int16x8_t neon_s16(V v) noexcept { return as<int16x8_t>(v); }
template <class V> raze_always_inline uint16x8_t neon_u16(V v) noexcept { return as<uint16x8_t>(v); }
template <class V> raze_always_inline int32x4_t neon_s32(V v) noexcept { return as<int32x4_t>(v); }
template <class V> raze_always_inline uint32x4_t neon_u32(V v) noexcept { return as<uint32x4_t>(v); }
template <class V> raze_always_inline int64x2_t neon_s64(V v) noexcept { return as<int64x2_t>(v); }
template <class V> raze_always_inline uint64x2_t neon_u64(V v) noexcept { return as<uint64x2_t>(v); }
template <class V> raze_always_inline float32x4_t neon_f32(V v) noexcept { return as<float32x4_t>(v); }
template <class V> raze_always_inline float64x2_t neon_f64(V v) noexcept { return as<float64x2_t>(v); }

template <class M, class Res>
raze_always_inline Res neon_mask_and(Res r, M mask) noexcept {
    return as<Res>(vandq_u8(neon_u8(r), neon_u8(mask)));
}

template <class V, class M>
raze_always_inline V neon_select_raw(V x, V src, M mask) noexcept {
    return as<V>(vbslq_u8(neon_u8(mask), neon_u8(x), neon_u8(src)));
}

template <class V, class M>
raze_always_inline V neon_selectz_raw(V x, M mask) noexcept {
    return as<V>(vandq_u8(neon_u8(x), neon_u8(mask)));
}

raze_nodiscard raze_always_inline uint8x16_t neon_iota_u8() noexcept {
    alignas(16) static constexpr u8 data[16] = { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };
    return vld1q_u8(data);
}

raze_nodiscard raze_always_inline uint16x8_t neon_iota_u16() noexcept {
    alignas(16) static constexpr u16 data[8] = { 0,1,2,3,4,5,6,7 };
    return vld1q_u16(data);
}

raze_nodiscard raze_always_inline uint32x4_t neon_iota_u32() noexcept {
    alignas(16) static constexpr u32 data[4] = { 0,1,2,3 };
    return vld1q_u32(data);
}

raze_nodiscard raze_always_inline uint64x2_t neon_iota_u64() noexcept {
    alignas(16) static constexpr uint64_t data[2] = { 0,1 };
    return vld1q_u64(data);
}

template <arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M neon_clear_lane(M x, u32 pos) noexcept {
    if constexpr (sizeof(T) == 1)      return as<M>(vbicq_u8(neon_u8(x), vceqq_u8(neon_iota_u8(), vdupq_n_u8(static_cast<u8>(pos)))));
    else if constexpr (sizeof(T) == 2) return as<M>(vbicq_u16(neon_u16(x), vceqq_u16(neon_iota_u16(), vdupq_n_u16(static_cast<u16>(pos)))));
    else if constexpr (sizeof(T) == 4) return as<M>(vbicq_u32(neon_u32(x), vceqq_u32(neon_iota_u32(), vdupq_n_u32(pos))));
    else                               return as<M>(vbicq_u64(neon_u64(x), vceqq_u64(neon_iota_u64(), vdupq_n_u64(static_cast<u64>(pos)))));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif
