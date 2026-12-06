#pragma once 

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/arch/ProcessorDetection.h>
#include <type_traits>


__RAZE_ARCH_NAMESPACE_BEGIN

enum class ISA : raze::uchar {
	None, SSE, SSE2, SSE3, SSSE3, SSE41, SSE42,
	AVX, FMA3, AVX2,
	AVX2FMA3,			// AXV2 + FMA3
	AVX512F, AVX512BW, AVX512DQ,
	AVX512BWDQ,			// AVX512BW + AVX512DQ
	AVX512VLBWDQ,		// AVX512VL + AVX512BW + AVX512DQ
	AVX512VLDQ,			// AVX512VL + AVX512DQ
	AVX512VLBW,			// AVX512VL + AVX512BW
	AVX512VLF,			// AVX512VL + AVX512F
	AVX512VBMI,			// AVX512VBMI + AVX512BW
	AVX512VBMI2,		// AVX512VBMI2 + AVX512BW
	AVX512VBMIVL,		// AVX512VBMI + AVX512VL
	AVX512VBMI2VL,		// AVX512VBMI2 + AVX512VL
	AVX512VBMIDQ,		// AVX512VBMI + AVX512BW + AVX512DQ
	AVX512VBMI2DQ,		// AVX512VBMI2 + AVX512BW + AVX512DQ
	AVX512VBMIVLDQ,		// AVX512VBMI + AVX512BW + AVX512DQ + AVX512VL
	AVX512VBMI2VLDQ,	// AVX512VBMI2 + AVX512BW + AVX512DQ + AVX512VL
	NEON, NEON_DOT, SVE, SVE2, SVE128, SVE256, SVE512, SVE1024, SVE2048, SME,
	VMX, VSX, VSX_P8, VSX_P9, VSX_P10,
	RVV10, RVV10_B
};

template <ISA Feature, ISA Candidate, class	Enable = void>
struct is_in_list_helper:
	std::false_type
{};

template <ISA Feature, ISA Candidate>
struct is_in_list_helper<Feature, Candidate, std::enable_if_t<(Feature == Candidate)>>:
	std::true_type
{};

template <ISA Feature, ISA ... List>
struct contains {
	static constexpr bool value = (is_in_list_helper<Feature, List>::value || ...);
};

#define __xmm_features arch::ISA::SSE, arch::ISA::SSE2, arch::ISA::SSE3, arch::ISA::SSSE3, arch::ISA::SSE41, arch::ISA::SSE42
#define __ymm_features arch::ISA::AVX, arch::ISA::AVX2, arch::ISA::AVX2FMA3, arch::ISA::FMA3
#define __zmm_features arch::ISA::AVX512F, arch::ISA::AVX512BW, arch::ISA::AVX512BWDQ, \
	arch::ISA::AVX512DQ, arch::ISA::AVX512VLDQ, arch::ISA::AVX512VLBW, arch::ISA::AVX512VLF, \
	arch::ISA::AVX512VLBWDQ, arch::ISA::AVX512VBMI, arch::ISA::AVX512VBMI2, arch::ISA::AVX512VBMIDQ,\
	arch::ISA::AVX512VBMI2DQ, arch::ISA::AVX512VBMIVL, arch::ISA::AVX512VBMI2VL, arch::ISA::AVX512VBMIVLDQ, arch::ISA::AVX512VBMI2VLDQ

template <arch::ISA ISA> 
constexpr inline bool is_xmm_v = contains<ISA, __xmm_features>::value;

template <arch::ISA ISA>
constexpr inline bool is_ymm_v = contains<ISA, __ymm_features>::value;

template <arch::ISA ISA>
constexpr inline bool is_zmm_v = contains<ISA, __zmm_features>::value;

template <ISA Feature>
constexpr inline bool is_x86_isa =
	static_cast<int>(Feature) >= static_cast<int>(ISA::SSE) &&
	static_cast<int>(Feature) <= static_cast<int>(ISA::AVX512VBMI2VLDQ);

template <ISA Feature>
constexpr inline bool is_arm_sve_isa =
	Feature == ISA::SVE || Feature == ISA::SVE2 ||
	Feature == ISA::SVE128 || Feature == ISA::SVE256 ||
	Feature == ISA::SVE512 || Feature == ISA::SVE1024 ||
	Feature == ISA::SVE2048 || Feature == ISA::SME;

template <ISA Feature>
constexpr inline bool is_arm_neon_isa =
	Feature == ISA::NEON || Feature == ISA::NEON_DOT || is_arm_sve_isa<Feature>;

template <ISA Feature>
constexpr inline bool is_arm_isa = is_arm_neon_isa<Feature>;

template <ISA Feature>
constexpr inline bool is_ppc_vmx_isa =
	Feature == ISA::VMX || Feature == ISA::VSX ||
	Feature == ISA::VSX_P8 || Feature == ISA::VSX_P9 || Feature == ISA::VSX_P10;

template <ISA Feature>
constexpr inline bool is_ppc_vsx_isa =
	Feature == ISA::VSX || Feature == ISA::VSX_P8 ||
	Feature == ISA::VSX_P9 || Feature == ISA::VSX_P10;

template <ISA Feature>
constexpr inline bool is_ppc_isa = is_ppc_vmx_isa<Feature>;

template <ISA Feature>
constexpr inline bool is_riscv_isa = Feature == ISA::RVV10 || Feature == ISA::RVV10_B;

#if defined(raze_processor_arm_64) && defined(__ARM_FEATURE_SVE) && defined(__ARM_FEATURE_SVE_BITS) && \
    (__ARM_FEATURE_SVE_BITS == 128 || __ARM_FEATURE_SVE_BITS == 256 || __ARM_FEATURE_SVE_BITS == 512 || \
     __ARM_FEATURE_SVE_BITS == 1024 || __ARM_FEATURE_SVE_BITS == 2048)
constexpr inline u32 arm_sve_bits = __ARM_FEATURE_SVE_BITS;
#else
constexpr inline u32 arm_sve_bits = 0;
#endif

constexpr u32 arm_sve_width_of(ISA isa) noexcept {
	switch (isa) {
		case ISA::SVE128:  return 128;
		case ISA::SVE256:  return 256;
		case ISA::SVE512:  return 512;
		case ISA::SVE1024: return 1024;
		case ISA::SVE2048: return 2048;
		case ISA::SVE:
		case ISA::SVE2:
		case ISA::SME:     return arm_sve_bits;
		default:           return 0;
	}
}

__RAZE_ARCH_NAMESPACE_END
