#ifndef RAZE_GUARD_SRC_RAZE_VX_VLATYPES_H_
#define RAZE_GUARD_SRC_RAZE_VX_VLATYPES_H_
#include <src/raze/vx/hw/SimdIntegralTypesCheck.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/compatibility/Nodiscard.h>
#include <cstdint>
#include <iosfwd>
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
template <class T> struct vla_lmul : std::integral_constant<sizetype, 1> {};
template <class T> constexpr inline sizetype vla_lmul_v = vla_lmul<std::remove_cvref_t<T>>::value;

template <class Elem, sizetype Lmul = 1>
raze_nodiscard raze_always_inline std::size_t vla_ptrue_cnt() noexcept;

template <class T, sizetype Lmul = 1>
struct vla_pred {
    using value_type = T;
    static constexpr sizetype lmul = Lmul;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t& raw;
#else
    sizetype vl = 0;
#endif

    template <class CharT, class Traits>
    friend std::basic_ostream<CharT, Traits>& operator<<(
        std::basic_ostream<CharT, Traits>& os, const vla_pred& p)
    {
        os.put(os.widen('['));
#if __RAZE_SVE_VLA_ACTIVE
        constexpr sizetype elem_bytes = sizeof(T);
        const auto n = static_cast<sizetype>(svcntb() / elem_bytes);
        std::uint8_t buf[256]{};
        svst1_u8(svptrue_b8(), buf, svdup_n_u8_z(p.raw, 1u));
        for (sizetype i = 0; i < n; ++i) {
            if (i > 0) {
                os.put(os.widen(','));
                os.put(os.widen(' '));
            }
            os << static_cast<bool>(buf[i * elem_bytes] != 0);
        }
#elif __RAZE_RVV_VLA_ACTIVE
        const auto n = static_cast<sizetype>(vla_ptrue_cnt<T, Lmul>());
        for (sizetype i = 0; i < n; ++i) {
            if (i > 0) {
                os.put(os.widen(','));
                os.put(os.widen(' '));
            }
            os << static_cast<bool>(i < p.vl);
        }
#else
        (void)p;
#endif
        os.put(os.widen(']'));
        return os;
    }
};

template <class P> struct is_vla_pred : std::false_type {};
template <class T, sizetype Lmul> struct is_vla_pred<vla_pred<T, Lmul>> : std::true_type {};
template <class T, sizetype Lmul> struct vla_lmul<vla_pred<T, Lmul>> : std::integral_constant<sizetype, Lmul> {};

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
#define RAZE_REG_RVV_VEC(VecType, ElemType, L)                             \
    template <> struct is_vla_simd<VecType>    : std::true_type {};        \
    template <> struct vla_value_type<VecType> { using type = ElemType; }; \
    template <> struct vla_lmul<VecType>       : std::integral_constant<sizetype, L> {};

#define RAZE_REG_RVV_LMUL_INT(L) \
    RAZE_REG_RVV_VEC(vint8m##L##_t,   i8,  L) \
    RAZE_REG_RVV_VEC(vuint8m##L##_t,  u8,  L) \
    RAZE_REG_RVV_VEC(vint16m##L##_t,  i16, L) \
    RAZE_REG_RVV_VEC(vuint16m##L##_t, u16, L) \
    RAZE_REG_RVV_VEC(vint32m##L##_t,  i32, L) \
    RAZE_REG_RVV_VEC(vuint32m##L##_t, u32, L)

RAZE_REG_RVV_LMUL_INT(1)
RAZE_REG_RVV_LMUL_INT(2)
RAZE_REG_RVV_LMUL_INT(4)
RAZE_REG_RVV_LMUL_INT(8)
#undef RAZE_REG_RVV_LMUL_INT

#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
#    define RAZE_REG_RVV_LMUL_I64(L) \
        RAZE_REG_RVV_VEC(vint64m##L##_t,  i64, L) \
        RAZE_REG_RVV_VEC(vuint64m##L##_t, u64, L)
RAZE_REG_RVV_LMUL_I64(1)
RAZE_REG_RVV_LMUL_I64(2)
RAZE_REG_RVV_LMUL_I64(4)
RAZE_REG_RVV_LMUL_I64(8)
#    undef RAZE_REG_RVV_LMUL_I64
#  endif

#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
RAZE_REG_RVV_VEC(vfloat32m1_t, f32, 1)
RAZE_REG_RVV_VEC(vfloat32m2_t, f32, 2)
RAZE_REG_RVV_VEC(vfloat32m4_t, f32, 4)
RAZE_REG_RVV_VEC(vfloat32m8_t, f32, 8)
#  endif

#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
RAZE_REG_RVV_VEC(vfloat64m1_t, f64, 1)
RAZE_REG_RVV_VEC(vfloat64m2_t, f64, 2)
RAZE_REG_RVV_VEC(vfloat64m4_t, f64, 4)
RAZE_REG_RVV_VEC(vfloat64m8_t, f64, 8)
#  endif
#undef RAZE_REG_RVV_VEC

template <> struct is_vla_mask<vbool1_t>     : std::true_type {};
template <> struct is_vla_mask<vbool2_t>     : std::true_type {};
template <> struct is_vla_mask<vbool4_t>     : std::true_type {};
template <> struct is_vla_mask<vbool8_t>     : std::true_type {};
template <> struct is_vla_mask<vbool16_t>    : std::true_type {};
template <> struct is_vla_mask<vbool32_t>    : std::true_type {};
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
template <> struct is_vla_mask<vbool64_t>    : std::true_type {};
#  endif

template <> struct vla_value_type<vbool1_t>     { using type = u8; };
template <> struct vla_value_type<vbool2_t>     { using type = u8; };
template <> struct vla_value_type<vbool4_t>     { using type = u8; };
template <> struct vla_value_type<vbool8_t>     { using type = u8; };
template <> struct vla_value_type<vbool16_t>    { using type = u16; };
template <> struct vla_value_type<vbool32_t>    { using type = u32; };
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
template <> struct vla_value_type<vbool64_t>    { using type = u64; };
#  endif
#endif

template <class T, sizetype Lmul>
struct vla_value_type<vla_pred<T, Lmul>> {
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

template <class T, sizetype Lmul = 1>
consteval auto deduce_vla_raw_simd() noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    (void)Lmul;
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
    auto pick = []<class M1, class M2, class M4, class M8>() consteval {
        if constexpr (Lmul == 1)      return std::type_identity<M1>{};
        else if constexpr (Lmul == 2) return std::type_identity<M2>{};
        else if constexpr (Lmul == 4) return std::type_identity<M4>{};
        else if constexpr (Lmul == 8) return std::type_identity<M8>{};
        else                          return std::type_identity<void>{};
    };
    if constexpr (std::is_same_v<Norm, i8>)       return pick.template operator()<vint8m1_t, vint8m2_t, vint8m4_t, vint8m8_t>();
    else if constexpr (std::is_same_v<Norm, u8>)  return pick.template operator()<vuint8m1_t, vuint8m2_t, vuint8m4_t, vuint8m8_t>();
    else if constexpr (std::is_same_v<Norm, i16>) return pick.template operator()<vint16m1_t, vint16m2_t, vint16m4_t, vint16m8_t>();
    else if constexpr (std::is_same_v<Norm, u16>) return pick.template operator()<vuint16m1_t, vuint16m2_t, vuint16m4_t, vuint16m8_t>();
    else if constexpr (std::is_same_v<Norm, i32>) return pick.template operator()<vint32m1_t, vint32m2_t, vint32m4_t, vint32m8_t>();
    else if constexpr (std::is_same_v<Norm, u32>) return pick.template operator()<vuint32m1_t, vuint32m2_t, vuint32m4_t, vuint32m8_t>();
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
    else if constexpr (std::is_same_v<Norm, i64>) return pick.template operator()<vint64m1_t, vint64m2_t, vint64m4_t, vint64m8_t>();
    else if constexpr (std::is_same_v<Norm, u64>) return pick.template operator()<vuint64m1_t, vuint64m2_t, vuint64m4_t, vuint64m8_t>();
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
    else if constexpr (std::is_same_v<Norm, f32>) return pick.template operator()<vfloat32m1_t, vfloat32m2_t, vfloat32m4_t, vfloat32m8_t>();
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
    else if constexpr (std::is_same_v<Norm, f64>) return pick.template operator()<vfloat64m1_t, vfloat64m2_t, vfloat64m4_t, vfloat64m8_t>();
#  endif
    else                                          return std::type_identity<void>{};
#else
    return std::type_identity<void>{};
#endif
}

template <class T, sizetype Lmul = 1>
consteval auto deduce_vla_raw_mask() noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    (void)Lmul;
    using Norm = vla_norm_t<T>;
    if constexpr (!std::is_void_v<Norm>) return std::type_identity<svbool_t>{};
    else return std::type_identity<void>{};
#elif __RAZE_RVV_VLA_ACTIVE
    using Norm = vla_norm_t<T>;
    if constexpr (std::is_void_v<Norm> || (Lmul != 1 && Lmul != 2 && Lmul != 4 && Lmul != 8)) {
        return std::type_identity<void>{};
    }
    else {
        constexpr sizetype ratio = (sizeof(Norm) * 8) / Lmul;
        if constexpr (ratio == 1)       return std::type_identity<vbool1_t>{};
        else if constexpr (ratio == 2)  return std::type_identity<vbool2_t>{};
        else if constexpr (ratio == 4)  return std::type_identity<vbool4_t>{};
        else if constexpr (ratio == 8)  return std::type_identity<vbool8_t>{};
        else if constexpr (ratio == 16) return std::type_identity<vbool16_t>{};
        else if constexpr (ratio == 32) return std::type_identity<vbool32_t>{};
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
        else if constexpr (ratio == 64) return std::type_identity<vbool64_t>{};
#  endif
        else                            return std::type_identity<void>{};
    }
#else
    return std::type_identity<void>{};
#endif
}

template <class T, sizetype Lmul = 1>
using vla_raw_simd_t = typename decltype(deduce_vla_raw_simd<T, Lmul>())::type;

template <class T, sizetype Lmul = 1>
using vla_raw_mask_t = typename decltype(deduce_vla_raw_mask<T, Lmul>())::type;

template <arch::ISA ISA>
consteval bool is_vla_isa_v() noexcept {
    return (has_sve<ISA> && !RAZE_SVE_FIXED_VLEN) ||
           (has_rvv<ISA> && !RAZE_RVV_FIXED_VLEN);
}

template <class T, arch::ISA ISA = target_isa(), sizetype Lmul = 1>
struct vla_tag {
    using value_type = T;
    using mask_type  = vla_pred<T, Lmul>;
    static constexpr arch::ISA isa = ISA;
    static constexpr sizetype lmul = Lmul;
};

template <class T> struct is_vla_tag : std::false_type {};
template <class T, arch::ISA ISA, sizetype Lmul> struct is_vla_tag<vla_tag<T, ISA, Lmul>> : std::true_type {};
template <class T, arch::ISA ISA, sizetype Lmul> struct vla_lmul<vla_tag<T, ISA, Lmul>> : std::integral_constant<sizetype, Lmul> {};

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
    constexpr sizetype Lmul = vla_lmul_v<Vec>;
    if constexpr (std::is_same_v<Vec, vla_raw_simd_t<Norm, Lmul>>) {
        return v;
    }
    else {
#define RAZE_VLA_REINT_CASE(L) \
        if constexpr (Lmul == L) { \
            auto to_u8 = [](Vec x) raze_always_inline_lambda -> vuint8m##L##_t { \
                if constexpr (std::is_same_v<Vec, vuint8m##L##_t>)        return x; \
                else if constexpr (std::is_same_v<Vec, vint8m##L##_t>)    return __riscv_vreinterpret_v_i8m##L##_u8m##L(x); \
                else if constexpr (std::is_same_v<Vec, vint16m##L##_t>)   return __riscv_vreinterpret_v_u16m##L##_u8m##L(__riscv_vreinterpret_v_i16m##L##_u16m##L(x)); \
                else if constexpr (std::is_same_v<Vec, vuint16m##L##_t>)  return __riscv_vreinterpret_v_u16m##L##_u8m##L(x); \
                else if constexpr (std::is_same_v<Vec, vint32m##L##_t>)   return __riscv_vreinterpret_v_u32m##L##_u8m##L(__riscv_vreinterpret_v_i32m##L##_u32m##L(x)); \
                else if constexpr (std::is_same_v<Vec, vuint32m##L##_t>)  return __riscv_vreinterpret_v_u32m##L##_u8m##L(x); \
                else if constexpr (std::is_same_v<Vec, vint64m##L##_t>)   return __riscv_vreinterpret_v_u64m##L##_u8m##L(__riscv_vreinterpret_v_i64m##L##_u64m##L(x)); \
                else if constexpr (std::is_same_v<Vec, vuint64m##L##_t>)  return __riscv_vreinterpret_v_u64m##L##_u8m##L(x); \
                else if constexpr (std::is_same_v<Vec, vfloat32m##L##_t>) return __riscv_vreinterpret_v_u32m##L##_u8m##L(__riscv_vreinterpret_v_f32m##L##_u32m##L(x)); \
                else                                                      return __riscv_vreinterpret_v_u64m##L##_u8m##L(__riscv_vreinterpret_v_f64m##L##_u64m##L(x)); \
            }; \
            const vuint8m##L##_t raw = to_u8(v); \
            if constexpr (std::is_same_v<Norm, u8>)       return raw; \
            else if constexpr (std::is_same_v<Norm, i8>)  return __riscv_vreinterpret_v_u8m##L##_i8m##L(raw); \
            else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vreinterpret_v_u16m##L##_i16m##L(__riscv_vreinterpret_v_u8m##L##_u16m##L(raw)); \
            else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vreinterpret_v_u8m##L##_u16m##L(raw); \
            else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vreinterpret_v_u32m##L##_i32m##L(__riscv_vreinterpret_v_u8m##L##_u32m##L(raw)); \
            else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vreinterpret_v_u8m##L##_u32m##L(raw); \
            else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vreinterpret_v_u64m##L##_i64m##L(__riscv_vreinterpret_v_u8m##L##_u64m##L(raw)); \
            else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vreinterpret_v_u8m##L##_u64m##L(raw); \
            else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vreinterpret_v_u32m##L##_f32m##L(__riscv_vreinterpret_v_u8m##L##_u32m##L(raw)); \
            else                                          return __riscv_vreinterpret_v_u64m##L##_f64m##L(__riscv_vreinterpret_v_u8m##L##_u64m##L(raw)); \
        }
        RAZE_VLA_REINT_CASE(1)
        else RAZE_VLA_REINT_CASE(2)
        else RAZE_VLA_REINT_CASE(4)
        else RAZE_VLA_REINT_CASE(8)
#undef RAZE_VLA_REINT_CASE
    }
#else
    return v;
#endif
}

template <class Elem, sizetype Lmul>
raze_nodiscard raze_always_inline std::size_t vla_ptrue_cnt() noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    (void)Lmul;
    return static_cast<std::size_t>(svcntb()) / sizeof(Norm);
#elif __RAZE_RVV_VLA_ACTIVE
#define RAZE_VLA_VLMAX_CASE(L) \
    if constexpr (Lmul == L) { \
        if constexpr (sizeof(Norm) == 1)      return static_cast<std::size_t>(__riscv_vsetvlmax_e8m##L()); \
        else if constexpr (sizeof(Norm) == 2) return static_cast<std::size_t>(__riscv_vsetvlmax_e16m##L()); \
        else if constexpr (sizeof(Norm) == 4) return static_cast<std::size_t>(__riscv_vsetvlmax_e32m##L()); \
        else                                  return static_cast<std::size_t>(__riscv_vsetvlmax_e64m##L()); \
    }
    RAZE_VLA_VLMAX_CASE(1)
    else RAZE_VLA_VLMAX_CASE(2)
    else RAZE_VLA_VLMAX_CASE(4)
    else RAZE_VLA_VLMAX_CASE(8)
#undef RAZE_VLA_VLMAX_CASE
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
        constexpr sizetype Lmul = MP::lmul;
        const std::size_t vlmax = vla_ptrue_cnt<Elem, Lmul>();
        const std::size_t clamped = (static_cast<std::size_t>(mp.vl) > vlmax) ? vlmax : static_cast<std::size_t>(mp.vl);
        if constexpr ((sizeof(Elem) * 8) / Lmul == 1) {
            if (clamped >= vlmax) return __riscv_vmset_m_b1(vlmax);
            const std::size_t vl16 = __riscv_vsetvlmax_e16m1();
            const std::size_t full_words = clamped >> 4;
            const std::size_t rem_bits = clamped & 15u;
            const auto wid = __riscv_vid_v_u16m1(vl16);
            const auto full_m = __riscv_vmsltu_vx_u16m1_b16(wid, static_cast<std::uint16_t>(full_words), vl16);
            const auto part_m = __riscv_vmseq_vx_u16m1_b16(wid, static_cast<std::uint16_t>(full_words), vl16);
            const auto tail_val = static_cast<std::uint16_t>((1u << rem_bits) - 1u);
            auto words = __riscv_vmv_v_x_u16m1(0u, vl16);
            words = __riscv_vmerge_vxm_u16m1(words, static_cast<std::uint16_t>(0xFFFFu), full_m, vl16);
            words = __riscv_vmerge_vxm_u16m1(words, tail_val, part_m, vl16);
            return __riscv_vreinterpret_v_u8m1_b1(__riscv_vreinterpret_v_u16m1_u8m1(words));
        }
        else if constexpr (sizeof(Elem) == 1) {
            constexpr sizetype ratio = 8 / Lmul;
            auto make_mask = [&](auto idx, auto vl) raze_always_inline_lambda {
                if constexpr (ratio == 8)      return __riscv_vmsltu_vx_u16m2_b8(idx, static_cast<std::uint16_t>(clamped), vl);
                else if constexpr (ratio == 4) return __riscv_vmsltu_vx_u16m4_b4(idx, static_cast<std::uint16_t>(clamped), vl);
                else                           return __riscv_vmsltu_vx_u16m8_b2(idx, static_cast<std::uint16_t>(clamped), vl);
            };
            auto make_vid = [&]() raze_always_inline_lambda {
                if constexpr (Lmul == 1)      return __riscv_vid_v_u16m2(vlmax);
                else if constexpr (Lmul == 2) return __riscv_vid_v_u16m4(vlmax);
                else                          return __riscv_vid_v_u16m8(vlmax);
            };
            if (clamped >= vlmax) {
                if constexpr (ratio == 8)      return __riscv_vmset_m_b8(vlmax);
                else if constexpr (ratio == 4) return __riscv_vmset_m_b4(vlmax);
                else                           return __riscv_vmset_m_b2(vlmax);
            }
            return make_mask(make_vid(), vlmax);
        }
#define RAZE_VLA_TOMASK_CASE(L) \
        if constexpr (Lmul == L) { \
            if constexpr (sizeof(Elem) == 2) return __riscv_vmsltu(__riscv_vid_v_u16m##L(vlmax), static_cast<std::uint16_t>(clamped), vlmax); \
            else if constexpr (sizeof(Elem) == 4) return __riscv_vmsltu(__riscv_vid_v_u32m##L(vlmax), static_cast<std::uint32_t>(clamped), vlmax); \
            else                                  return __riscv_vmsltu(__riscv_vid_v_u64m##L(vlmax), static_cast<std::uint64_t>(clamped), vlmax); \
        }
        else RAZE_VLA_TOMASK_CASE(1)
        else RAZE_VLA_TOMASK_CASE(2)
        else RAZE_VLA_TOMASK_CASE(4)
        else RAZE_VLA_TOMASK_CASE(8)
#undef RAZE_VLA_TOMASK_CASE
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
