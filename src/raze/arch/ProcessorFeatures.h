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

#if (defined(raze_processor_arm_64) || defined(raze_processor_power) || defined(raze_processor_riscv)) && \
    (defined(__linux__) || defined(__FreeBSD__))
#  include <sys/auxv.h>
#  if defined(raze_processor_riscv) && defined(__linux__) && __has_include(<sys/syscall.h>) && __has_include(<unistd.h>)
#    include <sys/syscall.h>
#    include <unistd.h>
#  endif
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
#elif defined(raze_processor_arm_64) && defined(_WIN32)
#  if !defined(_WINBASE_) && !defined(_PROCESSTHREADSAPI_H_)
extern "C" __declspec(dllimport) int __stdcall IsProcessorFeaturePresent(unsigned long);
#  endif
#endif

__RAZE_ARCH_NAMESPACE_BEGIN

enum class features : u8 {
    ERMS, SSE, SSE2, SSE3, SSSE3, SSE41, SSE42, AVX, AVX2, FMA3,
    AVX512F, AVX512BW, AVX512PF, AVX512ER, AVX512CD, AVX512VL,
    AVX512DQ, AVX512VBMI, AVX512VBMI2, POPCNT, BMI1, BMI2, FAST_BMI2, LZCNT,
    NEON, SVE, SVE2, VMX, VSX, VSX_P8, VSX_P9, VSX_P10,
    RVV10, RVV10_B, WASM_SIMD128, WASM_RELAXED_SIMD, UNKNOWN
};

consteval u64 feature_mask_of(ISA isa) noexcept {
    constexpr auto bit = [](features f) constexpr noexcept -> u64 {
        return 1ull << static_cast<u32>(f);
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
        case ISA::AVX2FASTBMI2:   return bit(features::AVX2) | bit(features::FMA3) | bit(features::BMI2) | bit(features::FAST_BMI2);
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
        case ISA::RVV10:          return bit(features::RVV10);
        case ISA::RVV10_B:        return bit(features::RVV10) | bit(features::RVV10_B);
        case ISA::WASM_SIMD128:   return bit(features::WASM_SIMD128);
        case ISA::WASM_RELAXED_SIMD: return bit(features::WASM_SIMD128) | bit(features::WASM_RELAXED_SIMD);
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
        case ISA::RVV10: return features::RVV10;
        case ISA::RVV10_B: return features::RVV10_B;
        case ISA::WASM_SIMD128: return features::WASM_SIMD128;
        case ISA::WASM_RELAXED_SIMD: return features::WASM_RELAXED_SIMD;
        default: return features::UNKNOWN;
    }
}

#if defined(raze_processor_x86)
enum class dispatch_tier : u8 {
    avx512_vbmi2  = 0,
    avx512        = 1,
    avx2_fastbmi2 = 2,
    avx2          = 3,
    sse42         = 4,
    sse2          = 5
};

constexpr inline sizetype dispatch_tier_count = 6;

constexpr inline std::array<ISA, dispatch_tier_count> dispatch_tier_isas = {
    ISA::AVX512VBMI2VLDQ,
    ISA::AVX512VLBWDQ,
    ISA::AVX2FASTBMI2,
    ISA::AVX2FMA3,
    ISA::SSE42,
    ISA::SSE2
};
#elif defined(raze_processor_arm_64)
enum class dispatch_tier : u8 {
    sve2 = 0,
    sve  = 1,
    neon = 2
};

constexpr inline sizetype dispatch_tier_count = 3;

constexpr inline std::array<ISA, dispatch_tier_count> dispatch_tier_isas = {
    ISA::SVE2,
    ISA::SVE,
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
#elif defined(raze_processor_riscv)
#  if defined(raze_cpp_clang) && defined(__riscv_vector)
enum class dispatch_tier : u8 {
    rvv10_b = 0,
    rvv10   = 1
};

constexpr inline sizetype dispatch_tier_count = 2;

constexpr inline std::array<ISA, dispatch_tier_count> dispatch_tier_isas = {
    ISA::RVV10_B,
    ISA::RVV10
};
#  else
enum class dispatch_tier : u8 {
    rvv = 0
};

constexpr inline sizetype dispatch_tier_count = 1;

constexpr inline std::array<ISA, dispatch_tier_count> dispatch_tier_isas = {
#    if defined(__riscv_vector) && defined(__riscv_zba) && defined(__riscv_zbb)
    ISA::RVV10_B
#    elif defined(__riscv_vector)
    ISA::RVV10
#    else
    ISA::None
#    endif
};
#  endif
#elif defined(raze_processor_wasm)
enum class dispatch_tier : u8 {
    wasm = 0
};

constexpr inline sizetype dispatch_tier_count = 1;

constexpr inline std::array<ISA, dispatch_tier_count> dispatch_tier_isas = {
#if defined(__wasm_simd128__) && defined(__wasm_relaxed_simd__)
    ISA::WASM_RELAXED_SIMD
#elif defined(__wasm_simd128__)
    ISA::WASM_SIMD128
#else
    ISA::None
#endif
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

consteval u64 tier_feature_mask(ISA tier) noexcept {
    constexpr auto bit = [](features f) constexpr noexcept -> u64 {
        return 1ull << static_cast<u32>(f);
    };

    switch (tier) {
        case ISA::SSE2:
            return feature_mask_of(ISA::SSE2);
        case ISA::SSE42:
            return feature_mask_of(ISA::SSE42) | bit(features::POPCNT);
        case ISA::AVX2FMA3:
            return feature_mask_of(ISA::AVX2FMA3) |
                bit(features::POPCNT) | bit(features::BMI1) | bit(features::BMI2) | bit(features::LZCNT);
        case ISA::AVX2FASTBMI2:
            return feature_mask_of(ISA::AVX2FASTBMI2) |
                bit(features::POPCNT) | bit(features::BMI1) | bit(features::LZCNT);
        case ISA::AVX512VLBWDQ:
            return feature_mask_of(ISA::AVX512VLBWDQ) |
                bit(features::AVX512CD) | bit(features::POPCNT) |
                bit(features::BMI1) | bit(features::BMI2) | bit(features::LZCNT);
        case ISA::AVX512VBMI2VLDQ:
            return feature_mask_of(ISA::AVX512VBMI2VLDQ) |
                bit(features::AVX512CD) | bit(features::POPCNT) |
                bit(features::BMI1) | bit(features::BMI2) | bit(features::LZCNT);
        case ISA::NEON:
        case ISA::SVE:
        case ISA::SVE2:
        case ISA::VMX:
        case ISA::VSX:
        case ISA::VSX_P8:
        case ISA::VSX_P9:
        case ISA::VSX_P10:
        case ISA::RVV10:
        case ISA::RVV10_B:
        case ISA::WASM_SIMD128:
        case ISA::WASM_RELAXED_SIMD:
            return feature_mask_of(tier);
        default:
            return bit(features::UNKNOWN);
    }
}

class ProcessorFeatures
{
public:
    raze_nodiscard raze_always_inline static u64 all() noexcept;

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
    raze_nodiscard raze_always_inline static bool FAST_BMI2()     noexcept;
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
    raze_nodiscard raze_always_inline static bool RVV10()         noexcept;
    raze_nodiscard raze_always_inline static bool RVV10_B()       noexcept;
    raze_nodiscard raze_always_inline static u32  RVVVectorBits() noexcept;
    raze_nodiscard raze_always_inline static bool WASM_SIMD128()      noexcept;
    raze_nodiscard raze_always_inline static bool WASM_RELAXED_SIMD() noexcept;

    raze_nodiscard raze_always_inline static u32 tier_mask() noexcept;
    
    template <arch::ISA Feature>
    raze_nodiscard raze_always_inline static bool isSupported() noexcept;

    template <features Feature>
    static raze_always_inline bool has(u64 all) noexcept {
        constexpr auto bit = 1ull << static_cast<u32>(Feature);
        return (all & bit) != 0;
    }

    template <arch::ISA Feature>
    static raze_always_inline bool has_isa(u64 all) noexcept {
        constexpr u64 mask = feature_mask_of(Feature);
        return (all & mask) == mask;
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
        bool _fast_bmi2 = false;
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

        bool _rvv10 = false;
        bool _rvv10_b = false;
        u32  _rvv_bits = 0;

        bool _wasm_simd128 = false;
        bool _wasm_relaxed_simd = false;

        u32 _tier_mask = 0;
        u64 _all = 0;
    };

#if defined(raze_processor_riscv) && defined(__riscv_vector) && (defined(__clang__) || defined(__GNUC__))
    static u32 query_runtime_rvv_bits() noexcept {
        unsigned long vlenb = 0;
        __asm__ volatile("csrr %0, vlenb" : "=r"(vlenb));
        return static_cast<u32>(vlenb * 8ul);
    }
#endif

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

    const bool is_intel = (registers[1] == 0x756e6547u && registers[3] == 0x49656e69u && registers[2] == 0x6c65746eu);
    const bool is_amd   = (registers[1] == 0x68747541u && registers[3] == 0x69746e65u && registers[2] == 0x444d4163u);
    u32 cpu_family = 0;

    bool avx_os_support = false;
    bool avx512_os_support = false;

    if (leaf_count >= 1) {
        std::memset(registers.data(), 0, registers.size() * sizeof(u32));
        cpuidex(registers.data(), 1, 0);

        const u32 leaf1_eax   = registers[0];
        const u32 base_family = (leaf1_eax >> 8) & 0xFu;
        const u32 ext_family  = (leaf1_eax >> 20) & 0xFFu;
        cpu_family            = (base_family == 0xFu) ? (base_family + ext_family) : base_family;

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
        _fast_bmi2      = _bmi2 && (is_intel || (is_amd && cpu_family >= 0x19u));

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

    _all = (u64(_sse) << static_cast<u32>(features::SSE)) |
        (u64(_sse2) << static_cast<u32>(features::SSE2)) |
        (u64(_sse3) << static_cast<u32>(features::SSE3)) |
        (u64(_ssse3) << static_cast<u32>(features::SSSE3)) |
        (u64(_sse41) << static_cast<u32>(features::SSE41)) |
        (u64(_sse42) << static_cast<u32>(features::SSE42)) |
        (u64(_avx) << static_cast<u32>(features::AVX)) |
        (u64(_avx2) << static_cast<u32>(features::AVX2)) |
        (u64(_fma3) << static_cast<u32>(features::FMA3)) |
        (u64(_avx512f) << static_cast<u32>(features::AVX512F)) |
        (u64(_avx512bw) << static_cast<u32>(features::AVX512BW)) |
        (u64(_avx512pf) << static_cast<u32>(features::AVX512PF)) |
        (u64(_avx512er) << static_cast<u32>(features::AVX512ER)) |
        (u64(_avx512cd) << static_cast<u32>(features::AVX512CD)) |
        (u64(_avx512vl) << static_cast<u32>(features::AVX512VL)) |
        (u64(_avx512dq) << static_cast<u32>(features::AVX512DQ)) |
        (u64(_avx512vbmi) << static_cast<u32>(features::AVX512VBMI)) |
        (u64(_avx512vbmi2) << static_cast<u32>(features::AVX512VBMI2)) |
        (u64(_popcnt) << static_cast<u32>(features::POPCNT)) |
        (u64(_erms) << static_cast<u32>(features::ERMS)) |
        (u64(_bmi1) << static_cast<u32>(features::BMI1)) |
        (u64(_bmi2) << static_cast<u32>(features::BMI2)) |
        (u64(_fast_bmi2) << static_cast<u32>(features::FAST_BMI2)) |
        (u64(_lzcnt) << static_cast<u32>(features::LZCNT));

    constexpr u64 sse42_mask         = tier_feature_mask(ISA::SSE42);
    constexpr u64 avx2_mask          = tier_feature_mask(ISA::AVX2FMA3);
    constexpr u64 avx2_fastbmi2_mask = tier_feature_mask(ISA::AVX2FASTBMI2);
    constexpr u64 avx512_mask        = tier_feature_mask(ISA::AVX512VLBWDQ);
    constexpr u64 vbmi2_mask         = tier_feature_mask(ISA::AVX512VBMI2VLDQ);

    const u64 uall = _all;
    _tier_mask =
        (u32((uall & vbmi2_mask)         == vbmi2_mask)         << static_cast<u32>(dispatch_tier::avx512_vbmi2)) |
        (u32((uall & avx512_mask)        == avx512_mask)        << static_cast<u32>(dispatch_tier::avx512)) |
        (u32((uall & avx2_fastbmi2_mask) == avx2_fastbmi2_mask) << static_cast<u32>(dispatch_tier::avx2_fastbmi2)) |
        (u32((uall & avx2_mask)          == avx2_mask)          << static_cast<u32>(dispatch_tier::avx2)) |
        (u32((uall & sse42_mask)         == sse42_mask)         << static_cast<u32>(dispatch_tier::sse42)) |
        (u32(_sse2)                                             << static_cast<u32>(dispatch_tier::sse2));
#elif defined(raze_processor_arm_64)
    _neon = true;
#  if defined(__linux__)
    const unsigned long hwcap = ::getauxval(AT_HWCAP);
    const unsigned long hwcap2 = ::getauxval(AT_HWCAP2);
    _sve = (hwcap & HWCAP_SVE) != 0;
    _sve2 = _sve && ((hwcap2 & HWCAP2_SVE2) != 0);
#  elif defined(__FreeBSD__)
    unsigned long hwcap = 0;
    unsigned long hwcap2 = 0;
    if (::elf_aux_info(AT_HWCAP, &hwcap, sizeof(hwcap)) == 0)
        _sve = (hwcap & HWCAP_SVE) != 0;
    if (_sve && ::elf_aux_info(AT_HWCAP2, &hwcap2, sizeof(hwcap2)) == 0)
        _sve2 = (hwcap2 & HWCAP2_SVE2) != 0;
#  elif defined(_WIN32)
    constexpr unsigned long pf_arm_sve = 46ul;
    constexpr unsigned long pf_arm_sve2 = 47ul;
    _sve = ::IsProcessorFeaturePresent(pf_arm_sve) != 0;
    _sve2 = _sve && (::IsProcessorFeaturePresent(pf_arm_sve2) != 0);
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
        (u64(_neon) << static_cast<u32>(features::NEON)) |
        (u64(_sve)  << static_cast<u32>(features::SVE)) |
        (u64(_sve2) << static_cast<u32>(features::SVE2));

    _tier_mask =
        (u32(_sve2) << static_cast<u32>(dispatch_tier::sve2)) |
        (u32(_sve)  << static_cast<u32>(dispatch_tier::sve)) |
        (u32(_neon) << static_cast<u32>(dispatch_tier::neon));
#elif defined(raze_processor_power)
#  if defined(__linux__) || defined(__FreeBSD__)
#    if defined(__linux__)
    const unsigned long hwcap = ::getauxval(AT_HWCAP);
    const unsigned long hwcap2 = ::getauxval(AT_HWCAP2);
#    else
    unsigned long hwcap = 0;
    unsigned long hwcap2 = 0;
    (void)::elf_aux_info(AT_HWCAP, &hwcap, sizeof(hwcap));
    (void)::elf_aux_info(AT_HWCAP2, &hwcap2, sizeof(hwcap2));
#    endif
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

    const u64 ppc_all =
        (u64(_vmx)     << static_cast<u32>(features::VMX)) |
        (u64(_vsx)     << static_cast<u32>(features::VSX)) |
        (u64(_vsx_p8)  << static_cast<u32>(features::VSX_P8)) |
        (u64(_vsx_p9)  << static_cast<u32>(features::VSX_P9)) |
        (u64(_vsx_p10) << static_cast<u32>(features::VSX_P10));

    _all = ppc_all;
    _tier_mask =
        (u32(_vsx_p10) << static_cast<u32>(dispatch_tier::vsx_p10)) |
        (u32(_vsx_p9)  << static_cast<u32>(dispatch_tier::vsx_p9)) |
        (u32(_vsx_p8)  << static_cast<u32>(dispatch_tier::vsx_p8)) |
        (u32(_vsx)     << static_cast<u32>(dispatch_tier::vsx));
#elif defined(raze_processor_riscv)
#  if defined(__linux__)
    const unsigned long hwcap = ::getauxval(AT_HWCAP);
    _rvv10 = (hwcap & (1UL << ('V' - 'A'))) != 0;
#    if __has_include(<sys/syscall.h>) && __has_include(<unistd.h>)
    struct raze_riscv_hwprobe {
        i64 key;
        u64 value;
    };
    raze_riscv_hwprobe pair{ 4, 0ull };
    if (::syscall(258, &pair, 1, 0, nullptr, 0) == 0) {
        if ((pair.value & (1ull << 2)) != 0)
            _rvv10 = true;
        _rvv10_b = _rvv10 && ((pair.value & ((1ull << 3) | (1ull << 4))) == ((1ull << 3) | (1ull << 4)));
    }
#    endif
#  elif defined(__FreeBSD__)
    unsigned long hwcap = 0;
    if (::elf_aux_info(AT_HWCAP, &hwcap, sizeof(hwcap)) == 0)
        _rvv10 = (hwcap & (1UL << ('V' - 'A'))) != 0;
#  elif defined(__riscv_vector)
    _rvv10 = true;
#  endif
#  if defined(__riscv_zba) && defined(__riscv_zbb)
    _rvv10_b = _rvv10_b || _rvv10;
#  endif
#  if defined(__riscv_vector)
    if (_rvv10) {
#    if defined(__clang__) || defined(__GNUC__)
        _rvv_bits = ProcessorFeatures::query_runtime_rvv_bits();
#    else
        _rvv_bits = riscv_rvv_bits;
#    endif
    }
#  endif

    _all =
        (u64(_rvv10)   << static_cast<u32>(features::RVV10)) |
        (u64(_rvv10_b) << static_cast<u32>(features::RVV10_B));

#  if defined(raze_cpp_clang) && defined(__riscv_vector)
    _tier_mask =
        (u32(_rvv10_b) << static_cast<u32>(dispatch_tier::rvv10_b)) |
        (u32(_rvv10)   << static_cast<u32>(dispatch_tier::rvv10));
#  else
    _tier_mask = u32(_rvv10) << static_cast<u32>(dispatch_tier::rvv);
#  endif
#elif defined(raze_processor_wasm)
#  if defined(__wasm_simd128__)
    _wasm_simd128 = true;
#    if defined(__wasm_relaxed_simd__)
    _wasm_relaxed_simd = true;
#    endif
#  endif

    _all =
        (u64(_wasm_simd128)      << static_cast<u32>(features::WASM_SIMD128)) |
        (u64(_wasm_relaxed_simd) << static_cast<u32>(features::WASM_RELAXED_SIMD));

    _tier_mask = u32(_wasm_simd128) << static_cast<u32>(dispatch_tier::wasm);
#endif // defined(raze_processor_x86)
}

u32 ProcessorFeatures::tier_mask() noexcept { return instance()._tier_mask; }
u64 ProcessorFeatures::all() noexcept { return instance()._all; }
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
bool ProcessorFeatures::FAST_BMI2() noexcept { return instance()._fast_bmi2; }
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
bool ProcessorFeatures::RVV10() noexcept { return instance()._rvv10; }
bool ProcessorFeatures::RVV10_B() noexcept { return instance()._rvv10_b; }
u32  ProcessorFeatures::RVVVectorBits() noexcept { return instance()._rvv_bits; }
bool ProcessorFeatures::WASM_SIMD128() noexcept { return instance()._wasm_simd128; }
bool ProcessorFeatures::WASM_RELAXED_SIMD() noexcept { return instance()._wasm_relaxed_simd; }

template <arch::ISA Feature>
bool ProcessorFeatures::isSupported() noexcept {
    if constexpr (Feature == ISA::None) return false;
    else return has_isa<Feature>(instance()._all);
}

__RAZE_ARCH_NAMESPACE_END