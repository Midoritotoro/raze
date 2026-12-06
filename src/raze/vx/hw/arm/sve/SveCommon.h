#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SVECOMMON_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SVECOMMON_H_
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Cast.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class V>
concept sve_intrin_type = is_sve_intrin_type<std::remove_cvref_t<V>>::value;

template <class V>
concept sve_mask_type = sve_intrin_type<V>;

using sve_f32_t = traits::sve_vec_for_bits_t<f32, target_sve_bits()>;
using sve_f64_t = traits::sve_vec_for_bits_t<f64, target_sve_bits()>;

using sve_s8_t  = traits::sve_vec_for_bits_t<i8, target_sve_bits()>;
using sve_s16_t = traits::sve_vec_for_bits_t<i16, target_sve_bits()>;
using sve_s32_t = traits::sve_vec_for_bits_t<i32, target_sve_bits()>;
using sve_s64_t = traits::sve_vec_for_bits_t<i64, target_sve_bits()>;

using sve_u8_t  = traits::sve_vec_for_bits_t<u8, target_sve_bits()>;
using sve_u16_t = traits::sve_vec_for_bits_t<u16, target_sve_bits()>;
using sve_u32_t = traits::sve_vec_for_bits_t<u32, target_sve_bits()>;
using sve_u64_t = traits::sve_vec_for_bits_t<u64, target_sve_bits()>;

template <arithmetic_type T>
using sve_mask_vec_t = std::conditional_t<sizeof(T) == 1, sve_u8_t,
    std::conditional_t<sizeof(T) == 2, sve_u16_t,
    std::conditional_t<sizeof(T) == 4, sve_u32_t,
    std::conditional_t<sizeof(T) == 8, sve_u64_t, void>>>>;

template <class V>
raze_always_inline svuint8_t sve_raw_u8(const V& v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<V>) {
        if (svcntb() != sizeof(V)) __builtin_unreachable();
        if constexpr (std::is_same_v<typename V::value_type, u8>)
            return svld1_u8(svptrue_b8(), v.data);
        else
            return svld1_u8(svptrue_b8(), reinterpret_cast<const uint8_t*>(v.data));
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else {
        return as<traits::sve_u8_t>(v);
    }
#endif
}

template <class V>
raze_always_inline svint8_t sve_s8(const V& v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<V>) {
        if (svcntb() != sizeof(V)) __builtin_unreachable();
        if constexpr (std::is_same_v<typename V::value_type, i8>) return svld1_s8(svptrue_b8(), v.data);
        else return svreinterpret_s8_u8(sve_raw_u8(v));
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else return as<traits::sve_s8_t>(v);
#endif
}

template <class V>
raze_always_inline svuint8_t sve_u8(const V& v) noexcept { return sve_raw_u8(v); }

template <class V>
raze_always_inline svint16_t sve_s16(const V& v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<V>) {
        if (svcntb() != sizeof(V)) __builtin_unreachable();
        if constexpr (std::is_same_v<typename V::value_type, i16>) return svld1_s16(svptrue_b16(), v.data);
        else return svreinterpret_s16_u8(sve_raw_u8(v));
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else return as<traits::sve_s16_t>(v);
#endif
}

template <class V>
raze_always_inline svuint16_t sve_u16(const V& v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<V>) {
        if (svcntb() != sizeof(V)) __builtin_unreachable();
        if constexpr (std::is_same_v<typename V::value_type, u16>) return svld1_u16(svptrue_b16(), v.data);
        else return svreinterpret_u16_u8(sve_raw_u8(v));
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else return as<traits::sve_u16_t>(v);
#endif
}

template <class V>
raze_always_inline svint32_t sve_s32(const V& v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<V>) {
        if (svcntb() != sizeof(V)) __builtin_unreachable();
        if constexpr (std::is_same_v<typename V::value_type, i32>) return svld1_s32(svptrue_b32(), v.data);
        else return svreinterpret_s32_u8(sve_raw_u8(v));
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else return as<traits::sve_s32_t>(v);
#endif
}

template <class V>
raze_always_inline svuint32_t sve_u32(const V& v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<V>) {
        if (svcntb() != sizeof(V)) __builtin_unreachable();
        if constexpr (std::is_same_v<typename V::value_type, u32>) return svld1_u32(svptrue_b32(), v.data);
        else return svreinterpret_u32_u8(sve_raw_u8(v));
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else return as<traits::sve_u32_t>(v);
#endif
}

template <class V>
raze_always_inline svint64_t sve_s64(const V& v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<V>) {
        if (svcntb() != sizeof(V)) __builtin_unreachable();
        if constexpr (std::is_same_v<typename V::value_type, i64>) return svld1_s64(svptrue_b64(), v.data);
        else return svreinterpret_s64_u8(sve_raw_u8(v));
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else return as<traits::sve_s64_t>(v);
#endif
}

template <class V>
raze_always_inline svuint64_t sve_u64(const V& v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<V>) {
        if (svcntb() != sizeof(V)) __builtin_unreachable();
        if constexpr (std::is_same_v<typename V::value_type, u64>) return svld1_u64(svptrue_b64(), v.data);
        else return svreinterpret_u64_u8(sve_raw_u8(v));
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else return as<traits::sve_u64_t>(v);
#endif
}

template <class V>
raze_always_inline svfloat32_t sve_f32(const V& v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<V>) {
        if (svcntb() != sizeof(V)) __builtin_unreachable();
        if constexpr (std::is_same_v<typename V::value_type, f32>) return svld1_f32(svptrue_b32(), v.data);
        else return svreinterpret_f32_u8(sve_raw_u8(v));
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else return as<traits::sve_f32_t>(v);
#endif
}

template <class V>
raze_always_inline svfloat64_t sve_f64(const V& v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<V>) {
        if (svcntb() != sizeof(V)) __builtin_unreachable();
        if constexpr (std::is_same_v<typename V::value_type, f64>) return svld1_f64(svptrue_b64(), v.data);
        else return svreinterpret_f64_u8(sve_raw_u8(v));
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else return as<traits::sve_f64_t>(v);
#endif
}

#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
raze_always_inline traits::sve_s8_t  sve_fix(svint8_t v) noexcept    { return v; }
raze_always_inline traits::sve_u8_t  sve_fix(svuint8_t v) noexcept   { return v; }
raze_always_inline traits::sve_s16_t sve_fix(svint16_t v) noexcept   { return v; }
raze_always_inline traits::sve_u16_t sve_fix(svuint16_t v) noexcept  { return v; }
raze_always_inline traits::sve_s32_t sve_fix(svint32_t v) noexcept   { return v; }
raze_always_inline traits::sve_u32_t sve_fix(svuint32_t v) noexcept  { return v; }
raze_always_inline traits::sve_s64_t sve_fix(svint64_t v) noexcept   { return v; }
raze_always_inline traits::sve_u64_t sve_fix(svuint64_t v) noexcept  { return v; }
raze_always_inline traits::sve_f32_t sve_fix(svfloat32_t v) noexcept { return v; }
raze_always_inline traits::sve_f64_t sve_fix(svfloat64_t v) noexcept { return v; }
#endif

template <class Sv>
raze_always_inline svuint8_t sve_sv_to_u8(Sv v) noexcept {
    if constexpr (std::is_same_v<Sv, svuint8_t>)        return v;
    else if constexpr (std::is_same_v<Sv, svint8_t>)    return svreinterpret_u8_s8(v);
    else if constexpr (std::is_same_v<Sv, svint16_t>)   return svreinterpret_u8_s16(v);
    else if constexpr (std::is_same_v<Sv, svuint16_t>)  return svreinterpret_u8_u16(v);
    else if constexpr (std::is_same_v<Sv, svint32_t>)   return svreinterpret_u8_s32(v);
    else if constexpr (std::is_same_v<Sv, svuint32_t>)  return svreinterpret_u8_u32(v);
    else if constexpr (std::is_same_v<Sv, svint64_t>)   return svreinterpret_u8_s64(v);
    else if constexpr (std::is_same_v<Sv, svuint64_t>)  return svreinterpret_u8_u64(v);
    else if constexpr (std::is_same_v<Sv, svfloat32_t>) return svreinterpret_u8_f32(v);
    else                                                return svreinterpret_u8_f64(v);
}

template <sve_intrin_type To, class Sv>
raze_always_inline To sve_ret(Sv v) noexcept {
    if constexpr (traits::is_sve_fixed_vec_v<To>) {
        if (svcntb() != sizeof(To)) __builtin_unreachable();
        To r;
        using E = typename To::value_type;
        if constexpr (std::is_same_v<Sv, svint8_t> && std::is_same_v<E, i8>)         svst1_s8(svptrue_b8(), r.data, v);
        else if constexpr (std::is_same_v<Sv, svuint8_t> && std::is_same_v<E, u8>)   svst1_u8(svptrue_b8(), r.data, v);
        else if constexpr (std::is_same_v<Sv, svint16_t> && std::is_same_v<E, i16>)  svst1_s16(svptrue_b16(), r.data, v);
        else if constexpr (std::is_same_v<Sv, svuint16_t> && std::is_same_v<E, u16>) svst1_u16(svptrue_b16(), r.data, v);
        else if constexpr (std::is_same_v<Sv, svint32_t> && std::is_same_v<E, i32>)  svst1_s32(svptrue_b32(), r.data, v);
        else if constexpr (std::is_same_v<Sv, svuint32_t> && std::is_same_v<E, u32>) svst1_u32(svptrue_b32(), r.data, v);
        else if constexpr (std::is_same_v<Sv, svint64_t> && std::is_same_v<E, i64>)  svst1_s64(svptrue_b64(), r.data, v);
        else if constexpr (std::is_same_v<Sv, svuint64_t> && std::is_same_v<E, u64>) svst1_u64(svptrue_b64(), r.data, v);
        else if constexpr (std::is_same_v<Sv, svfloat32_t> && std::is_same_v<E, f32>) svst1_f32(svptrue_b32(), r.data, v);
        else if constexpr (std::is_same_v<Sv, svfloat64_t> && std::is_same_v<E, f64>) svst1_f64(svptrue_b64(), r.data, v);
        else svst1_u8(svptrue_b8(), reinterpret_cast<uint8_t*>(r.data), sve_sv_to_u8(v));
        return r;
    }
#if RAZE_HAS_NATIVE_SVE_FIXED_TYPES
    else {
        return as<To>(sve_fix(v));
    }
#endif
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline svbool_t sve_ptrue() noexcept {
    if constexpr (sizeof(T) == 1)      return svptrue_b8();
    else if constexpr (sizeof(T) == 2) return svptrue_b16();
    else if constexpr (sizeof(T) == 4) return svptrue_b32();
    else                               return svptrue_b64();
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline svbool_t sve_whilelt(u32 begin, u32 end) noexcept {
    if constexpr (sizeof(T) == 1)      return svwhilelt_b8_u32(begin, end);
    else if constexpr (sizeof(T) == 2) return svwhilelt_b16_u32(begin, end);
    else if constexpr (sizeof(T) == 4) return svwhilelt_b32_u32(begin, end);
    else                               return svwhilelt_b64_u32(begin, end);
}

template <arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline svbool_t sve_to_pred(M mask) noexcept {
    if constexpr (sizeof(T) == 1)      return svcmplt_n_s8(svptrue_b8(), sve_s8(mask), 0);
    else if constexpr (sizeof(T) == 2) return svcmplt_n_s16(svptrue_b16(), sve_s16(mask), 0);
    else if constexpr (sizeof(T) == 4) return svcmplt_n_s32(svptrue_b32(), sve_s32(mask), 0);
    else                               return svcmplt_n_s64(svptrue_b64(), sve_s64(mask), 0);
}

template <sve_mask_type R, arithmetic_type T>
raze_nodiscard raze_always_inline R sve_from_pred(svbool_t pg) noexcept {
    if constexpr (sizeof(T) == 1)      return sve_ret<R>(svdup_n_u8_z(pg, 0xFFu));
    else if constexpr (sizeof(T) == 2) return sve_ret<R>(svdup_n_u16_z(pg, 0xFFFFu));
    else if constexpr (sizeof(T) == 4) return sve_ret<R>(svdup_n_u32_z(pg, 0xFFFFFFFFu));
    else                               return sve_ret<R>(svdup_n_u64_z(pg, 0xFFFFFFFFFFFFFFFFull));
}

template <arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V sve_select_raw(V x, V src, M mask) noexcept {
    const svbool_t pg = sve_to_pred<T>(mask);
    if constexpr (sizeof(T) == 1)      return sve_ret<V>(svsel_u8(pg, sve_u8(x), sve_u8(src)));
    else if constexpr (sizeof(T) == 2) return sve_ret<V>(svsel_u16(pg, sve_u16(x), sve_u16(src)));
    else if constexpr (sizeof(T) == 4) return sve_ret<V>(svsel_u32(pg, sve_u32(x), sve_u32(src)));
    else                               return sve_ret<V>(svsel_u64(pg, sve_u64(x), sve_u64(src)));
}

template <sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V sve_selectz_raw(V x, M mask) noexcept {
    return sve_ret<V>(svand_u8_x(svptrue_b8(), sve_u8(x), sve_u8(mask)));
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline i32 sve_pred_first_true(svbool_t pg, svbool_t p) noexcept {
    const svbool_t before = svbrkb_b_z(pg, p);
    if constexpr (sizeof(T) == 1)      return static_cast<i32>(svcntp_b8(pg, before));
    else if constexpr (sizeof(T) == 2) return static_cast<i32>(svcntp_b16(pg, before));
    else if constexpr (sizeof(T) == 4) return static_cast<i32>(svcntp_b32(pg, before));
    else                               return static_cast<i32>(svcntp_b64(pg, before));
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline svbool_t sve_rev_pred(svbool_t p) noexcept {
    if constexpr (sizeof(T) == 1)      return svrev_b8(p);
    else if constexpr (sizeof(T) == 2) return svrev_b16(p);
    else if constexpr (sizeof(T) == 4) return svrev_b32(p);
    else                               return svrev_b64(p);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif
