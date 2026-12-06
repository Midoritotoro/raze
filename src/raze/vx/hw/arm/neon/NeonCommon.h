#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_NEONCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_NEONCOMMON_H_
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Cast.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class V>
concept neon_intrin_type = intrin_type<V> && (sizeof(V) == 16);

template <class V>
concept neon_mask_type = neon_intrin_type<V>;

template <arithmetic_type T>
using neon_mask_vec_t = traits::deduce_simd_vector_type<typename IntegerForSizeof<T>::Unsigned, 128>;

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

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif
