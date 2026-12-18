#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_SIMDINTEGRALTYPESCHECK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_SIMDINTEGRALTYPESCHECK_H_
#include <src/raze/arch/CpuFeature.h>

#include <src/raze/traits/TypeCheck.h>
#include <src/raze/traits/SimdTypeCheck.h>
#include <src/raze/traits/IsVirtualBaseOf.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#if defined(raze_processor_x86)
#  include <immintrin.h>
#endif

__RAZE_VX_NAMESPACE_BEGIN

#if defined(raze_processor_x86)
template <class T>
constexpr bool is_intrin_type_v = traits::is_any_of_v<std::remove_cvref_t<T>,
	__m128, __m128i, __m128d, __m256, __m256i, __m256d, __m512, __m512i, __m512d>;
#elif defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
template <class T> struct is_neon_intrin_type : std::false_type {};
template <> struct is_neon_intrin_type<int8x16_t>   : std::true_type {};
template <> struct is_neon_intrin_type<uint8x16_t>  : std::true_type {};
template <> struct is_neon_intrin_type<int16x8_t>   : std::true_type {};
template <> struct is_neon_intrin_type<uint16x8_t>  : std::true_type {};
template <> struct is_neon_intrin_type<int32x4_t>   : std::true_type {};
template <> struct is_neon_intrin_type<uint32x4_t>  : std::true_type {};
template <> struct is_neon_intrin_type<int64x2_t>   : std::true_type {};
template <> struct is_neon_intrin_type<uint64x2_t>  : std::true_type {};
template <> struct is_neon_intrin_type<float32x4_t> : std::true_type {};
template <> struct is_neon_intrin_type<float64x2_t> : std::true_type {};

template <class T>
constexpr bool is_neon_intrin_type_v = is_neon_intrin_type<std::remove_cvref_t<T>>::value;
#  else
template <class T> struct is_neon_intrin_type : std::false_type {};

template <class T>
constexpr bool is_neon_intrin_type_v = false;
#  endif
#  if __RAZE_CUR_HAS_SVE
template <class T> struct is_sve_intrin_type : std::false_type {};
template <> struct is_sve_intrin_type<traits::sve_s8_t>  : std::true_type {};
template <> struct is_sve_intrin_type<traits::sve_u8_t>  : std::true_type {};
template <> struct is_sve_intrin_type<traits::sve_s16_t> : std::true_type {};
template <> struct is_sve_intrin_type<traits::sve_u16_t> : std::true_type {};
template <> struct is_sve_intrin_type<traits::sve_s32_t> : std::true_type {};
template <> struct is_sve_intrin_type<traits::sve_u32_t> : std::true_type {};
template <> struct is_sve_intrin_type<traits::sve_s64_t> : std::true_type {};
template <> struct is_sve_intrin_type<traits::sve_u64_t> : std::true_type {};
template <> struct is_sve_intrin_type<traits::sve_f32_t> : std::true_type {};
template <> struct is_sve_intrin_type<traits::sve_f64_t> : std::true_type {};

template <class T>
constexpr bool is_sve_intrin_type_v = is_sve_intrin_type<std::remove_cvref_t<T>>::value;
#  else
template <class T> struct is_sve_intrin_type : std::false_type {};

template <class T>
constexpr bool is_sve_intrin_type_v = false;
#  endif

template <class T>
struct is_intrin_type : std::bool_constant<
    is_sve_intrin_type<std::remove_cvref_t<T>>::value ||
    is_neon_intrin_type<std::remove_cvref_t<T>>::value> {};

template <class T>
constexpr bool is_intrin_type_v = is_intrin_type<T>::value;
#elif defined(raze_processor_power)
#  if RAZE_HAS_VMX_SUPPORT
template <class T> struct is_ppc_intrin_type : std::false_type {};
template <> struct is_ppc_intrin_type<traits::ppc_s8_t>  : std::true_type {};
template <> struct is_ppc_intrin_type<traits::ppc_u8_t>  : std::true_type {};
template <> struct is_ppc_intrin_type<traits::ppc_s16_t> : std::true_type {};
template <> struct is_ppc_intrin_type<traits::ppc_u16_t> : std::true_type {};
template <> struct is_ppc_intrin_type<traits::ppc_s32_t> : std::true_type {};
template <> struct is_ppc_intrin_type<traits::ppc_u32_t> : std::true_type {};
template <> struct is_ppc_intrin_type<traits::ppc_f32_t> : std::true_type {};
#    if RAZE_HAS_VSX_SUPPORT
template <> struct is_ppc_intrin_type<traits::ppc_s64_t> : std::true_type {};
template <> struct is_ppc_intrin_type<traits::ppc_u64_t> : std::true_type {};
template <> struct is_ppc_intrin_type<traits::ppc_f64_t> : std::true_type {};
#    endif

template <class T>
constexpr bool is_ppc_intrin_type_v = is_ppc_intrin_type<std::remove_cvref_t<T>>::value;
#  else
template <class T> struct is_ppc_intrin_type : std::false_type {};

template <class T>
constexpr bool is_ppc_intrin_type_v = false;
#  endif

template <class T>
struct is_intrin_type : std::bool_constant<is_ppc_intrin_type<std::remove_cvref_t<T>>::value> {};

template <class T>
constexpr bool is_intrin_type_v = is_intrin_type<T>::value;
#elif defined(raze_processor_riscv)
#  if RAZE_HAS_RVV_SUPPORT
template <class T> struct is_rvv_intrin_type : std::false_type {};
template <> struct is_rvv_intrin_type<traits::rvv_s8_t>  : std::true_type {};
template <> struct is_rvv_intrin_type<traits::rvv_u8_t>  : std::true_type {};
template <> struct is_rvv_intrin_type<traits::rvv_s16_t> : std::true_type {};
template <> struct is_rvv_intrin_type<traits::rvv_u16_t> : std::true_type {};
template <> struct is_rvv_intrin_type<traits::rvv_s32_t> : std::true_type {};
template <> struct is_rvv_intrin_type<traits::rvv_u32_t> : std::true_type {};
#    if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
template <> struct is_rvv_intrin_type<traits::rvv_s64_t> : std::true_type {};
template <> struct is_rvv_intrin_type<traits::rvv_u64_t> : std::true_type {};
#    endif
#    if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
template <> struct is_rvv_intrin_type<traits::rvv_f32_t> : std::true_type {};
#    endif
#    if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
template <> struct is_rvv_intrin_type<traits::rvv_f64_t> : std::true_type {};
#    endif

template <class T>
constexpr bool is_rvv_intrin_type_v = is_rvv_intrin_type<std::remove_cvref_t<T>>::value;
#  else
template <class T> struct is_rvv_intrin_type : std::false_type {};

template <class T>
constexpr bool is_rvv_intrin_type_v = false;
#  endif

template <class T>
struct is_intrin_type : std::bool_constant<is_rvv_intrin_type<std::remove_cvref_t<T>>::value> {};

template <class T>
constexpr bool is_intrin_type_v = is_intrin_type<T>::value;
#elif defined(raze_processor_wasm)
#  if RAZE_HAS_WASM_SIMD128_SUPPORT
template <class T> struct is_wasm_intrin_type : std::false_type {};
template <> struct is_wasm_intrin_type<traits::wasm_v128_t> : std::true_type {};

template <class T>
constexpr bool is_wasm_intrin_type_v = is_wasm_intrin_type<std::remove_cvref_t<T>>::value;
#  else
template <class T> struct is_wasm_intrin_type : std::false_type {};

template <class T>
constexpr bool is_wasm_intrin_type_v = false;
#  endif

template <class T>
struct is_intrin_type : std::bool_constant<is_wasm_intrin_type<std::remove_cvref_t<T>>::value> {};

template <class T>
constexpr bool is_intrin_type_v = is_intrin_type<T>::value;
#else
template <class T>
struct is_intrin_type : std::false_type {};

template <class T>
constexpr bool is_intrin_type_v = false;
#endif

#if defined(raze_processor_arm_64) || defined(raze_processor_power) || defined(raze_processor_riscv) || defined(raze_processor_wasm)
template <class T>
concept intrin_type = is_intrin_type<T>::value;
#else
template <class T>
concept intrin_type = is_intrin_type_v<T>;
#endif

template <class T>
concept arithmetic_type = std::is_arithmetic_v<T>;

template <class T>
concept raw_mask_type = intrin_type<T> || std::is_integral_v<T>;

template <class T>
concept intrin_or_arithmetic_type = intrin_type<T> || arithmetic_type<T>;

template <class T>
concept epi64 = ((std::is_signed_v<T> && !std::is_floating_point_v<T>) 
	|| std::is_pointer_v<T> || std::is_same_v<T, std::nullptr_t>) && sizeof(T) == 8;

template <class T>
concept epu64 = ((std::is_unsigned_v<T> && !std::is_floating_point_v<T>) 
	|| std::is_pointer_v<T> || std::is_same_v<T, std::nullptr_t>) && sizeof(T) == 8;

template <class T>
concept epi32 = ((std::is_signed_v<T> && !std::is_floating_point_v<T>) 
	|| std::is_pointer_v<T> || std::is_same_v<T, std::nullptr_t>) && sizeof(T) == 4;

template <class T>
concept epu32 = ((std::is_unsigned_v<T> && !std::is_floating_point_v<T>)
	|| std::is_pointer_v<T> || std::is_same_v<T, std::nullptr_t>) && sizeof(T) == 4;

template <class T>
concept epi16 = sizeof(T) == 2 && std::is_signed_v<T> && !std::is_floating_point_v<T>;

template <class T>
concept epu16 = sizeof(T) == 2 && std::is_unsigned_v<T> && !std::is_floating_point_v<T>;

template <class T>
concept epi8  = sizeof(T) == 1 && std::is_signed_v<T> && !std::is_floating_point_v<T>;

template <class T>
concept epu8  = sizeof(T) == 1 && std::is_unsigned_v<T> && !std::is_floating_point_v<T>;

template <class T>
concept pd = sizeof(T) == 8 && traits::is_any_of_v<T, f64, long double>;

template <class T>
concept ps = sizeof(T) == 4 && std::is_same_v<T, f32>;

template <arch::ISA ISA>
concept has_sse2 = arch::is_x86_isa<ISA> && static_cast<int>(ISA) >= static_cast<int>(arch::ISA::SSE2);

template <arch::ISA ISA>
concept has_sse3 = arch::is_x86_isa<ISA> && static_cast<int>(ISA) >= static_cast<int>(arch::ISA::SSE3);

template <arch::ISA ISA>
concept has_ssse3 = arch::is_x86_isa<ISA> && static_cast<int>(ISA) >= static_cast<int>(arch::ISA::SSSE3);

template <arch::ISA ISA>
concept has_sse41 = arch::is_x86_isa<ISA> && static_cast<int>(ISA) >= static_cast<int>(arch::ISA::SSE41);

template <arch::ISA ISA>
concept has_sse42 = arch::is_x86_isa<ISA> && static_cast<int>(ISA) >= static_cast<int>(arch::ISA::SSE42);

template <arch::ISA ISA>
concept has_avx = arch::is_x86_isa<ISA> && static_cast<int>(ISA) >= static_cast<int>(arch::ISA::AVX);

template <arch::ISA ISA>
concept has_fma3 = arch::is_x86_isa<ISA> && (static_cast<int>(ISA) == static_cast<int>(arch::ISA::FMA3)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX2FMA3)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX2FASTBMI2)
    || static_cast<int>(ISA) >= static_cast<int>(arch::ISA::AVX512F));

template <arch::ISA ISA>
concept has_avx2 = arch::is_x86_isa<ISA> && static_cast<int>(ISA) >= static_cast<int>(arch::ISA::AVX2);

template <arch::ISA ISA> 
concept has_avx512f = arch::is_x86_isa<ISA> && static_cast<int>(ISA) >= static_cast<int>(arch::ISA::AVX512F);

template <arch::ISA ISA>
concept has_avx512vbmi = arch::is_x86_isa<ISA> && (static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMIDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMIVLDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMIVL) 
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2DQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2VLDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2VL));

template <arch::ISA ISA>
concept has_avx512vbmi2 = arch::is_x86_isa<ISA> && (static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2DQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2VLDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2VL));

template <arch::ISA ISA>
concept has_avx512bw = arch::is_x86_isa<ISA> && (static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512BW)
	|| static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512BWDQ)
	|| static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VLBWDQ)
	|| static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VLBW)
    || has_avx512vbmi<ISA> || has_avx512vbmi2<ISA>);

template <arch::ISA ISA>
concept has_avx512dq = arch::is_x86_isa<ISA> && (static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512DQ)
	|| static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512BWDQ)
	|| static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VLBWDQ)
	|| static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VLDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMIDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2DQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMIVLDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2VLDQ));

template <arch::ISA ISA>
concept has_avx512vl = arch::is_x86_isa<ISA> && (static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VLDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMIVLDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2VLDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VLF)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VLBW)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VLBWDQ)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMIVL)
    || static_cast<int>(ISA) == static_cast<int>(arch::ISA::AVX512VBMI2VL));

#if defined(__BMI__)
#  define __RAZE_COMPILER_HAS_BMI1 1
#else
#  define __RAZE_COMPILER_HAS_BMI1 0
#endif

#if defined(__BMI2__)
#  define __RAZE_COMPILER_HAS_BMI2 1
#else
#  define __RAZE_COMPILER_HAS_BMI2 0
#endif

#if defined(RAZE_TARGET_BMI1_OVERRIDE)
constexpr inline bool __raze_cur_has_bmi1 = RAZE_TARGET_BMI1_OVERRIDE;
#else
constexpr inline bool __raze_cur_has_bmi1 = __RAZE_COMPILER_HAS_BMI1;
#endif

#if defined(RAZE_TARGET_BMI2_OVERRIDE)
constexpr inline bool __raze_cur_has_bmi2 = RAZE_TARGET_BMI2_OVERRIDE;
#else
constexpr inline bool __raze_cur_has_bmi2 = __RAZE_COMPILER_HAS_BMI2;
#endif

#if defined(RAZE_TARGET_FAST_BMI2_OVERRIDE)
constexpr inline bool __raze_cur_has_fast_bmi2 = RAZE_TARGET_FAST_BMI2_OVERRIDE;
#else
constexpr inline bool __raze_cur_has_fast_bmi2 = (RAZE_HAS_FAST_BMI2_SUPPORT != 0);
#endif

#undef __RAZE_COMPILER_HAS_BMI1
#undef __RAZE_COMPILER_HAS_BMI2

template <arch::ISA ISA>
concept has_bmi1 = has_avx2<ISA> && __raze_cur_has_bmi1;

template <arch::ISA ISA>
concept has_bmi2 = has_avx2<ISA> && __raze_cur_has_bmi2;

template <arch::ISA ISA>
concept has_fast_bmi2 =
#if defined(raze_cpp_msvc_only)
    (ISA == arch::ISA::AVX2FASTBMI2 || has_avx512f<ISA> || (has_bmi2<ISA> && __raze_cur_has_fast_bmi2));
#else
    has_bmi2<ISA> && (ISA == arch::ISA::AVX2FASTBMI2 || has_avx512f<ISA> || __raze_cur_has_fast_bmi2);
#endif

template <arch::ISA ISA>
concept has_neon = (RAZE_HAS_NEON_SUPPORT != 0) && arch::is_arm_neon_isa<ISA>;

template <arch::ISA ISA>
concept has_sve = (RAZE_SVE_VECTOR_BITS > 0) && arch::is_arm_sve_isa<ISA>;

template <arch::ISA ISA>
concept has_sve2 = (RAZE_SVE_VECTOR_BITS > 0) && (ISA == arch::ISA::SVE2 || ISA == arch::ISA::SME);

template <arch::ISA ISA>
concept has_vmx = (RAZE_HAS_VMX_SUPPORT != 0) && arch::is_ppc_vmx_isa<ISA>;

template <arch::ISA ISA>
concept has_vsx = (RAZE_HAS_VSX_SUPPORT != 0) && arch::is_ppc_vsx_isa<ISA>;

template <arch::ISA ISA>
concept has_vsx_p8 = (RAZE_HAS_VSX_SUPPORT != 0) &&
    (ISA == arch::ISA::VSX_P8 || ISA == arch::ISA::VSX_P9 || ISA == arch::ISA::VSX_P10);

template <arch::ISA ISA>
concept has_vsx_p9 = (RAZE_HAS_VSX_SUPPORT != 0) &&
    (ISA == arch::ISA::VSX_P9 || ISA == arch::ISA::VSX_P10);

template <arch::ISA ISA>
concept has_vsx_p10 = (RAZE_HAS_VSX_SUPPORT != 0) &&
    (ISA == arch::ISA::VSX_P10);

template <arch::ISA ISA>
concept has_rvv = (RAZE_HAS_RVV_SUPPORT != 0) && arch::is_riscv_isa<ISA>;

template <arch::ISA ISA>
concept has_rvv_b = (RAZE_HAS_RVV_SUPPORT != 0) && (ISA == arch::ISA::RVV10_B);

template <arch::ISA ISA>
concept has_wasm_simd128 = (RAZE_HAS_WASM_SIMD128_SUPPORT != 0) && arch::is_wasm_simd128_isa<ISA>;

template <arch::ISA ISA>
concept has_wasm_relaxed_simd = (RAZE_HAS_WASM_RELAXED_SIMD_SUPPORT != 0) && arch::is_wasm_relaxed_isa<ISA>;

template <arch::ISA ISA>
constexpr inline u32 max_isa_width_v =
    has_avx512f<ISA> ? 512 :
    has_avx<ISA> ? 256 :
    has_sse2<ISA> ? 128 :
    has_sve<ISA> ? arch::arm_sve_bits :
    has_neon<ISA> ? 128 :
    has_vmx<ISA> ? 128 :
    has_rvv<ISA> ? arch::riscv_rvv_bits :
    has_wasm_simd128<ISA> ? 128 : 0;

__RAZE_VX_NAMESPACE_END
#endif
