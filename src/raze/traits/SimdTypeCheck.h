#pragma once 

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/arch/CpuFeature.h>
#include <src/raze/arch/ProcessorDetection.h>
#include <src/raze/compatibility/SimdCompatibility.h>
#include <src/raze/traits/IntegralProperties.h>
#include <src/raze/traits/TypeCheck.h>
#include <src/raze/vx/Config.h>
#include <type_traits>

#if defined(raze_processor_x86)
#  include <immintrin.h>
#endif

__RAZE_TRAITS_NAMESPACE_BEGIN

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

#if defined(raze_processor_arm_64) && defined(__ARM_FEATURE_SVE) && defined(__ARM_FEATURE_SVE_BITS) && \
    (__ARM_FEATURE_SVE_BITS == 128 || __ARM_FEATURE_SVE_BITS == 256 || __ARM_FEATURE_SVE_BITS == 512 || \
     __ARM_FEATURE_SVE_BITS == 1024 || __ARM_FEATURE_SVE_BITS == 2048)
#  define RAZE_HAS_NATIVE_SVE_FIXED_TYPES 1
#else
#  define RAZE_HAS_NATIVE_SVE_FIXED_TYPES 0
#endif

#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    using sve_f32_t  = svfloat32_t __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_f64_t  = svfloat64_t __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));

    using sve_s8_t   = svint8_t    __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_s16_t  = svint16_t   __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_s32_t  = svint32_t   __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_s64_t  = svint64_t   __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));

    using sve_u8_t   = svuint8_t   __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_u16_t  = svuint16_t  __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_u32_t  = svuint32_t  __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
    using sve_u64_t  = svuint64_t  __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));

    using sve_bool_t = svbool_t    __attribute__((arm_sve_vector_bits(__ARM_FEATURE_SVE_BITS)));
#endif

#if defined(raze_processor_arm_64) && (defined(raze_cpp_clang) || defined(raze_cpp_gnu))
    template <class T, u32 Bits>
    struct alignas(16) sve_fixed_vec {
        using value_type = T;
        static constexpr u32 bits = Bits;
        T data[Bits / (8 * sizeof(T))];
    };

    template <class T>
    struct is_sve_fixed_vec : std::false_type {};

    template <class T, u32 Bits>
    struct is_sve_fixed_vec<sve_fixed_vec<T, Bits>> : std::true_type {};

    template <class T>
    constexpr inline bool is_sve_fixed_vec_v = is_sve_fixed_vec<std::remove_cvref_t<T>>::value;

    template <class T, u32 Bits>
    consteval auto deduce_sve_fixed_vec_for_bits() noexcept {
        using Type = std::decay_t<T>;
        constexpr bool is_fp64 = std::is_same_v<Type, f64> ||
            (std::is_same_v<Type, long double> && sizeof(long double) == sizeof(f64));
        constexpr bool is_fp32 = std::is_same_v<Type, f32>;
        constexpr bool use_i = is_nonbool_integral_v<Type> || is_pointer_decay_v<T> || std::is_same_v<Type, std::nullptr_t>;
        constexpr bool is_u = std::is_unsigned_v<Type>;

        if constexpr (!(Bits == 128 || Bits == 256 || Bits == 512 || Bits == 1024 || Bits == 2048)) {
            return std::type_identity<void>{};
        }
        else if constexpr (is_fp64) {
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
            if constexpr (Bits == __ARM_FEATURE_SVE_BITS) return std::type_identity<sve_f64_t>{};
            else
#endif
            return std::type_identity<sve_fixed_vec<f64, Bits>>{};
        }
        else if constexpr (is_fp32) {
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
            if constexpr (Bits == __ARM_FEATURE_SVE_BITS) return std::type_identity<sve_f32_t>{};
            else
#endif
            return std::type_identity<sve_fixed_vec<f32, Bits>>{};
        }
        else if constexpr (use_i) {
            if constexpr (sizeof(Type) == 1 && is_u) {
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
                if constexpr (Bits == __ARM_FEATURE_SVE_BITS) return std::type_identity<sve_u8_t>{};
                else
#endif
                return std::type_identity<sve_fixed_vec<u8, Bits>>{};
            }
            else if constexpr (sizeof(Type) == 1) {
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
                if constexpr (Bits == __ARM_FEATURE_SVE_BITS) return std::type_identity<sve_s8_t>{};
                else
#endif
                return std::type_identity<sve_fixed_vec<i8, Bits>>{};
            }
            else if constexpr (sizeof(Type) == 2 && is_u) {
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
                if constexpr (Bits == __ARM_FEATURE_SVE_BITS) return std::type_identity<sve_u16_t>{};
                else
#endif
                return std::type_identity<sve_fixed_vec<u16, Bits>>{};
            }
            else if constexpr (sizeof(Type) == 2) {
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
                if constexpr (Bits == __ARM_FEATURE_SVE_BITS) return std::type_identity<sve_s16_t>{};
                else
#endif
                return std::type_identity<sve_fixed_vec<i16, Bits>>{};
            }
            else if constexpr (sizeof(Type) == 4 && is_u) {
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
                if constexpr (Bits == __ARM_FEATURE_SVE_BITS) return std::type_identity<sve_u32_t>{};
                else
#endif
                return std::type_identity<sve_fixed_vec<u32, Bits>>{};
            }
            else if constexpr (sizeof(Type) == 4) {
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
                if constexpr (Bits == __ARM_FEATURE_SVE_BITS) return std::type_identity<sve_s32_t>{};
                else
#endif
                return std::type_identity<sve_fixed_vec<i32, Bits>>{};
            }
            else if constexpr (sizeof(Type) == 8 && is_u) {
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
                if constexpr (Bits == __ARM_FEATURE_SVE_BITS) return std::type_identity<sve_u64_t>{};
                else
#endif
                return std::type_identity<sve_fixed_vec<u64, Bits>>{};
            }
            else if constexpr (sizeof(Type) == 8) {
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
                if constexpr (Bits == __ARM_FEATURE_SVE_BITS) return std::type_identity<sve_s64_t>{};
                else
#endif
                return std::type_identity<sve_fixed_vec<i64, Bits>>{};
            }
            else {
                return std::type_identity<void>{};
            }
        }
        else {
            return std::type_identity<void>{};
        }
    }

    template <class T, u32 Bits>
    using sve_vec_for_bits_t = typename decltype(deduce_sve_fixed_vec_for_bits<T, Bits>())::type;
#endif

template <class T, u32 Width, u32 SveBits = arch::arm_sve_bits>
struct deduce_simd_vector_type_impl {
private:
    using Type = std::decay_t<T>;

    static constexpr bool is_fp64 = std::is_same_v<Type, f64> ||
        (std::is_same_v<Type, long double> && sizeof(long double) == sizeof(f64));
    static constexpr bool is_fp32 = std::is_same_v<Type, f32>;
    static constexpr bool use_i = is_nonbool_integral_v<Type> || is_pointer_decay_v<T> || std::is_same_v<Type, std::nullptr_t>;
    static constexpr bool is_u = std::is_unsigned_v<Type>;

    static consteval auto deduce_type() noexcept {
#if defined(raze_processor_x86)
        if constexpr (Width == 512) {
            if constexpr (is_fp64) return std::type_identity<__m512d>{};
            else if constexpr (is_fp32) return std::type_identity<__m512>{};
            else if constexpr (use_i) return std::type_identity<__m512i>{};
            else return std::type_identity<void>{};
        }
        else if constexpr (Width == 256) {
            if constexpr (is_fp64) return std::type_identity<__m256d>{};
            else if constexpr (is_fp32) return std::type_identity<__m256>{};
            else if constexpr (use_i) return std::type_identity<__m256i>{};
            else return std::type_identity<void>{};
        }
        else if constexpr (Width == 128) {
            if constexpr (is_fp64) return std::type_identity<__m128d>{};
            else if constexpr (is_fp32) return std::type_identity<__m128>{};
            else if constexpr (use_i) return std::type_identity<__m128i>{};
            else return std::type_identity<void>{};
        }
        else {
            return std::type_identity<void>{};
        }
#elif defined(raze_processor_arm_64)
#  if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
        if constexpr (SveBits > 0 && Width == SveBits) {
            return std::type_identity<sve_vec_for_bits_t<T, SveBits>>{};
        }
        else
#  endif
#  if RAZE_HAS_NEON_SUPPORT
        if constexpr (Width == 128) {
            if constexpr (is_fp64) return std::type_identity<float64x2_t>{};
            else if constexpr (is_fp32) return std::type_identity<float32x4_t>{};
            else if constexpr (use_i) {
                if constexpr (sizeof(Type) == 1 && is_u)      return std::type_identity<uint8x16_t>{};
                else if constexpr (sizeof(Type) == 1)         return std::type_identity<int8x16_t>{};
                else if constexpr (sizeof(Type) == 2 && is_u) return std::type_identity<uint16x8_t>{};
                else if constexpr (sizeof(Type) == 2)         return std::type_identity<int16x8_t>{};
                else if constexpr (sizeof(Type) == 4 && is_u) return std::type_identity<uint32x4_t>{};
                else if constexpr (sizeof(Type) == 4)         return std::type_identity<int32x4_t>{};
                else if constexpr (sizeof(Type) == 8 && is_u) return std::type_identity<uint64x2_t>{};
                else if constexpr (sizeof(Type) == 8)         return std::type_identity<int64x2_t>{};
                else                                          return std::type_identity<void>{};
            }
            else return std::type_identity<void>{};
        }
        else
#  endif
        {
            return std::type_identity<void>{};
        }
#else
        return std::type_identity<void>{};
#endif
    }
public:
    using type = typename decltype(deduce_type())::type;
};

template <class T, u32 Width, u32 SveBits = arch::arm_sve_bits>
using deduce_simd_vector_type = typename deduce_simd_vector_type_impl<T, Width, SveBits>::type;

__RAZE_TRAITS_NAMESPACE_END