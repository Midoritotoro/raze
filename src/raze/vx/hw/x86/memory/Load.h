#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MEMORY_LOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MEMORY_LOAD_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/Cast.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstring>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, intrin_or_arithmetic_type V>
raze_always_inline V loada_(x86_tag, const void* mem) noexcept {
    if constexpr (std::is_same_v<V, __m128i>) return _mm_load_si128(static_cast<const __m128i*>(mem));
    else if constexpr (std::is_same_v<V, __m128d>) return _mm_load_pd(static_cast<const f64*>(mem));
    else if constexpr (std::is_same_v<V, __m128>)  return _mm_load_ps(static_cast<const f32*>(mem));
    else if constexpr (std::is_same_v<V, __m256i>) return _mm256_load_si256(static_cast<const __m256i*>(mem));
    else if constexpr (std::is_same_v<V, __m256d>) return _mm256_load_pd(static_cast<const f64*>(mem));
    else if constexpr (std::is_same_v<V, __m256>)  return _mm256_load_ps(static_cast<const f32*>(mem));
    else if constexpr (std::is_same_v<V, __m512i>) return _mm512_load_si512(mem);
    else if constexpr (std::is_same_v<V, __m512d>) return _mm512_load_pd(mem);
    else if constexpr (std::is_same_v<V, __m512>)  return _mm512_load_ps(mem);
    else {
        V v;
        std::memcpy(&v, mem, sizeof(V));
        return v;
    }
}

template <arch::ISA ISA, intrin_or_arithmetic_type V>
raze_always_inline V loadu_(x86_tag, const void* mem) noexcept {
    if constexpr (std::is_same_v<V, __m128i>) return _mm_loadu_si128(static_cast<const __m128i*>(mem));
    else if constexpr (std::is_same_v<V, __m128d>) return _mm_loadu_pd(static_cast<const f64*>(mem));
    else if constexpr (std::is_same_v<V, __m128>)  return _mm_loadu_ps(static_cast<const f32*>(mem));
    else if constexpr (std::is_same_v<V, __m256i>) return _mm256_loadu_si256(static_cast<const __m256i*>(mem));
    else if constexpr (std::is_same_v<V, __m256d>) return _mm256_loadu_pd(static_cast<const f64*>(mem));
    else if constexpr (std::is_same_v<V, __m256>)  return _mm256_loadu_ps(static_cast<const f32*>(mem));
    else if constexpr (std::is_same_v<V, __m512i>) return _mm512_loadu_si512(static_cast<const __m512i*>(mem));
    else if constexpr (std::is_same_v<V, __m512d>) return _mm512_loadu_pd(static_cast<const f64*>(mem));
    else if constexpr (std::is_same_v<V, __m512>)  return _mm512_loadu_ps(static_cast<const f32*>(mem));
    else {
        V v;
        std::memcpy(&v, mem, sizeof(V));
        return v;
    }
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, class Policy = unaligned_policy>
raze_always_inline V load_(x86_tag, const void* mem, Policy = Policy{}) noexcept {
    if constexpr (is_aligned_v<Policy>) return loada_<ISA, V>(x86_tag{}, mem);
    else return loadu_<ISA, V>(x86_tag{}, mem);
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
