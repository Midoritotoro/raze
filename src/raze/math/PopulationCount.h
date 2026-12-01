#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_MATH_POPULATIONCOUNT_H_)
#    define RAZE_P10_SRC_RAZE_MATH_POPULATIONCOUNT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_MATH_POPULATIONCOUNT_H_)
#    define RAZE_P20_SRC_RAZE_MATH_POPULATIONCOUNT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_MATH_POPULATIONCOUNT_H_)
#    define RAZE_P30_SRC_RAZE_MATH_POPULATIONCOUNT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_MATH_POPULATIONCOUNT_H_)
#    define RAZE_P40_SRC_RAZE_MATH_POPULATIONCOUNT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_MATH_POPULATIONCOUNT_H_)
#    define RAZE_P50_SRC_RAZE_MATH_POPULATIONCOUNT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_MATH_POPULATIONCOUNT_H_)
#  define RAZE_GUARD_SRC_RAZE_MATH_POPULATIONCOUNT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/arch/ProcessorDetection.h>
#include <src/raze/arch/ProcessorFeatures.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/compatibility/MemoryMacros.h>
#include <src/raze/compatibility/SimdCompatibility.h>
#include <src/raze/compatibility/Warnings.h>
#include <src/raze/traits/IntegralProperties.h>
#include <src/raze/math/IntegralTypesConversions.h>
#include <src/raze/vx/hw/x86/cast/SimdIntegralTypesCheck.h>
#include <concepts>
#include <limits>

raze_disable_warning_msvc(4293)

__RAZE_MATH_NAMESPACE_BEGIN

#if (defined(raze_processor_x86_32) || defined(raze_processor_x86_64))

#  if defined(raze_cpp_gnu) || defined(raze_cpp_clang) || defined(raze_cpp_nvhpc)

#    if !defined(raze_popcnt_u32)
#      define raze_popcnt_u32 __builtin_popcount
#    endif // !defined(raze_popcnt_u32)

#    if !defined(raze_popcnt_u64)
#      define raze_popcnt_u64 __builtin_popcountll
#    endif // !defined(raze_popcnt_u64)

#  elif defined(raze_cpp_msvc) 

#    if !defined(raze_popcnt_u32)
#      define raze_popcnt_u32 __popcnt
#    endif // !defined(raze_popcnt_u32)

#    if !defined(raze_popcnt_u64)
#      define raze_popcnt_u64 __popcnt64
#    endif // !defined(raze_popcnt_u64)

#  endif // defined(raze_cpp_gnu) || defined(raze_cpp_clang)

#endif // (defined(raze_processor_x86_32) || defined(raze_processor_x86_64))


template <std::unsigned_integral T>
constexpr raze_always_inline i32 bit_hacks_population_count(T v) noexcept {
    if constexpr (sizeof(T) == 8) {
        return (((v) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f +
        (((v >> 12) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f +
        (((v >> 24) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f +
        (((v >> 36) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f +
        (((v >> 48) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f +
        (((v >> 60) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f;
    }
    else if constexpr (sizeof(T) == 4) {
        return (((v) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f +
        (((v >> 12) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f +
        (((v >> 24) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f;
    }
    else if constexpr (sizeof(T) == 2) {
        return (((v) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f +
            (((v >> 12) & 0xfff) * static_cast<u64>(0x1001001001001)
                & static_cast<u64>(0x84210842108421)) % 0x1f;
    }
    else if constexpr (sizeof(T) == 1) {
        return (((v) & 0xfff) * static_cast<u64>(0x1001001001001)
            & static_cast<u64>(0x84210842108421)) % 0x1f;
    }
}

#if defined(raze_processor_x86)

template <std::unsigned_integral T>
raze_always_inline i32 popcnt_population_count(T v) noexcept {
    constexpr auto digits = std::numeric_limits<T>::digits;

    if constexpr (digits == 64) {
#if defined(raze_cpp_msvc) && !defined(raze_processor_x86_64)
        const u64 u = static_cast<u64>(v);
        return static_cast<i32>(raze_popcnt_u32(static_cast<u32>(u))) +
               static_cast<i32>(raze_popcnt_u32(static_cast<u32>(u >> 32)));
#else
        return static_cast<i32>(raze_popcnt_u64(static_cast<u64>(v)));
#endif
    }
    else return static_cast<i32>(raze_popcnt_u32(static_cast<u32>(v)));
}

#endif // defined(raze_processor_x86)

template <arch::ISA ISA, std::unsigned_integral T>
constexpr raze_always_inline i32 population_count_impl(T v) noexcept {
#if defined(raze_processor_x86)
    if !consteval {
        if constexpr (vx::has_sse42<ISA>) return popcnt_population_count(v);
        else { 
#if defined(raze_cpp_msvc_only)
            if (arch::ProcessorFeatures::POPCNT())  return popcnt_population_count(v);
#endif
        }
    }
#endif // defined(raze_processor_x86)
    return bit_hacks_population_count(v);
}

template <arch::ISA ISA, sizetype Bits, std::unsigned_integral T>
constexpr raze_always_inline i32 popcnt_n_bits(T v) noexcept {
    static_assert(Bits <= 64);
    static_assert(Bits <= raze_sizeof_in_bits(T));

    constexpr auto max_for_n_bits = (Bits == raze_sizeof_in_bits(T))
        ? math::max_limit<T>()
        : T(((T(1) << Bits) - 1));
    constexpr sizetype mask_size = (Bits <= 8) ? 1 : (Bits <= 16) ? 2 : (Bits <= 32) ? 4 : 8;

    using UT = typename IntegerForSize<mask_size>::Unsigned;
    return population_count_impl<ISA>(static_cast<UT>(v & max_for_n_bits));
}

__RAZE_MATH_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
