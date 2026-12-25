#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_RISCVCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_RISCVCOMMON_H_
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Cast.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <src/raze/vx/VlaTypes.h>
#include <cstddef>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class V>
concept rvv_intrin_type = is_rvv_intrin_type<std::remove_cvref_t<V>>::value;

template <class V>
concept rvv_mask_type = rvv_intrin_type<V>;

template <class T> struct is_rvv_sizeless_type : std::false_type {};
template <class T> struct rvv_lmul : std::integral_constant<sizetype, 1> {};
template <class T> constexpr inline sizetype rvv_lmul_v = rvv_lmul<std::remove_cvref_t<T>>::value;

#define RAZE_REG_RVV_SIZELESS_BASE(L) \
    template <> struct is_rvv_sizeless_type<vint8m##L##_t>   : std::true_type {}; \
    template <> struct is_rvv_sizeless_type<vuint8m##L##_t>  : std::true_type {}; \
    template <> struct is_rvv_sizeless_type<vint16m##L##_t>  : std::true_type {}; \
    template <> struct is_rvv_sizeless_type<vuint16m##L##_t> : std::true_type {}; \
    template <> struct is_rvv_sizeless_type<vint32m##L##_t>  : std::true_type {}; \
    template <> struct is_rvv_sizeless_type<vuint32m##L##_t> : std::true_type {}; \
    template <> struct rvv_lmul<vint8m##L##_t>   : std::integral_constant<sizetype, L> {}; \
    template <> struct rvv_lmul<vuint8m##L##_t>  : std::integral_constant<sizetype, L> {}; \
    template <> struct rvv_lmul<vint16m##L##_t>  : std::integral_constant<sizetype, L> {}; \
    template <> struct rvv_lmul<vuint16m##L##_t> : std::integral_constant<sizetype, L> {}; \
    template <> struct rvv_lmul<vint32m##L##_t>  : std::integral_constant<sizetype, L> {}; \
    template <> struct rvv_lmul<vuint32m##L##_t> : std::integral_constant<sizetype, L> {};

RAZE_REG_RVV_SIZELESS_BASE(1)
RAZE_REG_RVV_SIZELESS_BASE(2)
RAZE_REG_RVV_SIZELESS_BASE(4)
RAZE_REG_RVV_SIZELESS_BASE(8)
#undef RAZE_REG_RVV_SIZELESS_BASE

#if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
#  define RAZE_REG_RVV_SIZELESS_I64(L) \
    template <> struct is_rvv_sizeless_type<vint64m##L##_t>  : std::true_type {}; \
    template <> struct is_rvv_sizeless_type<vuint64m##L##_t> : std::true_type {}; \
    template <> struct rvv_lmul<vint64m##L##_t>  : std::integral_constant<sizetype, L> {}; \
    template <> struct rvv_lmul<vuint64m##L##_t> : std::integral_constant<sizetype, L> {};
RAZE_REG_RVV_SIZELESS_I64(1)
RAZE_REG_RVV_SIZELESS_I64(2)
RAZE_REG_RVV_SIZELESS_I64(4)
RAZE_REG_RVV_SIZELESS_I64(8)
#  undef RAZE_REG_RVV_SIZELESS_I64
#endif
#if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
template <> struct is_rvv_sizeless_type<vfloat32m1_t> : std::true_type {};
template <> struct is_rvv_sizeless_type<vfloat32m2_t> : std::true_type {};
template <> struct is_rvv_sizeless_type<vfloat32m4_t> : std::true_type {};
template <> struct is_rvv_sizeless_type<vfloat32m8_t> : std::true_type {};
template <> struct rvv_lmul<vfloat32m2_t> : std::integral_constant<sizetype, 2> {};
template <> struct rvv_lmul<vfloat32m4_t> : std::integral_constant<sizetype, 4> {};
template <> struct rvv_lmul<vfloat32m8_t> : std::integral_constant<sizetype, 8> {};
#endif
#if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
template <> struct is_rvv_sizeless_type<vfloat64m1_t> : std::true_type {};
template <> struct is_rvv_sizeless_type<vfloat64m2_t> : std::true_type {};
template <> struct is_rvv_sizeless_type<vfloat64m4_t> : std::true_type {};
template <> struct is_rvv_sizeless_type<vfloat64m8_t> : std::true_type {};
template <> struct rvv_lmul<vfloat64m2_t> : std::integral_constant<sizetype, 2> {};
template <> struct rvv_lmul<vfloat64m4_t> : std::integral_constant<sizetype, 4> {};
template <> struct rvv_lmul<vfloat64m8_t> : std::integral_constant<sizetype, 8> {};
#endif

template <class V>
concept rvv_sizeless_type = is_rvv_sizeless_type<std::remove_cvref_t<V>>::value && !rvv_intrin_type<V>;

template <class M> struct is_rvv_bool_type : std::false_type {};
template <> struct is_rvv_bool_type<vbool1_t>  : std::true_type {};
template <> struct is_rvv_bool_type<vbool2_t>  : std::true_type {};
template <> struct is_rvv_bool_type<vbool4_t>  : std::true_type {};
template <> struct is_rvv_bool_type<vbool8_t>  : std::true_type {};
template <> struct is_rvv_bool_type<vbool16_t> : std::true_type {};
template <> struct is_rvv_bool_type<vbool32_t> : std::true_type {};
#if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
template <> struct is_rvv_bool_type<vbool64_t> : std::true_type {};
#endif

template <class Elem, sizetype Lmul>
consteval auto deduce_rvv_vec() noexcept {
    auto pick = []<class M1, class M2, class M4, class M8>() consteval {
        if constexpr (Lmul == 1)      return std::type_identity<M1>{};
        else if constexpr (Lmul == 2) return std::type_identity<M2>{};
        else if constexpr (Lmul == 4) return std::type_identity<M4>{};
        else                          return std::type_identity<M8>{};
    };
    if constexpr (std::is_same_v<Elem, i8>)       return pick.template operator()<vint8m1_t, vint8m2_t, vint8m4_t, vint8m8_t>();
    else if constexpr (std::is_same_v<Elem, u8>)  return pick.template operator()<vuint8m1_t, vuint8m2_t, vuint8m4_t, vuint8m8_t>();
    else if constexpr (std::is_same_v<Elem, i16>) return pick.template operator()<vint16m1_t, vint16m2_t, vint16m4_t, vint16m8_t>();
    else if constexpr (std::is_same_v<Elem, u16>) return pick.template operator()<vuint16m1_t, vuint16m2_t, vuint16m4_t, vuint16m8_t>();
    else if constexpr (std::is_same_v<Elem, i32>) return pick.template operator()<vint32m1_t, vint32m2_t, vint32m4_t, vint32m8_t>();
    else if constexpr (std::is_same_v<Elem, u32>) return pick.template operator()<vuint32m1_t, vuint32m2_t, vuint32m4_t, vuint32m8_t>();
#if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
    else if constexpr (std::is_same_v<Elem, i64>) return pick.template operator()<vint64m1_t, vint64m2_t, vint64m4_t, vint64m8_t>();
    else if constexpr (std::is_same_v<Elem, u64>) return pick.template operator()<vuint64m1_t, vuint64m2_t, vuint64m4_t, vuint64m8_t>();
#endif
#if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
    else if constexpr (std::is_same_v<Elem, f32>) return pick.template operator()<vfloat32m1_t, vfloat32m2_t, vfloat32m4_t, vfloat32m8_t>();
#endif
#if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
    else                                          return pick.template operator()<vfloat64m1_t, vfloat64m2_t, vfloat64m4_t, vfloat64m8_t>();
#endif
}

template <class Elem, sizetype Lmul = 1>
using rvv_vec_t = typename decltype(deduce_rvv_vec<Elem, Lmul>())::type;

template <class M>
concept rvv_bool_type = is_rvv_bool_type<std::remove_cvref_t<M>>::value && !rvv_intrin_type<M>;

template <class V>
concept rvv_any_vec_type = rvv_intrin_type<V> || rvv_sizeless_type<V>;

template <class V>
concept rvv_any_mask_type = rvv_mask_type<V> || rvv_bool_type<V> || vla_pred_type<V>;

template <rvv_sizeless_type To, rvv_sizeless_type From>
raze_nodiscard raze_always_inline To rvv_reinterpret(From v) noexcept {
    using CleanFrom = std::remove_cvref_t<From>;
    using CleanTo = std::remove_cvref_t<To>;

    if constexpr (std::is_same_v<CleanTo, CleanFrom>) {
        return v;
    }
    else {
        constexpr sizetype Lmul = rvv_lmul_v<CleanFrom>;
#define RAZE_RVV_REINT_LMUL(L) \
        if constexpr (Lmul == L) { \
            vuint8m##L##_t raw{}; \
            if constexpr (std::is_same_v<CleanFrom, vuint8m##L##_t>)        raw = v; \
            else if constexpr (std::is_same_v<CleanFrom, vint8m##L##_t>)    raw = __riscv_vreinterpret_v_i8m##L##_u8m##L(v); \
            else if constexpr (std::is_same_v<CleanFrom, vint16m##L##_t>)   raw = __riscv_vreinterpret_v_u16m##L##_u8m##L(__riscv_vreinterpret_v_i16m##L##_u16m##L(v)); \
            else if constexpr (std::is_same_v<CleanFrom, vuint16m##L##_t>)  raw = __riscv_vreinterpret_v_u16m##L##_u8m##L(v); \
            else if constexpr (std::is_same_v<CleanFrom, vint32m##L##_t>)   raw = __riscv_vreinterpret_v_u32m##L##_u8m##L(__riscv_vreinterpret_v_i32m##L##_u32m##L(v)); \
            else if constexpr (std::is_same_v<CleanFrom, vuint32m##L##_t>)  raw = __riscv_vreinterpret_v_u32m##L##_u8m##L(v); \
            else if constexpr (std::is_same_v<CleanFrom, vint64m##L##_t>)   raw = __riscv_vreinterpret_v_u64m##L##_u8m##L(__riscv_vreinterpret_v_i64m##L##_u64m##L(v)); \
            else if constexpr (std::is_same_v<CleanFrom, vuint64m##L##_t>)  raw = __riscv_vreinterpret_v_u64m##L##_u8m##L(v); \
            else if constexpr (std::is_same_v<CleanFrom, vfloat32m##L##_t>) raw = __riscv_vreinterpret_v_u32m##L##_u8m##L(__riscv_vreinterpret_v_f32m##L##_u32m##L(v)); \
            else                                                            raw = __riscv_vreinterpret_v_u64m##L##_u8m##L(__riscv_vreinterpret_v_f64m##L##_u64m##L(v)); \
            if constexpr (std::is_same_v<CleanTo, vuint8m##L##_t>)          return raw; \
            else if constexpr (std::is_same_v<CleanTo, vint8m##L##_t>)      return __riscv_vreinterpret_v_u8m##L##_i8m##L(raw); \
            else if constexpr (std::is_same_v<CleanTo, vint16m##L##_t>)     return __riscv_vreinterpret_v_u16m##L##_i16m##L(__riscv_vreinterpret_v_u8m##L##_u16m##L(raw)); \
            else if constexpr (std::is_same_v<CleanTo, vuint16m##L##_t>)    return __riscv_vreinterpret_v_u8m##L##_u16m##L(raw); \
            else if constexpr (std::is_same_v<CleanTo, vint32m##L##_t>)     return __riscv_vreinterpret_v_u32m##L##_i32m##L(__riscv_vreinterpret_v_u8m##L##_u32m##L(raw)); \
            else if constexpr (std::is_same_v<CleanTo, vuint32m##L##_t>)    return __riscv_vreinterpret_v_u8m##L##_u32m##L(raw); \
            else if constexpr (std::is_same_v<CleanTo, vint64m##L##_t>)     return __riscv_vreinterpret_v_u64m##L##_i64m##L(__riscv_vreinterpret_v_u8m##L##_u64m##L(raw)); \
            else if constexpr (std::is_same_v<CleanTo, vuint64m##L##_t>)    return __riscv_vreinterpret_v_u8m##L##_u64m##L(raw); \
            else if constexpr (std::is_same_v<CleanTo, vfloat32m##L##_t>)   return __riscv_vreinterpret_v_u32m##L##_f32m##L(__riscv_vreinterpret_v_u8m##L##_u32m##L(raw)); \
            else                                                            return __riscv_vreinterpret_v_u64m##L##_f64m##L(__riscv_vreinterpret_v_u8m##L##_u64m##L(raw)); \
        }
        RAZE_RVV_REINT_LMUL(1)
        else RAZE_RVV_REINT_LMUL(2)
        else RAZE_RVV_REINT_LMUL(4)
        else RAZE_RVV_REINT_LMUL(8)
#undef RAZE_RVV_REINT_LMUL
    }
}

template <arithmetic_type T>
using rvv_mask_vec_t = std::conditional_t<sizeof(T) == 1, traits::rvv_u8_t,
    std::conditional_t<sizeof(T) == 2, traits::rvv_u16_t,
    std::conditional_t<sizeof(T) == 4, traits::rvv_u32_t,
#if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
    std::conditional_t<sizeof(T) == 8, traits::rvv_u64_t, void>>>>;
#else
    void>>>;
#endif

template <class T>
consteval std::size_t rvv_vl() noexcept {
    return static_cast<std::size_t>(arch::riscv_rvv_bits / (8u * sizeof(T)));
}

consteval std::size_t rvv_bytes_vl() noexcept {
    return static_cast<std::size_t>(arch::riscv_rvv_bits / 8u);
}

template <class T, sizetype Lmul = 1>
raze_nodiscard raze_always_inline std::size_t rvv_vlmax() noexcept {
#define RAZE_RVV_VLMAX_CASE(L) \
    if constexpr (Lmul == L) { \
        if constexpr (sizeof(T) == 1)      return static_cast<std::size_t>(__riscv_vsetvlmax_e8m##L()); \
        else if constexpr (sizeof(T) == 2) return static_cast<std::size_t>(__riscv_vsetvlmax_e16m##L()); \
        else if constexpr (sizeof(T) == 4) return static_cast<std::size_t>(__riscv_vsetvlmax_e32m##L()); \
        else                               return static_cast<std::size_t>(__riscv_vsetvlmax_e64m##L()); \
    }
    RAZE_RVV_VLMAX_CASE(1)
    else RAZE_RVV_VLMAX_CASE(2)
    else RAZE_RVV_VLMAX_CASE(4)
    else RAZE_RVV_VLMAX_CASE(8)
#undef RAZE_RVV_VLMAX_CASE
}

template <class M>
raze_nodiscard raze_always_inline std::size_t rvv_bool_vlmax() noexcept {
    if constexpr (std::is_same_v<M, vbool1_t>)       return static_cast<std::size_t>(__riscv_vsetvlmax_e8m8());
    else if constexpr (std::is_same_v<M, vbool2_t>)  return static_cast<std::size_t>(__riscv_vsetvlmax_e8m4());
    else if constexpr (std::is_same_v<M, vbool4_t>)  return static_cast<std::size_t>(__riscv_vsetvlmax_e8m2());
    else if constexpr (std::is_same_v<M, vbool8_t>)  return static_cast<std::size_t>(__riscv_vsetvlmax_e8m1());
    else if constexpr (std::is_same_v<M, vbool16_t>) return static_cast<std::size_t>(__riscv_vsetvlmax_e16m1());
    else if constexpr (std::is_same_v<M, vbool32_t>) return static_cast<std::size_t>(__riscv_vsetvlmax_e32m1());
    else                                             return static_cast<std::size_t>(__riscv_vsetvlmax_e64m1());
}

template <class Elem, sizetype Lmul>
raze_nodiscard raze_always_inline auto rvv_vle_u(const void* mem, std::size_t vl) noexcept {
#define RAZE_RVV_VLE_CASE(L) \
    if constexpr (Lmul == L) { \
        if constexpr (sizeof(Elem) == 1)      return __riscv_vle8_v_u8m##L(static_cast<const std::uint8_t*>(mem), vl); \
        else if constexpr (sizeof(Elem) == 2) return __riscv_vle16_v_u16m##L(static_cast<const std::uint16_t*>(mem), vl); \
        else if constexpr (sizeof(Elem) == 4) return __riscv_vle32_v_u32m##L(static_cast<const std::uint32_t*>(mem), vl); \
        else                                  return __riscv_vle64_v_u64m##L(static_cast<const std::uint64_t*>(mem), vl); \
    }
    RAZE_RVV_VLE_CASE(1)
    else RAZE_RVV_VLE_CASE(2)
    else RAZE_RVV_VLE_CASE(4)
    else RAZE_RVV_VLE_CASE(8)
#undef RAZE_RVV_VLE_CASE
}

template <class Elem, sizetype Lmul>
raze_nodiscard raze_always_inline auto rvv_vid_u(std::size_t vl) noexcept {
#define RAZE_RVV_VID_CASE(L) \
    if constexpr (Lmul == L) { \
        if constexpr (sizeof(Elem) == 1)      return __riscv_vid_v_u8m##L(vl); \
        else if constexpr (sizeof(Elem) == 2) return __riscv_vid_v_u16m##L(vl); \
        else if constexpr (sizeof(Elem) == 4) return __riscv_vid_v_u32m##L(vl); \
        else                                  return __riscv_vid_v_u64m##L(vl); \
    }
    RAZE_RVV_VID_CASE(1)
    else RAZE_RVV_VID_CASE(2)
    else RAZE_RVV_VID_CASE(4)
    else RAZE_RVV_VID_CASE(8)
#undef RAZE_RVV_VID_CASE
}

template <class V, class T>
raze_nodiscard raze_always_inline std::size_t rvv_vl_for() noexcept {
    if constexpr (rvv_sizeless_type<V>)      return rvv_vlmax<T, rvv_lmul_v<V>>();
    else if constexpr (vla_pred_type<V>)     return rvv_vlmax<T, vla_lmul_v<V>>();
    else if constexpr (rvv_bool_type<V>)     return rvv_bool_vlmax<V>();
    else                                     return rvv_vl<T>();
}

template <class V>
raze_nodiscard raze_always_inline std::size_t rvv_bytes_vl_for() noexcept {
    if constexpr (rvv_sizeless_type<V> || rvv_bool_type<V> || vla_pred_type<V>)
        return rvv_vlmax<u8, rvv_lmul_v<V>>();
    else
        return rvv_bytes_vl();
}

template <class V>
concept rvv_native_simd = requires {
    { V::is_native() } -> std::same_as<bool>;
    typename V::tuple_type;
} && V::is_native() && rvv_intrin_type<typename meta::element_t<0, typename V::tuple_type>::unwrapped_type>;

#if RAZE_RVV_FIXED_VLEN
template <class V> raze_always_inline auto rvv_s8(V v)  noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<i8, rvv_lmul_v<V>>>(v);  else return as<traits::rvv_s8_t>(v); }
template <class V> raze_always_inline auto rvv_u8(V v)  noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<u8, rvv_lmul_v<V>>>(v);  else return as<traits::rvv_u8_t>(v); }
template <class V> raze_always_inline auto rvv_s16(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<i16, rvv_lmul_v<V>>>(v); else return as<traits::rvv_s16_t>(v); }
template <class V> raze_always_inline auto rvv_u16(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<u16, rvv_lmul_v<V>>>(v); else return as<traits::rvv_u16_t>(v); }
template <class V> raze_always_inline auto rvv_s32(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<i32, rvv_lmul_v<V>>>(v); else return as<traits::rvv_s32_t>(v); }
template <class V> raze_always_inline auto rvv_u32(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<u32, rvv_lmul_v<V>>>(v); else return as<traits::rvv_u32_t>(v); }
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
template <class V> raze_always_inline auto rvv_s64(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<i64, rvv_lmul_v<V>>>(v); else return as<traits::rvv_s64_t>(v); }
template <class V> raze_always_inline auto rvv_u64(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<u64, rvv_lmul_v<V>>>(v); else return as<traits::rvv_u64_t>(v); }
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
template <class V> raze_always_inline auto rvv_f32(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<f32, rvv_lmul_v<V>>>(v); else return as<traits::rvv_f32_t>(v); }
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
template <class V> raze_always_inline auto rvv_f64(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<f64, rvv_lmul_v<V>>>(v); else return as<traits::rvv_f64_t>(v); }
#  endif

template <rvv_any_vec_type To, class Rv>
raze_always_inline To rvv_ret(Rv v) noexcept {
    if constexpr (rvv_sizeless_type<To>) {
        return rvv_reinterpret<To>(v);
    }
    else {
        if constexpr (std::is_same_v<Rv, vint8m1_t>)         return as<To>(static_cast<traits::rvv_s8_t>(v));
        else if constexpr (std::is_same_v<Rv, vuint8m1_t>)   return as<To>(static_cast<traits::rvv_u8_t>(v));
        else if constexpr (std::is_same_v<Rv, vint16m1_t>)   return as<To>(static_cast<traits::rvv_s16_t>(v));
        else if constexpr (std::is_same_v<Rv, vuint16m1_t>)  return as<To>(static_cast<traits::rvv_u16_t>(v));
        else if constexpr (std::is_same_v<Rv, vint32m1_t>)   return as<To>(static_cast<traits::rvv_s32_t>(v));
        else if constexpr (std::is_same_v<Rv, vuint32m1_t>)  return as<To>(static_cast<traits::rvv_u32_t>(v));
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
        else if constexpr (std::is_same_v<Rv, vint64m1_t>)   return as<To>(static_cast<traits::rvv_s64_t>(v));
        else if constexpr (std::is_same_v<Rv, vuint64m1_t>)  return as<To>(static_cast<traits::rvv_u64_t>(v));
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
        else if constexpr (std::is_same_v<Rv, vfloat32m1_t>) return as<To>(static_cast<traits::rvv_f32_t>(v));
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
        else                                                 return as<To>(static_cast<traits::rvv_f64_t>(v));
#  endif
    }
}
#else
template <class V>
raze_always_inline auto rvv_u8(V v) noexcept {
    if constexpr (rvv_sizeless_type<V>) {
        return rvv_reinterpret<rvv_vec_t<u8, rvv_lmul_v<V>>>(v);
    }
    else {
        alignas(64) u8 buf[rvv_bytes_vl()];
        std::memcpy(buf, &v, sizeof(buf));
        return __riscv_vle8_v_u8m1(buf, rvv_bytes_vl());
    }
}

template <class V> raze_always_inline auto rvv_s8(V v)  noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<i8, rvv_lmul_v<V>>>(v);  else return __riscv_vreinterpret_v_u8m1_i8m1(rvv_u8(v)); }
template <class V> raze_always_inline auto rvv_u16(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<u16, rvv_lmul_v<V>>>(v); else return __riscv_vreinterpret_v_u8m1_u16m1(rvv_u8(v)); }
template <class V> raze_always_inline auto rvv_s16(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<i16, rvv_lmul_v<V>>>(v); else return __riscv_vreinterpret_v_u16m1_i16m1(rvv_u16(v)); }
template <class V> raze_always_inline auto rvv_u32(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<u32, rvv_lmul_v<V>>>(v); else return __riscv_vreinterpret_v_u8m1_u32m1(rvv_u8(v)); }
template <class V> raze_always_inline auto rvv_s32(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<i32, rvv_lmul_v<V>>>(v); else return __riscv_vreinterpret_v_u32m1_i32m1(rvv_u32(v)); }
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
template <class V> raze_always_inline auto rvv_u64(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<u64, rvv_lmul_v<V>>>(v); else return __riscv_vreinterpret_v_u8m1_u64m1(rvv_u8(v)); }
template <class V> raze_always_inline auto rvv_s64(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<i64, rvv_lmul_v<V>>>(v); else return __riscv_vreinterpret_v_u64m1_i64m1(rvv_u64(v)); }
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
template <class V> raze_always_inline auto rvv_f32(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<f32, rvv_lmul_v<V>>>(v); else return __riscv_vreinterpret_v_u32m1_f32m1(rvv_u32(v)); }
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
template <class V> raze_always_inline auto rvv_f64(V v) noexcept { if constexpr (rvv_sizeless_type<V>) return rvv_reinterpret<rvv_vec_t<f64, rvv_lmul_v<V>>>(v); else return __riscv_vreinterpret_v_u64m1_f64m1(rvv_u64(v)); }
#  endif

template <rvv_any_vec_type To, class Rv>
raze_always_inline To rvv_ret(Rv v) noexcept {
    if constexpr (rvv_sizeless_type<To>) {
        return rvv_reinterpret<To>(v);
    }
    else {
        vuint8m1_t raw{};
        if constexpr (std::is_same_v<Rv, vuint8m1_t>)        raw = v;
        else if constexpr (std::is_same_v<Rv, vint8m1_t>)    raw = __riscv_vreinterpret_v_i8m1_u8m1(v);
        else if constexpr (std::is_same_v<Rv, vint16m1_t>)   raw = __riscv_vreinterpret_v_u16m1_u8m1(__riscv_vreinterpret_v_i16m1_u16m1(v));
        else if constexpr (std::is_same_v<Rv, vuint16m1_t>)  raw = __riscv_vreinterpret_v_u16m1_u8m1(v);
        else if constexpr (std::is_same_v<Rv, vint32m1_t>)   raw = __riscv_vreinterpret_v_u32m1_u8m1(__riscv_vreinterpret_v_i32m1_u32m1(v));
        else if constexpr (std::is_same_v<Rv, vuint32m1_t>)  raw = __riscv_vreinterpret_v_u32m1_u8m1(v);
#  if !defined(__riscv_v_elen) || (__riscv_v_elen >= 64)
        else if constexpr (std::is_same_v<Rv, vint64m1_t>)   raw = __riscv_vreinterpret_v_u64m1_u8m1(__riscv_vreinterpret_v_i64m1_u64m1(v));
        else if constexpr (std::is_same_v<Rv, vuint64m1_t>)  raw = __riscv_vreinterpret_v_u64m1_u8m1(v);
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 32)
        else if constexpr (std::is_same_v<Rv, vfloat32m1_t>) raw = __riscv_vreinterpret_v_u32m1_u8m1(__riscv_vreinterpret_v_f32m1_u32m1(v));
#  endif
#  if !defined(__riscv_v_elen_fp) || (__riscv_v_elen_fp >= 64)
        else                                                 raw = __riscv_vreinterpret_v_u64m1_u8m1(__riscv_vreinterpret_v_f64m1_u64m1(v));
#  endif

        alignas(64) u8 buf[rvv_bytes_vl()];
        __riscv_vse8_v_u8m1(buf, raw, rvv_bytes_vl());
        To out{};
        std::memcpy(&out, buf, sizeof(buf));
        return out;
    }
}
#endif

raze_nodiscard raze_always_inline vuint8m1_t rvv_zero_u8(std::size_t byte_vl) noexcept {
    return __riscv_vmv_v_x_u8m1(0, byte_vl);
}

raze_nodiscard raze_always_inline vuint8m1_t rvv_zero_u8() noexcept {
    return rvv_zero_u8(rvv_bytes_vl());
}

template <rvv_any_vec_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V rvv_zero(std::size_t vl) noexcept {
    if constexpr (rvv_sizeless_type<V>) {
        constexpr sizetype L = rvv_lmul_v<V>;
#define RAZE_RVV_ZERO_CASE(LM) \
        if constexpr (L == LM) { \
            if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vmv_v_x_u8m##LM(0, vl)); \
            else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vmv_v_x_u16m##LM(0, vl)); \
            else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vmv_v_x_u32m##LM(0, vl)); \
            else                               return rvv_ret<V>(__riscv_vmv_v_x_u64m##LM(0, vl)); \
        }
        RAZE_RVV_ZERO_CASE(1)
        else RAZE_RVV_ZERO_CASE(2)
        else RAZE_RVV_ZERO_CASE(4)
        else RAZE_RVV_ZERO_CASE(8)
#undef RAZE_RVV_ZERO_CASE
    }
    else {
        if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vmv_v_x_u8m1(0, vl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vmv_v_x_u16m1(0, vl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vmv_v_x_u32m1(0, vl));
        else                               return rvv_ret<V>(__riscv_vmv_v_x_u64m1(0, vl));
    }
}

raze_nodiscard raze_always_inline vuint8m1_t rvv_allones_u8(std::size_t byte_vl) noexcept {
    return __riscv_vmv_v_x_u8m1(0xFFu, byte_vl);
}

raze_nodiscard raze_always_inline vuint8m1_t rvv_allones_u8() noexcept {
    return rvv_allones_u8(rvv_bytes_vl());
}

template <arithmetic_type T, sizetype Lmul = 1>
struct rvv_pred_select {
    static consteval auto deduce() noexcept {
        constexpr sizetype ratio = (sizeof(T) * 8) / Lmul;
        if constexpr (ratio == 1)       return std::type_identity<vbool1_t>{};
        else if constexpr (ratio == 2)  return std::type_identity<vbool2_t>{};
        else if constexpr (ratio == 4)  return std::type_identity<vbool4_t>{};
        else if constexpr (ratio == 8)  return std::type_identity<vbool8_t>{};
        else if constexpr (ratio == 16) return std::type_identity<vbool16_t>{};
        else if constexpr (ratio == 32) return std::type_identity<vbool32_t>{};
        else                            return std::type_identity<vbool64_t>{};
    }
    using type = typename decltype(deduce())::type;
};

template <arithmetic_type T, sizetype Lmul = 1>
using rvv_pred_t = typename rvv_pred_select<T, Lmul>::type;

template <class V, arithmetic_type T>
using rvv_mask_return_t = std::conditional_t<rvv_sizeless_type<V>, rvv_pred_t<T, rvv_lmul_v<V>>, rvv_mask_vec_t<T>>;

template <arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline auto rvv_to_pred(M mask, std::size_t vl) noexcept {
    if constexpr (rvv_bool_type<M>) {
        return mask;
    }
    else if constexpr (vla_pred_type<M>) {
        (void)vl;
        return vla_to_raw_mask(mask);
    }
    else {
        if constexpr (sizeof(T) == 1)      return __riscv_vmslt_vx_i8m1_b8(rvv_s8(mask), 0, vl);
        else if constexpr (sizeof(T) == 2) return __riscv_vmslt_vx_i16m1_b16(rvv_s16(mask), 0, vl);
        else if constexpr (sizeof(T) == 4) return __riscv_vmslt_vx_i32m1_b32(rvv_s32(mask), 0, vl);
        else                               return __riscv_vmslt_vx_i64m1_b64(rvv_s64(mask), 0, vl);
    }
}

template <rvv_any_mask_type R, arithmetic_type T, class Pred>
raze_nodiscard raze_always_inline R rvv_from_pred(Pred pred, std::size_t vl) noexcept {
    if constexpr (rvv_bool_type<R>)    return pred;
    else if constexpr (sizeof(T) == 1) return rvv_ret<R>(__riscv_vmerge_vxm_i8m1(__riscv_vmv_v_x_i8m1(0, vl), -1, pred, vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<R>(__riscv_vmerge_vxm_i16m1(__riscv_vmv_v_x_i16m1(0, vl), -1, pred, vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<R>(__riscv_vmerge_vxm_i32m1(__riscv_vmv_v_x_i32m1(0, vl), -1, pred, vl));
    else                               return rvv_ret<R>(__riscv_vmerge_vxm_i64m1(__riscv_vmv_v_x_i64m1(0, vl), -1, pred, vl));
}

template <arithmetic_type T, rvv_mask_type M>
raze_nodiscard raze_always_inline auto rvv_to_pred(M mask) noexcept {
    return rvv_to_pred<T>(mask, rvv_vl<T>());
}

template <rvv_mask_type R, arithmetic_type T, class Pred>
raze_nodiscard raze_always_inline R rvv_from_pred(Pred pred) noexcept {
    return rvv_from_pred<R, T>(pred, rvv_vl<T>());
}

template <arithmetic_type T, rvv_any_mask_type R, rvv_any_mask_type M>
raze_nodiscard raze_always_inline R rvv_mask_and(R r, M mask, std::size_t vl) noexcept {
    if constexpr (rvv_bool_type<R>) {
        if constexpr (vla_pred_type<M>) {
            if (static_cast<std::size_t>(mask.vl) >= vl)
                return r;
        }
        return __riscv_vmand(r, rvv_to_pred<T>(mask, vl), vl);
    }
    else {
        return rvv_ret<R>(__riscv_vand_vv_u8m1(rvv_u8(r), rvv_u8(mask), vl * sizeof(T)));
    }
}

template <class M, class Res>
raze_always_inline Res rvv_mask_and(Res r, M mask) noexcept {
    return rvv_ret<Res>(__riscv_vand_vv_u8m1(rvv_u8(r), rvv_u8(mask), rvv_bytes_vl()));
}

template <arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V rvv_select_raw(V x, V src, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);
        if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vmv_v_v_u8m1_tu(rvv_u8(src), rvv_u8(x), mvl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vmv_v_v_u16m1_tu(rvv_u16(src), rvv_u16(x), mvl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vmv_v_v_u32m1_tu(rvv_u32(src), rvv_u32(x), mvl));
        else                               return rvv_ret<V>(__riscv_vmv_v_v_u64m1_tu(rvv_u64(src), rvv_u64(x), mvl));
    }
    else {
        const auto pred = rvv_to_pred<T>(mask, vl);
        if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vmerge_vvm_u8m1(rvv_u8(src), rvv_u8(x), pred, vl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vmerge_vvm_u16m1(rvv_u16(src), rvv_u16(x), pred, vl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vmerge_vvm_u32m1(rvv_u32(src), rvv_u32(x), pred, vl));
        else                               return rvv_ret<V>(__riscv_vmerge_vvm_u64m1(rvv_u64(src), rvv_u64(x), pred, vl));
    }
}

template <arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V rvv_selectz_raw(V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);
        if (mvl >= vl) return x;
        const auto z = rvv_zero<V, T>(vl);
        return rvv_select_raw<T>(x, z, mask, vl);
    }
    else if constexpr (rvv_bool_type<M>) {
        if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vmerge_vvm_u8m1(__riscv_vmv_v_x_u8m1(0, vl), rvv_u8(x), mask, vl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vmerge_vvm_u16m1(__riscv_vmv_v_x_u16m1(0, vl), rvv_u16(x), mask, vl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vmerge_vvm_u32m1(__riscv_vmv_v_x_u32m1(0, vl), rvv_u32(x), mask, vl));
        else                               return rvv_ret<V>(__riscv_vmerge_vvm_u64m1(__riscv_vmv_v_x_u64m1(0, vl), rvv_u64(x), mask, vl));
    }
    else {
        return rvv_ret<V>(__riscv_vand_vv_u8m1(rvv_u8(x), rvv_u8(mask), vl * sizeof(T)));
    }
}

template <arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V rvv_select_raw(V x, V src, M mask) noexcept {
    return rvv_select_raw<T>(x, src, mask, rvv_vl<T>());
}

template <rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V rvv_selectz_raw(V x, M mask) noexcept {
    return rvv_ret<V>(__riscv_vand_vv_u8m1(rvv_u8(x), rvv_u8(mask), rvv_bytes_vl()));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
