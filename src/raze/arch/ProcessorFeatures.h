#pragma once

#include <array>
#include <cstring>

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/arch/CpuId.h>
#include <src/raze/arch/ProcessorDetection.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/compatibility/Nodiscard.h>

#if (defined(raze_processor_arm_64) || defined(raze_processor_power)) && defined(__linux__)
#  include <sys/auxv.h>
#  if defined(raze_processor_arm_64)
#    if !defined(HWCAP_SVE)
#      define HWCAP_SVE (1UL << 22)
#    endif
#    if !defined(HWCAP2_SVE2)
#      define HWCAP2_SVE2 (1UL << 1)
#    endif
#  endif
#  if defined(raze_processor_power)
#    if !defined(PPC_FEATURE_HAS_ALTIVEC)
#      define PPC_FEATURE_HAS_ALTIVEC 0x10000000UL
#    endif
#    if !defined(PPC_FEATURE_HAS_VSX)
#      define PPC_FEATURE_HAS_VSX     0x00000080UL
#    endif
#    if !defined(PPC_FEATURE2_ARCH_2_07)
#      define PPC_FEATURE2_ARCH_2_07  0x80000000UL
#    endif
#    if !defined(PPC_FEATURE2_ARCH_3_00)
#      define PPC_FEATURE2_ARCH_3_00  0x00800000UL
#    endif
#    if !defined(PPC_FEATURE2_ARCH_3_1)
#      define PPC_FEATURE2_ARCH_3_1   0x00040000UL
#    endif
#  endif
#endif

__RAZE_ARCH_NAMESPACE_BEGIN

enum class features : u8 {
    ERMS, SSE, SSE2, SSE3, SSSE3, SSE41, SSE42, AVX, AVX2, FMA3,
    AVX512F, AVX512BW, AVX512PF, AVX512ER, AVX512CD, AVX512VL,
    AVX512DQ, AVX512VBMI, AVX512VBMI2, POPCNT, BMI1, BMI2, LZCNT,
    NEON, SVE, SVE2, VMX, VSX, VSX_P8, VSX_P9, VSX_P10, UNKNOWN
};

consteval u32 feature_mask_of(ISA isa) noexcept {
    constexpr auto bit = [](features f) constexpr noexcept -> u32 {
        return 1u << static_cast<u32>(f);
    };

    switch (isa) {
        case ISA::SSE:            return bit(features::SSE);
        case ISA::SSE2:           return bit(features::SSE2);
        case ISA::SSE3:           return bit(features::SSE3);
        case ISA::SSSE3:          return bit(features::SSSE3);
        case ISA::SSE41:          return bit(features::SSE41);
        case ISA::SSE42:          return bit(features::SSE42);
        case ISA::AVX:            return bit(features::AVX);
        case ISA::FMA3:           return bit(features::FMA3);
        case ISA::AVX2:           return bit(features::AVX2);
        case ISA::AVX2FMA3:       return bit(features::AVX2) | bit(features::FMA3);
        case ISA::AVX512F:        return bit(features::AVX512F);
        case ISA::AVX512BW:       return bit(features::AVX512F) | bit(features::AVX512BW);
        case ISA::AVX512DQ:       return bit(features::AVX512F) | bit(features::AVX512DQ);
        case ISA::AVX512BWDQ:     return bit(features::AVX512F) | bit(features::AVX512BW) | bit(features::AVX512DQ);
        case ISA::AVX512VLF:      return bit(features::AVX512F) | bit(features::AVX512VL);
        case ISA::AVX512VLBW:     return bit(features::AVX512F) | bit(features::AVX512VL) | bit(features::AVX512BW);
        case ISA::AVX512VLDQ:     return bit(features::AVX512F) | bit(features::AVX512VL) | bit(features::AVX512DQ);
        case ISA::AVX512VLBWDQ:   return bit(features::AVX512F) | bit(features::AVX512VL) | bit(features::AVX512BW) | bit(features::AVX512DQ);
        case ISA::AVX512VBMI:     return bit(features::AVX512F) | bit(features::AVX512BW) | bit(features::AVX512VBMI);
        case ISA::AVX512VBMI2:    return bit(features::AVX512F) | bit(features::AVX512BW) | bit(features::AVX512VBMI) | bit(features::AVX512VBMI2);
        case ISA::AVX512VBMIDQ:   return bit(features::AVX512F) | bit(features::AVX512BW) | bit(features::AVX512DQ) | bit(features::AVX512VBMI);
        case ISA::AVX512VBMI2DQ:  return bit(features::AVX512F) | bit(features::AVX512BW) | bit(features::AVX512DQ) | bit(features::AVX512VBMI) | bit(features::AVX512VBMI2);
        case ISA::AVX512VBMIVL:   return bit(features::AVX512F) | bit(features::AVX512BW) | bit(features::AVX512VL) | bit(features::AVX512VBMI);
        case ISA::AVX512VBMI2VL:  return bit(features::AVX512F) | bit(features::AVX512BW) | bit(features::AVX512VL) | bit(features::AVX512VBMI) | bit(features::AVX512VBMI2);
        case ISA::AVX512VBMIVLDQ: return bit(features::AVX512F) | bit(features::AVX512BW) | bit(features::AVX512VL) | bit(features::AVX512DQ) | bit(features::AVX512VBMI);
        case ISA::AVX512VBMI2VLDQ:return bit(features::AVX512F) | bit(features::AVX512BW) | bit(features::AVX512VL) | bit(features::AVX512DQ) | bit(features::AVX512VBMI) | bit(features::AVX512VBMI2);
        case ISA::NEON:
        case ISA::NEON_DOT:       return bit(features::NEON);
        case ISA::SVE:            return bit(features::NEON) | bit(features::SVE);
        case ISA::SVE2:           return bit(features::NEON) | bit(features::SVE) | bit(features::SVE2);
        case ISA::VMX:            return bit(features::VMX);
        case ISA::VSX:            return bit(features::VMX) | bit(features::VSX);
        case ISA::VSX_P8:         return bit(features::VMX) | bit(features::VSX) | bit(features::VSX_P8);
        case ISA::VSX_P9:         return bit(features::VMX) | bit(features::VSX) | bit(features::VSX_P8) | bit(features::VSX_P9);
        case ISA::VSX_P10:        return bit(features::VMX) | bit(features::VSX) | bit(features::VSX_P8) | bit(features::VSX_P9) | bit(features::VSX_P10);
        default:                  return bit(features::UNKNOWN);
    }
}

consteval features feature_of(ISA isa) noexcept {
    switch (isa) {
        case ISA::SSE: return features::SSE;
        case ISA::SSE2: return features::SSE2;
        case ISA::SSE3: return features::SSE3;
        case ISA::SSSE3: return features::SSSE3;
        case ISA::SSE41: return features::SSE41;
        case ISA::SSE42: return features::SSE42;
        case ISA::AVX: return features::AVX;
        case ISA::FMA3: return features::FMA3;
        case ISA::AVX2: return features::AVX2;
        case ISA::AVX512F: return features::AVX512F;
        case ISA::AVX512BW: return features::AVX512BW;
        case ISA::AVX512VLF: return features::AVX512VL;
        case ISA::AVX512DQ: return features::AVX512DQ;
        case ISA::AVX512VBMI: return features::AVX512VBMI;
        case ISA::AVX512VBMI2: return features::AVX512VBMI2;
        case ISA::NEON:
        case ISA::NEON_DOT: return features::NEON;
        case ISA::SVE: return features::SVE;
        case ISA::SVE2: return features::SVE2;
        case ISA::VMX: return features::VMX;
        case ISA::VSX: return features::VSX;
        case ISA::VSX_P8: return features::VSX_P8;
        case ISA::VSX_P9: return features::VSX_P9;
        case ISA::VSX_P10: return features::VSX_P10;
        default: return features::UNKNOWN;
    }
}

#if defined(raze_processor_x86)
enum class dispatch_tier : u8 {
    avx512_vbmi2 = 0,
    avx512       = 1,
    avx2         = 2,
    sse42        = 3,
    sse2         = 4
};

constexpr inline sizetype dispatch_tier_count = 5;

constexpr inline std::array<ISA, dispatch_tier_count> dispatch_tier_isas = {
    ISA::AVX512VBMI2VLDQ,
    ISA::AVX512VLBWDQ,
    ISA::AVX2FMA3,
    ISA::SSE42,
    ISA::SSE2
};
#elif defined(raze_processor_arm_64)
enum class dispatch_tier : u8 {
    neon = 0
};

constexpr inline sizetype dispatch_tier_count = 1;

constexpr inline std::array<ISA, dispatch_tier_count> dispatch_tier_isas = {
    ISA::NEON
};
#elif defined(raze_processor_power)
enum class dispatch_tier : u8 {
    vsx_p10 = 0,
    vsx_p9  = 1,
    vsx_p8  = 2,
    vsx     = 3
};

constexpr inline sizetype dispatch_tier_count = 4;

constexpr inline std::array<ISA, dispatch_tier_count> dispatch_tier_isas = {
    ISA::VSX_P10,
    ISA::VSX_P9,
    ISA::VSX_P8,
    ISA::VSX
};
#else
enum class dispatch_tier : u8 {
    baseline = 0
};

constexpr inline sizetype dispatch_tier_count = 1;

constexpr inline std::array<ISA, dispatch_tier_count> dispatch_tier_isas = {
    ISA::None
};
#endif

consteval u32 tier_feature_mask(ISA tier) noexcept {
    constexpr auto bit = [](features f) constexpr noexcept -> u32 {
        return 1u << static_cast<u32>(f);
    };

    switch (tier) {
        case ISA::SSE2:
            return feature_mask_of(ISA::SSE2);
        case ISA::SSE42:
            return feature_mask_of(ISA::SSE42) | bit(features::POPCNT);
        case ISA::AVX2FMA3:
            return feature_mask_of(ISA::AVX2FMA3) |
                bit(features::POPCNT) | bit(features::BMI1) | bit(features::BMI2) | bit(features::LZCNT);
        case ISA::AVX512VLBWDQ:
            return feature_mask_of(ISA::AVX512VLBWDQ) |
                bit(features::AVX512CD) | bit(features::POPCNT) |
                bit(features::BMI1) | bit(features::BMI2) | bit(features::LZCNT);
        case ISA::AVX512VBMI2VLDQ:
            return feature_mask_of(ISA::AVX512VBMI2VLDQ) |
                bit(features::AVX512CD) | bit(features::POPCNT) |
                bit(features::BMI1) | bit(features::BMI2) | bit(features::LZCNT);
        case ISA::NEON:
        case ISA::VMX:
        case ISA::VSX:
        case ISA::VSX_P8:
        case ISA::VSX_P9:
        case ISA::VSX_P10:
            return feature_mask_of(tier);
        default:
            return bit(features::UNKNOWN);
    }
}

class ProcessorFeatures
{
public:
    raze_nodiscard raze_always_inline static i32 all() noexcept;

    raze_nodiscard raze_always_inline static bool SSE()         noexcept;
    raze_nodiscard raze_always_inline static bool SSE2()        noexcept;
    raze_nodiscard raze_always_inline static bool SSE3()        noexcept;
    raze_nodiscard raze_always_inline static bool SSSE3()       noexcept;
    raze_nodiscard raze_always_inline static bool SSE41()       noexcept;
    raze_nodiscard raze_always_inline static bool SSE42()       noexcept;
    raze_nodiscard raze_always_inline static bool AVX()         noexcept;
    raze_nodiscard raze_always_inline static bool AVX2()        noexcept;
    raze_nodiscard raze_always_inline static bool FMA3()        noexcept;
    raze_nodiscard raze_always_inline static bool AVX512F()     noexcept;
    raze_nodiscard raze_always_inline static bool AVX512BW()    noexcept;
    raze_nodiscard raze_always_inline static bool AVX512PF()    noexcept;
    raze_nodiscard raze_always_inline static bool AVX512ER()    noexcept;
    raze_nodiscard raze_always_inline static bool AVX512CD()    noexcept;
    raze_nodiscard raze_always_inline static bool AVX512VL()    noexcept;
    raze_nodiscard raze_always_inline static bool AVX512DQ()    noexcept;
    raze_nodiscard raze_always_inline static bool AVX512VBMI()  noexcept;
    raze_nodiscard raze_always_inline static bool AVX512VBMI2() noexcept;
    raze_nodiscard raze_always_inline static bool ERMS()        noexcept;

    raze_nodiscard raze_always_inline static bool POPCNT()        noexcept;
    raze_nodiscard raze_always_inline static bool BMI1()          noexcept;
    raze_nodiscard raze_always_inline static bool BMI2()          noexcept;
    raze_nodiscard raze_always_inline static bool LZCNT()         noexcept;
    raze_nodiscard raze_always_inline static bool NEON()          noexcept;
    raze_nodiscard raze_always_inline static bool SVE()           noexcept;
    raze_nodiscard raze_always_inline static bool SVE2()          noexcept;
    raze_nodiscard raze_always_inline static u32  SVEVectorBits() noexcept;
    raze_nodiscard raze_always_inline static bool VMX()           noexcept;
    raze_nodiscard raze_always_inline static bool VSX()           noexcept;
    raze_nodiscard raze_always_inline static bool VSX_P8()        noexcept;
    raze_nodiscard raze_always_inline static bool VSX_P9()        noexcept;
    raze_nodiscard raze_always_inline static bool VSX_P10()       noexcept;

    raze_nodiscard raze_always_inline static u32 tier_mask() noexcept;
    
    template <arch::ISA Feature>
    raze_nodiscard raze_always_inline static bool isSupported() noexcept;

    template <features Feature>
    static raze_always_inline bool has(i32 all) noexcept {
        constexpr auto bit = 1u << static_cast<u32>(Feature);
        return (all & bit) != 0;
    }

    template <arch::ISA Feature>
    static raze_always_inline bool has_isa(i32 all) noexcept {
        constexpr u32 mask = feature_mask_of(Feature);
        return (static_cast<u32>(all) & mask) == mask;
    }
private:
    class ProcessorFeaturesInternal
    {
        raze_nodiscard raze_always_inline static i32 highest_function_id(u32* registers) noexcept;
    public:
        raze_always_inline ProcessorFeaturesInternal() noexcept;

        bool _sse = false;
        bool _sse2 = false;
        bool _sse3 = false;
        bool _sse41 = false;
        bool _sse42 = false;
        bool _ssse3 = false;

        bool _avx = false;
        bool _avx2 = false;
        bool _fma3 = false;

        bool _avx512f = false;
        bool _avx512bw = false;
        bool _avx512pf = false;
        bool _avx512er = false;
        bool _avx512cd = false;
        bool _avx512vl = false;
        bool _avx512dq = false;
        bool _avx512vbmi = false;
        bool _avx512vbmi2 = false;

        bool _popcnt = false;
        bool _erms = false;
        bool _bmi1 = false;
        bool _bmi2 = false;
        bool _lzcnt = false;

        bool _neon = false;
        bool _sve = false;
        bool _sve2 = false;
        u32  _sve_bits = 0;

        bool _vmx = false;
        bool _vsx = false;
        bool _vsx_p8 = false;
        bool _vsx_p9 = false;
        bool _vsx_p10 = false;

        u32 _tier_mask = 0;
        i32 _all = 0;
    };

#if defined(raze_processor_arm_64) && (defined(__clang__) || defined(__GNUC__))
#  if defined(__clang__)
    __attribute__((target("sve"), noinline))
#  else
    __attribute__((target("+sve"), noinline))
#  endif
    static u32 query_runtime_sve_bits() noexcept {
        u64 bytes = 0;
        __asm__ volatile("cntb %0" : "=r"(bytes));
        return static_cast<u32>(bytes * 8u);
    }
#endif

    raze_nodiscard static const ProcessorFeaturesInternal& instance() noexcept {
        static const ProcessorFeaturesInternal inst;
        return inst;
    }
};

raze_always_inline i32 ProcessorFeatures::ProcessorFeaturesInternal::highest_function_id(u32* registers) noexcept {
#if defined(raze_processor_x86)
    cpuid(registers, 0);
    return registers[0];
#else
    (void)registers;
    return 0;
#endif
}

ProcessorFeatures::ProcessorFeaturesInternal::ProcessorFeaturesInternal() noexcept {
#if defined(raze_processor_x86)
    std::array<u32, 4> registers{};

    const auto leaf_count = highest_function_id(registers.data());

    bool avx_os_support = false;
    bool avx512_os_support = false;

    if (leaf_count >= 1) {
        std::memset(registers.data(), 0, registers.size() * sizeof(u32));
        cpuidex(registers.data(), 1, 0);

        const auto leaf1_ecx = registers[2];

#if defined(raze_processor_x86_64)
        _sse    = true;
        _sse2   = true;
#else
        const auto leaf1_edx = registers[3];

        _sse    = (leaf1_edx >> 25) & 1;
        _sse2   = (leaf1_edx >> 26) & 1;
#endif

        _sse3   = (leaf1_ecx & 1) != 0;
        _ssse3  = ((leaf1_ecx >> 9) & 1) != 0;
        _sse41  = ((leaf1_ecx >> 19) & 1) != 0;
        _sse42  = ((leaf1_ecx >> 20) & 1) != 0;

        _popcnt = ((leaf1_ecx >> 23) & 1) != 0;

        const bool osxsave = ((leaf1_ecx >> 27) & 1) != 0;
        const u64 xcr0 = osxsave ? xgetbv(0) : 0;

        avx_os_support    = osxsave && ((xcr0 & 0x06ull) == 0x06ull);
        avx512_os_support = osxsave && ((xcr0 & 0xE6ull) == 0xE6ull);

        _avx    = avx_os_support && (((leaf1_ecx >> 28) & 1) != 0);
        _fma3   = _avx && (((leaf1_ecx >> 12) & 1) != 0);
    }

    if (leaf_count >= 7) {
        std::memset(registers.data(), 0, registers.size() * sizeof(u32));
        cpuidex(registers.data(), 7, 0);

        const auto leaf7_ebx = registers[1];
        const auto leaf7_ecx = registers[2];

        _avx2           = _avx && (((leaf7_ebx >> 5) & 1) != 0);
        _bmi1           = ((leaf7_ebx >> 3) & 1) != 0;
        _bmi2           = ((leaf7_ebx >> 8) & 1) != 0;

        _avx512f        = avx512_os_support && (((leaf7_ebx >> 16) & 1) != 0);
        _avx512dq       = _avx512f && (((leaf7_ebx >> 17) & 1) != 0);
        _avx512bw       = _avx512f && (((leaf7_ebx >> 30) & 1) != 0);
        _avx512pf       = _avx512f && (((leaf7_ebx >> 26) & 1) != 0);
        _avx512er       = _avx512f && (((leaf7_ebx >> 27) & 1) != 0);
        _avx512cd       = _avx512f && (((leaf7_ebx >> 28) & 1) != 0);
        _avx512vl       = _avx512f && (((leaf7_ebx >> 31) & 1) != 0);
        _erms           = ((leaf7_ebx >> 9) & 1) != 0;

        _avx512vbmi     = _avx512bw && (((leaf7_ecx >> 1) & 1) != 0);
        _avx512vbmi2    = _avx512bw && (((leaf7_ecx >> 6) & 1) != 0);
    }

    std::memset(registers.data(), 0, registers.size() * sizeof(u32));
    cpuid(registers.data(), 0x80000000u);
    if (registers[0] >= 0x80000001u) {
        std::memset(registers.data(), 0, registers.size() * sizeof(u32));
        cpuidex(registers.data(), 0x80000001u, 0);
        _lzcnt = ((registers[2] >> 5) & 1) != 0;
    }

    _all = (i32(_sse) << static_cast<u32>(features::SSE)) |
        (i32(_sse2) << static_cast<u32>(features::SSE2)) |
        (i32(_sse3) << static_cast<u32>(features::SSE3)) |
        (i32(_ssse3) << static_cast<u32>(features::SSSE3)) |
        (i32(_sse41) << static_cast<u32>(features::SSE41)) |
        (i32(_sse42) << static_cast<u32>(features::SSE42)) |
        (i32(_avx) << static_cast<u32>(features::AVX)) |
        (i32(_avx2) << static_cast<u32>(features::AVX2)) |
        (i32(_fma3) << static_cast<u32>(features::FMA3)) |
        (i32(_avx512f) << static_cast<u32>(features::AVX512F)) |
        (i32(_avx512bw) << static_cast<u32>(features::AVX512BW)) |
        (i32(_avx512pf) << static_cast<u32>(features::AVX512PF)) |
        (i32(_avx512er) << static_cast<u32>(features::AVX512ER)) |
        (i32(_avx512cd) << static_cast<u32>(features::AVX512CD)) |
        (i32(_avx512vl) << static_cast<u32>(features::AVX512VL)) |
        (i32(_avx512dq) << static_cast<u32>(features::AVX512DQ)) |
        (i32(_avx512vbmi) << static_cast<u32>(features::AVX512VBMI)) |
        (i32(_avx512vbmi2) << static_cast<u32>(features::AVX512VBMI2)) |
        (i32(_popcnt) << static_cast<u32>(features::POPCNT)) |
        (i32(_erms) << static_cast<u32>(features::ERMS)) |
        (i32(_bmi1) << static_cast<u32>(features::BMI1)) |
        (i32(_bmi2) << static_cast<u32>(features::BMI2)) |
        (i32(_lzcnt) << static_cast<u32>(features::LZCNT));

    constexpr u32 sse42_mask  = tier_feature_mask(ISA::SSE42);
    constexpr u32 avx2_mask   = tier_feature_mask(ISA::AVX2FMA3);
    constexpr u32 avx512_mask = tier_feature_mask(ISA::AVX512VLBWDQ);
    constexpr u32 vbmi2_mask  = tier_feature_mask(ISA::AVX512VBMI2VLDQ);

    const u32 uall = static_cast<u32>(_all);
    _tier_mask =
        (u32((uall & vbmi2_mask)  == vbmi2_mask)  << static_cast<u32>(dispatch_tier::avx512_vbmi2)) |
        (u32((uall & avx512_mask) == avx512_mask) << static_cast<u32>(dispatch_tier::avx512)) |
        (u32((uall & avx2_mask)   == avx2_mask)   << static_cast<u32>(dispatch_tier::avx2)) |
        (u32((uall & sse42_mask)  == sse42_mask)  << static_cast<u32>(dispatch_tier::sse42)) |
        (u32(_sse2)                               << static_cast<u32>(dispatch_tier::sse2));
#elif defined(raze_processor_arm_64)
    _neon = true;
#  if defined(__linux__)
    const unsigned long hwcap = ::getauxval(AT_HWCAP);
    const unsigned long hwcap2 = ::getauxval(AT_HWCAP2);
    _sve = (hwcap & HWCAP_SVE) != 0;
    _sve2 = _sve && ((hwcap2 & HWCAP2_SVE2) != 0);
#  elif defined(__ARM_FEATURE_SVE)
    _sve = true;
#    if defined(__ARM_FEATURE_SVE2)
    _sve2 = true;
#    endif
#  endif

    if (_sve) {
#  if defined(__clang__) || defined(__GNUC__)
        _sve_bits = ProcessorFeatures::query_runtime_sve_bits();
#  else
        _sve_bits = arm_sve_bits;
#  endif
    }

    _all =
        (i32(_neon) << static_cast<u32>(features::NEON)) |
        (i32(_sve)  << static_cast<u32>(features::SVE)) |
        (i32(_sve2) << static_cast<u32>(features::SVE2));

    _tier_mask = u32(_neon) << static_cast<u32>(dispatch_tier::neon);
#elif defined(raze_processor_power)
#  if defined(__linux__)
    const unsigned long hwcap = ::getauxval(AT_HWCAP);
    const unsigned long hwcap2 = ::getauxval(AT_HWCAP2);
    _vmx     = (hwcap & PPC_FEATURE_HAS_ALTIVEC) != 0;
    _vsx     = _vmx && ((hwcap & PPC_FEATURE_HAS_VSX) != 0);
    _vsx_p8  = _vsx && ((hwcap2 & PPC_FEATURE2_ARCH_2_07) != 0);
    _vsx_p9  = _vsx_p8 && ((hwcap2 & PPC_FEATURE2_ARCH_3_00) != 0);
    _vsx_p10 = _vsx_p9 && ((hwcap2 & PPC_FEATURE2_ARCH_3_1) != 0);
#  else
#    if defined(__ALTIVEC__)
    _vmx = true;
#    endif
#    if defined(__VSX__)
    _vsx = _vmx;
#    endif
#    if defined(_ARCH_PWR8) || defined(__POWER8_VECTOR__)
    _vsx_p8 = _vsx;
#    endif
#    if defined(_ARCH_PWR9) || defined(__POWER9_VECTOR__)
    _vsx_p9 = _vsx_p8;
#    endif
#    if defined(_ARCH_PWR10) || defined(__POWER10_VECTOR__)
    _vsx_p10 = _vsx_p9;
#    endif
#  endif

    const u32 ppc_all =
        (u32(_vmx)     << static_cast<u32>(features::VMX)) |
        (u32(_vsx)     << static_cast<u32>(features::VSX)) |
        (u32(_vsx_p8)  << static_cast<u32>(features::VSX_P8)) |
        (u32(_vsx_p9)  << static_cast<u32>(features::VSX_P9)) |
        (u32(_vsx_p10) << static_cast<u32>(features::VSX_P10));

    _all = static_cast<i32>(ppc_all);
    _tier_mask =
        (u32(_vsx_p10) << static_cast<u32>(dispatch_tier::vsx_p10)) |
        (u32(_vsx_p9)  << static_cast<u32>(dispatch_tier::vsx_p9)) |
        (u32(_vsx_p8)  << static_cast<u32>(dispatch_tier::vsx_p8)) |
        (u32(_vsx)     << static_cast<u32>(dispatch_tier::vsx));
#endif // defined(raze_processor_x86)
}

u32 ProcessorFeatures::tier_mask() noexcept { return instance()._tier_mask; }
i32 ProcessorFeatures::all() noexcept { return instance()._all; }
bool ProcessorFeatures::ERMS() noexcept { return instance()._erms; }
bool ProcessorFeatures::SSE() noexcept { return instance()._sse; }
bool ProcessorFeatures::SSE2() noexcept { return instance()._sse2; }
bool ProcessorFeatures::SSE3() noexcept { return instance()._sse3; }
bool ProcessorFeatures::SSSE3() noexcept { return instance()._ssse3; }
bool ProcessorFeatures::SSE41() noexcept { return instance()._sse41; }
bool ProcessorFeatures::SSE42() noexcept { return instance()._sse42; }
bool ProcessorFeatures::AVX() noexcept { return instance()._avx; }
bool ProcessorFeatures::AVX2() noexcept { return instance()._avx2; }
bool ProcessorFeatures::FMA3() noexcept { return instance()._fma3; }
bool ProcessorFeatures::AVX512F() noexcept { return instance()._avx512f; }
bool ProcessorFeatures::AVX512BW() noexcept { return instance()._avx512bw; }
bool ProcessorFeatures::AVX512PF() noexcept { return instance()._avx512pf; }
bool ProcessorFeatures::AVX512ER() noexcept { return instance()._avx512er; }
bool ProcessorFeatures::AVX512CD() noexcept { return instance()._avx512cd; }
bool ProcessorFeatures::AVX512VL() noexcept { return instance()._avx512vl; }
bool ProcessorFeatures::AVX512DQ() noexcept { return instance()._avx512dq; }
bool ProcessorFeatures::AVX512VBMI() noexcept { return instance()._avx512vbmi; }
bool ProcessorFeatures::AVX512VBMI2() noexcept { return instance()._avx512vbmi2; }
bool ProcessorFeatures::POPCNT() noexcept { return instance()._popcnt; }
bool ProcessorFeatures::BMI1() noexcept { return instance()._bmi1; }
bool ProcessorFeatures::BMI2() noexcept { return instance()._bmi2; }
bool ProcessorFeatures::LZCNT() noexcept { return instance()._lzcnt; }
bool ProcessorFeatures::NEON() noexcept { return instance()._neon; }
bool ProcessorFeatures::SVE() noexcept { return instance()._sve; }
bool ProcessorFeatures::SVE2() noexcept { return instance()._sve2; }
u32 ProcessorFeatures::SVEVectorBits() noexcept { return instance()._sve_bits; }
bool ProcessorFeatures::VMX() noexcept { return instance()._vmx; }
bool ProcessorFeatures::VSX() noexcept { return instance()._vsx; }
bool ProcessorFeatures::VSX_P8() noexcept { return instance()._vsx_p8; }
bool ProcessorFeatures::VSX_P9() noexcept { return instance()._vsx_p9; }
bool ProcessorFeatures::VSX_P10() noexcept { return instance()._vsx_p10; }

template <arch::ISA Feature>
bool ProcessorFeatures::isSupported() noexcept {
    if constexpr (Feature == ISA::None) return false;
    else return has_isa<Feature>(instance()._all);
}

__RAZE_ARCH_NAMESPACE_END