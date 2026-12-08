#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_CAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_CAST_H_
#include <raze/math/BitCast.h>
#include <src/raze/vx/hw/SimdIntegralTypesCheck.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/compatibility/Nodiscard.h>

__RAZE_VX_NAMESPACE_BEGIN

#if !defined(raze_processor_x86)
template <intrin_type ToVector, intrin_type FromVector>
    requires (sizeof(std::remove_cvref_t<ToVector>) == sizeof(std::remove_cvref_t<FromVector>))
raze_nodiscard raze_always_inline ToVector as(FromVector from) noexcept {
    using From = std::remove_cvref_t<FromVector>;
    using To = std::remove_cvref_t<ToVector>;

    if constexpr (std::is_same_v<From, To>) {
        return from;
    }
#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
    else if constexpr (is_neon_intrin_type_v<From> && is_neon_intrin_type_v<To>) {
        uint8x16_t raw{};
        if constexpr (std::is_same_v<From, uint8x16_t>)       raw = from;
        else if constexpr (std::is_same_v<From, int8x16_t>)   raw = vreinterpretq_u8_s8(from);
        else if constexpr (std::is_same_v<From, int16x8_t>)   raw = vreinterpretq_u8_s16(from);
        else if constexpr (std::is_same_v<From, uint16x8_t>)  raw = vreinterpretq_u8_u16(from);
        else if constexpr (std::is_same_v<From, int32x4_t>)   raw = vreinterpretq_u8_s32(from);
        else if constexpr (std::is_same_v<From, uint32x4_t>)  raw = vreinterpretq_u8_u32(from);
        else if constexpr (std::is_same_v<From, int64x2_t>)   raw = vreinterpretq_u8_s64(from);
        else if constexpr (std::is_same_v<From, uint64x2_t>)  raw = vreinterpretq_u8_u64(from);
        else if constexpr (std::is_same_v<From, float32x4_t>) raw = vreinterpretq_u8_f32(from);
        else                                                  raw = vreinterpretq_u8_f64(from);

        if constexpr (std::is_same_v<To, uint8x16_t>)         return raw;
        else if constexpr (std::is_same_v<To, int8x16_t>)     return vreinterpretq_s8_u8(raw);
        else if constexpr (std::is_same_v<To, int16x8_t>)     return vreinterpretq_s16_u8(raw);
        else if constexpr (std::is_same_v<To, uint16x8_t>)    return vreinterpretq_u16_u8(raw);
        else if constexpr (std::is_same_v<To, int32x4_t>)     return vreinterpretq_s32_u8(raw);
        else if constexpr (std::is_same_v<To, uint32x4_t>)    return vreinterpretq_u32_u8(raw);
        else if constexpr (std::is_same_v<To, int64x2_t>)     return vreinterpretq_s64_u8(raw);
        else if constexpr (std::is_same_v<To, uint64x2_t>)    return vreinterpretq_u64_u8(raw);
        else if constexpr (std::is_same_v<To, float32x4_t>)   return vreinterpretq_f32_u8(raw);
        else                                                  return vreinterpretq_f64_u8(raw);
    }
#endif
#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT && RAZE_SVE_FIXED_VLEN
    else if constexpr (is_sve_intrin_type_v<From> && is_sve_intrin_type_v<To>) {
        auto to_u8 = [](From v) raze_always_inline_lambda -> traits::sve_u8_t {
            if constexpr (std::is_same_v<From, traits::sve_u8_t>)       return v;
            else if constexpr (std::is_same_v<From, traits::sve_s8_t>)  return svreinterpret_u8_s8(v);
            else if constexpr (std::is_same_v<From, traits::sve_s16_t>) return svreinterpret_u8_s16(v);
            else if constexpr (std::is_same_v<From, traits::sve_u16_t>) return svreinterpret_u8_u16(v);
            else if constexpr (std::is_same_v<From, traits::sve_s32_t>) return svreinterpret_u8_s32(v);
            else if constexpr (std::is_same_v<From, traits::sve_u32_t>) return svreinterpret_u8_u32(v);
            else if constexpr (std::is_same_v<From, traits::sve_s64_t>) return svreinterpret_u8_s64(v);
            else if constexpr (std::is_same_v<From, traits::sve_u64_t>) return svreinterpret_u8_u64(v);
            else if constexpr (std::is_same_v<From, traits::sve_f32_t>) return svreinterpret_u8_f32(v);
            else                                                        return svreinterpret_u8_f64(v);
        };

        const traits::sve_u8_t raw = to_u8(from);

        if constexpr (std::is_same_v<To, traits::sve_u8_t>)         return raw;
        else if constexpr (std::is_same_v<To, traits::sve_s8_t>)    return svreinterpret_s8_u8(raw);
        else if constexpr (std::is_same_v<To, traits::sve_s16_t>)   return svreinterpret_s16_u8(raw);
        else if constexpr (std::is_same_v<To, traits::sve_u16_t>)   return svreinterpret_u16_u8(raw);
        else if constexpr (std::is_same_v<To, traits::sve_s32_t>)   return svreinterpret_s32_u8(raw);
        else if constexpr (std::is_same_v<To, traits::sve_u32_t>)   return svreinterpret_u32_u8(raw);
        else if constexpr (std::is_same_v<To, traits::sve_s64_t>)   return svreinterpret_s64_u8(raw);
        else if constexpr (std::is_same_v<To, traits::sve_u64_t>)   return svreinterpret_u64_u8(raw);
        else if constexpr (std::is_same_v<To, traits::sve_f32_t>)   return svreinterpret_f32_u8(raw);
        else                                                        return svreinterpret_f64_u8(raw);
    }
#endif
#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
    else if constexpr (is_ppc_intrin_type_v<From> && is_ppc_intrin_type_v<To>) {
        return (To)(from);
    }
#endif
#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT && RAZE_RVV_FIXED_VLEN
    else if constexpr (is_rvv_intrin_type_v<From> && is_rvv_intrin_type_v<To>) {
        auto to_u8 = [](From v) raze_always_inline_lambda -> traits::rvv_u8_t {
            if constexpr (std::is_same_v<From, traits::rvv_u8_t>)       return v;
            else if constexpr (std::is_same_v<From, traits::rvv_s8_t>)  return __riscv_vreinterpret_v_i8m1_u8m1(v);
            else if constexpr (std::is_same_v<From, traits::rvv_s16_t>) return __riscv_vreinterpret_v_u16m1_u8m1(__riscv_vreinterpret_v_i16m1_u16m1(v));
            else if constexpr (std::is_same_v<From, traits::rvv_u16_t>) return __riscv_vreinterpret_v_u16m1_u8m1(v);
            else if constexpr (std::is_same_v<From, traits::rvv_s32_t>) return __riscv_vreinterpret_v_u32m1_u8m1(__riscv_vreinterpret_v_i32m1_u32m1(v));
            else if constexpr (std::is_same_v<From, traits::rvv_u32_t>) return __riscv_vreinterpret_v_u32m1_u8m1(v);
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
            else if constexpr (std::is_same_v<From, traits::rvv_s64_t>) return __riscv_vreinterpret_v_u64m1_u8m1(__riscv_vreinterpret_v_i64m1_u64m1(v));
            else if constexpr (std::is_same_v<From, traits::rvv_u64_t>) return __riscv_vreinterpret_v_u64m1_u8m1(v);
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
            else if constexpr (std::is_same_v<From, traits::rvv_f32_t>) return __riscv_vreinterpret_v_u32m1_u8m1(__riscv_vreinterpret_v_f32m1_u32m1(v));
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
            else                                                        return __riscv_vreinterpret_v_u64m1_u8m1(__riscv_vreinterpret_v_f64m1_u64m1(v));
#  endif
        };

        const traits::rvv_u8_t raw = to_u8(from);

        if constexpr (std::is_same_v<To, traits::rvv_u8_t>)         return raw;
        else if constexpr (std::is_same_v<To, traits::rvv_s8_t>)    return __riscv_vreinterpret_v_u8m1_i8m1(raw);
        else if constexpr (std::is_same_v<To, traits::rvv_s16_t>)   return __riscv_vreinterpret_v_u16m1_i16m1(__riscv_vreinterpret_v_u8m1_u16m1(raw));
        else if constexpr (std::is_same_v<To, traits::rvv_u16_t>)   return __riscv_vreinterpret_v_u8m1_u16m1(raw);
        else if constexpr (std::is_same_v<To, traits::rvv_s32_t>)   return __riscv_vreinterpret_v_u32m1_i32m1(__riscv_vreinterpret_v_u8m1_u32m1(raw));
        else if constexpr (std::is_same_v<To, traits::rvv_u32_t>)   return __riscv_vreinterpret_v_u8m1_u32m1(raw);
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
        else if constexpr (std::is_same_v<To, traits::rvv_s64_t>)   return __riscv_vreinterpret_v_u64m1_i64m1(__riscv_vreinterpret_v_u8m1_u64m1(raw));
        else if constexpr (std::is_same_v<To, traits::rvv_u64_t>)   return __riscv_vreinterpret_v_u8m1_u64m1(raw);
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
        else if constexpr (std::is_same_v<To, traits::rvv_f32_t>)   return __riscv_vreinterpret_v_u32m1_f32m1(__riscv_vreinterpret_v_u8m1_u32m1(raw));
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
        else                                                        return __riscv_vreinterpret_v_u64m1_f64m1(__riscv_vreinterpret_v_u8m1_u64m1(raw));
#  endif
    }
#endif
    else {
        return math::bit_cast<To>(from);
    }
}
#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
template <intrin_type ToVector, class FromBool>
    requires (is_ppc_intrin_type_v<ToVector> && (
        std::is_same_v<std::remove_cvref_t<FromBool>, __vector __bool char> ||
        std::is_same_v<std::remove_cvref_t<FromBool>, __vector __bool short> ||
        std::is_same_v<std::remove_cvref_t<FromBool>, __vector __bool int>
#  if RAZE_HAS_VSX_SUPPORT
        || std::is_same_v<std::remove_cvref_t<FromBool>, __vector __bool long long>
#  endif
    ))
raze_nodiscard raze_always_inline ToVector as(FromBool from) noexcept {
    return (ToVector)(from);
}
#endif
#endif // !defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_END
#endif
