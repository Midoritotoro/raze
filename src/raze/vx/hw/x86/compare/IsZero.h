#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_ISZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_ISZERO_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/compare/Equal.h>
#include <src/raze/vx/hw/x86/construct/Zero.h>
#include <raze/math/BitCast.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline auto is_zero_(x86_tag, V x) noexcept {
    if constexpr (sizeof(V) == 16 && has_avx512vl<ISA> && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm_fpclass_pd_mask(as<__m128d>(x), 0x06);
        else if constexpr (ps<T>) return _mm_fpclass_ps_mask(as<__m128>(x), 0x06);
    }
    else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA> && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm256_fpclass_pd_mask(as<__m256d>(x), 0x06);
        else if constexpr (ps<T>) return _mm256_fpclass_ps_mask(as<__m256>(x), 0x06);
    }
    else if constexpr (sizeof(V) == 64 && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm512_fpclass_pd_mask(as<__m512d>(x), 0x06);
        else if constexpr (ps<T>) return _mm512_fpclass_ps_mask(as<__m512>(x), 0x06);
    }
    else if constexpr (arithmetic_type<V>) {
        if constexpr (pd<T>) return (math::bit_cast<u64>(x) & 0x7FFFFFFFFFFFFFFFull) == 0ull;
        else return (math::bit_cast<u32>(x) & 0x7FFFFFFFu) == 0u;
    }
    else {
        return equal_<ISA, T>(x86_tag{}, x, zero_<ISA, V, T>(x86_tag{}));
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type Mask>
raze_nodiscard raze_always_inline auto is_zero_(x86_tag, V x, Mask mask) noexcept {
    if constexpr (sizeof(V) == 16 && has_avx512vl<ISA> && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm_mask_fpclass_pd_mask(mask, as<__m128d>(x), 0x06);
        else if constexpr (ps<T>) return _mm_mask_fpclass_ps_mask(mask, as<__m128>(x), 0x06);
    }
    else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA> && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm256_mask_fpclass_pd_mask(mask, as<__m256d>(x), 0x06);
        else if constexpr (ps<T>) return _mm256_mask_fpclass_ps_mask(mask, as<__m256>(x), 0x06);
    }
    else if constexpr (sizeof(V) == 64 && has_avx512dq<ISA>) {
        if constexpr (pd<T>) return _mm512_mask_fpclass_pd_mask(mask, as<__m512d>(x), 0x06);
        else if constexpr (ps<T>) return _mm512_mask_fpclass_ps_mask(mask, as<__m512>(x), 0x06);
    }
    else if constexpr (!arithmetic_type<V>) {
        return equal_<ISA, T>(x86_tag{}, x, zero_<ISA, V, T>(x86_tag{}), mask);
    }
    else {
        return mask_and_<ISA, T>(x86_tag{}, is_zero_<ISA, T>(x86_tag{}, x), mask);
    }
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
