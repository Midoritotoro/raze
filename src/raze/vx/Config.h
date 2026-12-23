#ifndef RAZE_GUARD_SRC_RAZE_VX_CONFIG_H_
#define RAZE_GUARD_SRC_RAZE_VX_CONFIG_H_
#include <src/raze/RazeNamespace.h>
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/compatibility/SimdCompatibility.h>

#if !defined(RAZE_HAS_SSE2_SUPPORT) 
#  if defined(__SSE2__)
#    define RAZE_HAS_SSE2_SUPPORT 1
#  else
#    define RAZE_HAS_SSE2_SUPPORT 0
#  endif // defined(__SSE2__)
#endif // !defined(RAZE_HAS_SSE2_SUPPORT)

#if !defined(RAZE_HAS_SSE3_SUPPORT) 
#  if defined(__SSE3__)
#    define RAZE_HAS_SSE3_SUPPORT 1
#  else
#    define RAZE_HAS_SSE3_SUPPORT 0
#  endif // defined(__SSE3__)
#endif // !defined(RAZE_HAS_SSE3_SUPPORT)

#if !defined(RAZE_HAS_SSSE3_SUPPORT) 
#  if defined(__SSSE3__)
#    define RAZE_HAS_SSSE3_SUPPORT 1
#  else
#    define RAZE_HAS_SSSE3_SUPPORT 0
#  endif // defined(__SSSE3__)
#endif // !defined(RAZE_HAS_SSSE3_SUPPORT)

#if !defined(RAZE_HAS_SSE41_SUPPORT) 
#  if defined(__SSE4_1__)
#    define RAZE_HAS_SSE41_SUPPORT 1
#  else 
#    define RAZE_HAS_SSE41_SUPPORT 0
#  endif // defined(__SSE4_1__)
#endif // !defined(RAZE_HAS_SSE41_SUPPORT)

#if !defined(RAZE_HAS_SSE42_SUPPORT) 
#  if defined(__SSE4_2__)
#    define RAZE_HAS_SSE42_SUPPORT 1
#  else
#    define RAZE_HAS_SSE42_SUPPORT 0
#  endif // defined(__SSE4_2__)
#endif // !defined(RAZE_HAS_SSE42_SUPPORT)

#if !defined(RAZE_HAS_AVX_SUPPORT) 
#  if defined(__AVX__)
#    define RAZE_HAS_AVX_SUPPORT 1
#  else
#    define RAZE_HAS_AVX_SUPPORT 0
#  endif // defined(__AVX__)
#endif // !defined(RAZE_HAS_AVX_SUPPORT)

#if !defined(RAZE_HAS_AVX2_SUPPORT) 
#  if defined(__AVX2__)
#    define RAZE_HAS_AVX2_SUPPORT 1
#  else 
#    define RAZE_HAS_AVX2_SUPPORT 0
#  endif // defined(__AVX2__)
#endif // !defined(RAZE_HAS_AVX2_SUPPORT)

#if !defined(RAZE_HAS_FMA3_SUPPORT)
#  if defined(__FMA__)
#    define RAZE_HAS_FMA3_SUPPORT 1 
#  else
#    define RAZE_HAS_FMA3_SUPPORT 0
#  endif // defined(__FMA3__)
#endif // !defined(RAZE_HAS_FMA3_SUPPORT)

#if !defined(RAZE_HAS_AVX512F_SUPPORT) 
#  if defined(__AVX512F__)
#    define RAZE_HAS_AVX512F_SUPPORT 1
#  else 
#    define RAZE_HAS_AVX512F_SUPPORT 0
#  endif // defined(__AVX512F__)
#endif // !defined(RAZE_HAS_AVX512F_SUPPORT)

#if !defined(RAZE_HAS_AVX512BW_SUPPORT) 
#  if defined(__AVX512BW__)
#    define RAZE_HAS_AVX512BW_SUPPORT 1
#  else 
#    define RAZE_HAS_AVX512BW_SUPPORT 0
#  endif // defined(__AVX512BW__)
#endif // !defined(RAZE_HAS_AVX512BW_SUPPORT)

#if !defined(RAZE_HAS_AVX512CD_SUPPORT) 
#  if defined(__AVX512CD__)
#    define RAZE_HAS_AVX512CD_SUPPORT 1
#  else 
#    define RAZE_HAS_AVX512CD_SUPPORT 0
#  endif // defined(__AVX512CD__)
#endif // !defined(RAZE_HAS_AVX512CD_SUPPORT)

#if !defined(RAZE_HAS_AVX512DQ_SUPPORT) 
#  if defined(__AVX512DQ__)
#    define RAZE_HAS_AVX512DQ_SUPPORT 1
#  else 
#    define RAZE_HAS_AVX512DQ_SUPPORT 0
#  endif // defined(__AVX512DQ__)
#endif // !defined(RAZE_HAS_AVX512DQ_SUPPORT)

#if !defined(RAZE_HAS_AVX512VL_SUPPORT) 
#  if defined(__AVX512VL__)
#    define RAZE_HAS_AVX512VL_SUPPORT 1
#  else 
#    define RAZE_HAS_AVX512VL_SUPPORT 0
#  endif // defined(__AVX512VL__)
#endif // !defined(RAZE_HAS_AVX512VL_SUPPORT)

#if !defined(RAZE_HAS_AVX512VBMI_SUPPORT) 
#  if defined(__AVX512VBMI__)
#    define RAZE_HAS_AVX512VBMI_SUPPORT 1
#  else 
#    define RAZE_HAS_AVX512VBMI_SUPPORT 0
#  endif // defined(__AVX512VBMI__)
#endif // !defined(RAZE_HAS_AVX512VBMI_SUPPORT)

#if !defined(RAZE_HAS_AVX512VBMI2_SUPPORT) 
#  if defined(__AVX512VBMI2__)
#    define RAZE_HAS_AVX512VBMI2_SUPPORT 1
#  else 
#    define RAZE_HAS_AVX512VBMI2_SUPPORT 0
#  endif // defined(__AVX512VBMI2__)
#endif // !defined(RAZE_HAS_AVX512VBMI2_SUPPORT)

#if RAZE_HAS_AVX512VBMI2_SUPPORT && !RAZE_HAS_AVX512VBMI_SUPPORT
#  error "RAZE: inconsistent AVX-512 VBMI feature detection: VBMI2 is enabled but VBMI is not"
#endif

#if !defined(RAZE_HAS_FAST_BMI2_SUPPORT)
#  if defined(__RAZE_SLOW_BMI2) && (__RAZE_SLOW_BMI2 != 0)
#    define RAZE_HAS_FAST_BMI2_SUPPORT 0
#  elif defined(__BMI2__) && (RAZE_HAS_AVX512F_SUPPORT || \
        defined(__core_avx2__) || defined(__skylake__) || defined(__skylake_avx512__) || \
        defined(__cannonlake__) || defined(__icelake_client__) || defined(__icelake_server__) || \
        defined(__cascadelake__) || defined(__cooperlake__) || defined(__tigerlake__) || \
        defined(__sapphirerapids__) || defined(__alderlake__) || defined(__rocketlake__) || \
        defined(__raptorlake__) || defined(__meteorlake__) || defined(__arrowlake__) || \
        defined(__lunarlake__) || defined(__emeraldrapids__) || defined(__graniterapids__) || \
        defined(__sierraforest__) || defined(__grandridge__) || defined(__pantherlake__) || \
        defined(__znver3__) || defined(__znver4__) || defined(__znver5__))
#    define RAZE_HAS_FAST_BMI2_SUPPORT 1
#  else
#    define RAZE_HAS_FAST_BMI2_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_ERMS_SUPPORT)
#  if RAZE_HAS_AVX512F_SUPPORT || \
        defined(__core_avx2__) || defined(__haswell__) || defined(__broadwell__) || \
        defined(__skylake__) || defined(__skylake_avx512__) || defined(__cannonlake__) || \
        defined(__icelake_client__) || defined(__icelake_server__) || defined(__cascadelake__) || \
        defined(__cooperlake__) || defined(__tigerlake__) || defined(__sapphirerapids__) || \
        defined(__alderlake__) || defined(__rocketlake__) || defined(__raptorlake__) || \
        defined(__meteorlake__) || defined(__arrowlake__) || defined(__lunarlake__) || \
        defined(__emeraldrapids__) || defined(__graniterapids__) || defined(__sierraforest__) || \
        defined(__grandridge__) || defined(__pantherlake__) || \
        defined(__znver3__) || defined(__znver4__) || defined(__znver5__)
#    define RAZE_HAS_ERMS_SUPPORT 1
#  else
#    define RAZE_HAS_ERMS_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_FSRM_SUPPORT)
#  if defined(__icelake_client__) || defined(__icelake_server__) || defined(__tigerlake__) || \
        defined(__rocketlake__) || defined(__alderlake__) || defined(__raptorlake__) || \
        defined(__sapphirerapids__) || defined(__emeraldrapids__) || defined(__graniterapids__) || \
        defined(__meteorlake__) || defined(__arrowlake__) || defined(__lunarlake__) || \
        defined(__sierraforest__) || defined(__grandridge__) || defined(__pantherlake__) || \
        defined(__znver3__) || defined(__znver4__) || defined(__znver5__)
#    define RAZE_HAS_FSRM_SUPPORT 1
#  else
#    define RAZE_HAS_FSRM_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_FSRS_SUPPORT)
#  if defined(__sapphirerapids__) || defined(__emeraldrapids__) || defined(__graniterapids__) || \
        defined(__meteorlake__) || defined(__arrowlake__) || defined(__lunarlake__) || \
        defined(__sierraforest__) || defined(__grandridge__) || defined(__pantherlake__) || \
        defined(__znver4__) || defined(__znver5__)
#    define RAZE_HAS_FSRS_SUPPORT 1
#  else
#    define RAZE_HAS_FSRS_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_NEON_SUPPORT)
#  if defined(raze_processor_arm_64) && (defined(__ARM_NEON) || defined(__ARM_NEON__) || (defined(_M_ARM64) && defined(raze_cpp_msvc_only)))
#    define RAZE_HAS_NEON_SUPPORT 1
#  else
#    define RAZE_HAS_NEON_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_SVE_FIXED_VLEN)
#  if defined(raze_processor_arm_64) && defined(__ARM_FEATURE_SVE_BITS) && \
        (__ARM_FEATURE_SVE_BITS == 128 || __ARM_FEATURE_SVE_BITS == 256 || __ARM_FEATURE_SVE_BITS == 512 || \
         __ARM_FEATURE_SVE_BITS == 1024 || __ARM_FEATURE_SVE_BITS == 2048)
#    define RAZE_SVE_FIXED_VLEN 1
#  else
#    define RAZE_SVE_FIXED_VLEN 0
#  endif
#endif

#if !defined(RAZE_SVE_VECTOR_BITS)
#  if defined(raze_processor_arm_64) && defined(__ARM_FEATURE_SVE) && RAZE_SVE_FIXED_VLEN
#    define RAZE_SVE_VECTOR_BITS __ARM_FEATURE_SVE_BITS
#  elif defined(raze_processor_arm_64) && (defined(raze_cpp_gnu) || defined(raze_cpp_clang)) && \
         __has_include(<arm_sve.h>) && __has_include(<arm_neon_sve_bridge.h>)
#    define RAZE_SVE_VECTOR_BITS 128
#  else
#    define RAZE_SVE_VECTOR_BITS 0
#  endif
#endif

#if !defined(RAZE_HAS_SVE_SUPPORT)
#  if defined(raze_processor_arm_64) && defined(__ARM_FEATURE_SVE) && (RAZE_SVE_VECTOR_BITS > 0)
#    define RAZE_HAS_SVE_SUPPORT 1
#  else
#    define RAZE_HAS_SVE_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_SVE2_SUPPORT)
#  if defined(raze_processor_arm_64) && defined(__ARM_FEATURE_SVE2) && (RAZE_SVE_VECTOR_BITS > 0)
#    define RAZE_HAS_SVE2_SUPPORT 1
#  else
#    define RAZE_HAS_SVE2_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_VMX_SUPPORT)
#  if defined(raze_processor_power) && defined(__ALTIVEC__)
#    define RAZE_HAS_VMX_SUPPORT 1
#  else
#    define RAZE_HAS_VMX_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_VSX_SUPPORT)
#  if RAZE_HAS_VMX_SUPPORT && defined(__VSX__)
#    define RAZE_HAS_VSX_SUPPORT 1
#  else
#    define RAZE_HAS_VSX_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_VSX_P8_SUPPORT)
#  if RAZE_HAS_VSX_SUPPORT && (defined(_ARCH_PWR8) || defined(__POWER8_VECTOR__))
#    define RAZE_HAS_VSX_P8_SUPPORT 1
#  else
#    define RAZE_HAS_VSX_P8_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_VSX_P9_SUPPORT)
#  if RAZE_HAS_VSX_P8_SUPPORT && (defined(_ARCH_PWR9) || defined(__POWER9_VECTOR__))
#    define RAZE_HAS_VSX_P9_SUPPORT 1
#  else
#    define RAZE_HAS_VSX_P9_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_VSX_P10_SUPPORT)
#  if RAZE_HAS_VSX_P9_SUPPORT && (defined(_ARCH_PWR10) || defined(__POWER10_VECTOR__))
#    define RAZE_HAS_VSX_P10_SUPPORT 1
#  else
#    define RAZE_HAS_VSX_P10_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_RVV_VECTOR_BITS)
#  if defined(raze_processor_riscv) && defined(__riscv_vector)
#    if defined(__riscv_v_fixed_vlen) && \
        (__riscv_v_fixed_vlen == 128 || __riscv_v_fixed_vlen == 256 || __riscv_v_fixed_vlen == 512 || \
         __riscv_v_fixed_vlen == 1024 || __riscv_v_fixed_vlen == 2048)
#      define RAZE_RVV_VECTOR_BITS __riscv_v_fixed_vlen
#      define RAZE_RVV_FIXED_VLEN  1
#    elif defined(__riscv_v_min_vlen) && \
          (__riscv_v_min_vlen == 128 || __riscv_v_min_vlen == 256 || __riscv_v_min_vlen == 512 || \
           __riscv_v_min_vlen == 1024 || __riscv_v_min_vlen == 2048)
#      define RAZE_RVV_VECTOR_BITS __riscv_v_min_vlen
#      define RAZE_RVV_FIXED_VLEN  0
#    else
#      define RAZE_RVV_VECTOR_BITS 128
#      define RAZE_RVV_FIXED_VLEN  0
#    endif
#  else
#    define RAZE_RVV_VECTOR_BITS 0
#    define RAZE_RVV_FIXED_VLEN  0
#  endif
#elif !defined(RAZE_RVV_FIXED_VLEN)
#  define RAZE_RVV_FIXED_VLEN 0
#endif

#if !defined(RAZE_HAS_RVV_SUPPORT)
#  if defined(raze_processor_riscv) && defined(__riscv_vector) && (RAZE_RVV_VECTOR_BITS >= 128)
#    define RAZE_HAS_RVV_SUPPORT 1
#  else
#    define RAZE_HAS_RVV_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_RVV_B_SUPPORT)
#  if RAZE_HAS_RVV_SUPPORT && defined(__riscv_zba) && defined(__riscv_zbb)
#    define RAZE_HAS_RVV_B_SUPPORT 1
#  else
#    define RAZE_HAS_RVV_B_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_WASM_SIMD128_SUPPORT)
#  if defined(raze_processor_wasm) && defined(__wasm_simd128__)
#    define RAZE_HAS_WASM_SIMD128_SUPPORT 1
#  else
#    define RAZE_HAS_WASM_SIMD128_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_WASM_RELAXED_SIMD_SUPPORT)
#  if RAZE_HAS_WASM_SIMD128_SUPPORT && defined(__wasm_relaxed_simd__)
#    define RAZE_HAS_WASM_RELAXED_SIMD_SUPPORT 1
#  else
#    define RAZE_HAS_WASM_RELAXED_SIMD_SUPPORT 0
#  endif
#endif

#undef __RAZE_CUR_HAS_SVE
#undef __RAZE_CUR_HAS_SVE2
#undef __RAZE_CUR_HAS_RVV_B

#if defined(RAZE_TARGET_SVE_OVERRIDE)
#  define __RAZE_CUR_HAS_SVE RAZE_TARGET_SVE_OVERRIDE
#else
#  define __RAZE_CUR_HAS_SVE RAZE_HAS_SVE_SUPPORT
#endif

#if defined(RAZE_TARGET_SVE2_OVERRIDE)
#  define __RAZE_CUR_HAS_SVE2 RAZE_TARGET_SVE2_OVERRIDE
#else
#  define __RAZE_CUR_HAS_SVE2 RAZE_HAS_SVE2_SUPPORT
#endif

#if defined(RAZE_TARGET_RVV_B_OVERRIDE)
#  define __RAZE_CUR_HAS_RVV_B RAZE_TARGET_RVV_B_OVERRIDE
#else
#  define __RAZE_CUR_HAS_RVV_B RAZE_HAS_RVV_B_SUPPORT
#endif

__RAZE_VX_NAMESPACE_BEGIN

constexpr raze_always_inline arch::ISA target_isa() noexcept {
#if defined(RAZE_TARGET_ISA_OVERRIDE)
    return RAZE_TARGET_ISA_OVERRIDE;
#elif RAZE_HAS_AVX512VBMI2_SUPPORT && RAZE_HAS_AVX512VL_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT
    return arch::ISA::AVX512VBMI2VLDQ;
#elif RAZE_HAS_AVX512VBMI_SUPPORT && RAZE_HAS_AVX512VL_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT
    return arch::ISA::AVX512VBMIVLDQ;
#elif RAZE_HAS_AVX512VBMI2_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT
    return arch::ISA::AVX512VBMI2DQ;
#elif RAZE_HAS_AVX512VBMI_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT
    return arch::ISA::AVX512VBMIDQ;
#elif RAZE_HAS_AVX512VBMI2_SUPPORT && RAZE_HAS_AVX512VL_SUPPORT
    return arch::ISA::AVX512VBMI2VL;
#elif RAZE_HAS_AVX512VBMI_SUPPORT && RAZE_HAS_AVX512VL_SUPPORT
    return arch::ISA::AVX512VBMIVL;
#elif RAZE_HAS_AVX512VL_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT
    return arch::ISA::AVX512VLBWDQ;
#elif RAZE_HAS_AVX512VL_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT
    return arch::ISA::AVX512VLDQ;
#elif RAZE_HAS_AVX512VL_SUPPORT && RAZE_HAS_AVX512BW_SUPPORT
    return arch::ISA::AVX512VLBW;
#elif RAZE_HAS_AVX512VL_SUPPORT && RAZE_HAS_AVX512F_SUPPORT
    return arch::ISA::AVX512VLF;
#elif RAZE_HAS_AVX512BW_SUPPORT && RAZE_HAS_AVX512DQ_SUPPORT
    return arch::ISA::AVX512BWDQ;
#elif RAZE_HAS_AVX512VBMI2_SUPPORT
    return arch::ISA::AVX512VBMI2;
#elif RAZE_HAS_AVX512VBMI_SUPPORT
    return arch::ISA::AVX512VBMI;
#elif RAZE_HAS_AVX512DQ_SUPPORT
    return arch::ISA::AVX512DQ;
#elif RAZE_HAS_AVX512BW_SUPPORT
    return arch::ISA::AVX512BW;
#elif RAZE_HAS_AVX512F_SUPPORT
    return arch::ISA::AVX512F;
#elif RAZE_HAS_AVX2_SUPPORT && RAZE_HAS_FMA3_SUPPORT && RAZE_HAS_FAST_BMI2_SUPPORT
    return arch::ISA::AVX2FASTBMI2;
#elif RAZE_HAS_AVX2_SUPPORT && RAZE_HAS_FMA3_SUPPORT
    return arch::ISA::AVX2FMA3;
#elif RAZE_HAS_AVX2_SUPPORT
    return arch::ISA::AVX2;
#elif RAZE_HAS_FMA3_SUPPORT
    return arch::ISA::FMA3;
#elif RAZE_HAS_AVX_SUPPORT
    return arch::ISA::AVX;
#elif RAZE_HAS_SSE42_SUPPORT
    return arch::ISA::SSE42;
#elif RAZE_HAS_SSE41_SUPPORT
    return arch::ISA::SSE41;
#elif RAZE_HAS_SSSE3_SUPPORT
    return arch::ISA::SSSE3;
#elif RAZE_HAS_SSE3_SUPPORT
    return arch::ISA::SSE3;
#elif RAZE_HAS_SSE2_SUPPORT
    return arch::ISA::SSE2;
#elif RAZE_HAS_SVE2_SUPPORT
    return arch::ISA::SVE2;
#elif RAZE_HAS_SVE_SUPPORT
    return arch::ISA::SVE;
#elif RAZE_HAS_NEON_SUPPORT
    return arch::ISA::NEON;
#elif RAZE_HAS_VSX_P10_SUPPORT
    return arch::ISA::VSX_P10;
#elif RAZE_HAS_VSX_P9_SUPPORT
    return arch::ISA::VSX_P9;
#elif RAZE_HAS_VSX_P8_SUPPORT
    return arch::ISA::VSX_P8;
#elif RAZE_HAS_VSX_SUPPORT
    return arch::ISA::VSX;
#elif RAZE_HAS_VMX_SUPPORT
    return arch::ISA::VMX;
#elif RAZE_HAS_RVV_B_SUPPORT
    return arch::ISA::RVV10_B;
#elif RAZE_HAS_RVV_SUPPORT
    return arch::ISA::RVV10;
#elif RAZE_HAS_WASM_RELAXED_SIMD_SUPPORT
    return arch::ISA::WASM_RELAXED_SIMD;
#elif RAZE_HAS_WASM_SIMD128_SUPPORT
    return arch::ISA::WASM_SIMD128;
#else
    return arch::ISA::None;
#endif
}

__RAZE_VX_NAMESPACE_END
#endif
