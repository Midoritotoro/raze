#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, neon_intrin_type V>
raze_nodiscard raze_always_inline V loada_(armneon_tag, const void* mem) noexcept {
    const auto* p = std::assume_aligned<16>(static_cast<const uint8_t*>(mem));
    if constexpr (std::same_as<V, float32x4_t>)      return vld1q_f32(reinterpret_cast<const float32_t*>(p));
    else if constexpr (std::same_as<V, float64x2_t>) return vld1q_f64(reinterpret_cast<const float64_t*>(p));
    else if constexpr (std::same_as<V, int8x16_t>)   return vld1q_s8(reinterpret_cast<const int8_t*>(p));
    else if constexpr (std::same_as<V, int16x8_t>)   return vld1q_s16(reinterpret_cast<const int16_t*>(p));
    else if constexpr (std::same_as<V, uint16x8_t>)  return vld1q_u16(reinterpret_cast<const uint16_t*>(p));
    else if constexpr (std::same_as<V, int32x4_t>)   return vld1q_s32(reinterpret_cast<const int32_t*>(p));
    else if constexpr (std::same_as<V, uint32x4_t>)  return vld1q_u32(reinterpret_cast<const uint32_t*>(p));
    else if constexpr (std::same_as<V, int64x2_t>)   return vld1q_s64(reinterpret_cast<const int64_t*>(p));
    else if constexpr (std::same_as<V, uint64x2_t>)  return vld1q_u64(reinterpret_cast<const uint64_t*>(p));
    else                                             return as<V>(vld1q_u8(p));
}

template <arch::ISA ISA, neon_intrin_type V>
raze_nodiscard raze_always_inline V loadu_(armneon_tag, const void* mem) noexcept {
    const auto* p = static_cast<const uint8_t*>(mem);
    if constexpr (std::same_as<V, float32x4_t>)      return vld1q_f32(reinterpret_cast<const float32_t*>(p));
    else if constexpr (std::same_as<V, float64x2_t>) return vld1q_f64(reinterpret_cast<const float64_t*>(p));
    else if constexpr (std::same_as<V, int8x16_t>)   return vld1q_s8(reinterpret_cast<const int8_t*>(p));
    else if constexpr (std::same_as<V, int16x8_t>)   return vld1q_s16(reinterpret_cast<const int16_t*>(p));
    else if constexpr (std::same_as<V, uint16x8_t>)  return vld1q_u16(reinterpret_cast<const uint16_t*>(p));
    else if constexpr (std::same_as<V, int32x4_t>)   return vld1q_s32(reinterpret_cast<const int32_t*>(p));
    else if constexpr (std::same_as<V, uint32x4_t>)  return vld1q_u32(reinterpret_cast<const uint32_t*>(p));
    else if constexpr (std::same_as<V, int64x2_t>)   return vld1q_s64(reinterpret_cast<const int64_t*>(p));
    else if constexpr (std::same_as<V, uint64x2_t>)  return vld1q_u64(reinterpret_cast<const uint64_t*>(p));
    else                                             return as<V>(vld1q_u8(p));
}

template <arch::ISA ISA, neon_intrin_type V, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(armneon_tag, const void* mem, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        return loada_<ISA, V>(armneon_tag{}, mem);
    else return loadu_<ISA, V>(armneon_tag{}, mem);
}

template <neon_intrin_type V>
raze_always_inline void storea_(armneon_tag, void* mem, V x) noexcept {
    auto* p = std::assume_aligned<16>(static_cast<uint8_t*>(mem));
    if constexpr (std::same_as<V, float32x4_t>)      vst1q_f32(reinterpret_cast<float32_t*>(p), x);
    else if constexpr (std::same_as<V, float64x2_t>) vst1q_f64(reinterpret_cast<float64_t*>(p), x);
    else if constexpr (std::same_as<V, int8x16_t>)   vst1q_s8(reinterpret_cast<int8_t*>(p), x);
    else if constexpr (std::same_as<V, int16x8_t>)   vst1q_s16(reinterpret_cast<int16_t*>(p), x);
    else if constexpr (std::same_as<V, uint16x8_t>)  vst1q_u16(reinterpret_cast<uint16_t*>(p), x);
    else if constexpr (std::same_as<V, int32x4_t>)   vst1q_s32(reinterpret_cast<int32_t*>(p), x);
    else if constexpr (std::same_as<V, uint32x4_t>)  vst1q_u32(reinterpret_cast<uint32_t*>(p), x);
    else if constexpr (std::same_as<V, int64x2_t>)   vst1q_s64(reinterpret_cast<int64_t*>(p), x);
    else if constexpr (std::same_as<V, uint64x2_t>)  vst1q_u64(reinterpret_cast<uint64_t*>(p), x);
    else                                             vst1q_u8(p, neon_u8(x));
}

template <neon_intrin_type V>
raze_always_inline void storeu_(armneon_tag, void* mem, V x) noexcept {
    auto* p = static_cast<uint8_t*>(mem);
    if constexpr (std::same_as<V, float32x4_t>)      vst1q_f32(reinterpret_cast<float32_t*>(p), x);
    else if constexpr (std::same_as<V, float64x2_t>) vst1q_f64(reinterpret_cast<float64_t*>(p), x);
    else if constexpr (std::same_as<V, int8x16_t>)   vst1q_s8(reinterpret_cast<int8_t*>(p), x);
    else if constexpr (std::same_as<V, int16x8_t>)   vst1q_s16(reinterpret_cast<int16_t*>(p), x);
    else if constexpr (std::same_as<V, uint16x8_t>)  vst1q_u16(reinterpret_cast<uint16_t*>(p), x);
    else if constexpr (std::same_as<V, int32x4_t>)   vst1q_s32(reinterpret_cast<int32_t*>(p), x);
    else if constexpr (std::same_as<V, uint32x4_t>)  vst1q_u32(reinterpret_cast<uint32_t*>(p), x);
    else if constexpr (std::same_as<V, int64x2_t>)   vst1q_s64(reinterpret_cast<int64_t*>(p), x);
    else if constexpr (std::same_as<V, uint64x2_t>)  vst1q_u64(reinterpret_cast<uint64_t*>(p), x);
    else                                             vst1q_u8(p, neon_u8(x));
}

template <neon_intrin_type V, class Policy = unaligned_policy>
raze_always_inline void store_(armneon_tag, void* mem, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        storea_(armneon_tag{}, mem, x);
    else
        storeu_(armneon_tag{}, mem, x);
}

template <i32 Hint>
raze_always_inline void prefetch_(armneon_tag, const void* addr) noexcept {
#if defined(raze_cpp_msvc)
    __prefetch(addr);
#else
    __builtin_prefetch(addr, 0, Hint < 0 ? 0 : (Hint > 3 ? 3 : Hint));
#endif
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif