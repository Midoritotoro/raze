#ifndef RAZE_GUARD_SRC_RAZE_MATH_POPULATIONCOUNT_H_
#define RAZE_GUARD_SRC_RAZE_MATH_POPULATIONCOUNT_H_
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
#include <src/raze/vx/hw/SimdIntegralTypesCheck.h>
#include <bit>
#include <concepts>
#include <limits>

raze_warning_push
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


constexpr raze_always_inline i32 popcnt_12(u64 x) noexcept {
    return static_cast<i32>(((x & 0xfff) * 0x1001001001001ull & 0x84210842108421ull) % 0x1f);
}

template <std::unsigned_integral T>
constexpr raze_always_inline i32 bit_hacks_population_count(T v) noexcept {
    const u64 x = static_cast<u64>(v);
    i32 sum = popcnt_12(x);
    if constexpr (sizeof(T) >= 2) sum += popcnt_12(x >> 12);
    if constexpr (sizeof(T) >= 4) sum += popcnt_12(x >> 24);
    if constexpr (sizeof(T) >= 8) {
        sum += popcnt_12(x >> 36);
        sum += popcnt_12(x >> 48);
        sum += popcnt_12(x >> 60);
    }
    return sum;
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
    if (!std::is_constant_evaluated()) {
        if constexpr (vx::has_sse42<ISA>) return popcnt_population_count(v);
        else { 
#if defined(raze_cpp_msvc_only)
            if (arch::ProcessorFeatures::POPCNT())  return popcnt_population_count(v);
#endif
        }
    }
#elif (defined(raze_processor_arm_64) || defined(raze_processor_power) || defined(raze_processor_wasm) || defined(raze_processor_riscv)) && \
      (defined(raze_cpp_clang) || defined(raze_cpp_gnu))
    if (!std::is_constant_evaluated()) {
#  if defined(raze_processor_riscv)
        if constexpr (vx::has_rvv_b<ISA>) {
            if constexpr (sizeof(T) <= 4) return __builtin_popcount(static_cast<u32>(v));
            else                          return __builtin_popcountll(static_cast<u64>(v));
        }
#  else
        if constexpr (sizeof(T) <= 4) return __builtin_popcount(static_cast<u32>(v));
        else                          return __builtin_popcountll(static_cast<u64>(v));
#  endif
    }
#elif defined(raze_processor_arm_64) && defined(raze_cpp_msvc_only)
    if (!std::is_constant_evaluated()) {
        return static_cast<i32>(std::popcount(v));
    }
#endif
    return bit_hacks_population_count(v);
}

template <arch::ISA ISA, sizetype Bits, std::unsigned_integral T>
constexpr raze_always_inline i32 popcnt_n_bits(T v) noexcept {
    static_assert(Bits <= 64);
    static_assert(Bits <= raze_sizeof_in_bits(T));

    constexpr auto max_for_n_bits = []() consteval noexcept -> T {
        if constexpr (Bits == raze_sizeof_in_bits(T)) return math::max_limit<T>();
        else return static_cast<T>((T(1) << Bits) - 1);
    }();
    constexpr sizetype mask_size = (Bits <= 8) ? 1 : (Bits <= 16) ? 2 : (Bits <= 32) ? 4 : 8;

    using UT = typename IntegerForSize<mask_size>::Unsigned;
    return population_count_impl<ISA>(static_cast<UT>(v & max_for_n_bits));
}

__RAZE_MATH_NAMESPACE_END
raze_warning_pop
#endif
