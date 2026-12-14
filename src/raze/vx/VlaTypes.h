#ifndef RAZE_GUARD_SRC_RAZE_VX_VLATYPES_H_
#define RAZE_GUARD_SRC_RAZE_VX_VLATYPES_H_
#include <src/raze/vx/hw/SimdIntegralTypesCheck.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/compatibility/Nodiscard.h>
#include <cstdint>
#include <type_traits>

#undef __RAZE_SVE_VLA_ACTIVE
#undef __RAZE_RVV_VLA_ACTIVE

#if defined(raze_processor_arm_64) && (__RAZE_CUR_HAS_SVE != 0) && !RAZE_SVE_FIXED_VLEN
#  define __RAZE_SVE_VLA_ACTIVE 1
#else
#  define __RAZE_SVE_VLA_ACTIVE 0
#endif

#if defined(raze_processor_riscv) && (RAZE_HAS_RVV_SUPPORT != 0) && !RAZE_RVV_FIXED_VLEN
#  define __RAZE_RVV_VLA_ACTIVE 1
#else
#  define __RAZE_RVV_VLA_ACTIVE 0
#endif

__RAZE_VX_NAMESPACE_BEGIN

template <class V> struct is_vla_simd : std::false_type {};
template <class M> struct is_vla_mask : std::false_type {};
template <class V> struct vla_value_type { using type = void; };

template <class T>
struct vla_pred {
    using value_type = T;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t& raw;
#else
    sizetype vl = 0;
#endif
};

template <class P> struct is_vla_pred : std::false_type {};
template <class T> struct is_vla_pred<vla_pred<T>> : std::true_type {};

#if __RAZE_SVE_VLA_ACTIVE
template <> struct is_vla_simd<svint8_t>    : std::true_type {};
template <> struct is_vla_simd<svuint8_t>   : std::true_type {};
template <> struct is_vla_simd<svint16_t>   : std::true_type {};
template <> struct is_vla_simd<svuint16_t>  : std::true_type {};
template <> struct is_vla_simd<svint32_t>   : std::true_type {};
template <> struct is_vla_simd<svuint32_t>  : std::true_type {};
template <> struct is_vla_simd<svint64_t>   : std::true_type {};
template <> struct is_vla_simd<svuint64_t>  : std::true_type {};
template <> struct is_vla_simd<svfloat32_t> : std::true_type {};
template <> struct is_vla_simd<svfloat64_t> : std::true_type {};

template <> struct is_vla_mask<svbool_t>    : std::true_type {};

template <> struct vla_value_type<svint8_t>    { using type = i8; };
template <> struct vla_value_type<svuint8_t>   { using type = u8; };
template <> struct vla_value_type<svint16_t>   { using type = i16; };
template <> struct vla_value_type<svuint16_t>  { using type = u16; };
template <> struct vla_value_type<svint32_t>   { using type = i32; };
template <> struct vla_value_type<svuint32_t>  { using type = u32; };
template <> struct vla_value_type<svint64_t>   { using type = i64; };
template <> struct vla_value_type<svuint64_t>  { using type = u64; };
template <> struct vla_value_type<svfloat32_t> { using type = f32; };
template <> struct vla_value_type<svfloat64_t> { using type = f64; };
#endif

#if __RAZE_RVV_VLA_ACTIVE
template <> struct is_vla_simd<vint8m1_t>    : std::true_type {};
template <> struct is_vla_simd<vuint8m1_t>   : std::true_type {};
template <> struct is_vla_simd<vint16m1_t>   : std::true_type {};
template <> struct is_vla_simd<vuint16m1_t>  : std::true_type {};
template <> struct is_vla_simd<vint32m1_t>   : std::true_type {};
template <> struct is_vla_simd<vuint32m1_t>  : std::true_type {};
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
template <> struct is_vla_simd<vint64m1_t>   : std::true_type {};
template <> struct is_vla_simd<vuint64m1_t>  : std::true_type {};
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
template <> struct is_vla_simd<vfloat32m1_t> : std::true_type {};
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
template <> struct is_vla_simd<vfloat64m1_t> : std::true_type {};
#  endif

template <> struct is_vla_mask<vbool8_t>     : std::true_type {};
template <> struct is_vla_mask<vbool16_t>    : std::true_type {};
template <> struct is_vla_mask<vbool32_t>    : std::true_type {};
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
template <> struct is_vla_mask<vbool64_t>    : std::true_type {};
#  endif

template <> struct vla_value_type<vint8m1_t>    { using type = i8; };
template <> struct vla_value_type<vuint8m1_t>   { using type = u8; };
template <> struct vla_value_type<vint16m1_t>   { using type = i16; };
template <> struct vla_value_type<vuint16m1_t>  { using type = u16; };
template <> struct vla_value_type<vint32m1_t>   { using type = i32; };
template <> struct vla_value_type<vuint32m1_t>  { using type = u32; };
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
template <> struct vla_value_type<vint64m1_t>   { using type = i64; };
template <> struct vla_value_type<vuint64m1_t>  { using type = u64; };
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
template <> struct vla_value_type<vfloat32m1_t> { using type = f32; };
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
template <> struct vla_value_type<vfloat64m1_t> { using type = f64; };
#  endif

template <> struct vla_value_type<vbool8_t>     { using type = u8; };
template <> struct vla_value_type<vbool16_t>    { using type = u16; };
template <> struct vla_value_type<vbool32_t>    { using type = u32; };
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
template <> struct vla_value_type<vbool64_t>    { using type = u64; };
#  endif
#endif

template <class T>
struct vla_value_type<vla_pred<T>> {
    using type = T;
};

template <class V>
constexpr inline bool is_vla_simd_v = is_vla_simd<std::remove_cvref_t<V>>::value;

template <class M>
constexpr inline bool is_vla_mask_v = is_vla_mask<std::remove_cvref_t<M>>::value;

template <class P>
constexpr inline bool is_vla_pred_v = is_vla_pred<std::remove_cvref_t<P>>::value;

template <class T>
constexpr inline bool is_vla_type_v = is_vla_simd_v<T> || is_vla_mask_v<T>;

template <class T>
concept vla_simd_type = is_vla_simd_v<T>;

template <class T>
concept vla_mask_type = is_vla_mask_v<T>;

template <class T>
concept vla_pred_type = is_vla_pred_v<T>;

template <class T>
concept vla_mask_or_pred_type = vla_mask_type<T> || vla_pred_type<T>;

template <class T>
concept vla_simd_or_mask_type = vla_simd_type<T> || vla_mask_type<T>;

template <class V>
using vla_value_type_t = typename vla_value_type<std::remove_cvref_t<V>>::type;

template <class T>
concept vla_fp_simd_type = vla_simd_type<T> && std::floating_point<vla_value_type_t<T>>;

template <class T>
concept vla_integral_simd_type = vla_simd_type<T> && std::integral<vla_value_type_t<T>>;

template <vla_simd_type V>
struct vla_ref;

template <class T>
struct is_vla_ref : std::false_type {};

template <vla_simd_type V>
struct is_vla_ref<vla_ref<V>> : std::true_type {};

template <class T>
concept vla_ref_type = is_vla_ref<std::remove_cvref_t<T>>::value ||
    requires { typename std::remove_cvref_t<T>::__raze_vla_ref_tag; };

template <class T>
raze_nodiscard raze_always_inline constexpr decltype(auto) vla_unwrap(T&& x) noexcept {
    if constexpr (vla_ref_type<T>) return x._raw;
    else return std::forward<T>(x);
}

#if __RAZE_RVV_VLA_ACTIVE
constexpr inline bool is_rvv_vla_active_v = true;
#else
constexpr inline bool is_rvv_vla_active_v = false;
#endif

template <class First, class... Rest>
raze_nodiscard raze_always_inline constexpr auto vla_extract_pg(const First& first, const Rest&... rest) noexcept {
    if constexpr (is_rvv_vla_active_v) {
        if constexpr (vla_ref_type<First>) return first._pg;
        else if constexpr (sizeof...(Rest) > 0) return vla_extract_pg(rest...);
        else return 0;
    }
    else {
        return 0;
    }
}

template <class Tag>
using tag_value_type_t = typename std::remove_cvref_t<Tag>::value_type;

template <class T>
consteval auto deduce_vla_norm_scalar() noexcept {
    using Clean = std::decay_t<T>;
    if constexpr (std::is_pointer_v<Clean> || std::is_null_pointer_v<Clean>) {
        return std::type_identity<std::conditional_t<sizeof(void*) == 8, u64, u32>>{};
    }
    else if constexpr (std::is_enum_v<Clean>) {
        return deduce_vla_norm_scalar<std::underlying_type_t<Clean>>();
    }
    else if constexpr (std::is_same_v<Clean, f32>) {
        return std::type_identity<f32>{};
    }
    else if constexpr (std::is_same_v<Clean, f64> || (std::is_same_v<Clean, long double> && sizeof(long double) == 8)) {
        return std::type_identity<f64>{};
    }
    else if constexpr (std::is_integral_v<Clean> && !std::is_same_v<Clean, bool>) {
        if constexpr (sizeof(Clean) == 1)      return std::type_identity<std::conditional_t<std::is_signed_v<Clean>, i8, u8>>{};
        else if constexpr (sizeof(Clean) == 2) return std::type_identity<std::conditional_t<std::is_signed_v<Clean>, i16, u16>>{};
        else if constexpr (sizeof(Clean) == 4) return std::type_identity<std::conditional_t<std::is_signed_v<Clean>, i32, u32>>{};
        else                                   return std::type_identity<std::conditional_t<std::is_signed_v<Clean>, i64, u64>>{};
    }
    else {
        return std::type_identity<void>{};
    }
}

template <class T>
using vla_norm_t = typename decltype(deduce_vla_norm_scalar<T>())::type;

template <class Norm>
consteval auto deduce_vla_c_elem() noexcept {
    if constexpr (std::is_same_v<Norm, i8>) return std::type_identity<std::int8_t>{};
    else if constexpr (std::is_same_v<Norm, u8>) return std::type_identity<std::uint8_t>{};
    else if constexpr (std::is_same_v<Norm, i16>) return std::type_identity<std::int16_t>{};
    else if constexpr (std::is_same_v<Norm, u16>) return std::type_identity<std::uint16_t>{};
    else if constexpr (std::is_same_v<Norm, i32>) return std::type_identity<std::int32_t>{};
    else if constexpr (std::is_same_v<Norm, u32>) return std::type_identity<std::uint32_t>{};
    else if constexpr (std::is_same_v<Norm, i64>) return std::type_identity<std::int64_t>{};
    else if constexpr (std::is_same_v<Norm, u64>) return std::type_identity<std::uint64_t>{};
    else if constexpr (std::is_same_v<Norm, f32>) return std::type_identity<float>{};
    else return std::type_identity<double>{};
}

template <class Norm>
using vla_c_elem_t = typename decltype(deduce_vla_c_elem<Norm>())::type;

template <class T>
consteval auto deduce_vla_raw_simd() noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    using Norm = vla_norm_t<T>;
    if constexpr (std::is_same_v<Norm, f32>)      return std::type_identity<svfloat32_t>{};
    else if constexpr (std::is_same_v<Norm, f64>) return std::type_identity<svfloat64_t>{};
    else if constexpr (std::is_same_v<Norm, i8>)  return std::type_identity<svint8_t>{};
    else if constexpr (std::is_same_v<Norm, u8>)  return std::type_identity<svuint8_t>{};
    else if constexpr (std::is_same_v<Norm, i16>) return std::type_identity<svint16_t>{};
    else if constexpr (std::is_same_v<Norm, u16>) return std::type_identity<svuint16_t>{};
    else if constexpr (std::is_same_v<Norm, i32>) return std::type_identity<svint32_t>{};
    else if constexpr (std::is_same_v<Norm, u32>) return std::type_identity<svuint32_t>{};
    else if constexpr (std::is_same_v<Norm, i64>) return std::type_identity<svint64_t>{};
    else if constexpr (std::is_same_v<Norm, u64>) return std::type_identity<svuint64_t>{};
    else                                          return std::type_identity<void>{};
#elif __RAZE_RVV_VLA_ACTIVE
    using Norm = vla_norm_t<T>;
    if constexpr (std::is_same_v<Norm, i8>)       return std::type_identity<vint8m1_t>{};
    else if constexpr (std::is_same_v<Norm, u8>)  return std::type_identity<vuint8m1_t>{};
    else if constexpr (std::is_same_v<Norm, i16>) return std::type_identity<vint16m1_t>{};
    else if constexpr (std::is_same_v<Norm, u16>) return std::type_identity<vuint16m1_t>{};
    else if constexpr (std::is_same_v<Norm, i32>) return std::type_identity<vint32m1_t>{};
    else if constexpr (std::is_same_v<Norm, u32>) return std::type_identity<vuint32m1_t>{};
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
    else if constexpr (std::is_same_v<Norm, i64>) return std::type_identity<vint64m1_t>{};
    else if constexpr (std::is_same_v<Norm, u64>) return std::type_identity<vuint64m1_t>{};
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
    else if constexpr (std::is_same_v<Norm, f32>) return std::type_identity<vfloat32m1_t>{};
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
    else if constexpr (std::is_same_v<Norm, f64>) return std::type_identity<vfloat64m1_t>{};
#  endif
    else                                          return std::type_identity<void>{};
#else
    return std::type_identity<void>{};
#endif
}

template <class T>
consteval auto deduce_vla_raw_mask() noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    using Norm = vla_norm_t<T>;
    if constexpr (!std::is_void_v<Norm>) return std::type_identity<svbool_t>{};
    else return std::type_identity<void>{};
#elif __RAZE_RVV_VLA_ACTIVE
    using Norm = vla_norm_t<T>;
    if constexpr (std::is_void_v<Norm>)     return std::type_identity<void>{};
    else if constexpr (sizeof(Norm) == 1)   return std::type_identity<vbool8_t>{};
    else if constexpr (sizeof(Norm) == 2)   return std::type_identity<vbool16_t>{};
    else if constexpr (sizeof(Norm) == 4)   return std::type_identity<vbool32_t>{};
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
    else if constexpr (sizeof(Norm) == 8)   return std::type_identity<vbool64_t>{};
#  endif
    else                                    return std::type_identity<void>{};
#else
    return std::type_identity<void>{};
#endif
}

template <class T>
using vla_raw_simd_t = typename decltype(deduce_vla_raw_simd<T>())::type;

template <class T>
using vla_raw_mask_t = typename decltype(deduce_vla_raw_mask<T>())::type;

template <arch::ISA ISA>
consteval bool is_vla_isa_v() noexcept {
    return (has_sve<ISA> && !RAZE_SVE_FIXED_VLEN) ||
           (has_rvv<ISA> && !RAZE_RVV_FIXED_VLEN);
}

template <class T, arch::ISA ISA = target_isa()>
struct vla_tag {
    using value_type = T;
    using mask_type  = vla_pred<T>;
    static constexpr arch::ISA isa = ISA;
};

template <class T> struct is_vla_tag : std::false_type {};
template <class T, arch::ISA ISA> struct is_vla_tag<vla_tag<T, ISA>> : std::true_type {};

template <class T>
concept vla_tag_type = is_vla_tag<std::remove_cvref_t<T>>::value;

template <class Elem, class Vec>
raze_nodiscard raze_always_inline auto vla_reinterpret(Vec v) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (std::is_same_v<Vec, vla_raw_simd_t<Norm>>) {
        return v;
    }
    else {
        auto to_u8 = [](Vec x) raze_always_inline_lambda -> svuint8_t {
            if constexpr (std::is_same_v<Vec, svuint8_t>)        return x;
            else if constexpr (std::is_same_v<Vec, svint8_t>)    return svreinterpret_u8_s8(x);
            else if constexpr (std::is_same_v<Vec, svint16_t>)   return svreinterpret_u8_s16(x);
            else if constexpr (std::is_same_v<Vec, svuint16_t>)  return svreinterpret_u8_u16(x);
            else if constexpr (std::is_same_v<Vec, svint32_t>)   return svreinterpret_u8_s32(x);
            else if constexpr (std::is_same_v<Vec, svuint32_t>)  return svreinterpret_u8_u32(x);
            else if constexpr (std::is_same_v<Vec, svint64_t>)   return svreinterpret_u8_s64(x);
            else if constexpr (std::is_same_v<Vec, svuint64_t>)  return svreinterpret_u8_u64(x);
            else if constexpr (std::is_same_v<Vec, svfloat32_t>) return svreinterpret_u8_f32(x);
            else                                                 return svreinterpret_u8_f64(x);
        };
        const svuint8_t raw = to_u8(v);
        if constexpr (std::is_same_v<Norm, u8>)       return raw;
        else if constexpr (std::is_same_v<Norm, i8>)  return svreinterpret_s8_u8(raw);
        else if constexpr (std::is_same_v<Norm, i16>) return svreinterpret_s16_u8(raw);
        else if constexpr (std::is_same_v<Norm, u16>) return svreinterpret_u16_u8(raw);
        else if constexpr (std::is_same_v<Norm, i32>) return svreinterpret_s32_u8(raw);
        else if constexpr (std::is_same_v<Norm, u32>) return svreinterpret_u32_u8(raw);
        else if constexpr (std::is_same_v<Norm, i64>) return svreinterpret_s64_u8(raw);
        else if constexpr (std::is_same_v<Norm, u64>) return svreinterpret_u64_u8(raw);
        else if constexpr (std::is_same_v<Norm, f32>) return svreinterpret_f32_u8(raw);
        else                                          return svreinterpret_f64_u8(raw);
    }
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (std::is_same_v<Vec, vla_raw_simd_t<Norm>>) {
        return v;
    }
    else {
        auto to_u8 = [](Vec x) raze_always_inline_lambda -> vuint8m1_t {
            if constexpr (std::is_same_v<Vec, vuint8m1_t>)        return x;
            else if constexpr (std::is_same_v<Vec, vint8m1_t>)    return __riscv_vreinterpret_v_i8m1_u8m1(x);
            else if constexpr (std::is_same_v<Vec, vint16m1_t>)   return __riscv_vreinterpret_v_u16m1_u8m1(__riscv_vreinterpret_v_i16m1_u16m1(x));
            else if constexpr (std::is_same_v<Vec, vuint16m1_t>)  return __riscv_vreinterpret_v_u16m1_u8m1(x);
            else if constexpr (std::is_same_v<Vec, vint32m1_t>)   return __riscv_vreinterpret_v_u32m1_u8m1(__riscv_vreinterpret_v_i32m1_u32m1(x));
            else if constexpr (std::is_same_v<Vec, vuint32m1_t>)  return __riscv_vreinterpret_v_u32m1_u8m1(x);
            else if constexpr (std::is_same_v<Vec, vint64m1_t>)   return __riscv_vreinterpret_v_u64m1_u8m1(__riscv_vreinterpret_v_i64m1_u64m1(x));
            else if constexpr (std::is_same_v<Vec, vuint64m1_t>)  return __riscv_vreinterpret_v_u64m1_u8m1(x);
            else if constexpr (std::is_same_v<Vec, vfloat32m1_t>) return __riscv_vreinterpret_v_u32m1_u8m1(__riscv_vreinterpret_v_f32m1_u32m1(x));
            else                                                  return __riscv_vreinterpret_v_u64m1_u8m1(__riscv_vreinterpret_v_f64m1_u64m1(x));
        };
        const vuint8m1_t raw = to_u8(v);
        if constexpr (std::is_same_v<Norm, u8>)       return raw;
        else if constexpr (std::is_same_v<Norm, i8>)  return __riscv_vreinterpret_v_u8m1_i8m1(raw);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vreinterpret_v_u16m1_i16m1(__riscv_vreinterpret_v_u8m1_u16m1(raw));
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vreinterpret_v_u8m1_u16m1(raw);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vreinterpret_v_u32m1_i32m1(__riscv_vreinterpret_v_u8m1_u32m1(raw));
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vreinterpret_v_u8m1_u32m1(raw);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vreinterpret_v_u64m1_i64m1(__riscv_vreinterpret_v_u8m1_u64m1(raw));
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vreinterpret_v_u8m1_u64m1(raw);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vreinterpret_v_u32m1_f32m1(__riscv_vreinterpret_v_u8m1_u32m1(raw));
        else                                          return __riscv_vreinterpret_v_u64m1_f64m1(__riscv_vreinterpret_v_u8m1_u64m1(raw));
    }
#else
    return v;
#endif
}

template <class Elem>
raze_nodiscard raze_always_inline std::size_t vla_ptrue_cnt() noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    return static_cast<std::size_t>(svcntb()) / sizeof(Norm);
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (sizeof(Norm) == 1)      return static_cast<std::size_t>(__riscv_vsetvlmax_e8m1());
    else if constexpr (sizeof(Norm) == 2) return static_cast<std::size_t>(__riscv_vsetvlmax_e16m1());
    else if constexpr (sizeof(Norm) == 4) return static_cast<std::size_t>(__riscv_vsetvlmax_e32m1());
    else                                  return static_cast<std::size_t>(__riscv_vsetvlmax_e64m1());
#else
    return 0;
#endif
}

template <vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline auto vla_to_raw_mask(const MP& mp) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (vla_pred_type<MP>) return mp.raw;
    else                             return mp;
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<MP>) {
        using Elem = vla_norm_t<typename MP::value_type>;
        const std::size_t vlmax = []() raze_always_inline_lambda -> std::size_t {
            if constexpr (sizeof(Elem) == 1)      return static_cast<std::size_t>(__riscv_vsetvlmax_e8m1());
            else if constexpr (sizeof(Elem) == 2) return static_cast<std::size_t>(__riscv_vsetvlmax_e16m1());
            else if constexpr (sizeof(Elem) == 4) return static_cast<std::size_t>(__riscv_vsetvlmax_e32m1());
            else                                  return static_cast<std::size_t>(__riscv_vsetvlmax_e64m1());
        }();
        const std::size_t clamped = (static_cast<std::size_t>(mp.vl) > vlmax) ? vlmax : static_cast<std::size_t>(mp.vl);
        if constexpr (sizeof(Elem) == 1) {
            if (clamped >= vlmax) return __riscv_vmset_m_b8(vlmax);
            return __riscv_vmsltu_vx_u16m2_b8(__riscv_vid_v_u16m2(vlmax), static_cast<std::uint16_t>(clamped), vlmax);
        }
        else if constexpr (sizeof(Elem) == 2) return __riscv_vmsltu_vx_u16m1_b16(__riscv_vid_v_u16m1(vlmax), static_cast<std::uint16_t>(clamped), vlmax);
        else if constexpr (sizeof(Elem) == 4) return __riscv_vmsltu_vx_u32m1_b32(__riscv_vid_v_u32m1(vlmax), static_cast<std::uint32_t>(clamped), vlmax);
        else                                  return __riscv_vmsltu_vx_u64m1_b64(__riscv_vid_v_u64m1(vlmax), static_cast<std::uint64_t>(clamped), vlmax);
    }
    else {
        return mp;
    }
#else
    return mp;
#endif
}

__RAZE_VX_NAMESPACE_END
#endif
