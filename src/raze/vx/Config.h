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

#if !defined(RAZE_HAS_NEON_SUPPORT)
#  if defined(raze_processor_arm_64) && (defined(__ARM_NEON) || defined(__ARM_NEON__) || (defined(_M_ARM64) && defined(raze_cpp_msvc_only)))
#    define RAZE_HAS_NEON_SUPPORT 1
#  else
#    define RAZE_HAS_NEON_SUPPORT 0
#  endif
#endif

#if !defined(__RAZE_STATIC_SVE_VECTOR_BITS)
#  if defined(raze_processor_arm_64) && defined(__ARM_FEATURE_SVE) && defined(__ARM_FEATURE_SVE_BITS) && \
        (__ARM_FEATURE_SVE_BITS == 128 || __ARM_FEATURE_SVE_BITS == 256 || __ARM_FEATURE_SVE_BITS == 512 || \
         __ARM_FEATURE_SVE_BITS == 1024 || __ARM_FEATURE_SVE_BITS == 2048)
#    define __RAZE_STATIC_SVE_VECTOR_BITS __ARM_FEATURE_SVE_BITS
#  else
#    define __RAZE_STATIC_SVE_VECTOR_BITS 0
#  endif
#endif

#if !defined(__RAZE_STATIC_HAS_SVE_SUPPORT)
#  if defined(raze_processor_arm_64) && defined(__ARM_FEATURE_SVE) && (__RAZE_STATIC_SVE_VECTOR_BITS > 0)
#    define __RAZE_STATIC_HAS_SVE_SUPPORT 1
#  else
#    define __RAZE_STATIC_HAS_SVE_SUPPORT 0
#  endif
#endif

#if !defined(__RAZE_STATIC_HAS_SVE2_SUPPORT)
#  if defined(raze_processor_arm_64) && defined(__ARM_FEATURE_SVE2) && (__RAZE_STATIC_SVE_VECTOR_BITS > 0)
#    define __RAZE_STATIC_HAS_SVE2_SUPPORT 1
#  else
#    define __RAZE_STATIC_HAS_SVE2_SUPPORT 0
#  endif
#endif

#if defined(RAZE_TARGET_SVE_BITS_OVERRIDE)
#  undef  RAZE_SVE_VECTOR_BITS
#  define RAZE_SVE_VECTOR_BITS RAZE_TARGET_SVE_BITS_OVERRIDE
#  undef  RAZE_HAS_SVE_SUPPORT
#  define RAZE_HAS_SVE_SUPPORT (RAZE_SVE_VECTOR_BITS > 0)
#  undef  RAZE_HAS_SVE2_SUPPORT
#  if defined(RAZE_TARGET_SVE2_OVERRIDE)
#    define RAZE_HAS_SVE2_SUPPORT (RAZE_TARGET_SVE2_OVERRIDE && (RAZE_SVE_VECTOR_BITS > 0))
#  else
#    define RAZE_HAS_SVE2_SUPPORT 0
#  endif
#else
#  if !defined(RAZE_SVE_VECTOR_BITS)
#    define RAZE_SVE_VECTOR_BITS __RAZE_STATIC_SVE_VECTOR_BITS
#  endif
#  if !defined(RAZE_HAS_SVE_SUPPORT)
#    define RAZE_HAS_SVE_SUPPORT __RAZE_STATIC_HAS_SVE_SUPPORT
#  endif
#  if !defined(RAZE_HAS_SVE2_SUPPORT)
#    define RAZE_HAS_SVE2_SUPPORT __RAZE_STATIC_HAS_SVE2_SUPPORT
#  endif
#endif

#if !defined(RAZE_HAS_VMX_SUPPORT)
#  if defined(__ALTIVEC__)
#    define RAZE_HAS_VMX_SUPPORT 1
#  else
#    define RAZE_HAS_VMX_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_VSX_SUPPORT)
#  if defined(__VSX__)
#    define RAZE_HAS_VSX_SUPPORT 1
#  else
#    define RAZE_HAS_VSX_SUPPORT 0
#  endif
#endif

#if !defined(RAZE_HAS_RVV_SUPPORT)
#  if defined(__riscv_vector)
#    define RAZE_HAS_RVV_SUPPORT 1
#  else
#    define RAZE_HAS_RVV_SUPPORT 0
#  endif
#endif

__RAZE_VX_NAMESPACE_BEGIN

constexpr raze_always_inline u32 target_sve_bits() noexcept {
#if defined(RAZE_TARGET_SVE_BITS_OVERRIDE)
    return RAZE_TARGET_SVE_BITS_OVERRIDE;
#else
    return RAZE_SVE_VECTOR_BITS;
#endif
}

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
#elif RAZE_HAS_VSX_SUPPORT
    return arch::ISA::VSX;
#elif RAZE_HAS_VMX_SUPPORT
    return arch::ISA::VMX;
#elif RAZE_HAS_RVV_SUPPORT
    return arch::ISA::RVV10;
#else
    return arch::ISA::None;
#endif
}

__RAZE_VX_NAMESPACE_END
#endif
