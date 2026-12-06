#pragma once 

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/arch/ProcessorDetection.h>
#include <src/raze/compatibility/SimdCompatibility.h>
#include <src/raze/traits/IntegralProperties.h>
#include <src/raze/traits/TypeCheck.h>
#include <type_traits>

#if defined(raze_processor_x86)
#  include <immintrin.h>
#endif

__RAZE_TRAITS_NAMESPACE_BEGIN

#if defined(raze_cpp_processor_arm_64) && (defined(RAZE_HAS_SVE_SUPPORT))
    using sve_f32_t = svfloat32_t __attribute__((arm_sve_vector_bits(arm_sve_bits)));
    using sve_f64_t = svfloat64_t __attribute__((arm_sve_vector_bits(arm_sve_bits)));

    using sve_s8_t  = svint8_t    __attribute__((arm_sve_vector_bits(arm_sve_bits)));
    using sve_s16_t = svint16_t   __attribute__((arm_sve_vector_bits(arm_sve_bits)));
    using sve_s32_t = svint32_t   __attribute__((arm_sve_vector_bits(arm_sve_bits)));
    using sve_s64_t = svint64_t   __attribute__((arm_sve_vector_bits(arm_sve_bits)));

    using sve_u8_t  = svuint8_t   __attribute__((arm_sve_vector_bits(arm_sve_bits)));
    using sve_u16_t = svuint16_t  __attribute__((arm_sve_vector_bits(arm_sve_bits)));
    using sve_u32_t = svuint32_t  __attribute__((arm_sve_vector_bits(arm_sve_bits)));
    using sve_u64_t = svuint64_t  __attribute__((arm_sve_vector_bits(arm_sve_bits)));
#endif

template <arch::ISA ISA>
constexpr inline bool is_generation_supported_v =
    arch::contains<ISA, __ymm_features, __xmm_features, __zmm_features>::value;

template <class T>
constexpr inline bool is_pointer_decay_v = std::is_pointer_v<std::decay_t<T>>;

template <class T>
constexpr inline bool is_vector_type_supported_v = []() consteval {
    using Decayed = std::decay_t<T>;
    if constexpr (std::is_arithmetic_v<Decayed>) {
        return !std::is_same_v<Decayed, bool>
            && (!std::is_same_v<Decayed, long double> || sizeof(long double) == sizeof(f64))
            && (sizeof(Decayed) <= 8);
    }
    else {
        return is_pointer_decay_v<T> || std::is_same_v<Decayed, std::nullptr_t>;
    }
}();

template <class T, u32 Width>
struct deduce_simd_vector_type_impl {
private:
    using Type = std::decay_t<T>;

    static constexpr bool is_fp64 = std::is_same_v<Type, f64> ||
        (std::is_same_v<Type, long double> && sizeof(long double) == sizeof(f64));
    static constexpr bool is_fp32 = std::is_same_v<Type, f32>;
    static constexpr bool use_i = is_nonbool_integral_v<Type> || is_pointer_decay_v<T> || std::is_same_v<Type, std::nullptr_t>;
public:
    consteval auto deduce_type() {
#if defined(raze_processor_x86)
        if constexpr (Width == 512) {
            if constexpr (is_fp64) return __m512d{};
            else if constexpr (is_fp32) return __m512{};
            else return __m512i{};
        }
        else if constexpr (Width == 256) {
            if constexpr (is_fp64) return __m256d{};
            else if constexpr (is_fp32) return __m256{};
            else return __m256i{};
        }
        else {
            if constexpr (is_fp64) return __m128d{};
            else if constexpr (is_fp32) return __m128{};
            else return __m128i{};
        }
#elif defined(raze_processor_arm_64) && (defined(__ARM_NEON) || defined(__ARM_NEON__) || defined(_M_ARM64))
        if constexpr (Width == 128) {
			if constexpr (epi64<Type>) return int64x2_t{};
			else if constexpr (epi32<Type>) return int32x4_t{};
			else if constexpr (epi16<Type>) return int16x8_t{};
			else if constexpr (epi8<Type>) return int8x16_t{};
            else if constexpr (epu64<Type>) return uint64x2_t{};
            else if constexpr (epu32<Type>) return uint32x4_t{};
            else if constexpr (epu16<Type>) return uint16x8_t{};
            else if constexpr (epu8<Type>) return uint8x16_t{};
			else if constexpr (is_fp64) return float64x2_t{};
			else if constexpr (is_fp32) return float32x4_t{};
        }
#endif
    }
    using type = decltype(deduce_type());
    static constexpr bool is_u = std::is_unsigned_v<Type>;
    using neon128_i =
        std::conditional_t<sizeof(Type) == 1, std::conditional_t<is_u, uint8x16_t, int8x16_t>,
        std::conditional_t<sizeof(Type) == 2, std::conditional_t<is_u, uint16x8_t, int16x8_t>,
        std::conditional_t<sizeof(Type) == 4, std::conditional_t<is_u, uint32x4_t, int32x4_t>,
        std::conditional_t<sizeof(Type) == 8, std::conditional_t<is_u, uint64x2_t, int64x2_t>,
        void>>>>;
    using type =
        std::conditional_t<
            Width == 128,
                std::conditional_t<
                    is_fp64, float64x2_t,
                    std::conditional_t<
                        is_fp32, float32x4_t,
                        std::conditional_t<
                            use_i, neon128_i, void>>>,
        void>;
#elif defined(raze_cpp_processor_arm_64) && (defined(RAZE_HAS_SVE_SUPPORT))
    using sve_i =
        std::conditional_t<sizeof(Type) == 1, std::conditional_t<is_u, sve_u8_t, sve_s8_t>,
        std::conditional_t<sizeof(Type) == 2, std::conditional_t<is_u, sve_u16_t, sve_s16_t>,
        std::conditional_t<sizeof(Type) == 4, std::conditional_t<is_u, sve_u32_t, sve_s32_t>,
        std::conditional_t<sizeof(Type) == 8, std::conditional_t<is_u, sve_u64_t, sve_s64_t>,
        void>>>>;

    using type = std::conditional_t<is_fp64, sve_f64_t, std::conditional_t<is_fp32,
		sve_f32_t, std::conditional_t<use_i, sve_i, void>>>;
#else
    using type = void;
#endif
};

template <class T, u32 Width>
using deduce_simd_vector_type = typename deduce_simd_vector_type_impl<T, Width>::type;

__RAZE_TRAITS_NAMESPACE_END