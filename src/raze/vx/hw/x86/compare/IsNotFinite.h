#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_ISNOTFINITE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/bitwise/BitAnd.h>
#include <src/raze/vx/hw/x86/compare/Equal.h>
#include <src/raze/vx/hw/x86/construct/Broadcast.h>
#include <raze/math/BitCast.h>
#include <limits>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline auto is_not_finite_(V x) noexcept {
    if constexpr (sizeof(V) == 16 && has_avx512vl<ISA> && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm_fpclass_pd_mask(as<__m128d>(x), 0x99);
        else if constexpr (ps<T>) return _mm_fpclass_ps_mask(as<__m128>(x), 0x99);
    }
    else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA> && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm256_fpclass_pd_mask(as<__m256d>(x), 0x99);
        else if constexpr (ps<T>) return _mm256_fpclass_ps_mask(as<__m256>(x), 0x99);
    }
    else if constexpr (sizeof(V) == 64 && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm512_fpclass_pd_mask(as<__m512d>(x), 0x99);
        else if constexpr (ps<T>) return _mm512_fpclass_ps_mask(as<__m512>(x), 0x99);
    }
    else if constexpr (arithmetic_type<V>) {
        if constexpr (pd<T>) return (math::bit_cast<u64>(x) & 0x7FF0000000000000ull) == 0x7FF0000000000000ull;
        else return (math::bit_cast<u32>(x) & 0x7F800000u) == 0x7F800000u;
    }
    else {
        const auto inf = broadcast_<ISA, V>(std::numeric_limits<T>::infinity());
        return equal_<ISA, T>(bit_and_<ISA, T>(x, inf), inf);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type Mask>
raze_nodiscard raze_always_inline auto is_not_finite_(V x, Mask mask) noexcept {
    if constexpr (sizeof(V) == 16 && has_avx512vl<ISA> && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm_mask_fpclass_pd_mask(mask, as<__m128d>(x), 0x99);
        else if constexpr (ps<T>) return _mm_mask_fpclass_ps_mask(mask, as<__m128>(x), 0x99);
    }
    else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA> && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm256_mask_fpclass_pd_mask(mask, as<__m256d>(x), 0x99);
        else if constexpr (ps<T>) return _mm256_mask_fpclass_ps_mask(mask, as<__m256>(x), 0x99);
    }
    else if constexpr (sizeof(V) == 64 && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm512_mask_fpclass_pd_mask(mask, as<__m512d>(x), 0x99);
        else if constexpr (ps<T>) return _mm512_mask_fpclass_ps_mask(mask, as<__m512>(x), 0x99);
    }
    else if constexpr (!arithmetic_type<V>) {
        const auto inf = broadcast_<ISA, V>(std::numeric_limits<T>::infinity());
        return equal_<ISA, T>(bit_and_<ISA, T>(x, inf), inf, mask);
    }
    else {
        return mask_and_<ISA, T>(is_not_finite_<ISA, T>(x), mask);
    }
}

__RAZE_VX_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
