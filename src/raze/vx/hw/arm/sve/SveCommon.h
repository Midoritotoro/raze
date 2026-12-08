#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SVECOMMON_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SVECOMMON_H_
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Cast.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <class V>
concept sve_intrin_type = is_sve_intrin_type<std::remove_cvref_t<V>>::value;

template <class V>
concept sve_mask_type = sve_intrin_type<V>;

template <arithmetic_type T>
using sve_mask_vec_t = std::conditional_t<sizeof(T) == 1, traits::sve_u8_t,
    std::conditional_t<sizeof(T) == 2, traits::sve_u16_t,
    std::conditional_t<sizeof(T) == 4, traits::sve_u32_t,
    std::conditional_t<sizeof(T) == 8, traits::sve_u64_t, void>>>>;

#if RAZE_SVE_FIXED_VLEN
template <class V> raze_always_inline traits::sve_s8_t  sve_s8(V v) noexcept  { return as<traits::sve_s8_t>(v); }
template <class V> raze_always_inline traits::sve_u8_t  sve_u8(V v) noexcept  { return as<traits::sve_u8_t>(v); }
template <class V> raze_always_inline traits::sve_s16_t sve_s16(V v) noexcept { return as<traits::sve_s16_t>(v); }
template <class V> raze_always_inline traits::sve_u16_t sve_u16(V v) noexcept { return as<traits::sve_u16_t>(v); }
template <class V> raze_always_inline traits::sve_s32_t sve_s32(V v) noexcept { return as<traits::sve_s32_t>(v); }
template <class V> raze_always_inline traits::sve_u32_t sve_u32(V v) noexcept { return as<traits::sve_u32_t>(v); }
template <class V> raze_always_inline traits::sve_s64_t sve_s64(V v) noexcept { return as<traits::sve_s64_t>(v); }
template <class V> raze_always_inline traits::sve_u64_t sve_u64(V v) noexcept { return as<traits::sve_u64_t>(v); }
template <class V> raze_always_inline traits::sve_f32_t sve_f32(V v) noexcept { return as<traits::sve_f32_t>(v); }
template <class V> raze_always_inline traits::sve_f64_t sve_f64(V v) noexcept { return as<traits::sve_f64_t>(v); }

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
#else
template <class V> raze_always_inline svint8_t    sve_s8(V v) noexcept  { return svset_neonq_s8(svundef_s8(), as<int8x16_t>(v)); }
template <class V> raze_always_inline svuint8_t   sve_u8(V v) noexcept  { return svset_neonq_u8(svundef_u8(), as<uint8x16_t>(v)); }
template <class V> raze_always_inline svint16_t   sve_s16(V v) noexcept { return svset_neonq_s16(svundef_s16(), as<int16x8_t>(v)); }
template <class V> raze_always_inline svuint16_t  sve_u16(V v) noexcept { return svset_neonq_u16(svundef_u16(), as<uint16x8_t>(v)); }
template <class V> raze_always_inline svint32_t   sve_s32(V v) noexcept { return svset_neonq_s32(svundef_s32(), as<int32x4_t>(v)); }
template <class V> raze_always_inline svuint32_t  sve_u32(V v) noexcept { return svset_neonq_u32(svundef_u32(), as<uint32x4_t>(v)); }
template <class V> raze_always_inline svint64_t   sve_s64(V v) noexcept { return svset_neonq_s64(svundef_s64(), as<int64x2_t>(v)); }
template <class V> raze_always_inline svuint64_t  sve_u64(V v) noexcept { return svset_neonq_u64(svundef_u64(), as<uint64x2_t>(v)); }
template <class V> raze_always_inline svfloat32_t sve_f32(V v) noexcept { return svset_neonq_f32(svundef_f32(), as<float32x4_t>(v)); }
template <class V> raze_always_inline svfloat64_t sve_f64(V v) noexcept { return svset_neonq_f64(svundef_f64(), as<float64x2_t>(v)); }

raze_always_inline traits::sve_s8_t  sve_fix(svint8_t v) noexcept    { return svget_neonq_s8(v); }
raze_always_inline traits::sve_u8_t  sve_fix(svuint8_t v) noexcept   { return svget_neonq_u8(v); }
raze_always_inline traits::sve_s16_t sve_fix(svint16_t v) noexcept   { return svget_neonq_s16(v); }
raze_always_inline traits::sve_u16_t sve_fix(svuint16_t v) noexcept  { return svget_neonq_u16(v); }
raze_always_inline traits::sve_s32_t sve_fix(svint32_t v) noexcept   { return svget_neonq_s32(v); }
raze_always_inline traits::sve_u32_t sve_fix(svuint32_t v) noexcept  { return svget_neonq_u32(v); }
raze_always_inline traits::sve_s64_t sve_fix(svint64_t v) noexcept   { return svget_neonq_s64(v); }
raze_always_inline traits::sve_u64_t sve_fix(svuint64_t v) noexcept  { return svget_neonq_u64(v); }
raze_always_inline traits::sve_f32_t sve_fix(svfloat32_t v) noexcept { return svget_neonq_f32(v); }
raze_always_inline traits::sve_f64_t sve_fix(svfloat64_t v) noexcept { return svget_neonq_f64(v); }
#endif

template <sve_intrin_type To, class Sv>
raze_always_inline To sve_ret(Sv v) noexcept {
    return as<To>(sve_fix(v));
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline svbool_t sve_ptrue() noexcept {
#if RAZE_SVE_FIXED_VLEN
    if constexpr (sizeof(T) == 1)      return svptrue_b8();
    else if constexpr (sizeof(T) == 2) return svptrue_b16();
    else if constexpr (sizeof(T) == 4) return svptrue_b32();
    else                               return svptrue_b64();
#else
    if constexpr (sizeof(T) == 1)      return svptrue_pat_b8(SV_VL16);
    else if constexpr (sizeof(T) == 2) return svptrue_pat_b16(SV_VL8);
    else if constexpr (sizeof(T) == 4) return svptrue_pat_b32(SV_VL4);
    else                               return svptrue_pat_b64(SV_VL2);
#endif
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline svbool_t sve_whilelt(u32 begin, u32 end) noexcept {
#if !RAZE_SVE_FIXED_VLEN
    constexpr u32 max_lanes = static_cast<u32>(16 / sizeof(T));
    if (end > max_lanes) end = max_lanes;
#endif
    if constexpr (sizeof(T) == 1)      return svwhilelt_b8_u32(begin, end);
    else if constexpr (sizeof(T) == 2) return svwhilelt_b16_u32(begin, end);
    else if constexpr (sizeof(T) == 4) return svwhilelt_b32_u32(begin, end);
    else                               return svwhilelt_b64_u32(begin, end);
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline svbool_t sve_whilelt(u64 begin, u64 end) noexcept {
#if !RAZE_SVE_FIXED_VLEN
    constexpr u64 max_lanes = static_cast<u64>(16 / sizeof(T));
    if (end > max_lanes) end = max_lanes;
#endif
    if constexpr (sizeof(T) == 1)      return svwhilelt_b8_u64(begin, end);
    else if constexpr (sizeof(T) == 2) return svwhilelt_b16_u64(begin, end);
    else if constexpr (sizeof(T) == 4) return svwhilelt_b32_u64(begin, end);
    else                               return svwhilelt_b64_u64(begin, end);
}

template <arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline svbool_t sve_to_pred(M mask) noexcept {
    const svbool_t pg = sve_ptrue<T>();
    if constexpr (sizeof(T) == 1)      return svcmplt_n_s8(pg, sve_s8(mask), 0);
    else if constexpr (sizeof(T) == 2) return svcmplt_n_s16(pg, sve_s16(mask), 0);
    else if constexpr (sizeof(T) == 4) return svcmplt_n_s32(pg, sve_s32(mask), 0);
    else                               return svcmplt_n_s64(pg, sve_s64(mask), 0);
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
    return sve_ret<V>(svand_u8_x(sve_ptrue<u8>(), sve_u8(x), sve_u8(mask)));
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

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
