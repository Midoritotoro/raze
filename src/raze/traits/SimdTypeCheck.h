#pragma once 

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/arch/ProcessorDetection.h>
#include <src/raze/compatibility/SimdCompatibility.h>
#include <src/raze/compatibility/Warnings.h>
#include <src/raze/traits/IntegralProperties.h>
#include <src/raze/traits/TypeCheck.h>
#include <src/raze/vx/Config.h>
#include <type_traits>

#if defined(raze_processor_x86)
#  include <immintrin.h>
#endif

__RAZE_TRAITS_NAMESPACE_BEGIN

template <arch::ISA ISA>
constexpr inline bool is_generation_supported_v =
    arch::contains<ISA, __ymm_features, __xmm_features, __zmm_features>::value;

template <class T>
constexpr inline bool is_pointer_decay_v = std::is_pointer_v<std::decay_t<T>>;

template <class T>
constexpr inline bool is_vector_type_supported_v = []() consteval {
    using Decayed = std::decay_t<T>;
    if constexpr (std::is_arithmetic_v<Decayed>) {
        return !std::is_same_v<Decayed, bool>
            && (!std::is_same_v<Decayed, long double> || sizeof(long double) == sizeof(f64))
            && (sizeof(Decayed) <= 8);
    }
    else {
        return is_pointer_decay_v<T> || std::is_same_v<Decayed, std::nullptr_t>;
    }
}();

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT && RAZE_SVE_FIXED_VLEN
    using sve_f32_t  = svfloat32_t __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_f64_t  = svfloat64_t __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));

    using sve_s8_t   = svint8_t    __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_s16_t  = svint16_t   __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_s32_t  = svint32_t   __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_s64_t  = svint64_t   __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));

    using sve_u8_t   = svuint8_t   __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_u16_t  = svuint16_t  __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_u32_t  = svuint32_t  __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_u64_t  = svuint64_t  __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));

    using sve_bool_t = svbool_t    __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
#elif defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT && (RAZE_SVE_VECTOR_BITS == 128)
    using sve_f32_t  = float32x4_t;
    using sve_f64_t  = float64x2_t;

    using sve_s8_t   = int8x16_t;
    using sve_s16_t  = int16x8_t;
    using sve_s32_t  = int32x4_t;
    using sve_s64_t  = int64x2_t;

    using sve_u8_t   = uint8x16_t;
    using sve_u16_t  = uint16x8_t;
    using sve_u32_t  = uint32x4_t;
    using sve_u64_t  = uint64x2_t;
#endif

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
    using ppc_s8_t  = __vector signed char;
    using ppc_u8_t  = __vector unsigned char;
    using ppc_s16_t = __vector signed short;
    using ppc_u16_t = __vector unsigned short;
    using ppc_s32_t = __vector signed int;
    using ppc_u32_t = __vector unsigned int;
    using ppc_f32_t = __vector float;
#  if RAZE_HAS_VSX_SUPPORT
    using ppc_s64_t = __vector signed long long;
    using ppc_u64_t = __vector unsigned long long;
    using ppc_f64_t = __vector double;
#  endif
#endif

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  if RAZE_RVV_FIXED_VLEN
    using rvv_s8_t  = vint8m1_t    __attribute__((riscv_rvv_vector_bits(RAZE_RVV_VECTOR_BITS)));
    using rvv_u8_t  = vuint8m1_t   __attribute__((riscv_rvv_vector_bits(RAZE_RVV_VECTOR_BITS)));
    using rvv_s16_t = vint16m1_t   __attribute__((riscv_rvv_vector_bits(RAZE_RVV_VECTOR_BITS)));
    using rvv_u16_t = vuint16m1_t  __attribute__((riscv_rvv_vector_bits(RAZE_RVV_VECTOR_BITS)));
    using rvv_s32_t = vint32m1_t   __attribute__((riscv_rvv_vector_bits(RAZE_RVV_VECTOR_BITS)));
    using rvv_u32_t = vuint32m1_t  __attribute__((riscv_rvv_vector_bits(RAZE_RVV_VECTOR_BITS)));
#    if defined(__riscv_v_elen) && (__riscv_v_elen >= 64)
    using rvv_s64_t = vint64m1_t   __attribute__((riscv_rvv_vector_bits(RAZE_RVV_VECTOR_BITS)));
    using rvv_u64_t = vuint64m1_t  __attribute__((riscv_rvv_vector_bits(RAZE_RVV_VECTOR_BITS)));
#    endif
#    if defined(__riscv_v_elen_fp) && (__riscv_v_elen_fp >= 32)
    using rvv_f32_t = vfloat32m1_t __attribute__((riscv_rvv_vector_bits(RAZE_RVV_VECTOR_BITS)));
#    endif
#    if defined(__riscv_v_elen_fp) && (__riscv_v_elen_fp >= 64)
    using rvv_f64_t = vfloat64m1_t __attribute__((riscv_rvv_vector_bits(RAZE_RVV_VECTOR_BITS)));
#    endif
#  else
    using rvv_s8_t  = i8  __attribute__((vector_size(RAZE_RVV_VECTOR_BITS / 8)));
    using rvv_u8_t  = u8  __attribute__((vector_size(RAZE_RVV_VECTOR_BITS / 8)));
    using rvv_s16_t = i16 __attribute__((vector_size(RAZE_RVV_VECTOR_BITS / 8)));
    using rvv_u16_t = u16 __attribute__((vector_size(RAZE_RVV_VECTOR_BITS / 8)));
    using rvv_s32_t = i32 __attribute__((vector_size(RAZE_RVV_VECTOR_BITS / 8)));
    using rvv_u32_t = u32 __attribute__((vector_size(RAZE_RVV_VECTOR_BITS / 8)));
#    if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
    using rvv_s64_t = i64 __attribute__((vector_size(RAZE_RVV_VECTOR_BITS / 8)));
    using rvv_u64_t = u64 __attribute__((vector_size(RAZE_RVV_VECTOR_BITS / 8)));
#    endif
#    if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
    using rvv_f32_t = f32 __attribute__((vector_size(RAZE_RVV_VECTOR_BITS / 8)));
#    endif
#    if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
    using rvv_f64_t = f64 __attribute__((vector_size(RAZE_RVV_VECTOR_BITS / 8)));
#    endif
#  endif
#endif

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
    using wasm_v128_t = v128_t;
#endif

raze_warning_push
raze_disable_warning_gcc("-Wignored-attributes")

template <class T, u32 Width>
struct deduce_simd_vector_type_impl {
private:
    using Type = std::decay_t<T>;

    static constexpr bool is_fp64 = std::is_same_v<Type, f64> ||
        (std::is_same_v<Type, long double> && sizeof(long double) == sizeof(f64));
    static constexpr bool is_fp32 = std::is_same_v<Type, f32>;
    static constexpr bool use_i = is_nonbool_integral_v<Type> || is_pointer_decay_v<T> || std::is_same_v<Type, std::nullptr_t>;
    static constexpr bool is_u = std::is_unsigned_v<Type>;

    static consteval auto deduce_type() noexcept {
#if defined(raze_processor_x86)
        if constexpr (Width == 512) {
            if constexpr (is_fp64) return std::type_identity<__m512d>{};
            else if constexpr (is_fp32) return std::type_identity<__m512>{};
            else if constexpr (use_i) return std::type_identity<__m512i>{};
            else return std::type_identity<void>{};
        }
        else if constexpr (Width == 256) {
            if constexpr (is_fp64) return std::type_identity<__m256d>{};
            else if constexpr (is_fp32) return std::type_identity<__m256>{};
            else if constexpr (use_i) return std::type_identity<__m256i>{};
            else return std::type_identity<void>{};
        }
        else if constexpr (Width == 128) {
            if constexpr (is_fp64) return std::type_identity<__m128d>{};
            else if constexpr (is_fp32) return std::type_identity<__m128>{};
            else if constexpr (use_i) return std::type_identity<__m128i>{};
            else return std::type_identity<void>{};
        }
        else {
            return std::type_identity<void>{};
        }
#elif defined(raze_processor_arm_64)
#  if RAZE_HAS_SVE_SUPPORT && RAZE_SVE_FIXED_VLEN
        if constexpr (Width == arch::arm_sve_bits) {
            if constexpr (is_fp64) return std::type_identity<sve_f64_t>{};
            else if constexpr (is_fp32) return std::type_identity<sve_f32_t>{};
            else if constexpr (use_i) {
                if constexpr (sizeof(Type) == 1 && is_u)      return std::type_identity<sve_u8_t>{};
                else if constexpr (sizeof(Type) == 1)         return std::type_identity<sve_s8_t>{};
                else if constexpr (sizeof(Type) == 2 && is_u) return std::type_identity<sve_u16_t>{};
                else if constexpr (sizeof(Type) == 2)         return std::type_identity<sve_s16_t>{};
                else if constexpr (sizeof(Type) == 4 && is_u) return std::type_identity<sve_u32_t>{};
                else if constexpr (sizeof(Type) == 4)         return std::type_identity<sve_s32_t>{};
                else if constexpr (sizeof(Type) == 8 && is_u) return std::type_identity<sve_u64_t>{};
                else if constexpr (sizeof(Type) == 8)         return std::type_identity<sve_s64_t>{};
                else                                          return std::type_identity<void>{};
            }
            else return std::type_identity<void>{};
        }
        else
#  endif
#  if RAZE_HAS_NEON_SUPPORT
        if constexpr (Width == 128) {
            if constexpr (is_fp64) return std::type_identity<float64x2_t>{};
            else if constexpr (is_fp32) return std::type_identity<float32x4_t>{};
            else if constexpr (use_i) {
                if constexpr (sizeof(Type) == 1 && is_u)      return std::type_identity<uint8x16_t>{};
                else if constexpr (sizeof(Type) == 1)         return std::type_identity<int8x16_t>{};
                else if constexpr (sizeof(Type) == 2 && is_u) return std::type_identity<uint16x8_t>{};
                else if constexpr (sizeof(Type) == 2)         return std::type_identity<int16x8_t>{};
                else if constexpr (sizeof(Type) == 4 && is_u) return std::type_identity<uint32x4_t>{};
                else if constexpr (sizeof(Type) == 4)         return std::type_identity<int32x4_t>{};
                else if constexpr (sizeof(Type) == 8 && is_u) return std::type_identity<uint64x2_t>{};
                else if constexpr (sizeof(Type) == 8)         return std::type_identity<int64x2_t>{};
                else                                          return std::type_identity<void>{};
            }
            else return std::type_identity<void>{};
        }
        else
#  endif
        {
            return std::type_identity<void>{};
        }
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
        if constexpr (Width == 128) {
#  if RAZE_HAS_VSX_SUPPORT
            if constexpr (is_fp64) return std::type_identity<ppc_f64_t>{};
            else
#  endif
            if constexpr (is_fp32) return std::type_identity<ppc_f32_t>{};
            else if constexpr (use_i) {
                if constexpr (sizeof(Type) == 1 && is_u)      return std::type_identity<ppc_u8_t>{};
                else if constexpr (sizeof(Type) == 1)         return std::type_identity<ppc_s8_t>{};
                else if constexpr (sizeof(Type) == 2 && is_u) return std::type_identity<ppc_u16_t>{};
                else if constexpr (sizeof(Type) == 2)         return std::type_identity<ppc_s16_t>{};
                else if constexpr (sizeof(Type) == 4 && is_u) return std::type_identity<ppc_u32_t>{};
                else if constexpr (sizeof(Type) == 4)         return std::type_identity<ppc_s32_t>{};
#  if RAZE_HAS_VSX_SUPPORT
                else if constexpr (sizeof(Type) == 8 && is_u) return std::type_identity<ppc_u64_t>{};
                else if constexpr (sizeof(Type) == 8)         return std::type_identity<ppc_s64_t>{};
#  endif
                else                                          return std::type_identity<void>{};
            }
            else return std::type_identity<void>{};
        }
        else {
            return std::type_identity<void>{};
        }
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
        if constexpr (Width == arch::riscv_rvv_bits) {
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
            if constexpr (is_fp64) return std::type_identity<rvv_f64_t>{};
            else
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
            if constexpr (is_fp32) return std::type_identity<rvv_f32_t>{};
            else
#  endif
            if constexpr (use_i) {
                if constexpr (sizeof(Type) == 1 && is_u)      return std::type_identity<rvv_u8_t>{};
                else if constexpr (sizeof(Type) == 1)         return std::type_identity<rvv_s8_t>{};
                else if constexpr (sizeof(Type) == 2 && is_u) return std::type_identity<rvv_u16_t>{};
                else if constexpr (sizeof(Type) == 2)         return std::type_identity<rvv_s16_t>{};
                else if constexpr (sizeof(Type) == 4 && is_u) return std::type_identity<rvv_u32_t>{};
                else if constexpr (sizeof(Type) == 4)         return std::type_identity<rvv_s32_t>{};
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
                else if constexpr (sizeof(Type) == 8 && is_u) return std::type_identity<rvv_u64_t>{};
                else if constexpr (sizeof(Type) == 8)         return std::type_identity<rvv_s64_t>{};
#  endif
                else                                          return std::type_identity<void>{};
            }
            else return std::type_identity<void>{};
        }
        else {
            return std::type_identity<void>{};
        }
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
        if constexpr (Width == 128) {
            if constexpr (is_fp64 || is_fp32 || use_i) return std::type_identity<wasm_v128_t>{};
            else return std::type_identity<void>{};
        }
        else {
            return std::type_identity<void>{};
        }
#else
        return std::type_identity<void>{};
#endif
    }
public:
    using type = typename decltype(deduce_type())::type;
};

template <class T, u32 Width>
using deduce_simd_vector_type = typename deduce_simd_vector_type_impl<T, Width>::type;

raze_warning_pop

__RAZE_TRAITS_NAMESPACE_END