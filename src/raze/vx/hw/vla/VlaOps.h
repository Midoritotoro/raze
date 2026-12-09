#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_VLA_VLAOPS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_VLA_VLAOPS_H_
#include <src/raze/vx/VlaTypes.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <raze/math/BitCast.h>
#include <src/raze/vx/hw/x86/reduce/ReduceAddType.h>
#include <cstdint>
#include <memory>

__RAZE_VX_NAMESPACE_BEGIN

template <class Norm>
consteval auto deduce_vla_c_elem() noexcept {
    if constexpr (std::is_same_v<Norm, i8>)       return std::type_identity<std::int8_t>{};
    else if constexpr (std::is_same_v<Norm, u8>)  return std::type_identity<std::uint8_t>{};
    else if constexpr (std::is_same_v<Norm, i16>) return std::type_identity<std::int16_t>{};
    else if constexpr (std::is_same_v<Norm, u16>) return std::type_identity<std::uint16_t>{};
    else if constexpr (std::is_same_v<Norm, i32>) return std::type_identity<std::int32_t>{};
    else if constexpr (std::is_same_v<Norm, u32>) return std::type_identity<std::uint32_t>{};
    else if constexpr (std::is_same_v<Norm, i64>) return std::type_identity<std::int64_t>{};
    else if constexpr (std::is_same_v<Norm, u64>) return std::type_identity<std::uint64_t>{};
    else if constexpr (std::is_same_v<Norm, f32>) return std::type_identity<float>{};
    else                                          return std::type_identity<double>{};
}

template <class Norm>
using vla_c_elem_t = typename decltype(deduce_vla_c_elem<Norm>())::type;

enum class vla_cmp_kind : u8 { eq, ne, lt, le, gt, ge };
enum class vla_bin_kind : u8 { add, sub, mul, div, rem, vmin, vmax, bit_and, bit_or, bit_xor, bit_andnot, bit_notand, shl, shr };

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
raze_nodiscard raze_always_inline auto vla_ptrue() noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (sizeof(Norm) == 1)      return svptrue_b8();
    else if constexpr (sizeof(Norm) == 2) return svptrue_b16();
    else if constexpr (sizeof(Norm) == 4) return svptrue_b32();
    else                                  return svptrue_b64();
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (sizeof(Norm) == 1)      return static_cast<size_t>(__riscv_vsetvlmax_e8m1());
    else if constexpr (sizeof(Norm) == 2) return static_cast<size_t>(__riscv_vsetvlmax_e16m1());
    else if constexpr (sizeof(Norm) == 4) return static_cast<size_t>(__riscv_vsetvlmax_e32m1());
    else                                  return static_cast<size_t>(__riscv_vsetvlmax_e64m1());
#else
    return 0;
#endif
}

template <class Elem, class MaskOrPred>
raze_nodiscard raze_always_inline auto vla_extract_cond(const MaskOrPred& mp) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (vla_pred_type<MaskOrPred>) return mp.raw;
    else                                     return mp;
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<MaskOrPred>) return mp.vl;
    else                                     return mp;
#else
    return mp;
#endif
}

template <class Elem>
raze_nodiscard raze_always_inline auto vla_broadcast(Elem val) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
    const Norm nv = static_cast<Norm>(val);
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (std::is_same_v<Norm, i8>)       return svdup_n_s8(nv);
    else if constexpr (std::is_same_v<Norm, u8>)  return svdup_n_u8(nv);
    else if constexpr (std::is_same_v<Norm, i16>) return svdup_n_s16(nv);
    else if constexpr (std::is_same_v<Norm, u16>) return svdup_n_u16(nv);
    else if constexpr (std::is_same_v<Norm, i32>) return svdup_n_s32(nv);
    else if constexpr (std::is_same_v<Norm, u32>) return svdup_n_u32(nv);
    else if constexpr (std::is_same_v<Norm, i64>) return svdup_n_s64(nv);
    else if constexpr (std::is_same_v<Norm, u64>) return svdup_n_u64(nv);
    else if constexpr (std::is_same_v<Norm, f32>) return svdup_n_f32(nv);
    else                                          return svdup_n_f64(nv);
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmv_v_x_i8m1(nv, vl);
    else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vmv_v_x_u8m1(nv, vl);
    else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmv_v_x_i16m1(nv, vl);
    else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vmv_v_x_u16m1(nv, vl);
    else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmv_v_x_i32m1(nv, vl);
    else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vmv_v_x_u32m1(nv, vl);
    else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmv_v_x_i64m1(nv, vl);
    else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vmv_v_x_u64m1(nv, vl);
    else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmv_v_f_f32m1(nv, vl);
    else                                          return __riscv_vfmv_v_f_f64m1(nv, vl);
#else
    return nv;
#endif
}

template <vla_mask_type M>
raze_nodiscard raze_always_inline M vla_mask_broadcast(bool val) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    return val ? svptrue_b8() : svpfalse_b();
#elif __RAZE_RVV_VLA_ACTIVE
    using Elem = vla_value_type_t<M>;
    const size_t vl = vla_ptrue<Elem>();
    if constexpr (sizeof(Elem) == 1)      return val ? __riscv_vmset_m_b8(vl)  : __riscv_vmclr_m_b8(vl);
    else if constexpr (sizeof(Elem) == 2) return val ? __riscv_vmset_m_b16(vl) : __riscv_vmclr_m_b16(vl);
    else if constexpr (sizeof(Elem) == 4) return val ? __riscv_vmset_m_b32(vl) : __riscv_vmclr_m_b32(vl);
    else                                  return val ? __riscv_vmset_m_b64(vl) : __riscv_vmclr_m_b64(vl);
#else
    (void)val;
    return M{};
#endif
}

template <vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline auto vla_to_raw_mask(const MP& mp) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    return vla_extract_cond<u8>(mp);
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<MP>) {
        using Elem = typename MP::value_type;
        const size_t vlmax = vla_ptrue<Elem>();
        if constexpr (sizeof(Elem) == 1)      return __riscv_vmsltu_vx_u8m1_b8(__riscv_vid_v_u8m1(vlmax), static_cast<u8>(mp.vl), vlmax);
        else if constexpr (sizeof(Elem) == 2) return __riscv_vmsltu_vx_u16m1_b16(__riscv_vid_v_u16m1(vlmax), static_cast<u16>(mp.vl), vlmax);
        else if constexpr (sizeof(Elem) == 4) return __riscv_vmsltu_vx_u32m1_b32(__riscv_vid_v_u32m1(vlmax), static_cast<u32>(mp.vl), vlmax);
        else                                  return __riscv_vmsltu_vx_u64m1_b64(__riscv_vid_v_u64m1(vlmax), static_cast<u64>(mp.vl), vlmax);
    }
    else {
        return mp;
    }
#else
    return mp;
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_select_impl(const auto& m_in, Vec x, Vec src) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_to_raw_mask(m_in);
    if constexpr (std::is_same_v<Norm, i8>)       return svsel_s8(pg, x, src);
    else if constexpr (std::is_same_v<Norm, u8>)  return svsel_u8(pg, x, src);
    else if constexpr (std::is_same_v<Norm, i16>) return svsel_s16(pg, x, src);
    else if constexpr (std::is_same_v<Norm, u16>) return svsel_u16(pg, x, src);
    else if constexpr (std::is_same_v<Norm, i32>) return svsel_s32(pg, x, src);
    else if constexpr (std::is_same_v<Norm, u32>) return svsel_u32(pg, x, src);
    else if constexpr (std::is_same_v<Norm, i64>) return svsel_s64(pg, x, src);
    else if constexpr (std::is_same_v<Norm, u64>) return svsel_u64(pg, x, src);
    else if constexpr (std::is_same_v<Norm, f32>) return svsel_f32(pg, x, src);
    else                                          return svsel_f64(pg, x, src);
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<std::remove_cvref_t<decltype(m_in)>>) {
        const size_t vl = static_cast<size_t>(m_in.vl);
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmv_v_v_i8m1_tu(src, x, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vmv_v_v_u8m1_tu(src, x, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmv_v_v_i16m1_tu(src, x, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vmv_v_v_u16m1_tu(src, x, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmv_v_v_i32m1_tu(src, x, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vmv_v_v_u32m1_tu(src, x, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmv_v_v_i64m1_tu(src, x, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vmv_v_v_u64m1_tu(src, x, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vmv_v_v_f32m1_tu(src, x, vl);
        else                                          return __riscv_vmv_v_v_f64m1_tu(src, x, vl);
    }
    else {
        const auto m = vla_to_raw_mask(m_in);
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmerge_vvm_i8m1(src, x, m, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vmerge_vvm_u8m1(src, x, m, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmerge_vvm_i16m1(src, x, m, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vmerge_vvm_u16m1(src, x, m, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmerge_vvm_i32m1(src, x, m, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vmerge_vvm_u32m1(src, x, m, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmerge_vvm_i64m1(src, x, m, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vmerge_vvm_u64m1(src, x, m, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vmerge_vvm_f32m1(src, x, m, vl);
        else                                          return __riscv_vmerge_vvm_f64m1(src, x, m, vl);
    }
#else
    (void)m_in; (void)src; return x;
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_selectz_impl(const auto& m_in, Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    return vla_select_impl(m_in, x, vla_broadcast<Norm>(Norm(0)));
}

template <class Elem, bool Aligned>
raze_nodiscard raze_always_inline auto vla_load_raw_with_pred(const void* mem, auto pg_or_vl) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
    using CElem = vla_c_elem_t<Norm>;
    const CElem* ptr = Aligned
        ? std::assume_aligned<16>(static_cast<const CElem*>(mem))
        : static_cast<const CElem*>(mem);
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (std::is_same_v<Norm, i8>)       return svld1_s8(pg_or_vl, ptr);
    else if constexpr (std::is_same_v<Norm, u8>)  return svld1_u8(pg_or_vl, ptr);
    else if constexpr (std::is_same_v<Norm, i16>) return svld1_s16(pg_or_vl, ptr);
    else if constexpr (std::is_same_v<Norm, u16>) return svld1_u16(pg_or_vl, ptr);
    else if constexpr (std::is_same_v<Norm, i32>) return svld1_s32(pg_or_vl, ptr);
    else if constexpr (std::is_same_v<Norm, u32>) return svld1_u32(pg_or_vl, ptr);
    else if constexpr (std::is_same_v<Norm, i64>) return svld1_s64(pg_or_vl, ptr);
    else if constexpr (std::is_same_v<Norm, u64>) return svld1_u64(pg_or_vl, ptr);
    else if constexpr (std::is_same_v<Norm, f32>) return svld1_f32(pg_or_vl, ptr);
    else                                          return svld1_f64(pg_or_vl, ptr);
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vle8_v_i8m1(ptr, pg_or_vl);
    else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vle8_v_u8m1(ptr, pg_or_vl);
    else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vle16_v_i16m1(ptr, pg_or_vl);
    else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vle16_v_u16m1(ptr, pg_or_vl);
    else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vle32_v_i32m1(ptr, pg_or_vl);
    else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vle32_v_u32m1(ptr, pg_or_vl);
    else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vle64_v_i64m1(ptr, pg_or_vl);
    else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vle64_v_u64m1(ptr, pg_or_vl);
    else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vle32_v_f32m1(ptr, pg_or_vl);
    else                                          return __riscv_vle64_v_f64m1(ptr, pg_or_vl);
#else
    (void)ptr; (void)pg_or_vl; return vla_raw_simd_t<Norm>{};
#endif
}

template <class Elem, bool Aligned>
raze_nodiscard raze_always_inline auto vla_load_unmasked(const void* mem) noexcept {
    return vla_load_raw_with_pred<Elem, Aligned>(mem, vla_ptrue<Elem>());
}

template <class Elem, bool Aligned, vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline auto vla_load_maskz(const void* mem, const MP& mp) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    return vla_load_raw_with_pred<Elem, Aligned>(mem, vla_extract_cond<Elem>(mp));
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<MP>) {
        return vla_load_raw_with_pred<Elem, Aligned>(mem, mp.vl);
    }
    else {
        using Norm [[maybe_unused]] = vla_norm_t<Elem>;
        using CElem = vla_c_elem_t<Norm>;
        const CElem* ptr = Aligned
            ? std::assume_aligned<16>(static_cast<const CElem*>(mem))
            : static_cast<const CElem*>(mem);
        const size_t vl = vla_ptrue<Norm>();
        const auto zero = vla_broadcast<Norm>(Norm(0));
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vle8_v_i8m1_tumu(mp, zero, ptr, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vle8_v_u8m1_tumu(mp, zero, ptr, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vle16_v_i16m1_tumu(mp, zero, ptr, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vle16_v_u16m1_tumu(mp, zero, ptr, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vle32_v_i32m1_tumu(mp, zero, ptr, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vle32_v_u32m1_tumu(mp, zero, ptr, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vle64_v_i64m1_tumu(mp, zero, ptr, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vle64_v_u64m1_tumu(mp, zero, ptr, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vle32_v_f32m1_tumu(mp, zero, ptr, vl);
        else                                          return __riscv_vle64_v_f64m1_tumu(mp, zero, ptr, vl);
    }
#else
    (void)mem; (void)mp; return vla_raw_simd_t<Elem>{};
#endif
}

template <class Elem, bool Aligned, vla_mask_or_pred_type MP, vla_simd_type Vec>
raze_nodiscard raze_always_inline auto vla_load_merge(const void* mem, const MP& mp, Vec src) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_extract_cond<Elem>(mp);
    return vla_select_impl(pg, vla_reinterpret<Elem>(vla_load_raw_with_pred<Elem, Aligned>(mem, pg)), vla_reinterpret<Elem>(src));
#elif __RAZE_RVV_VLA_ACTIVE
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
    using CElem = vla_c_elem_t<Norm>;
    const CElem* ptr = Aligned
        ? std::assume_aligned<16>(static_cast<const CElem*>(mem))
        : static_cast<const CElem*>(mem);
    const auto nsrc = vla_reinterpret<Norm>(src);
    if constexpr (vla_pred_type<MP>) {
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vle8_v_i8m1_tu(nsrc, ptr, mp.vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vle8_v_u8m1_tu(nsrc, ptr, mp.vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vle16_v_i16m1_tu(nsrc, ptr, mp.vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vle16_v_u16m1_tu(nsrc, ptr, mp.vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vle32_v_i32m1_tu(nsrc, ptr, mp.vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vle32_v_u32m1_tu(nsrc, ptr, mp.vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vle64_v_i64m1_tu(nsrc, ptr, mp.vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vle64_v_u64m1_tu(nsrc, ptr, mp.vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vle32_v_f32m1_tu(nsrc, ptr, mp.vl);
        else                                          return __riscv_vle64_v_f64m1_tu(nsrc, ptr, mp.vl);
    }
    else {
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vle8_v_i8m1_tumu(mp, nsrc, ptr, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vle8_v_u8m1_tumu(mp, nsrc, ptr, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vle16_v_i16m1_tumu(mp, nsrc, ptr, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vle16_v_u16m1_tumu(mp, nsrc, ptr, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vle32_v_i32m1_tumu(mp, nsrc, ptr, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vle32_v_u32m1_tumu(mp, nsrc, ptr, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vle64_v_i64m1_tumu(mp, nsrc, ptr, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vle64_v_u64m1_tumu(mp, nsrc, ptr, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vle32_v_f32m1_tumu(mp, nsrc, ptr, vl);
        else                                          return __riscv_vle64_v_f64m1_tumu(mp, nsrc, ptr, vl);
    }
#else
    (void)mem; (void)mp; return src;
#endif
}

template <bool Aligned, vla_simd_type Vec>
raze_always_inline void vla_store_unmasked(void* mem, Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    using CElem = vla_c_elem_t<Norm>;
    CElem* ptr = Aligned
        ? std::assume_aligned<16>(static_cast<CElem*>(mem))
        : static_cast<CElem*>(mem);
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, i8>)       svst1_s8(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, u8>)  svst1_u8(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, i16>) svst1_s16(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, u16>) svst1_u16(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, i32>) svst1_s32(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, u32>) svst1_u32(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, i64>) svst1_s64(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, u64>) svst1_u64(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, f32>) svst1_f32(pg, ptr, x);
    else                                          svst1_f64(pg, ptr, x);
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, i8>)       __riscv_vse8_v_i8m1(ptr, x, vl);
    else if constexpr (std::is_same_v<Norm, u8>)  __riscv_vse8_v_u8m1(ptr, x, vl);
    else if constexpr (std::is_same_v<Norm, i16>) __riscv_vse16_v_i16m1(ptr, x, vl);
    else if constexpr (std::is_same_v<Norm, u16>) __riscv_vse16_v_u16m1(ptr, x, vl);
    else if constexpr (std::is_same_v<Norm, i32>) __riscv_vse32_v_i32m1(ptr, x, vl);
    else if constexpr (std::is_same_v<Norm, u32>) __riscv_vse32_v_u32m1(ptr, x, vl);
    else if constexpr (std::is_same_v<Norm, i64>) __riscv_vse64_v_i64m1(ptr, x, vl);
    else if constexpr (std::is_same_v<Norm, u64>) __riscv_vse64_v_u64m1(ptr, x, vl);
    else if constexpr (std::is_same_v<Norm, f32>) __riscv_vse32_v_f32m1(ptr, x, vl);
    else                                          __riscv_vse64_v_f64m1(ptr, x, vl);
#else
    (void)ptr; (void)x;
#endif
}

template <bool Aligned, vla_simd_type Vec, vla_mask_or_pred_type MP>
raze_always_inline void vla_store_mask(void* mem, Vec x, const MP& mp) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    using CElem = vla_c_elem_t<Norm>;
    CElem* ptr = Aligned
        ? std::assume_aligned<16>(static_cast<CElem*>(mem))
        : static_cast<CElem*>(mem);
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_extract_cond<Norm>(mp);
    if constexpr (std::is_same_v<Norm, i8>)       svst1_s8(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, u8>)  svst1_u8(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, i16>) svst1_s16(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, u16>) svst1_u16(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, i32>) svst1_s32(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, u32>) svst1_u32(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, i64>) svst1_s64(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, u64>) svst1_u64(pg, ptr, x);
    else if constexpr (std::is_same_v<Norm, f32>) svst1_f32(pg, ptr, x);
    else                                          svst1_f64(pg, ptr, x);
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<MP>) {
        if constexpr (std::is_same_v<Norm, i8>)       __riscv_vse8_v_i8m1(ptr, x, mp.vl);
        else if constexpr (std::is_same_v<Norm, u8>)  __riscv_vse8_v_u8m1(ptr, x, mp.vl);
        else if constexpr (std::is_same_v<Norm, i16>) __riscv_vse16_v_i16m1(ptr, x, mp.vl);
        else if constexpr (std::is_same_v<Norm, u16>) __riscv_vse16_v_u16m1(ptr, x, mp.vl);
        else if constexpr (std::is_same_v<Norm, i32>) __riscv_vse32_v_i32m1(ptr, x, mp.vl);
        else if constexpr (std::is_same_v<Norm, u32>) __riscv_vse32_v_u32m1(ptr, x, mp.vl);
        else if constexpr (std::is_same_v<Norm, i64>) __riscv_vse64_v_i64m1(ptr, x, mp.vl);
        else if constexpr (std::is_same_v<Norm, u64>) __riscv_vse64_v_u64m1(ptr, x, mp.vl);
        else if constexpr (std::is_same_v<Norm, f32>) __riscv_vse32_v_f32m1(ptr, x, mp.vl);
        else                                          __riscv_vse64_v_f64m1(ptr, x, mp.vl);
    }
    else {
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       __riscv_vse8_v_i8m1_m(mp, ptr, x, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  __riscv_vse8_v_u8m1_m(mp, ptr, x, vl);
        else if constexpr (std::is_same_v<Norm, i16>) __riscv_vse16_v_i16m1_m(mp, ptr, x, vl);
        else if constexpr (std::is_same_v<Norm, u16>) __riscv_vse16_v_u16m1_m(mp, ptr, x, vl);
        else if constexpr (std::is_same_v<Norm, i32>) __riscv_vse32_v_i32m1_m(mp, ptr, x, vl);
        else if constexpr (std::is_same_v<Norm, u32>) __riscv_vse32_v_u32m1_m(mp, ptr, x, vl);
        else if constexpr (std::is_same_v<Norm, i64>) __riscv_vse64_v_i64m1_m(mp, ptr, x, vl);
        else if constexpr (std::is_same_v<Norm, u64>) __riscv_vse64_v_u64m1_m(mp, ptr, x, vl);
        else if constexpr (std::is_same_v<Norm, f32>) __riscv_vse32_v_f32m1_m(mp, ptr, x, vl);
        else                                          __riscv_vse64_v_f64m1_m(mp, ptr, x, vl);
    }
#else
    (void)ptr; (void)x; (void)mp;
#endif
}

#if __RAZE_SVE_VLA_ACTIVE
template <vla_cmp_kind K, vla_simd_type Vec>
raze_nodiscard raze_always_inline svbool_t vla_cmp_vv_pg(svbool_t pg, Vec x, Vec y) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
#  define __RAZE_VLA_SVE_CMP_CASE(type_t, suffix) \
    if constexpr (std::is_same_v<Norm, type_t>) { \
        if constexpr (K == vla_cmp_kind::eq)      return svcmpeq_##suffix(pg, x, y); \
        else if constexpr (K == vla_cmp_kind::ne) return svcmpne_##suffix(pg, x, y); \
        else if constexpr (K == vla_cmp_kind::lt) return svcmplt_##suffix(pg, x, y); \
        else if constexpr (K == vla_cmp_kind::le) return svcmple_##suffix(pg, x, y); \
        else if constexpr (K == vla_cmp_kind::gt) return svcmpgt_##suffix(pg, x, y); \
        else                                      return svcmpge_##suffix(pg, x, y); \
    }
    __RAZE_VLA_SVE_CMP_CASE(i8, s8)
    else __RAZE_VLA_SVE_CMP_CASE(u8, u8)
    else __RAZE_VLA_SVE_CMP_CASE(i16, s16)
    else __RAZE_VLA_SVE_CMP_CASE(u16, u16)
    else __RAZE_VLA_SVE_CMP_CASE(i32, s32)
    else __RAZE_VLA_SVE_CMP_CASE(u32, u32)
    else __RAZE_VLA_SVE_CMP_CASE(i64, s64)
    else __RAZE_VLA_SVE_CMP_CASE(u64, u64)
    else __RAZE_VLA_SVE_CMP_CASE(f32, f32)
    else __RAZE_VLA_SVE_CMP_CASE(f64, f64)
#  undef __RAZE_VLA_SVE_CMP_CASE
}
#endif

template <vla_cmp_kind K, vla_simd_type Vec>
raze_nodiscard raze_always_inline auto vla_cmp_vv(Vec x, Vec y) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
#if __RAZE_SVE_VLA_ACTIVE
    return vla_cmp_vv_pg<K>(vla_ptrue<Norm>(), x, y);
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
#  define __RAZE_VLA_RVV_CMP_CASE(type_t, eq_fn, ne_fn, lt_fn, le_fn) \
    if constexpr (std::is_same_v<Norm, type_t>) { \
        if constexpr (K == vla_cmp_kind::eq)      return eq_fn(x, y, vl); \
        else if constexpr (K == vla_cmp_kind::ne) return ne_fn(x, y, vl); \
        else if constexpr (K == vla_cmp_kind::lt) return lt_fn(x, y, vl); \
        else if constexpr (K == vla_cmp_kind::le) return le_fn(x, y, vl); \
        else if constexpr (K == vla_cmp_kind::gt) return lt_fn(y, x, vl); \
        else                                      return le_fn(y, x, vl); \
    }
    __RAZE_VLA_RVV_CMP_CASE(i8,  __riscv_vmseq_vv_i8m1_b8,   __riscv_vmsne_vv_i8m1_b8,   __riscv_vmslt_vv_i8m1_b8,   __riscv_vmsle_vv_i8m1_b8)
    else __RAZE_VLA_RVV_CMP_CASE(u8,  __riscv_vmseq_vv_u8m1_b8,   __riscv_vmsne_vv_u8m1_b8,   __riscv_vmsltu_vv_u8m1_b8,  __riscv_vmsleu_vv_u8m1_b8)
    else __RAZE_VLA_RVV_CMP_CASE(i16, __riscv_vmseq_vv_i16m1_b16, __riscv_vmsne_vv_i16m1_b16, __riscv_vmslt_vv_i16m1_b16, __riscv_vmsle_vv_i16m1_b16)
    else __RAZE_VLA_RVV_CMP_CASE(u16, __riscv_vmseq_vv_u16m1_b16, __riscv_vmsne_vv_u16m1_b16, __riscv_vmsltu_vv_u16m1_b16,__riscv_vmsleu_vv_u16m1_b16)
    else __RAZE_VLA_RVV_CMP_CASE(i32, __riscv_vmseq_vv_i32m1_b32, __riscv_vmsne_vv_i32m1_b32, __riscv_vmslt_vv_i32m1_b32, __riscv_vmsle_vv_i32m1_b32)
    else __RAZE_VLA_RVV_CMP_CASE(u32, __riscv_vmseq_vv_u32m1_b32, __riscv_vmsne_vv_u32m1_b32, __riscv_vmsltu_vv_u32m1_b32,__riscv_vmsleu_vv_u32m1_b32)
    else __RAZE_VLA_RVV_CMP_CASE(i64, __riscv_vmseq_vv_i64m1_b64, __riscv_vmsne_vv_i64m1_b64, __riscv_vmslt_vv_i64m1_b64, __riscv_vmsle_vv_i64m1_b64)
    else __RAZE_VLA_RVV_CMP_CASE(u64, __riscv_vmseq_vv_u64m1_b64, __riscv_vmsne_vv_u64m1_b64, __riscv_vmsltu_vv_u64m1_b64,__riscv_vmsleu_vv_u64m1_b64)
    else __RAZE_VLA_RVV_CMP_CASE(f32, __riscv_vmfeq_vv_f32m1_b32, __riscv_vmfne_vv_f32m1_b32, __riscv_vmflt_vv_f32m1_b32, __riscv_vmfle_vv_f32m1_b32)
    else __RAZE_VLA_RVV_CMP_CASE(f64, __riscv_vmfeq_vv_f64m1_b64, __riscv_vmfne_vv_f64m1_b64, __riscv_vmflt_vv_f64m1_b64, __riscv_vmfle_vv_f64m1_b64)
#  undef __RAZE_VLA_RVV_CMP_CASE
#else
    (void)x; (void)y; return false;
#endif
}

template <vla_cmp_kind K, vla_simd_type Vec, class Scalar>
raze_nodiscard raze_always_inline auto vla_cmp_vs(Vec x, Scalar y) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const Norm nv = static_cast<Norm>(y);
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
#  define __RAZE_VLA_SVE_CMP_N_CASE(type_t, suffix) \
    if constexpr (std::is_same_v<Norm, type_t>) { \
        if constexpr (K == vla_cmp_kind::eq)      return svcmpeq_n_##suffix(pg, x, nv); \
        else if constexpr (K == vla_cmp_kind::ne) return svcmpne_n_##suffix(pg, x, nv); \
        else if constexpr (K == vla_cmp_kind::lt) return svcmplt_n_##suffix(pg, x, nv); \
        else if constexpr (K == vla_cmp_kind::le) return svcmple_n_##suffix(pg, x, nv); \
        else if constexpr (K == vla_cmp_kind::gt) return svcmpgt_n_##suffix(pg, x, nv); \
        else                                      return svcmpge_n_##suffix(pg, x, nv); \
    }
    __RAZE_VLA_SVE_CMP_N_CASE(i8, s8)
    else __RAZE_VLA_SVE_CMP_N_CASE(u8, u8)
    else __RAZE_VLA_SVE_CMP_N_CASE(i16, s16)
    else __RAZE_VLA_SVE_CMP_N_CASE(u16, u16)
    else __RAZE_VLA_SVE_CMP_N_CASE(i32, s32)
    else __RAZE_VLA_SVE_CMP_N_CASE(u32, u32)
    else __RAZE_VLA_SVE_CMP_N_CASE(i64, s64)
    else __RAZE_VLA_SVE_CMP_N_CASE(u64, u64)
    else __RAZE_VLA_SVE_CMP_N_CASE(f32, f32)
    else __RAZE_VLA_SVE_CMP_N_CASE(f64, f64)
#  undef __RAZE_VLA_SVE_CMP_N_CASE
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
#  define __RAZE_VLA_RVV_CMP_VX_INT(type_t, eq_fn, ne_fn, lt_fn, le_fn, gt_fn, not_fn) \
    if constexpr (std::is_same_v<Norm, type_t>) { \
        if constexpr (K == vla_cmp_kind::eq)      return eq_fn(x, nv, vl); \
        else if constexpr (K == vla_cmp_kind::ne) return ne_fn(x, nv, vl); \
        else if constexpr (K == vla_cmp_kind::lt) return lt_fn(x, nv, vl); \
        else if constexpr (K == vla_cmp_kind::le) return le_fn(x, nv, vl); \
        else if constexpr (K == vla_cmp_kind::gt) return gt_fn(x, nv, vl); \
        else                                      return not_fn(lt_fn(x, nv, vl), vl); \
    }
#  define __RAZE_VLA_RVV_CMP_VF_FLT(type_t, eq_fn, ne_fn, lt_fn, le_fn, gt_fn, ge_fn) \
    if constexpr (std::is_same_v<Norm, type_t>) { \
        if constexpr (K == vla_cmp_kind::eq)      return eq_fn(x, nv, vl); \
        else if constexpr (K == vla_cmp_kind::ne) return ne_fn(x, nv, vl); \
        else if constexpr (K == vla_cmp_kind::lt) return lt_fn(x, nv, vl); \
        else if constexpr (K == vla_cmp_kind::le) return le_fn(x, nv, vl); \
        else if constexpr (K == vla_cmp_kind::gt) return gt_fn(x, nv, vl); \
        else                                      return ge_fn(x, nv, vl); \
    }
    __RAZE_VLA_RVV_CMP_VX_INT(i8,  __riscv_vmseq_vx_i8m1_b8,   __riscv_vmsne_vx_i8m1_b8,   __riscv_vmslt_vx_i8m1_b8,   __riscv_vmsle_vx_i8m1_b8,   __riscv_vmsgt_vx_i8m1_b8,   __riscv_vmnot_m_b8)
    else __RAZE_VLA_RVV_CMP_VX_INT(u8,  __riscv_vmseq_vx_u8m1_b8,   __riscv_vmsne_vx_u8m1_b8,   __riscv_vmsltu_vx_u8m1_b8,  __riscv_vmsleu_vx_u8m1_b8,  __riscv_vmsgtu_vx_u8m1_b8,  __riscv_vmnot_m_b8)
    else __RAZE_VLA_RVV_CMP_VX_INT(i16, __riscv_vmseq_vx_i16m1_b16, __riscv_vmsne_vx_i16m1_b16, __riscv_vmslt_vx_i16m1_b16, __riscv_vmsle_vx_i16m1_b16, __riscv_vmsgt_vx_i16m1_b16, __riscv_vmnot_m_b16)
    else __RAZE_VLA_RVV_CMP_VX_INT(u16, __riscv_vmseq_vx_u16m1_b16, __riscv_vmsne_vx_u16m1_b16, __riscv_vmsltu_vx_u16m1_b16,__riscv_vmsleu_vx_u16m1_b16,__riscv_vmsgtu_vx_u16m1_b16,__riscv_vmnot_m_b16)
    else __RAZE_VLA_RVV_CMP_VX_INT(i32, __riscv_vmseq_vx_i32m1_b32, __riscv_vmsne_vx_i32m1_b32, __riscv_vmslt_vx_i32m1_b32, __riscv_vmsle_vx_i32m1_b32, __riscv_vmsgt_vx_i32m1_b32, __riscv_vmnot_m_b32)
    else __RAZE_VLA_RVV_CMP_VX_INT(u32, __riscv_vmseq_vx_u32m1_b32, __riscv_vmsne_vx_u32m1_b32, __riscv_vmsltu_vx_u32m1_b32,__riscv_vmsleu_vx_u32m1_b32,__riscv_vmsgtu_vx_u32m1_b32,__riscv_vmnot_m_b32)
    else __RAZE_VLA_RVV_CMP_VX_INT(i64, __riscv_vmseq_vx_i64m1_b64, __riscv_vmsne_vx_i64m1_b64, __riscv_vmslt_vx_i64m1_b64, __riscv_vmsle_vx_i64m1_b64, __riscv_vmsgt_vx_i64m1_b64, __riscv_vmnot_m_b64)
    else __RAZE_VLA_RVV_CMP_VX_INT(u64, __riscv_vmseq_vx_u64m1_b64, __riscv_vmsne_vx_u64m1_b64, __riscv_vmsltu_vx_u64m1_b64,__riscv_vmsleu_vx_u64m1_b64,__riscv_vmsgtu_vx_u64m1_b64,__riscv_vmnot_m_b64)
    else __RAZE_VLA_RVV_CMP_VF_FLT(f32, __riscv_vmfeq_vf_f32m1_b32, __riscv_vmfne_vf_f32m1_b32, __riscv_vmflt_vf_f32m1_b32, __riscv_vmfle_vf_f32m1_b32, __riscv_vmfgt_vf_f32m1_b32, __riscv_vmfge_vf_f32m1_b32)
    else __RAZE_VLA_RVV_CMP_VF_FLT(f64, __riscv_vmfeq_vf_f64m1_b64, __riscv_vmfne_vf_f64m1_b64, __riscv_vmflt_vf_f64m1_b64, __riscv_vmfle_vf_f64m1_b64, __riscv_vmfgt_vf_f64m1_b64, __riscv_vmfge_vf_f64m1_b64)
#  undef __RAZE_VLA_RVV_CMP_VX_INT
#  undef __RAZE_VLA_RVV_CMP_VF_FLT
#else
    (void)x; (void)nv; return false;
#endif
}

template <vla_cmp_kind K, class Scalar, vla_simd_type Vec>
raze_nodiscard raze_always_inline auto vla_cmp_sv(Scalar x, Vec y) noexcept {
    constexpr vla_cmp_kind Flipped =
        (K == vla_cmp_kind::lt) ? vla_cmp_kind::gt :
        (K == vla_cmp_kind::le) ? vla_cmp_kind::ge :
        (K == vla_cmp_kind::gt) ? vla_cmp_kind::lt :
        (K == vla_cmp_kind::ge) ? vla_cmp_kind::le : K;
    return vla_cmp_vs<Flipped>(y, x);
}

template <vla_mask_type M>
raze_nodiscard raze_always_inline M vla_mask_and_impl(M a, M b) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    return svand_b_z(svptrue_b8(), a, b);
#elif __RAZE_RVV_VLA_ACTIVE
    using Elem = vla_value_type_t<M>;
    const size_t vl = vla_ptrue<Elem>();
    if constexpr (sizeof(Elem) == 1)      return __riscv_vmand_mm_b8(a, b, vl);
    else if constexpr (sizeof(Elem) == 2) return __riscv_vmand_mm_b16(a, b, vl);
    else if constexpr (sizeof(Elem) == 4) return __riscv_vmand_mm_b32(a, b, vl);
    else                                  return __riscv_vmand_mm_b64(a, b, vl);
#else
    (void)b; return a;
#endif
}

template <vla_mask_type M>
raze_nodiscard raze_always_inline M vla_mask_or_impl(M a, M b) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    return svorr_b_z(svptrue_b8(), a, b);
#elif __RAZE_RVV_VLA_ACTIVE
    using Elem = vla_value_type_t<M>;
    const size_t vl = vla_ptrue<Elem>();
    if constexpr (sizeof(Elem) == 1)      return __riscv_vmor_mm_b8(a, b, vl);
    else if constexpr (sizeof(Elem) == 2) return __riscv_vmor_mm_b16(a, b, vl);
    else if constexpr (sizeof(Elem) == 4) return __riscv_vmor_mm_b32(a, b, vl);
    else                                  return __riscv_vmor_mm_b64(a, b, vl);
#else
    (void)b; return a;
#endif
}

template <vla_mask_type M>
raze_nodiscard raze_always_inline M vla_mask_xor_impl(M a, M b) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    return sveor_b_z(svptrue_b8(), a, b);
#elif __RAZE_RVV_VLA_ACTIVE
    using Elem = vla_value_type_t<M>;
    const size_t vl = vla_ptrue<Elem>();
    if constexpr (sizeof(Elem) == 1)      return __riscv_vmxor_mm_b8(a, b, vl);
    else if constexpr (sizeof(Elem) == 2) return __riscv_vmxor_mm_b16(a, b, vl);
    else if constexpr (sizeof(Elem) == 4) return __riscv_vmxor_mm_b32(a, b, vl);
    else                                  return __riscv_vmxor_mm_b64(a, b, vl);
#else
    (void)b; return a;
#endif
}

template <vla_mask_type M>
raze_nodiscard raze_always_inline M vla_mask_andnot_impl(M a, M b) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    return svbic_b_z(svptrue_b8(), b, a);
#elif __RAZE_RVV_VLA_ACTIVE
    using Elem = vla_value_type_t<M>;
    const size_t vl = vla_ptrue<Elem>();
    if constexpr (sizeof(Elem) == 1)      return __riscv_vmandn_mm_b8(b, a, vl);
    else if constexpr (sizeof(Elem) == 2) return __riscv_vmandn_mm_b16(b, a, vl);
    else if constexpr (sizeof(Elem) == 4) return __riscv_vmandn_mm_b32(b, a, vl);
    else                                  return __riscv_vmandn_mm_b64(b, a, vl);
#else
    (void)b; return a;
#endif
}

template <vla_mask_type M>
raze_nodiscard raze_always_inline M vla_mask_not_impl(M a) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    return svnot_b_z(svptrue_b8(), a);
#elif __RAZE_RVV_VLA_ACTIVE
    using Elem = vla_value_type_t<M>;
    const size_t vl = vla_ptrue<Elem>();
    if constexpr (sizeof(Elem) == 1)      return __riscv_vmnot_m_b8(a, vl);
    else if constexpr (sizeof(Elem) == 2) return __riscv_vmnot_m_b16(a, vl);
    else if constexpr (sizeof(Elem) == 4) return __riscv_vmnot_m_b32(a, vl);
    else                                  return __riscv_vmnot_m_b64(a, vl);
#else
    return a;
#endif
}

template <vla_bin_kind K, vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_bin_vv(Vec x, Vec y) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    if constexpr (K == vla_bin_kind::add) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return svadd_s8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u8>)  return svadd_u8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) return svadd_s16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u16>) return svadd_u16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i32>) return svadd_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svadd_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svadd_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svadd_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svadd_f32_x(pg, x, y);
        else                                          return svadd_f64_x(pg, x, y);
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vadd_vv_i8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vadd_vv_u8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vadd_vv_i16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vadd_vv_u16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vadd_vv_i32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vadd_vv_u32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vadd_vv_i64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vadd_vv_u64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfadd_vv_f32m1(x, y, vl);
        else                                          return __riscv_vfadd_vv_f64m1(x, y, vl);
#endif
    }
    else if constexpr (K == vla_bin_kind::sub) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return svsub_s8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u8>)  return svsub_u8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) return svsub_s16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u16>) return svsub_u16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i32>) return svsub_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svsub_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svsub_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svsub_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svsub_f32_x(pg, x, y);
        else                                          return svsub_f64_x(pg, x, y);
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vsub_vv_i8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vsub_vv_u8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vsub_vv_i16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vsub_vv_u16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vsub_vv_i32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vsub_vv_u32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vsub_vv_i64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vsub_vv_u64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfsub_vv_f32m1(x, y, vl);
        else                                          return __riscv_vfsub_vv_f64m1(x, y, vl);
#endif
    }
    else if constexpr (K == vla_bin_kind::mul) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return svmul_s8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u8>)  return svmul_u8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) return svmul_s16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u16>) return svmul_u16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i32>) return svmul_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svmul_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svmul_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svmul_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svmul_f32_x(pg, x, y);
        else                                          return svmul_f64_x(pg, x, y);
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmul_vv_i8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vmul_vv_u8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmul_vv_i16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vmul_vv_u16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmul_vv_i32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vmul_vv_u32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmul_vv_i64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vmul_vv_u64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmul_vv_f32m1(x, y, vl);
        else                                          return __riscv_vfmul_vv_f64m1(x, y, vl);
#endif
    }
    else if constexpr (K == vla_bin_kind::div) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i32>)      return svdiv_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svdiv_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svdiv_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svdiv_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svdiv_f32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f64>) return svdiv_f64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) {
            const svbool_t pg32 = svptrue_b32();
            const svint32_t dlo = svdiv_s32_x(pg32, svunpklo_s32(x), svunpklo_s32(y));
            const svint32_t dhi = svdiv_s32_x(pg32, svunpkhi_s32(x), svunpkhi_s32(y));
            return svuzp1_s16(svreinterpret_s16_s32(dlo), svreinterpret_s16_s32(dhi));
        }
        else if constexpr (std::is_same_v<Norm, u16>) {
            const svbool_t pg32 = svptrue_b32();
            const svuint32_t dlo = svdiv_u32_x(pg32, svunpklo_u32(x), svunpklo_u32(y));
            const svuint32_t dhi = svdiv_u32_x(pg32, svunpkhi_u32(x), svunpkhi_u32(y));
            return svuzp1_u16(svreinterpret_u16_u32(dlo), svreinterpret_u16_u32(dhi));
        }
        else if constexpr (std::is_same_v<Norm, i8>) {
            const svbool_t pg32 = svptrue_b32();
            const svint16_t xlo = svunpklo_s16(x), xhi = svunpkhi_s16(x);
            const svint16_t ylo = svunpklo_s16(y), yhi = svunpkhi_s16(y);
            const svint32_t q0 = svdiv_s32_x(pg32, svunpklo_s32(xlo), svunpklo_s32(ylo));
            const svint32_t q1 = svdiv_s32_x(pg32, svunpkhi_s32(xlo), svunpkhi_s32(ylo));
            const svint32_t q2 = svdiv_s32_x(pg32, svunpklo_s32(xhi), svunpklo_s32(yhi));
            const svint32_t q3 = svdiv_s32_x(pg32, svunpkhi_s32(xhi), svunpkhi_s32(yhi));
            return svuzp1_s8(
                svreinterpret_s8_s16(svuzp1_s16(svreinterpret_s16_s32(q0), svreinterpret_s16_s32(q1))),
                svreinterpret_s8_s16(svuzp1_s16(svreinterpret_s16_s32(q2), svreinterpret_s16_s32(q3))));
        }
        else {
            const svbool_t pg32 = svptrue_b32();
            const svuint16_t xlo = svunpklo_u16(x), xhi = svunpkhi_u16(x);
            const svuint16_t ylo = svunpklo_u16(y), yhi = svunpkhi_u16(y);
            const svuint32_t q0 = svdiv_u32_x(pg32, svunpklo_u32(xlo), svunpklo_u32(ylo));
            const svuint32_t q1 = svdiv_u32_x(pg32, svunpkhi_u32(xlo), svunpkhi_u32(ylo));
            const svuint32_t q2 = svdiv_u32_x(pg32, svunpklo_u32(xhi), svunpklo_u32(yhi));
            const svuint32_t q3 = svdiv_u32_x(pg32, svunpkhi_u32(xhi), svunpkhi_u32(yhi));
            return svuzp1_u8(
                svreinterpret_u8_u16(svuzp1_u16(svreinterpret_u16_u32(q0), svreinterpret_u16_u32(q1))),
                svreinterpret_u8_u16(svuzp1_u16(svreinterpret_u16_u32(q2), svreinterpret_u16_u32(q3))));
        }
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vdiv_vv_i8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vdivu_vv_u8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vdiv_vv_i16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vdivu_vv_u16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vdiv_vv_i32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vdivu_vv_u32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vdiv_vv_i64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vdivu_vv_u64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfdiv_vv_f32m1(x, y, vl);
        else                                          return __riscv_vfdiv_vv_f64m1(x, y, vl);
#endif
    }
    else if constexpr (K == vla_bin_kind::rem) {
        if constexpr (std::is_integral_v<Norm>) {
#if __RAZE_SVE_VLA_ACTIVE
            return vla_bin_vv<vla_bin_kind::sub>(x, vla_bin_vv<vla_bin_kind::mul>(vla_bin_vv<vla_bin_kind::div>(x, y), y));
#elif __RAZE_RVV_VLA_ACTIVE
            const size_t vl = vla_ptrue<Norm>();
            if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vrem_vv_i8m1(x, y, vl);
            else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vremu_vv_u8m1(x, y, vl);
            else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vrem_vv_i16m1(x, y, vl);
            else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vremu_vv_u16m1(x, y, vl);
            else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vrem_vv_i32m1(x, y, vl);
            else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vremu_vv_u32m1(x, y, vl);
            else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vrem_vv_i64m1(x, y, vl);
            else                                          return __riscv_vremu_vv_u64m1(x, y, vl);
#endif
        }
        return x;
    }
    else if constexpr (K == vla_bin_kind::vmin) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return svmin_s8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u8>)  return svmin_u8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) return svmin_s16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u16>) return svmin_u16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i32>) return svmin_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svmin_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svmin_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svmin_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svminnm_f32_x(pg, x, y);
        else                                          return svminnm_f64_x(pg, x, y);
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmin_vv_i8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vminu_vv_u8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmin_vv_i16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vminu_vv_u16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmin_vv_i32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vminu_vv_u32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmin_vv_i64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vminu_vv_u64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmin_vv_f32m1(x, y, vl);
        else                                          return __riscv_vfmin_vv_f64m1(x, y, vl);
#endif
    }
    else if constexpr (K == vla_bin_kind::vmax) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return svmax_s8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u8>)  return svmax_u8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) return svmax_s16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u16>) return svmax_u16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i32>) return svmax_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svmax_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svmax_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svmax_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svmaxnm_f32_x(pg, x, y);
        else                                          return svmaxnm_f64_x(pg, x, y);
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmax_vv_i8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vmaxu_vv_u8m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmax_vv_i16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vmaxu_vv_u16m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmax_vv_i32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vmaxu_vv_u32m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmax_vv_i64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vmaxu_vv_u64m1(x, y, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmax_vv_f32m1(x, y, vl);
        else                                          return __riscv_vfmax_vv_f64m1(x, y, vl);
#endif
    }
    else {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = svptrue_b8();
        const svuint8_t ux = vla_reinterpret<u8>(x);
        const svuint8_t uy = vla_reinterpret<u8>(y);
        svuint8_t r;
        if constexpr (K == vla_bin_kind::bit_and)         r = svand_u8_x(pg, ux, uy);
        else if constexpr (K == vla_bin_kind::bit_or)     r = svorr_u8_x(pg, ux, uy);
        else if constexpr (K == vla_bin_kind::bit_xor)    r = sveor_u8_x(pg, ux, uy);
        else if constexpr (K == vla_bin_kind::bit_andnot) r = svbic_u8_x(pg, uy, ux);
        else                                              r = svbic_u8_x(pg, ux, uy);
        return vla_reinterpret<Norm>(r);
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<u8>();
        const vuint8m1_t ux = vla_reinterpret<u8>(x);
        const vuint8m1_t uy = vla_reinterpret<u8>(y);
        vuint8m1_t r;
        if constexpr (K == vla_bin_kind::bit_and)         r = __riscv_vand_vv_u8m1(ux, uy, vl);
        else if constexpr (K == vla_bin_kind::bit_or)     r = __riscv_vor_vv_u8m1(ux, uy, vl);
        else if constexpr (K == vla_bin_kind::bit_xor)    r = __riscv_vxor_vv_u8m1(ux, uy, vl);
        else if constexpr (K == vla_bin_kind::bit_andnot) r = __riscv_vand_vv_u8m1(uy, __riscv_vnot_v_u8m1(ux, vl), vl);
        else                                              r = __riscv_vand_vv_u8m1(ux, __riscv_vnot_v_u8m1(uy, vl), vl);
        return vla_reinterpret<Norm>(r);
#endif
    }
    (void)y;
    return x;
}

template <vla_bin_kind K, vla_simd_type Vec, class Scalar>
raze_nodiscard raze_always_inline Vec vla_bin_vs(Vec x, Scalar y) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const Norm nv = static_cast<Norm>(y);
    if constexpr (K == vla_bin_kind::add || K == vla_bin_kind::sub || K == vla_bin_kind::mul) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
#  define __RAZE_VLA_SVE_ARITH_N(type_t, suffix) \
        if constexpr (std::is_same_v<Norm, type_t>) { \
            if constexpr (K == vla_bin_kind::add)      return svadd_n_##suffix##_x(pg, x, nv); \
            else if constexpr (K == vla_bin_kind::sub) return svsub_n_##suffix##_x(pg, x, nv); \
            else                                       return svmul_n_##suffix##_x(pg, x, nv); \
        }
        __RAZE_VLA_SVE_ARITH_N(i8, s8)
        else __RAZE_VLA_SVE_ARITH_N(u8, u8)
        else __RAZE_VLA_SVE_ARITH_N(i16, s16)
        else __RAZE_VLA_SVE_ARITH_N(u16, u16)
        else __RAZE_VLA_SVE_ARITH_N(i32, s32)
        else __RAZE_VLA_SVE_ARITH_N(u32, u32)
        else __RAZE_VLA_SVE_ARITH_N(i64, s64)
        else __RAZE_VLA_SVE_ARITH_N(u64, u64)
        else __RAZE_VLA_SVE_ARITH_N(f32, f32)
        else __RAZE_VLA_SVE_ARITH_N(f64, f64)
#  undef __RAZE_VLA_SVE_ARITH_N
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
#  define __RAZE_VLA_RVV_ARITH_VX(type_t, add_fn, sub_fn, mul_fn) \
        if constexpr (std::is_same_v<Norm, type_t>) { \
            if constexpr (K == vla_bin_kind::add)      return add_fn(x, nv, vl); \
            else if constexpr (K == vla_bin_kind::sub) return sub_fn(x, nv, vl); \
            else                                       return mul_fn(x, nv, vl); \
        }
        __RAZE_VLA_RVV_ARITH_VX(i8,  __riscv_vadd_vx_i8m1,   __riscv_vsub_vx_i8m1,   __riscv_vmul_vx_i8m1)
        else __RAZE_VLA_RVV_ARITH_VX(u8,  __riscv_vadd_vx_u8m1,   __riscv_vsub_vx_u8m1,   __riscv_vmul_vx_u8m1)
        else __RAZE_VLA_RVV_ARITH_VX(i16, __riscv_vadd_vx_i16m1,  __riscv_vsub_vx_i16m1,  __riscv_vmul_vx_i16m1)
        else __RAZE_VLA_RVV_ARITH_VX(u16, __riscv_vadd_vx_u16m1,  __riscv_vsub_vx_u16m1,  __riscv_vmul_vx_u16m1)
        else __RAZE_VLA_RVV_ARITH_VX(i32, __riscv_vadd_vx_i32m1,  __riscv_vsub_vx_i32m1,  __riscv_vmul_vx_i32m1)
        else __RAZE_VLA_RVV_ARITH_VX(u32, __riscv_vadd_vx_u32m1,  __riscv_vsub_vx_u32m1,  __riscv_vmul_vx_u32m1)
        else __RAZE_VLA_RVV_ARITH_VX(i64, __riscv_vadd_vx_i64m1,  __riscv_vsub_vx_i64m1,  __riscv_vmul_vx_i64m1)
        else __RAZE_VLA_RVV_ARITH_VX(u64, __riscv_vadd_vx_u64m1,  __riscv_vsub_vx_u64m1,  __riscv_vmul_vx_u64m1)
        else __RAZE_VLA_RVV_ARITH_VX(f32, __riscv_vfadd_vf_f32m1, __riscv_vfsub_vf_f32m1, __riscv_vfmul_vf_f32m1)
        else __RAZE_VLA_RVV_ARITH_VX(f64, __riscv_vfadd_vf_f64m1, __riscv_vfsub_vf_f64m1, __riscv_vfmul_vf_f64m1)
#  undef __RAZE_VLA_RVV_ARITH_VX
#endif
    }
    else if constexpr (K == vla_bin_kind::vmin || K == vla_bin_kind::vmax) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
        if constexpr (K == vla_bin_kind::vmin) {
            if constexpr (std::is_same_v<Norm, i8>)       return svmin_n_s8_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, u8>)  return svmin_n_u8_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, i16>) return svmin_n_s16_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, u16>) return svmin_n_u16_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, i32>) return svmin_n_s32_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, u32>) return svmin_n_u32_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, i64>) return svmin_n_s64_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, u64>) return svmin_n_u64_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, f32>) return svminnm_n_f32_x(pg, x, nv);
            else                                          return svminnm_n_f64_x(pg, x, nv);
        }
        else {
            if constexpr (std::is_same_v<Norm, i8>)       return svmax_n_s8_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, u8>)  return svmax_n_u8_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, i16>) return svmax_n_s16_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, u16>) return svmax_n_u16_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, i32>) return svmax_n_s32_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, u32>) return svmax_n_u32_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, i64>) return svmax_n_s64_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, u64>) return svmax_n_u64_x(pg, x, nv);
            else if constexpr (std::is_same_v<Norm, f32>) return svmaxnm_n_f32_x(pg, x, nv);
            else                                          return svmaxnm_n_f64_x(pg, x, nv);
        }
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (K == vla_bin_kind::vmin) {
            if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmin_vx_i8m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vminu_vx_u8m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmin_vx_i16m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vminu_vx_u16m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmin_vx_i32m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vminu_vx_u32m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmin_vx_i64m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vminu_vx_u64m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmin_vf_f32m1(x, nv, vl);
            else                                          return __riscv_vfmin_vf_f64m1(x, nv, vl);
        }
        else {
            if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmax_vx_i8m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vmaxu_vx_u8m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmax_vx_i16m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vmaxu_vx_u16m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmax_vx_i32m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vmaxu_vx_u32m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmax_vx_i64m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vmaxu_vx_u64m1(x, nv, vl);
            else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmax_vf_f32m1(x, nv, vl);
            else                                          return __riscv_vfmax_vf_f64m1(x, nv, vl);
        }
#endif
    }
    else if constexpr (std::is_integral_v<Norm> && (K == vla_bin_kind::bit_and || K == vla_bin_kind::bit_or || K == vla_bin_kind::bit_xor)) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
#  define __RAZE_VLA_SVE_BIT_N(type_t, suffix) \
        if constexpr (std::is_same_v<Norm, type_t>) { \
            if constexpr (K == vla_bin_kind::bit_and)     return svand_n_##suffix##_x(pg, x, nv); \
            else if constexpr (K == vla_bin_kind::bit_or) return svorr_n_##suffix##_x(pg, x, nv); \
            else                                          return sveor_n_##suffix##_x(pg, x, nv); \
        }
        __RAZE_VLA_SVE_BIT_N(i8, s8)
        else __RAZE_VLA_SVE_BIT_N(u8, u8)
        else __RAZE_VLA_SVE_BIT_N(i16, s16)
        else __RAZE_VLA_SVE_BIT_N(u16, u16)
        else __RAZE_VLA_SVE_BIT_N(i32, s32)
        else __RAZE_VLA_SVE_BIT_N(u32, u32)
        else __RAZE_VLA_SVE_BIT_N(i64, s64)
        else __RAZE_VLA_SVE_BIT_N(u64, u64)
#  undef __RAZE_VLA_SVE_BIT_N
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
#  define __RAZE_VLA_RVV_BIT_VX(type_t, and_fn, or_fn, xor_fn) \
        if constexpr (std::is_same_v<Norm, type_t>) { \
            if constexpr (K == vla_bin_kind::bit_and)     return and_fn(x, nv, vl); \
            else if constexpr (K == vla_bin_kind::bit_or) return or_fn(x, nv, vl); \
            else                                          return xor_fn(x, nv, vl); \
        }
        __RAZE_VLA_RVV_BIT_VX(i8,  __riscv_vand_vx_i8m1,  __riscv_vor_vx_i8m1,  __riscv_vxor_vx_i8m1)
        else __RAZE_VLA_RVV_BIT_VX(u8,  __riscv_vand_vx_u8m1,  __riscv_vor_vx_u8m1,  __riscv_vxor_vx_u8m1)
        else __RAZE_VLA_RVV_BIT_VX(i16, __riscv_vand_vx_i16m1, __riscv_vor_vx_i16m1, __riscv_vxor_vx_i16m1)
        else __RAZE_VLA_RVV_BIT_VX(u16, __riscv_vand_vx_u16m1, __riscv_vor_vx_u16m1, __riscv_vxor_vx_u16m1)
        else __RAZE_VLA_RVV_BIT_VX(i32, __riscv_vand_vx_i32m1, __riscv_vor_vx_i32m1, __riscv_vxor_vx_i32m1)
        else __RAZE_VLA_RVV_BIT_VX(u32, __riscv_vand_vx_u32m1, __riscv_vor_vx_u32m1, __riscv_vxor_vx_u32m1)
        else __RAZE_VLA_RVV_BIT_VX(i64, __riscv_vand_vx_i64m1, __riscv_vor_vx_i64m1, __riscv_vxor_vx_i64m1)
        else __RAZE_VLA_RVV_BIT_VX(u64, __riscv_vand_vx_u64m1, __riscv_vor_vx_u64m1, __riscv_vxor_vx_u64m1)
#  undef __RAZE_VLA_RVV_BIT_VX
#endif
    }
    return vla_bin_vv<K>(x, vla_broadcast<Norm>(nv));
}

template <vla_bin_kind K, class Scalar, vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_bin_sv(Scalar x, Vec y) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const Norm nv = static_cast<Norm>(x);
    if constexpr (K == vla_bin_kind::sub) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return svsubr_n_s8_x(pg, y, nv);
        else if constexpr (std::is_same_v<Norm, u8>)  return svsubr_n_u8_x(pg, y, nv);
        else if constexpr (std::is_same_v<Norm, i16>) return svsubr_n_s16_x(pg, y, nv);
        else if constexpr (std::is_same_v<Norm, u16>) return svsubr_n_u16_x(pg, y, nv);
        else if constexpr (std::is_same_v<Norm, i32>) return svsubr_n_s32_x(pg, y, nv);
        else if constexpr (std::is_same_v<Norm, u32>) return svsubr_n_u32_x(pg, y, nv);
        else if constexpr (std::is_same_v<Norm, i64>) return svsubr_n_s64_x(pg, y, nv);
        else if constexpr (std::is_same_v<Norm, u64>) return svsubr_n_u64_x(pg, y, nv);
        else if constexpr (std::is_same_v<Norm, f32>) return svsubr_n_f32_x(pg, y, nv);
        else                                          return svsubr_n_f64_x(pg, y, nv);
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vrsub_vx_i8m1(y, nv, vl);
        else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vrsub_vx_u8m1(y, nv, vl);
        else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vrsub_vx_i16m1(y, nv, vl);
        else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vrsub_vx_u16m1(y, nv, vl);
        else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vrsub_vx_i32m1(y, nv, vl);
        else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vrsub_vx_u32m1(y, nv, vl);
        else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vrsub_vx_i64m1(y, nv, vl);
        else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vrsub_vx_u64m1(y, nv, vl);
        else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfrsub_vf_f32m1(y, nv, vl);
        else                                          return __riscv_vfrsub_vf_f64m1(y, nv, vl);
#endif
    }
    else if constexpr (K == vla_bin_kind::add || K == vla_bin_kind::mul ||
                       K == vla_bin_kind::vmin || K == vla_bin_kind::vmax ||
                       K == vla_bin_kind::bit_and || K == vla_bin_kind::bit_or || K == vla_bin_kind::bit_xor) {
        return vla_bin_vs<K>(y, x);
    }
    return vla_bin_vv<K>(vla_broadcast<Norm>(nv), y);
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_bit_not_v(Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
#if __RAZE_SVE_VLA_ACTIVE
    return vla_reinterpret<Norm>(svnot_u8_x(svptrue_b8(), vla_reinterpret<u8>(x)));
#elif __RAZE_RVV_VLA_ACTIVE
    return vla_reinterpret<Norm>(__riscv_vnot_v_u8m1(vla_reinterpret<u8>(x), vla_ptrue<u8>()));
#else
    return x;
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_neg_v(Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, f32>)      return svneg_f32_x(pg, x);
    else if constexpr (std::is_same_v<Norm, f64>) return svneg_f64_x(pg, x);
    else if constexpr (sizeof(Norm) == 1)         return vla_reinterpret<Norm>(svneg_s8_x(pg, vla_reinterpret<i8>(x)));
    else if constexpr (sizeof(Norm) == 2)         return vla_reinterpret<Norm>(svneg_s16_x(pg, vla_reinterpret<i16>(x)));
    else if constexpr (sizeof(Norm) == 4)         return vla_reinterpret<Norm>(svneg_s32_x(pg, vla_reinterpret<i32>(x)));
    else                                          return vla_reinterpret<Norm>(svneg_s64_x(pg, vla_reinterpret<i64>(x)));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, f32>)      return __riscv_vfneg_v_f32m1(x, vl);
    else if constexpr (std::is_same_v<Norm, f64>) return __riscv_vfneg_v_f64m1(x, vl);
    else if constexpr (sizeof(Norm) == 1)         return vla_reinterpret<Norm>(__riscv_vneg_v_i8m1(vla_reinterpret<i8>(x), vl));
    else if constexpr (sizeof(Norm) == 2)         return vla_reinterpret<Norm>(__riscv_vneg_v_i16m1(vla_reinterpret<i16>(x), vl));
    else if constexpr (sizeof(Norm) == 4)         return vla_reinterpret<Norm>(__riscv_vneg_v_i32m1(vla_reinterpret<i32>(x), vl));
    else                                          return vla_reinterpret<Norm>(__riscv_vneg_v_i64m1(vla_reinterpret<i64>(x), vl));
#else
    return x;
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_shl_u(Vec x, u32 shift) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    constexpr u32 elem_bits = static_cast<u32>(sizeof(Norm) * 8);
    if (shift >= elem_bits)
        return vla_broadcast<Norm>(Norm(0));
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(svlsl_n_u8_x(pg, vla_reinterpret<u8>(x), static_cast<u8>(shift)));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(svlsl_n_u16_x(pg, vla_reinterpret<u16>(x), static_cast<u16>(shift)));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(svlsl_n_u32_x(pg, vla_reinterpret<u32>(x), shift));
    else                                  return vla_reinterpret<Norm>(svlsl_n_u64_x(pg, vla_reinterpret<u64>(x), shift));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(__riscv_vsll_vx_u8m1(vla_reinterpret<u8>(x), shift, vl));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(__riscv_vsll_vx_u16m1(vla_reinterpret<u16>(x), shift, vl));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(__riscv_vsll_vx_u32m1(vla_reinterpret<u32>(x), shift, vl));
    else                                  return vla_reinterpret<Norm>(__riscv_vsll_vx_u64m1(vla_reinterpret<u64>(x), shift, vl));
#else
    return x;
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_shr_u(Vec x, u32 shift) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    constexpr u32 elem_bits = static_cast<u32>(sizeof(Norm) * 8);
    constexpr bool is_s = std::is_signed_v<Norm>;
    const u32 sh = (shift >= elem_bits) ? (is_s ? (elem_bits - 1u) : elem_bits) : shift;
    if constexpr (!is_s) {
        if (sh >= elem_bits)
            return vla_broadcast<Norm>(Norm(0));
    }
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1 && is_s)       return vla_reinterpret<Norm>(svasr_n_s8_x(pg, x, static_cast<u8>(sh)));
    else if constexpr (sizeof(Norm) == 1)          return vla_reinterpret<Norm>(svlsr_n_u8_x(pg, x, static_cast<u8>(sh)));
    else if constexpr (sizeof(Norm) == 2 && is_s)  return vla_reinterpret<Norm>(svasr_n_s16_x(pg, x, static_cast<u16>(sh)));
    else if constexpr (sizeof(Norm) == 2)          return vla_reinterpret<Norm>(svlsr_n_u16_x(pg, x, static_cast<u16>(sh)));
    else if constexpr (sizeof(Norm) == 4 && is_s)  return vla_reinterpret<Norm>(svasr_n_s32_x(pg, x, sh));
    else if constexpr (sizeof(Norm) == 4)          return vla_reinterpret<Norm>(svlsr_n_u32_x(pg, x, sh));
    else if constexpr (is_s)                       return vla_reinterpret<Norm>(svasr_n_s64_x(pg, x, sh));
    else                                           return vla_reinterpret<Norm>(svlsr_n_u64_x(pg, x, sh));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1 && is_s)       return vla_reinterpret<Norm>(__riscv_vsra_vx_i8m1(x, sh, vl));
    else if constexpr (sizeof(Norm) == 1)          return vla_reinterpret<Norm>(__riscv_vsrl_vx_u8m1(x, sh, vl));
    else if constexpr (sizeof(Norm) == 2 && is_s)  return vla_reinterpret<Norm>(__riscv_vsra_vx_i16m1(x, sh, vl));
    else if constexpr (sizeof(Norm) == 2)          return vla_reinterpret<Norm>(__riscv_vsrl_vx_u16m1(x, sh, vl));
    else if constexpr (sizeof(Norm) == 4 && is_s)  return vla_reinterpret<Norm>(__riscv_vsra_vx_i32m1(x, sh, vl));
    else if constexpr (sizeof(Norm) == 4)          return vla_reinterpret<Norm>(__riscv_vsrl_vx_u32m1(x, sh, vl));
    else if constexpr (is_s)                       return vla_reinterpret<Norm>(__riscv_vsra_vx_i64m1(x, sh, vl));
    else                                           return vla_reinterpret<Norm>(__riscv_vsrl_vx_u64m1(x, sh, vl));
#else
    return x;
#endif
}

template <vla_mask_type M>
raze_nodiscard raze_always_inline bool vla_any_of_impl(M x) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    return svptest_any(svptrue_b8(), x);
#elif __RAZE_RVV_VLA_ACTIVE
    using Elem = vla_value_type_t<M>;
    const size_t vl = vla_ptrue<Elem>();
    if constexpr (sizeof(Elem) == 1)      return __riscv_vfirst_m_b8(x, vl) >= 0;
    else if constexpr (sizeof(Elem) == 2) return __riscv_vfirst_m_b16(x, vl) >= 0;
    else if constexpr (sizeof(Elem) == 4) return __riscv_vfirst_m_b32(x, vl) >= 0;
    else                                  return __riscv_vfirst_m_b64(x, vl) >= 0;
#else
    (void)x; return false;
#endif
}

template <vla_mask_type M, vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline bool vla_any_of_impl(M x, const MP& mp) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_extract_cond<u8>(mp);
    return svptest_any(pg, x);
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<MP>) {
        using Elem = vla_value_type_t<M>;
        if constexpr (sizeof(Elem) == 1)      return __riscv_vfirst_m_b8(x, mp.vl) >= 0;
        else if constexpr (sizeof(Elem) == 2) return __riscv_vfirst_m_b16(x, mp.vl) >= 0;
        else if constexpr (sizeof(Elem) == 4) return __riscv_vfirst_m_b32(x, mp.vl) >= 0;
        else                                  return __riscv_vfirst_m_b64(x, mp.vl) >= 0;
    }
    else {
        return vla_any_of_impl(vla_mask_and_impl(x, mp));
    }
#else
    (void)x; (void)mp; return false;
#endif
}

template <class Elem, vla_mask_type M>
raze_nodiscard raze_always_inline i32 vla_count_set_impl(M x) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1)      return static_cast<i32>(svcntp_b8(pg, x));
    else if constexpr (sizeof(Norm) == 2) return static_cast<i32>(svcntp_b16(pg, x));
    else if constexpr (sizeof(Norm) == 4) return static_cast<i32>(svcntp_b32(pg, x));
    else                                  return static_cast<i32>(svcntp_b64(pg, x));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1)      return static_cast<i32>(__riscv_vcpop_m_b8(x, vl));
    else if constexpr (sizeof(Norm) == 2) return static_cast<i32>(__riscv_vcpop_m_b16(x, vl));
    else if constexpr (sizeof(Norm) == 4) return static_cast<i32>(__riscv_vcpop_m_b32(x, vl));
    else                                  return static_cast<i32>(__riscv_vcpop_m_b64(x, vl));
#else
    (void)x; return 0;
#endif
}

template <class Elem, vla_mask_type M, vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline i32 vla_count_set_impl(M x, const MP& mp) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_extract_cond<Norm>(mp);
    if constexpr (sizeof(Norm) == 1)      return static_cast<i32>(svcntp_b8(pg, x));
    else if constexpr (sizeof(Norm) == 2) return static_cast<i32>(svcntp_b16(pg, x));
    else if constexpr (sizeof(Norm) == 4) return static_cast<i32>(svcntp_b32(pg, x));
    else                                  return static_cast<i32>(svcntp_b64(pg, x));
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<MP>) {
        using MElem = vla_value_type_t<M>;
        if constexpr (sizeof(MElem) == 1)      return static_cast<i32>(__riscv_vcpop_m_b8(x, mp.vl));
        else if constexpr (sizeof(MElem) == 2) return static_cast<i32>(__riscv_vcpop_m_b16(x, mp.vl));
        else if constexpr (sizeof(MElem) == 4) return static_cast<i32>(__riscv_vcpop_m_b32(x, mp.vl));
        else                                   return static_cast<i32>(__riscv_vcpop_m_b64(x, mp.vl));
    }
    else {
        return vla_count_set_impl<Norm>(vla_mask_and_impl(x, mp));
    }
#else
    (void)x; (void)mp; return 0;
#endif
}

template <class Elem, bool Unsafe, vla_mask_type M>
raze_nodiscard raze_always_inline i32 vla_find_first_set_impl(M x) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    const svbool_t before = svbrkb_b_z(pg, x);
    if constexpr (sizeof(Norm) == 1)      return static_cast<i32>(svcntp_b8(pg, before));
    else if constexpr (sizeof(Norm) == 2) return static_cast<i32>(svcntp_b16(pg, before));
    else if constexpr (sizeof(Norm) == 4) return static_cast<i32>(svcntp_b32(pg, before));
    else                                  return static_cast<i32>(svcntp_b64(pg, before));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    long idx = -1;
    if constexpr (sizeof(Norm) == 1)      idx = __riscv_vfirst_m_b8(x, vl);
    else if constexpr (sizeof(Norm) == 2) idx = __riscv_vfirst_m_b16(x, vl);
    else if constexpr (sizeof(Norm) == 4) idx = __riscv_vfirst_m_b32(x, vl);
    else                                  idx = __riscv_vfirst_m_b64(x, vl);
    if constexpr (Unsafe) return static_cast<i32>(idx);
    else                  return idx < 0 ? static_cast<i32>(vl) : static_cast<i32>(idx);
#else
    (void)x; return 0;
#endif
}

template <class Elem, bool Unsafe, vla_mask_type M, vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline i32 vla_find_first_set_impl(M x, const MP& mp) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_extract_cond<Norm>(mp);
    const svbool_t before = svbrkb_b_z(pg, x);
    if constexpr (sizeof(Norm) == 1)      return static_cast<i32>(svcntp_b8(pg, before));
    else if constexpr (sizeof(Norm) == 2) return static_cast<i32>(svcntp_b16(pg, before));
    else if constexpr (sizeof(Norm) == 4) return static_cast<i32>(svcntp_b32(pg, before));
    else                                  return static_cast<i32>(svcntp_b64(pg, before));
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<MP>) {
        using MElem = vla_value_type_t<M>;
        long idx = -1;
        if constexpr (sizeof(MElem) == 1)      idx = __riscv_vfirst_m_b8(x, mp.vl);
        else if constexpr (sizeof(MElem) == 2) idx = __riscv_vfirst_m_b16(x, mp.vl);
        else if constexpr (sizeof(MElem) == 4) idx = __riscv_vfirst_m_b32(x, mp.vl);
        else                                   idx = __riscv_vfirst_m_b64(x, mp.vl);
        if constexpr (Unsafe) return static_cast<i32>(idx);
        else                  return idx < 0 ? static_cast<i32>(mp.vl) : static_cast<i32>(idx);
    }
    else {
        return vla_find_first_set_impl<Norm, Unsafe>(vla_mask_and_impl(x, mp));
    }
#else
    (void)x; (void)mp; return 0;
#endif
}

template <class To, bool Saturated, vla_simd_type Vec>
raze_nodiscard raze_always_inline auto vla_convert_vec(Vec x) noexcept {
    using FromNorm = vla_value_type_t<Vec>;
    using ToNorm = vla_norm_t<To>;
    static_assert(sizeof(FromNorm) == sizeof(ToNorm), "VLA convert currently requires equal element width");
    if constexpr (std::is_same_v<FromNorm, ToNorm>) {
        return x;
    }
    else if constexpr (std::is_integral_v<FromNorm> && std::is_integral_v<ToNorm>) {
        if constexpr (!Saturated || std::is_signed_v<FromNorm> == std::is_signed_v<ToNorm>) {
            return vla_reinterpret<ToNorm>(x);
        }
        else if constexpr (std::is_signed_v<FromNorm> && !std::is_signed_v<ToNorm>) {
#if __RAZE_SVE_VLA_ACTIVE
            const svbool_t pg = vla_ptrue<FromNorm>();
            if constexpr (sizeof(FromNorm) == 1)      return svreinterpret_u8_s8(svmax_n_s8_x(pg, x, 0));
            else if constexpr (sizeof(FromNorm) == 2) return svreinterpret_u16_s16(svmax_n_s16_x(pg, x, 0));
            else if constexpr (sizeof(FromNorm) == 4) return svreinterpret_u32_s32(svmax_n_s32_x(pg, x, 0));
            else                                      return svreinterpret_u64_s64(svmax_n_s64_x(pg, x, 0));
#elif __RAZE_RVV_VLA_ACTIVE
            const size_t vl = vla_ptrue<FromNorm>();
            if constexpr (sizeof(FromNorm) == 1)      return vla_reinterpret<u8>(__riscv_vmax_vx_i8m1(x, 0, vl));
            else if constexpr (sizeof(FromNorm) == 2) return vla_reinterpret<u16>(__riscv_vmax_vx_i16m1(x, 0, vl));
            else if constexpr (sizeof(FromNorm) == 4) return vla_reinterpret<u32>(__riscv_vmax_vx_i32m1(x, 0, vl));
            else                                      return vla_reinterpret<u64>(__riscv_vmax_vx_i64m1(x, 0, vl));
#endif
        }
        else {
#if __RAZE_SVE_VLA_ACTIVE
            const svbool_t pg = vla_ptrue<FromNorm>();
            if constexpr (sizeof(FromNorm) == 1)      return svreinterpret_s8_u8(svmin_n_u8_x(pg, x, static_cast<u8>(i8(127))));
            else if constexpr (sizeof(FromNorm) == 2) return svreinterpret_s16_u16(svmin_n_u16_x(pg, x, static_cast<u16>(32767)));
            else if constexpr (sizeof(FromNorm) == 4) return svreinterpret_s32_u32(svmin_n_u32_x(pg, x, static_cast<u32>(2147483647u)));
            else                                      return svreinterpret_s64_u64(svmin_n_u64_x(pg, x, static_cast<u64>(9223372036854775807ull)));
#elif __RAZE_RVV_VLA_ACTIVE
            const size_t vl = vla_ptrue<FromNorm>();
            if constexpr (sizeof(FromNorm) == 1)      return vla_reinterpret<i8>(__riscv_vminu_vx_u8m1(x, 127u, vl));
            else if constexpr (sizeof(FromNorm) == 2) return vla_reinterpret<i16>(__riscv_vminu_vx_u16m1(x, 32767u, vl));
            else if constexpr (sizeof(FromNorm) == 4) return vla_reinterpret<i32>(__riscv_vminu_vx_u32m1(x, 2147483647u, vl));
            else                                      return vla_reinterpret<i64>(__riscv_vminu_vx_u64m1(x, 9223372036854775807ull, vl));
#endif
        }
    }
    else if constexpr (std::is_integral_v<FromNorm> && std::is_floating_point_v<ToNorm>) {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<FromNorm>();
        if constexpr (sizeof(FromNorm) == 4) {
            if constexpr (std::is_signed_v<FromNorm>) return svcvt_f32_s32_x(pg, x);
            else                                      return svcvt_f32_u32_x(pg, x);
        }
        else {
            if constexpr (std::is_signed_v<FromNorm>) return svcvt_f64_s64_x(pg, x);
            else                                      return svcvt_f64_u64_x(pg, x);
        }
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<FromNorm>();
        if constexpr (sizeof(FromNorm) == 4) {
            if constexpr (std::is_signed_v<FromNorm>) return __riscv_vfcvt_f_x_v_f32m1(x, vl);
            else                                      return __riscv_vfcvt_f_xu_v_f32m1(x, vl);
        }
        else {
            if constexpr (std::is_signed_v<FromNorm>) return __riscv_vfcvt_f_x_v_f64m1(x, vl);
            else                                      return __riscv_vfcvt_f_xu_v_f64m1(x, vl);
        }
#endif
    }
    else {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<FromNorm>();
        if constexpr (sizeof(FromNorm) == 4) {
            if constexpr (std::is_signed_v<ToNorm>) return svcvt_s32_f32_x(pg, x);
            else                                    return svcvt_u32_f32_x(pg, x);
        }
        else {
            if constexpr (std::is_signed_v<ToNorm>) return svcvt_s64_f64_x(pg, x);
            else                                    return svcvt_u64_f64_x(pg, x);
        }
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<FromNorm>();
        if constexpr (sizeof(FromNorm) == 4) {
            if constexpr (std::is_signed_v<ToNorm>) return __riscv_vfcvt_rtz_x_f_v_i32m1(x, vl);
            else                                    return __riscv_vfcvt_rtz_xu_f_v_u32m1(x, vl);
        }
        else {
            if constexpr (std::is_signed_v<ToNorm>) return __riscv_vfcvt_rtz_x_f_v_i64m1(x, vl);
            else                                    return __riscv_vfcvt_rtz_xu_f_v_u64m1(x, vl);
        }
#endif
    }
    return vla_raw_simd_t<ToNorm>{};
}

#if __RAZE_SVE_VLA_ACTIVE
template <vla_bin_kind K, vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_bin_vv_pg(svbool_t pg, Vec x, Vec y) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    if constexpr (K == vla_bin_kind::add) {
        if constexpr (std::is_same_v<Norm, i8>)       return svadd_s8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u8>)  return svadd_u8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) return svadd_s16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u16>) return svadd_u16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i32>) return svadd_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svadd_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svadd_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svadd_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svadd_f32_x(pg, x, y);
        else                                          return svadd_f64_x(pg, x, y);
    }
    else if constexpr (K == vla_bin_kind::sub) {
        if constexpr (std::is_same_v<Norm, i8>)       return svsub_s8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u8>)  return svsub_u8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) return svsub_s16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u16>) return svsub_u16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i32>) return svsub_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svsub_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svsub_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svsub_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svsub_f32_x(pg, x, y);
        else                                          return svsub_f64_x(pg, x, y);
    }
    else if constexpr (K == vla_bin_kind::mul) {
        if constexpr (std::is_same_v<Norm, i8>)       return svmul_s8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u8>)  return svmul_u8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) return svmul_s16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u16>) return svmul_u16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i32>) return svmul_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svmul_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svmul_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svmul_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svmul_f32_x(pg, x, y);
        else                                          return svmul_f64_x(pg, x, y);
    }
    else if constexpr (K == vla_bin_kind::vmin) {
        if constexpr (std::is_same_v<Norm, i8>)       return svmin_s8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u8>)  return svmin_u8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) return svmin_s16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u16>) return svmin_u16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i32>) return svmin_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svmin_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svmin_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svmin_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svminnm_f32_x(pg, x, y);
        else                                          return svminnm_f64_x(pg, x, y);
    }
    else if constexpr (K == vla_bin_kind::vmax) {
        if constexpr (std::is_same_v<Norm, i8>)       return svmax_s8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u8>)  return svmax_u8_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i16>) return svmax_s16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u16>) return svmax_u16_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i32>) return svmax_s32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u32>) return svmax_u32_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, i64>) return svmax_s64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, u64>) return svmax_u64_x(pg, x, y);
        else if constexpr (std::is_same_v<Norm, f32>) return svmaxnm_f32_x(pg, x, y);
        else                                          return svmaxnm_f64_x(pg, x, y);
    }
    return vla_bin_vv<K>(x, y);
}
#endif

template <vla_bin_kind K, class Options, vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_apply_bin(const auto& opts, Vec x, Vec y) noexcept {
    using Mask = options::fetch_t<options::condition_key, Options>;
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
#if __RAZE_RVV_VLA_ACTIVE
        if constexpr (Mask::has_alternative &&
                      vla_pred_type<std::remove_cvref_t<decltype(condition.mask())>> &&
                      (K == vla_bin_kind::add || K == vla_bin_kind::sub || K == vla_bin_kind::mul ||
                       K == vla_bin_kind::vmin || K == vla_bin_kind::vmax ||
                       K == vla_bin_kind::bit_and || K == vla_bin_kind::bit_or || K == vla_bin_kind::bit_xor)) {
            using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
            const Vec alt = vla_reinterpret<Norm>(condition.alternative());
            const size_t vl = static_cast<size_t>(condition.mask().vl);
            if constexpr (K == vla_bin_kind::add) {
                if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vadd_vv_i8m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vadd_vv_u8m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vadd_vv_i16m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vadd_vv_u16m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vadd_vv_i32m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vadd_vv_u32m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vadd_vv_i64m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vadd_vv_u64m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfadd_vv_f32m1_tu(alt, x, y, vl);
                else                                          return __riscv_vfadd_vv_f64m1_tu(alt, x, y, vl);
            }
            else if constexpr (K == vla_bin_kind::sub) {
                if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vsub_vv_i8m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vsub_vv_u8m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vsub_vv_i16m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vsub_vv_u16m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vsub_vv_i32m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vsub_vv_u32m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vsub_vv_i64m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vsub_vv_u64m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfsub_vv_f32m1_tu(alt, x, y, vl);
                else                                          return __riscv_vfsub_vv_f64m1_tu(alt, x, y, vl);
            }
            else if constexpr (K == vla_bin_kind::mul) {
                if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmul_vv_i8m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vmul_vv_u8m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmul_vv_i16m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vmul_vv_u16m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmul_vv_i32m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vmul_vv_u32m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmul_vv_i64m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vmul_vv_u64m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmul_vv_f32m1_tu(alt, x, y, vl);
                else                                          return __riscv_vfmul_vv_f64m1_tu(alt, x, y, vl);
            }
            else if constexpr (K == vla_bin_kind::vmin) {
                if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmin_vv_i8m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vminu_vv_u8m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmin_vv_i16m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vminu_vv_u16m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmin_vv_i32m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vminu_vv_u32m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmin_vv_i64m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vminu_vv_u64m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmin_vv_f32m1_tu(alt, x, y, vl);
                else                                          return __riscv_vfmin_vv_f64m1_tu(alt, x, y, vl);
            }
            else if constexpr (K == vla_bin_kind::vmax) {
                if constexpr (std::is_same_v<Norm, i8>)       return __riscv_vmax_vv_i8m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u8>)  return __riscv_vmaxu_vv_u8m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i16>) return __riscv_vmax_vv_i16m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u16>) return __riscv_vmaxu_vv_u16m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i32>) return __riscv_vmax_vv_i32m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u32>) return __riscv_vmaxu_vv_u32m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, i64>) return __riscv_vmax_vv_i64m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, u64>) return __riscv_vmaxu_vv_u64m1_tu(alt, x, y, vl);
                else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmax_vv_f32m1_tu(alt, x, y, vl);
                else                                          return __riscv_vfmax_vv_f64m1_tu(alt, x, y, vl);
            }
            else {
                const size_t byte_vl = vl * sizeof(Norm);
                const auto ua = vla_reinterpret<u8>(alt);
                const auto ux = vla_reinterpret<u8>(x);
                const auto uy = vla_reinterpret<u8>(y);
                if constexpr (K == vla_bin_kind::bit_and)     return vla_reinterpret<Norm>(__riscv_vand_vv_u8m1_tu(ua, ux, uy, byte_vl));
                else if constexpr (K == vla_bin_kind::bit_or) return vla_reinterpret<Norm>(__riscv_vor_vv_u8m1_tu(ua, ux, uy, byte_vl));
                else                                          return vla_reinterpret<Norm>(__riscv_vxor_vv_u8m1_tu(ua, ux, uy, byte_vl));
            }
        }
#elif __RAZE_SVE_VLA_ACTIVE
        if constexpr (K == vla_bin_kind::add || K == vla_bin_kind::sub || K == vla_bin_kind::mul ||
                      K == vla_bin_kind::vmin || K == vla_bin_kind::vmax) {
            const svbool_t pg = vla_to_raw_mask(condition.mask());
            const Vec r = vla_bin_vv_pg<K>(pg, x, y);
            if constexpr (Mask::has_alternative)
                return vla_select_impl(pg, r, vla_reinterpret<vla_value_type_t<Vec>>(condition.alternative()));
            else
                return vla_selectz_impl(pg, r);
        }
#endif
        const Vec r = vla_bin_vv<K>(x, y);
        if constexpr (Mask::has_alternative)
            return vla_select_impl(condition.mask(), r, vla_reinterpret<vla_value_type_t<Vec>>(condition.alternative()));
        else
            return vla_selectz_impl(condition.mask(), r);
    }
    return vla_bin_vv<K>(x, y);
}

template <vla_bin_kind K, class Options, vla_mask_type M>
raze_nodiscard raze_always_inline M vla_apply_mask_bin(const auto& opts, M x, M y) noexcept {
    using Mask = options::fetch_t<options::condition_key, Options>;
    M r = x;
    if constexpr (K == vla_bin_kind::bit_and)         r = vla_mask_and_impl(x, y);
    else if constexpr (K == vla_bin_kind::bit_or)     r = vla_mask_or_impl(x, y);
    else if constexpr (K == vla_bin_kind::bit_xor)    r = vla_mask_xor_impl(x, y);
    else if constexpr (K == vla_bin_kind::bit_andnot) r = vla_mask_andnot_impl(x, y);
    else                                              r = vla_mask_andnot_impl(y, x);
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        const auto m = vla_to_raw_mask(condition.mask());
        if constexpr (Mask::has_alternative)
            return vla_mask_or_impl(vla_mask_and_impl(m, r), vla_mask_andnot_impl(m, condition.alternative()));
        else
            return vla_mask_and_impl(m, r);
    }
    return r;
}

template <vla_cmp_kind K, class Options, vla_simd_type Vec>
raze_nodiscard raze_always_inline auto vla_apply_cmp(const auto& opts, Vec x, Vec y) noexcept {
    using Mask = options::fetch_t<options::condition_key, Options>;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        const svbool_t m = vla_to_raw_mask(condition.mask());
        const svbool_t r = vla_cmp_vv_pg<K>(m, x, y);
        if constexpr (Mask::has_alternative)
            return vla_mask_or_impl(r, vla_mask_andnot_impl(m, condition.alternative()));
        else
            return r;
    }
#endif
    const auto r = vla_cmp_vv<K>(x, y);
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        const auto m = vla_to_raw_mask(condition.mask());
        if constexpr (Mask::has_alternative)
            return vla_mask_or_impl(vla_mask_and_impl(m, r), vla_mask_andnot_impl(m, condition.alternative()));
        else
            return vla_mask_and_impl(m, r);
    }
    return r;
}

template <class Elem>
raze_nodiscard raze_always_inline sizetype vla_ptrue_cnt() noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    return static_cast<sizetype>(svcntb() / sizeof(Norm));
#elif __RAZE_RVV_VLA_ACTIVE
    return static_cast<sizetype>(vla_ptrue<Norm>());
#else
    return 0;
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline vla_value_type_t<Vec> vla_extract0(Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pf = svpfalse_b();
    if constexpr (std::is_same_v<Norm, i8>)       return static_cast<Norm>(svlasta_s8(pf, x));
    else if constexpr (std::is_same_v<Norm, u8>)  return static_cast<Norm>(svlasta_u8(pf, x));
    else if constexpr (std::is_same_v<Norm, i16>) return static_cast<Norm>(svlasta_s16(pf, x));
    else if constexpr (std::is_same_v<Norm, u16>) return static_cast<Norm>(svlasta_u16(pf, x));
    else if constexpr (std::is_same_v<Norm, i32>) return static_cast<Norm>(svlasta_s32(pf, x));
    else if constexpr (std::is_same_v<Norm, u32>) return static_cast<Norm>(svlasta_u32(pf, x));
    else if constexpr (std::is_same_v<Norm, i64>) return static_cast<Norm>(svlasta_s64(pf, x));
    else if constexpr (std::is_same_v<Norm, u64>) return static_cast<Norm>(svlasta_u64(pf, x));
    else if constexpr (std::is_same_v<Norm, f32>) return svlasta_f32(pf, x);
    else                                          return svlasta_f64(pf, x);
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (std::is_same_v<Norm, i8>)       return static_cast<Norm>(__riscv_vmv_x_s_i8m1_i8(x));
    else if constexpr (std::is_same_v<Norm, u8>)  return static_cast<Norm>(__riscv_vmv_x_s_u8m1_u8(x));
    else if constexpr (std::is_same_v<Norm, i16>) return static_cast<Norm>(__riscv_vmv_x_s_i16m1_i16(x));
    else if constexpr (std::is_same_v<Norm, u16>) return static_cast<Norm>(__riscv_vmv_x_s_u16m1_u16(x));
    else if constexpr (std::is_same_v<Norm, i32>) return static_cast<Norm>(__riscv_vmv_x_s_i32m1_i32(x));
    else if constexpr (std::is_same_v<Norm, u32>) return static_cast<Norm>(__riscv_vmv_x_s_u32m1_u32(x));
    else if constexpr (std::is_same_v<Norm, i64>) return static_cast<Norm>(__riscv_vmv_x_s_i64m1_i64(x));
    else if constexpr (std::is_same_v<Norm, u64>) return static_cast<Norm>(__riscv_vmv_x_s_u64m1_u64(x));
    else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmv_f_s_f32m1_f32(x);
    else                                          return __riscv_vfmv_f_s_f64m1_f64(x);
#else
    (void)x; return Norm{};
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_abs_v(Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    if constexpr (std::is_unsigned_v<Norm>) {
        return x;
    }
    else {
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, i8>)       return svabs_s8_x(pg, x);
        else if constexpr (std::is_same_v<Norm, i16>) return svabs_s16_x(pg, x);
        else if constexpr (std::is_same_v<Norm, i32>) return svabs_s32_x(pg, x);
        else if constexpr (std::is_same_v<Norm, i64>) return svabs_s64_x(pg, x);
        else if constexpr (std::is_same_v<Norm, f32>) return svabs_f32_x(pg, x);
        else                                          return svabs_f64_x(pg, x);
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (std::is_same_v<Norm, f32>)      return __riscv_vfabs_v_f32m1(x, vl);
        else if constexpr (std::is_same_v<Norm, f64>) return __riscv_vfabs_v_f64m1(x, vl);
        else                                          return vla_bin_vv<vla_bin_kind::vmax>(x, vla_neg_v(x));
#else
        return x;
#endif
    }
}

template <class Options, vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_apply_abs(const auto& opts, Vec x) noexcept {
    using Mask = options::fetch_t<options::condition_key, Options>;
    const Vec r = vla_abs_v(x);
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            return vla_select_impl(condition.mask(), r, vla_reinterpret<vla_value_type_t<Vec>>(condition.alternative()));
        else
            return vla_selectz_impl(condition.mask(), r);
    }
    return r;
}

template <class Options, vla_tag_type Tag>
raze_nodiscard raze_always_inline auto vla_broadcast_tag(const auto& opts, typename Tag::value_type val) noexcept {
    using Norm = vla_norm_t<typename Tag::value_type>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    const auto r = vla_broadcast<Norm>(static_cast<Norm>(val));
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            return vla_select_impl(condition.mask(), r, vla_reinterpret<Norm>(condition.alternative()));
        else
            return vla_selectz_impl(condition.mask(), r);
    }
    return r;
}

template <class Options, vla_tag_type Tag>
raze_nodiscard raze_always_inline auto vla_zero_tag(const auto& opts) noexcept {
    using Norm = vla_norm_t<typename Tag::value_type>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    const auto r = vla_broadcast<Norm>(Norm(0));
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            return vla_select_impl(condition.mask(), r, vla_reinterpret<Norm>(condition.alternative()));
        else
            return vla_selectz_impl(condition.mask(), r);
    }
    return r;
}

template <class Options, vla_tag_type Tag>
raze_nodiscard raze_always_inline auto vla_all_bits_tag(const auto& opts) noexcept {
    using Norm = vla_norm_t<typename Tag::value_type>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    const auto r = vla_reinterpret<Norm>(vla_broadcast<u8>(u8(0xFF)));
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            return vla_select_impl(condition.mask(), r, vla_reinterpret<Norm>(condition.alternative()));
        else
            return vla_selectz_impl(condition.mask(), r);
    }
    return r;
}

template <vla_mask_or_pred_type A, vla_mask_or_pred_type B>
raze_nodiscard raze_always_inline auto vla_mask_and_mp(const A& a, const B& b) noexcept {
    return vla_mask_and_impl(vla_to_raw_mask(a), vla_to_raw_mask(b));
}

template <vla_mask_or_pred_type A, vla_mask_or_pred_type B>
raze_nodiscard raze_always_inline auto vla_mask_or_mp(const A& a, const B& b) noexcept {
    return vla_mask_or_impl(vla_to_raw_mask(a), vla_to_raw_mask(b));
}

template <vla_mask_or_pred_type A, vla_mask_or_pred_type B>
raze_nodiscard raze_always_inline auto vla_mask_xor_mp(const A& a, const B& b) noexcept {
    return vla_mask_xor_impl(vla_to_raw_mask(a), vla_to_raw_mask(b));
}

template <vla_mask_or_pred_type A, vla_mask_or_pred_type B>
raze_nodiscard raze_always_inline auto vla_mask_andnot_mp(const A& a, const B& b) noexcept {
    return vla_mask_andnot_impl(vla_to_raw_mask(a), vla_to_raw_mask(b));
}

template <vla_mask_or_pred_type A>
raze_nodiscard raze_always_inline auto vla_mask_not_mp(const A& a) noexcept {
    return vla_mask_not_impl(vla_to_raw_mask(a));
}

template <vla_mask_type M>
raze_nodiscard raze_always_inline bool vla_all_of_impl(M x) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = svptrue_b8();
    return !svptest_any(pg, svnot_b_z(pg, x));
#elif __RAZE_RVV_VLA_ACTIVE
    using Elem = vla_value_type_t<M>;
    const size_t vl = vla_ptrue<Elem>();
    if constexpr (sizeof(Elem) == 1)      return __riscv_vfirst_m_b8(__riscv_vmnot_m_b8(x, vl), vl) < 0;
    else if constexpr (sizeof(Elem) == 2) return __riscv_vfirst_m_b16(__riscv_vmnot_m_b16(x, vl), vl) < 0;
    else if constexpr (sizeof(Elem) == 4) return __riscv_vfirst_m_b32(__riscv_vmnot_m_b32(x, vl), vl) < 0;
    else                                  return __riscv_vfirst_m_b64(__riscv_vmnot_m_b64(x, vl), vl) < 0;
#else
    (void)x; return false;
#endif
}

template <vla_mask_type M, vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline bool vla_all_of_impl(M x, const MP& mp) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_extract_cond<u8>(mp);
    return !svptest_any(pg, svnot_b_z(pg, x));
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<MP>) {
        using Elem = vla_value_type_t<M>;
        if constexpr (sizeof(Elem) == 1)      return __riscv_vfirst_m_b8(__riscv_vmnot_m_b8(x, mp.vl), mp.vl) < 0;
        else if constexpr (sizeof(Elem) == 2) return __riscv_vfirst_m_b16(__riscv_vmnot_m_b16(x, mp.vl), mp.vl) < 0;
        else if constexpr (sizeof(Elem) == 4) return __riscv_vfirst_m_b32(__riscv_vmnot_m_b32(x, mp.vl), mp.vl) < 0;
        else                                  return __riscv_vfirst_m_b64(__riscv_vmnot_m_b64(x, mp.vl), mp.vl) < 0;
    }
    else {
        return vla_all_of_impl(vla_mask_or_impl(x, vla_mask_not_impl(mp)));
    }
#else
    (void)x; (void)mp; return false;
#endif
}

template <vla_mask_type M>
raze_nodiscard raze_always_inline bool vla_none_of_impl(M x) noexcept {
    return !vla_any_of_impl(x);
}

template <vla_mask_type M, vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline bool vla_none_of_impl(M x, const MP& mp) noexcept {
    return !vla_any_of_impl(x, mp);
}

template <class Elem, bool Unsafe, vla_mask_type M>
raze_nodiscard raze_always_inline i32 vla_find_first_not_set_impl(M x) noexcept {
    return vla_find_first_set_impl<Elem, Unsafe>(vla_mask_not_impl(x));
}

template <class Elem, bool Unsafe, vla_mask_type M, vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline i32 vla_find_first_not_set_impl(M x, const MP& mp) noexcept {
    return vla_find_first_set_impl<Elem, Unsafe>(vla_mask_not_impl(x), mp);
}

template <class Elem, vla_mask_type M>
raze_nodiscard raze_always_inline i32 vla_find_last_set_in_pg_sv(M px, M pg) noexcept {
#if __RAZE_SVE_VLA_ACTIVE
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
    const svbool_t ptrue = vla_ptrue<Norm>();
    if (!svptest_any(pg, px)) {
        if constexpr (sizeof(Norm) == 1)      return static_cast<i32>(svcntp_b8(pg, pg));
        else if constexpr (sizeof(Norm) == 2) return static_cast<i32>(svcntp_b16(pg, pg));
        else if constexpr (sizeof(Norm) == 4) return static_cast<i32>(svcntp_b32(pg, pg));
        else                                  return static_cast<i32>(svcntp_b64(pg, pg));
    }
    const svbool_t clean = svand_b_z(pg, px, pg);
    svbool_t rev_p{};
    u64 active_cnt = 0;
    u64 dist_full = 0;
    if constexpr (sizeof(Norm) == 1) {
        rev_p = svrev_b8(clean);
        active_cnt = svcntp_b8(pg, pg);
        dist_full = svcntp_b8(ptrue, svbrkb_b_z(ptrue, rev_p));
    }
    else if constexpr (sizeof(Norm) == 2) {
        rev_p = svrev_b16(clean);
        active_cnt = svcntp_b16(pg, pg);
        dist_full = svcntp_b16(ptrue, svbrkb_b_z(ptrue, rev_p));
    }
    else if constexpr (sizeof(Norm) == 4) {
        rev_p = svrev_b32(clean);
        active_cnt = svcntp_b32(pg, pg);
        dist_full = svcntp_b32(ptrue, svbrkb_b_z(ptrue, rev_p));
    }
    else {
        rev_p = svrev_b64(clean);
        active_cnt = svcntp_b64(pg, pg);
        dist_full = svcntp_b64(ptrue, svbrkb_b_z(ptrue, rev_p));
    }
    const u64 full_cnt = static_cast<u64>(svcntb() / sizeof(Norm));
    return static_cast<i32>(dist_full - (full_cnt - active_cnt));
#else
    (void)px; (void)pg; return 0;
#endif
}

template <class Elem, bool Unsafe, vla_mask_type M>
raze_nodiscard raze_always_inline i32 vla_find_last_set_impl(M x) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    return vla_find_last_set_in_pg_sv<Norm>(x, vla_ptrue<Norm>());
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    long first = -1;
    if constexpr (sizeof(Norm) == 1)      first = __riscv_vfirst_m_b8(x, vl);
    else if constexpr (sizeof(Norm) == 2) first = __riscv_vfirst_m_b16(x, vl);
    else if constexpr (sizeof(Norm) == 4) first = __riscv_vfirst_m_b32(x, vl);
    else                                  first = __riscv_vfirst_m_b64(x, vl);
    if constexpr (!Unsafe) {
        if (first < 0) return static_cast<i32>(vl);
    }
    if constexpr (sizeof(Norm) == 1) {
        const vuint8m1_t ids = __riscv_vmerge_vvm_u8m1(__riscv_vmv_v_x_u8m1(0, vl), __riscv_vid_v_u8m1(vl), x, vl);
        const u8 max_id = __riscv_vmv_x_s_u8m1_u8(__riscv_vredmaxu_vs_u8m1_u8m1(ids, __riscv_vmv_s_x_u8m1(0, 1), vl));
        return static_cast<i32>((vl - 1u) - max_id);
    }
    else if constexpr (sizeof(Norm) == 2) {
        const vuint16m1_t ids = __riscv_vmerge_vvm_u16m1(__riscv_vmv_v_x_u16m1(0, vl), __riscv_vid_v_u16m1(vl), x, vl);
        const u16 max_id = __riscv_vmv_x_s_u16m1_u16(__riscv_vredmaxu_vs_u16m1_u16m1(ids, __riscv_vmv_s_x_u16m1(0, 1), vl));
        return static_cast<i32>((vl - 1u) - max_id);
    }
    else if constexpr (sizeof(Norm) == 4) {
        const vuint32m1_t ids = __riscv_vmerge_vvm_u32m1(__riscv_vmv_v_x_u32m1(0, vl), __riscv_vid_v_u32m1(vl), x, vl);
        const u32 max_id = __riscv_vmv_x_s_u32m1_u32(__riscv_vredmaxu_vs_u32m1_u32m1(ids, __riscv_vmv_s_x_u32m1(0, 1), vl));
        return static_cast<i32>((vl - 1u) - max_id);
    }
    else {
        const vuint64m1_t ids = __riscv_vmerge_vvm_u64m1(__riscv_vmv_v_x_u64m1(0, vl), __riscv_vid_v_u64m1(vl), x, vl);
        const u64 max_id = __riscv_vmv_x_s_u64m1_u64(__riscv_vredmaxu_vs_u64m1_u64m1(ids, __riscv_vmv_s_x_u64m1(0, 1), vl));
        return static_cast<i32>((vl - 1u) - max_id);
    }
#else
    (void)x; return 0;
#endif
}

template <class Elem, bool Unsafe, vla_mask_type M, vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline i32 vla_find_last_set_impl(M x, const MP& mp) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    return vla_find_last_set_in_pg_sv<Norm>(x, vla_extract_cond<Norm>(mp));
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<MP>) {
        using MElem = vla_value_type_t<M>;
        const size_t vl = static_cast<size_t>(mp.vl);
        if (vl == 0) return 0;
        long first = -1;
        if constexpr (sizeof(MElem) == 1)      first = __riscv_vfirst_m_b8(x, vl);
        else if constexpr (sizeof(MElem) == 2) first = __riscv_vfirst_m_b16(x, vl);
        else if constexpr (sizeof(MElem) == 4) first = __riscv_vfirst_m_b32(x, vl);
        else                                   first = __riscv_vfirst_m_b64(x, vl);
        if constexpr (!Unsafe) {
            if (first < 0) return static_cast<i32>(vl);
        }
        if constexpr (sizeof(MElem) == 1) {
            const vuint8m1_t ids = __riscv_vmerge_vvm_u8m1(__riscv_vmv_v_x_u8m1(0, vl), __riscv_vid_v_u8m1(vl), x, vl);
            const u8 max_id = __riscv_vmv_x_s_u8m1_u8(__riscv_vredmaxu_vs_u8m1_u8m1(ids, __riscv_vmv_s_x_u8m1(0, 1), vl));
            return static_cast<i32>((vl - 1u) - max_id);
        }
        else if constexpr (sizeof(MElem) == 2) {
            const vuint16m1_t ids = __riscv_vmerge_vvm_u16m1(__riscv_vmv_v_x_u16m1(0, vl), __riscv_vid_v_u16m1(vl), x, vl);
            const u16 max_id = __riscv_vmv_x_s_u16m1_u16(__riscv_vredmaxu_vs_u16m1_u16m1(ids, __riscv_vmv_s_x_u16m1(0, 1), vl));
            return static_cast<i32>((vl - 1u) - max_id);
        }
        else if constexpr (sizeof(MElem) == 4) {
            const vuint32m1_t ids = __riscv_vmerge_vvm_u32m1(__riscv_vmv_v_x_u32m1(0, vl), __riscv_vid_v_u32m1(vl), x, vl);
            const u32 max_id = __riscv_vmv_x_s_u32m1_u32(__riscv_vredmaxu_vs_u32m1_u32m1(ids, __riscv_vmv_s_x_u32m1(0, 1), vl));
            return static_cast<i32>((vl - 1u) - max_id);
        }
        else {
            const vuint64m1_t ids = __riscv_vmerge_vvm_u64m1(__riscv_vmv_v_x_u64m1(0, vl), __riscv_vid_v_u64m1(vl), x, vl);
            const u64 max_id = __riscv_vmv_x_s_u64m1_u64(__riscv_vredmaxu_vs_u64m1_u64m1(ids, __riscv_vmv_s_x_u64m1(0, 1), vl));
            return static_cast<i32>((vl - 1u) - max_id);
        }
    }
    else {
        return vla_find_last_set_impl<Norm, Unsafe>(vla_mask_and_impl(x, mp));
    }
#else
    (void)x; (void)mp; return 0;
#endif
}

template <class Elem, bool Unsafe, vla_mask_type M>
raze_nodiscard raze_always_inline i32 vla_find_last_not_set_impl(M x) noexcept {
    return vla_find_last_set_impl<Elem, Unsafe>(vla_mask_not_impl(x));
}

template <class Elem, bool Unsafe, vla_mask_type M, vla_mask_or_pred_type MP>
raze_nodiscard raze_always_inline i32 vla_find_last_not_set_impl(M x, const MP& mp) noexcept {
    return vla_find_last_set_impl<Elem, Unsafe>(vla_mask_not_impl(x), mp);
}

template <class Elem, bool Unsafe, vla_mask_type M>
raze_nodiscard raze_always_inline i32 vla_find_next_set_impl(M x, i32 from) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
    const sizetype vl = vla_ptrue_cnt<Norm>();
    const i32 shift = from < 0 ? 0 : (from + 1);
    if (static_cast<sizetype>(shift) >= vl)
        return static_cast<i32>(vl);
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    svbool_t low_mask{};
    if constexpr (sizeof(Norm) == 1)      low_mask = svwhilelt_b8_u64(0ull, static_cast<u64>(shift));
    else if constexpr (sizeof(Norm) == 2) low_mask = svwhilelt_b16_u64(0ull, static_cast<u64>(shift));
    else if constexpr (sizeof(Norm) == 4) low_mask = svwhilelt_b32_u64(0ull, static_cast<u64>(shift));
    else                                  low_mask = svwhilelt_b64_u64(0ull, static_cast<u64>(shift));
    return vla_find_first_set_impl<Norm, Unsafe>(svbic_b_z(pg, x, low_mask));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t rvl = static_cast<size_t>(vl);
    M after{};
    if constexpr (sizeof(Norm) == 1)      after = __riscv_vmand_mm_b8(x, __riscv_vmsgeu_vx_u8m1_b8(__riscv_vid_v_u8m1(rvl), static_cast<u8>(shift), rvl), rvl);
    else if constexpr (sizeof(Norm) == 2) after = __riscv_vmand_mm_b16(x, __riscv_vmsgeu_vx_u16m1_b16(__riscv_vid_v_u16m1(rvl), static_cast<u16>(shift), rvl), rvl);
    else if constexpr (sizeof(Norm) == 4) after = __riscv_vmand_mm_b32(x, __riscv_vmsgeu_vx_u32m1_b32(__riscv_vid_v_u32m1(rvl), static_cast<u32>(shift), rvl), rvl);
    else                                  after = __riscv_vmand_mm_b64(x, __riscv_vmsgeu_vx_u64m1_b64(__riscv_vid_v_u64m1(rvl), static_cast<u64>(shift), rvl), rvl);
    return vla_find_first_set_impl<Norm, Unsafe>(after);
#else
    (void)x; return 0;
#endif
}

template <class Elem, bool Unsafe, vla_mask_type M>
raze_nodiscard raze_always_inline M vla_clear_first_impl(M x) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    return svbic_b_z(pg, x, svbrka_b_z(pg, x));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1)      return __riscv_vmandn_mm_b8(x, __riscv_vmsif_m_b8(x, vl), vl);
    else if constexpr (sizeof(Norm) == 2) return __riscv_vmandn_mm_b16(x, __riscv_vmsif_m_b16(x, vl), vl);
    else if constexpr (sizeof(Norm) == 4) return __riscv_vmandn_mm_b32(x, __riscv_vmsif_m_b32(x, vl), vl);
    else                                  return __riscv_vmandn_mm_b64(x, __riscv_vmsif_m_b64(x, vl), vl);
#else
    return x;
#endif
}

template <class Elem, bool Unsafe, vla_mask_type M>
raze_nodiscard raze_always_inline M vla_clear_last_impl(M x) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    auto rev = [](M m) raze_always_inline_lambda -> M {
        if constexpr (sizeof(Norm) == 1)      return svrev_b8(m);
        else if constexpr (sizeof(Norm) == 2) return svrev_b16(m);
        else if constexpr (sizeof(Norm) == 4) return svrev_b32(m);
        else                                  return svrev_b64(m);
    };
    const M rx = rev(x);
    return rev(svbic_b_z(pg, rx, svbrka_b_z(pg, rx)));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    const i32 lead = vla_find_last_set_impl<Norm, Unsafe>(x);
    if constexpr (!Unsafe) {
        if (lead >= static_cast<i32>(vl) || lead < 0)
            return x;
    }
    const u32 pos = (static_cast<u32>(vl) - 1u) - static_cast<u32>(lead);
    if constexpr (sizeof(Norm) == 1)      return __riscv_vmandn_mm_b8(x, __riscv_vmseq_vx_u8m1_b8(__riscv_vid_v_u8m1(vl), static_cast<u8>(pos), vl), vl);
    else if constexpr (sizeof(Norm) == 2) return __riscv_vmandn_mm_b16(x, __riscv_vmseq_vx_u16m1_b16(__riscv_vid_v_u16m1(vl), static_cast<u16>(pos), vl), vl);
    else if constexpr (sizeof(Norm) == 4) return __riscv_vmandn_mm_b32(x, __riscv_vmseq_vx_u32m1_b32(__riscv_vid_v_u32m1(vl), pos, vl), vl);
    else                                  return __riscv_vmandn_mm_b64(x, __riscv_vmseq_vx_u64m1_b64(__riscv_vid_v_u64m1(vl), static_cast<u64>(pos), vl), vl);
#else
    return x;
#endif
}

template <class Elem, vla_mask_type M>
raze_nodiscard raze_always_inline bool vla_is_contiguous_impl(M x, i32 n, i32 k) noexcept {
    using Norm [[maybe_unused]] = vla_norm_t<Elem>;
    if (k <= n) return true;
#if __RAZE_SVE_VLA_ACTIVE
    svbool_t win{};
    if constexpr (sizeof(Norm) == 1)      win = svwhilelt_b8_s32(n, k);
    else if constexpr (sizeof(Norm) == 2) win = svwhilelt_b16_s32(n, k);
    else if constexpr (sizeof(Norm) == 4) win = svwhilelt_b32_s32(n, k);
    else                                  win = svwhilelt_b64_s32(n, k);
    return !svptest_any(win, svnot_b_z(win, x));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1) {
        const vuint8m1_t ids = __riscv_vid_v_u8m1(vl);
        const vbool8_t win = __riscv_vmand_mm_b8(__riscv_vmsgeu_vx_u8m1_b8(ids, static_cast<u8>(n), vl), __riscv_vmsltu_vx_u8m1_b8(ids, static_cast<u8>(k), vl), vl);
        return __riscv_vfirst_m_b8(__riscv_vmandn_mm_b8(win, x, vl), vl) < 0;
    }
    else if constexpr (sizeof(Norm) == 2) {
        const vuint16m1_t ids = __riscv_vid_v_u16m1(vl);
        const vbool16_t win = __riscv_vmand_mm_b16(__riscv_vmsgeu_vx_u16m1_b16(ids, static_cast<u16>(n), vl), __riscv_vmsltu_vx_u16m1_b16(ids, static_cast<u16>(k), vl), vl);
        return __riscv_vfirst_m_b16(__riscv_vmandn_mm_b16(win, x, vl), vl) < 0;
    }
    else if constexpr (sizeof(Norm) == 4) {
        const vuint32m1_t ids = __riscv_vid_v_u32m1(vl);
        const vbool32_t win = __riscv_vmand_mm_b32(__riscv_vmsgeu_vx_u32m1_b32(ids, static_cast<u32>(n), vl), __riscv_vmsltu_vx_u32m1_b32(ids, static_cast<u32>(k), vl), vl);
        return __riscv_vfirst_m_b32(__riscv_vmandn_mm_b32(win, x, vl), vl) < 0;
    }
    else {
        const vuint64m1_t ids = __riscv_vid_v_u64m1(vl);
        const vbool64_t win = __riscv_vmand_mm_b64(__riscv_vmsgeu_vx_u64m1_b64(ids, static_cast<u64>(n), vl), __riscv_vmsltu_vx_u64m1_b64(ids, static_cast<u64>(k), vl), vl);
        return __riscv_vfirst_m_b64(__riscv_vmandn_mm_b64(win, x, vl), vl) < 0;
    }
#else
    (void)x; return false;
#endif
}

template <bool Unsafe, vla_simd_type Vec, vla_mask_type M>
raze_always_inline void* vla_compress_store_impl(void* dst, Vec x, M remove_mask) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (sizeof(Norm) == 4) {
        const svbool_t pg = svptrue_b32();
        const svbool_t keep = svnot_b_z(pg, remove_mask);
        const svuint32_t packed = svcompact_u32(keep, vla_reinterpret<u32>(x));
        const u64 count = svcntp_b32(pg, keep);
        const svbool_t st = Unsafe ? svptrue_b8() : svwhilelt_b8_u64(0ull, count * 4ull);
        svst1_u8(st, static_cast<std::uint8_t*>(dst), svreinterpret_u8_u32(packed));
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * 4u));
    }
    else if constexpr (sizeof(Norm) == 8) {
        const svbool_t pg = svptrue_b64();
        const svbool_t keep = svnot_b_z(pg, remove_mask);
        const svuint64_t packed = svcompact_u64(keep, vla_reinterpret<u64>(x));
        const u64 count = svcntp_b64(pg, keep);
        const svbool_t st = Unsafe ? svptrue_b8() : svwhilelt_b8_u64(0ull, count * 8ull);
        svst1_u8(st, static_cast<std::uint8_t*>(dst), svreinterpret_u8_u64(packed));
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * 8u));
    }
    else if constexpr (sizeof(Norm) == 2) {
        const svbool_t pg16 = svptrue_b16();
        const svbool_t pg32 = svptrue_b32();
        const svbool_t keep16 = svnot_b_z(pg16, remove_mask);
        const svbool_t k_lo = svunpklo_b(keep16), k_hi = svunpkhi_b(keep16);
        const svuint16_t u16x = vla_reinterpret<u16>(x);
        const svuint32_t p_lo = svcompact_u32(k_lo, svunpklo_u32(u16x));
        const svuint32_t p_hi = svcompact_u32(k_hi, svunpkhi_u32(u16x));
        const u64 c_lo = svcntp_b32(pg32, k_lo), c_hi = svcntp_b32(pg32, k_hi);
        const svuint16_t n_lo = svuzp1_u16(svreinterpret_u16_u32(p_lo), svreinterpret_u16_u32(p_lo));
        const svuint16_t n_hi = svuzp1_u16(svreinterpret_u16_u32(p_hi), svreinterpret_u16_u32(p_hi));
        std::uint8_t* p8 = static_cast<std::uint8_t*>(dst);
        svst1_u8(svwhilelt_b8_u64(0ull, c_lo * 2ull), p8, svreinterpret_u8_u16(n_lo));
        svst1_u8(svwhilelt_b8_u64(0ull, c_hi * 2ull), p8 + c_lo * 2ull, svreinterpret_u8_u16(n_hi));
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>((c_lo + c_hi) * 2u));
    }
    else {
        const svbool_t pg8 = svptrue_b8(), pg32 = svptrue_b32();
        const svbool_t keep8 = svnot_b_z(pg8, remove_mask);
        const svbool_t k16_lo = svunpklo_b(keep8), k16_hi = svunpkhi_b(keep8);
        const svuint8_t u8x = vla_reinterpret<u8>(x);
        const svuint16_t x16_lo = svunpklo_u16(u8x), x16_hi = svunpkhi_u16(u8x);
        auto store_quarter = [&](svbool_t k32, svuint32_t vals, std::uint8_t* p) raze_always_inline_lambda -> u64 {
            const svuint32_t packed = svcompact_u32(k32, vals);
            const u64 cnt = svcntp_b32(pg32, k32);
            svst1b_u32(svwhilelt_b32_u64(0ull, cnt), p, packed);
            return cnt;
        };
        std::uint8_t* p8 = static_cast<std::uint8_t*>(dst);
        const u64 c0 = store_quarter(svunpklo_b(k16_lo), svunpklo_u32(x16_lo), p8);
        const u64 c1 = store_quarter(svunpkhi_b(k16_lo), svunpkhi_u32(x16_lo), p8 + c0);
        const u64 c2 = store_quarter(svunpklo_b(k16_hi), svunpklo_u32(x16_hi), p8 + c0 + c1);
        const u64 c3 = store_quarter(svunpkhi_b(k16_hi), svunpkhi_u32(x16_hi), p8 + c0 + c1 + c2);
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(c0 + c1 + c2 + c3));
    }
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1) {
        const vbool8_t keep = __riscv_vmnot_m_b8(remove_mask, vl);
        const size_t count = __riscv_vcpop_m_b8(keep, vl);
        const vuint8m1_t packed = __riscv_vcompress_vm_u8m1(vla_reinterpret<u8>(x), keep, vl);
        __riscv_vse8_v_u8m1(static_cast<std::uint8_t*>(dst), packed, Unsafe ? vl : count);
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count));
    }
    else if constexpr (sizeof(Norm) == 2) {
        const vbool16_t keep = __riscv_vmnot_m_b16(remove_mask, vl);
        const size_t count = __riscv_vcpop_m_b16(keep, vl);
        const vuint16m1_t packed = __riscv_vcompress_vm_u16m1(vla_reinterpret<u16>(x), keep, vl);
        __riscv_vse16_v_u16m1(static_cast<std::uint16_t*>(dst), packed, Unsafe ? vl : count);
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * 2u));
    }
    else if constexpr (sizeof(Norm) == 4) {
        const vbool32_t keep = __riscv_vmnot_m_b32(remove_mask, vl);
        const size_t count = __riscv_vcpop_m_b32(keep, vl);
        const vuint32m1_t packed = __riscv_vcompress_vm_u32m1(vla_reinterpret<u32>(x), keep, vl);
        __riscv_vse32_v_u32m1(static_cast<std::uint32_t*>(dst), packed, Unsafe ? vl : count);
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * 4u));
    }
    else {
        const vbool64_t keep = __riscv_vmnot_m_b64(remove_mask, vl);
        const size_t count = __riscv_vcpop_m_b64(keep, vl);
        const vuint64m1_t packed = __riscv_vcompress_vm_u64m1(vla_reinterpret<u64>(x), keep, vl);
        __riscv_vse64_v_u64m1(static_cast<std::uint64_t*>(dst), packed, Unsafe ? vl : count);
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * 8u));
    }
#else
    (void)x; (void)remove_mask; return dst;
#endif
}

template <class Options, vla_simd_type Vec>
raze_nodiscard raze_always_inline reduce_type<vla_value_type_t<Vec>> vla_hsum_impl(const auto& opts, Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    using R = reduce_type<Norm>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            x = vla_select_impl(condition.mask(), x, vla_reinterpret<Norm>(condition.alternative()));
        else
            x = vla_selectz_impl(condition.mask(), x);
    }
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, i8>)       return static_cast<R>(svaddv_s8(pg, x));
    else if constexpr (std::is_same_v<Norm, u8>)  return static_cast<R>(svaddv_u8(pg, x));
    else if constexpr (std::is_same_v<Norm, i16>) return static_cast<R>(svaddv_s16(pg, x));
    else if constexpr (std::is_same_v<Norm, u16>) return static_cast<R>(svaddv_u16(pg, x));
    else if constexpr (std::is_same_v<Norm, i32>) return static_cast<R>(svaddv_s32(pg, x));
    else if constexpr (std::is_same_v<Norm, u32>) return static_cast<R>(svaddv_u32(pg, x));
    else if constexpr (std::is_same_v<Norm, i64>) return static_cast<R>(svaddv_s64(pg, x));
    else if constexpr (std::is_same_v<Norm, u64>) return static_cast<R>(svaddv_u64(pg, x));
    else if constexpr (std::is_same_v<Norm, f32>) return static_cast<R>(svaddv_f32(pg, x));
    else                                          return static_cast<R>(svaddv_f64(pg, x));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, f32>) {
        const vfloat64m1_t zero = __riscv_vfmv_s_f_f64m1(0.0, 1);
        return static_cast<R>(__riscv_vfmv_f_s_f64m1_f64(__riscv_vfwredosum_vs_f32m1_f64m1(x, zero, vl)));
    }
    else if constexpr (std::is_same_v<Norm, f64>) {
        const vfloat64m1_t zero = __riscv_vfmv_s_f_f64m1(0.0, 1);
        return static_cast<R>(__riscv_vfmv_f_s_f64m1_f64(__riscv_vfredosum_vs_f64m1_f64m1(x, zero, vl)));
    }
    else if constexpr (std::is_same_v<Norm, i8>)  return static_cast<R>(__riscv_vmv_x_s_i32m1_i32(__riscv_vwredsum_vs_i16m2_i32m1(__riscv_vsext_vf2_i16m2(x, vl), __riscv_vmv_s_x_i32m1(0, 1), vl)));
    else if constexpr (std::is_same_v<Norm, u8>)  return static_cast<R>(__riscv_vmv_x_s_u32m1_u32(__riscv_vwredsumu_vs_u16m2_u32m1(__riscv_vzext_vf2_u16m2(x, vl), __riscv_vmv_s_x_u32m1(0u, 1), vl)));
    else if constexpr (std::is_same_v<Norm, i16>) return static_cast<R>(__riscv_vmv_x_s_i32m1_i32(__riscv_vwredsum_vs_i16m1_i32m1(x, __riscv_vmv_s_x_i32m1(0, 1), vl)));
    else if constexpr (std::is_same_v<Norm, u16>) return static_cast<R>(__riscv_vmv_x_s_u32m1_u32(__riscv_vwredsumu_vs_u16m1_u32m1(x, __riscv_vmv_s_x_u32m1(0u, 1), vl)));
    else if constexpr (std::is_same_v<Norm, i32>) return static_cast<R>(__riscv_vmv_x_s_i64m1_i64(__riscv_vwredsum_vs_i32m1_i64m1(x, __riscv_vmv_s_x_i64m1(0, 1), vl)));
    else if constexpr (std::is_same_v<Norm, u32>) return static_cast<R>(__riscv_vmv_x_s_u64m1_u64(__riscv_vwredsumu_vs_u32m1_u64m1(x, __riscv_vmv_s_x_u64m1(0ull, 1), vl)));
    else if constexpr (std::is_same_v<Norm, i64>) return static_cast<R>(__riscv_vmv_x_s_i64m1_i64(__riscv_vredsum_vs_i64m1_i64m1(x, __riscv_vmv_s_x_i64m1(0, 1), vl)));
    else                                          return static_cast<R>(__riscv_vmv_x_s_u64m1_u64(__riscv_vredsum_vs_u64m1_u64m1(x, __riscv_vmv_s_x_u64m1(0ull, 1), vl)));
#else
    (void)x; return R{};
#endif
}

template <class Options, vla_simd_type Vec>
raze_nodiscard raze_always_inline vla_value_type_t<Vec> vla_hmin_impl(const auto& opts, Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            x = vla_select_impl(condition.mask(), x, vla_reinterpret<Norm>(condition.alternative()));
        else
            x = vla_selectz_impl(condition.mask(), x);
    }
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, i8>)       return svminv_s8(pg, x);
    else if constexpr (std::is_same_v<Norm, u8>)  return svminv_u8(pg, x);
    else if constexpr (std::is_same_v<Norm, i16>) return svminv_s16(pg, x);
    else if constexpr (std::is_same_v<Norm, u16>) return svminv_u16(pg, x);
    else if constexpr (std::is_same_v<Norm, i32>) return svminv_s32(pg, x);
    else if constexpr (std::is_same_v<Norm, u32>) return svminv_u32(pg, x);
    else if constexpr (std::is_same_v<Norm, i64>) return static_cast<Norm>(svminv_s64(pg, x));
    else if constexpr (std::is_same_v<Norm, u64>) return static_cast<Norm>(svminv_u64(pg, x));
    else if constexpr (std::is_same_v<Norm, f32>) return svminnmv_f32(pg, x);
    else                                          return svminnmv_f64(pg, x);
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, i8>)       return static_cast<Norm>(__riscv_vmv_x_s_i8m1_i8(__riscv_vredmin_vs_i8m1_i8m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, u8>)  return static_cast<Norm>(__riscv_vmv_x_s_u8m1_u8(__riscv_vredminu_vs_u8m1_u8m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, i16>) return static_cast<Norm>(__riscv_vmv_x_s_i16m1_i16(__riscv_vredmin_vs_i16m1_i16m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, u16>) return static_cast<Norm>(__riscv_vmv_x_s_u16m1_u16(__riscv_vredminu_vs_u16m1_u16m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, i32>) return static_cast<Norm>(__riscv_vmv_x_s_i32m1_i32(__riscv_vredmin_vs_i32m1_i32m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, u32>) return static_cast<Norm>(__riscv_vmv_x_s_u32m1_u32(__riscv_vredminu_vs_u32m1_u32m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, i64>) return static_cast<Norm>(__riscv_vmv_x_s_i64m1_i64(__riscv_vredmin_vs_i64m1_i64m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, u64>) return static_cast<Norm>(__riscv_vmv_x_s_u64m1_u64(__riscv_vredminu_vs_u64m1_u64m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmv_f_s_f32m1_f32(__riscv_vfredmin_vs_f32m1_f32m1(x, x, vl));
    else                                          return __riscv_vfmv_f_s_f64m1_f64(__riscv_vfredmin_vs_f64m1_f64m1(x, x, vl));
#else
    (void)x; return Norm{};
#endif
}

template <class Options, vla_simd_type Vec>
raze_nodiscard raze_always_inline vla_value_type_t<Vec> vla_hmax_impl(const auto& opts, Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            x = vla_select_impl(condition.mask(), x, vla_reinterpret<Norm>(condition.alternative()));
        else
            x = vla_selectz_impl(condition.mask(), x);
    }
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, i8>)       return svmaxv_s8(pg, x);
    else if constexpr (std::is_same_v<Norm, u8>)  return svmaxv_u8(pg, x);
    else if constexpr (std::is_same_v<Norm, i16>) return svmaxv_s16(pg, x);
    else if constexpr (std::is_same_v<Norm, u16>) return svmaxv_u16(pg, x);
    else if constexpr (std::is_same_v<Norm, i32>) return svmaxv_s32(pg, x);
    else if constexpr (std::is_same_v<Norm, u32>) return svmaxv_u32(pg, x);
    else if constexpr (std::is_same_v<Norm, i64>) return static_cast<Norm>(svmaxv_s64(pg, x));
    else if constexpr (std::is_same_v<Norm, u64>) return static_cast<Norm>(svmaxv_u64(pg, x));
    else if constexpr (std::is_same_v<Norm, f32>) return svmaxnmv_f32(pg, x);
    else                                          return svmaxnmv_f64(pg, x);
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, i8>)       return static_cast<Norm>(__riscv_vmv_x_s_i8m1_i8(__riscv_vredmax_vs_i8m1_i8m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, u8>)  return static_cast<Norm>(__riscv_vmv_x_s_u8m1_u8(__riscv_vredmaxu_vs_u8m1_u8m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, i16>) return static_cast<Norm>(__riscv_vmv_x_s_i16m1_i16(__riscv_vredmax_vs_i16m1_i16m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, u16>) return static_cast<Norm>(__riscv_vmv_x_s_u16m1_u16(__riscv_vredmaxu_vs_u16m1_u16m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, i32>) return static_cast<Norm>(__riscv_vmv_x_s_i32m1_i32(__riscv_vredmax_vs_i32m1_i32m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, u32>) return static_cast<Norm>(__riscv_vmv_x_s_u32m1_u32(__riscv_vredmaxu_vs_u32m1_u32m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, i64>) return static_cast<Norm>(__riscv_vmv_x_s_i64m1_i64(__riscv_vredmax_vs_i64m1_i64m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, u64>) return static_cast<Norm>(__riscv_vmv_x_s_u64m1_u64(__riscv_vredmaxu_vs_u64m1_u64m1(x, x, vl)));
    else if constexpr (std::is_same_v<Norm, f32>) return __riscv_vfmv_f_s_f32m1_f32(__riscv_vfredmax_vs_f32m1_f32m1(x, x, vl));
    else                                          return __riscv_vfmv_f_s_f64m1_f64(__riscv_vfredmax_vs_f64m1_f64m1(x, x, vl));
#else
    (void)x; return Norm{};
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_reverse_impl(Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (std::is_same_v<Norm, i8>)       return svrev_s8(x);
    else if constexpr (std::is_same_v<Norm, u8>)  return svrev_u8(x);
    else if constexpr (std::is_same_v<Norm, i16>) return svrev_s16(x);
    else if constexpr (std::is_same_v<Norm, u16>) return svrev_u16(x);
    else if constexpr (std::is_same_v<Norm, i32>) return svrev_s32(x);
    else if constexpr (std::is_same_v<Norm, u32>) return svrev_u32(x);
    else if constexpr (std::is_same_v<Norm, i64>) return svrev_s64(x);
    else if constexpr (std::is_same_v<Norm, u64>) return svrev_u64(x);
    else if constexpr (std::is_same_v<Norm, f32>) return svrev_f32(x);
    else                                          return svrev_f64(x);
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(__riscv_vrgather_vv_u8m1(vla_reinterpret<u8>(x), __riscv_vrsub_vx_u8m1(__riscv_vid_v_u8m1(vl), static_cast<u8>(vl - 1), vl), vl));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(__riscv_vrgather_vv_u16m1(vla_reinterpret<u16>(x), __riscv_vrsub_vx_u16m1(__riscv_vid_v_u16m1(vl), static_cast<u16>(vl - 1), vl), vl));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(__riscv_vrgather_vv_u32m1(vla_reinterpret<u32>(x), __riscv_vrsub_vx_u32m1(__riscv_vid_v_u32m1(vl), static_cast<u32>(vl - 1), vl), vl));
    else                                  return vla_reinterpret<Norm>(__riscv_vrgather_vv_u64m1(vla_reinterpret<u64>(x), __riscv_vrsub_vx_u64m1(__riscv_vid_v_u64m1(vl), static_cast<u64>(vl - 1), vl), vl));
#else
    return x;
#endif
}

template <sizetype Index, vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_splat_impl(Vec x) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const sizetype vl = vla_ptrue_cnt<Norm>();
    if (Index >= vl)
        return vla_broadcast<Norm>(Norm(0));
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(svtbl_u8(vla_reinterpret<u8>(x), svdup_n_u8(static_cast<u8>(Index))));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(svtbl_u16(vla_reinterpret<u16>(x), svdup_n_u16(static_cast<u16>(Index))));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(svtbl_u32(vla_reinterpret<u32>(x), svdup_n_u32(static_cast<u32>(Index))));
    else                                  return vla_reinterpret<Norm>(svtbl_u64(vla_reinterpret<u64>(x), svdup_n_u64(static_cast<u64>(Index))));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t rvl = static_cast<size_t>(vl);
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(__riscv_vrgather_vx_u8m1(vla_reinterpret<u8>(x), static_cast<size_t>(Index), rvl));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(__riscv_vrgather_vx_u16m1(vla_reinterpret<u16>(x), static_cast<size_t>(Index), rvl));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(__riscv_vrgather_vx_u32m1(vla_reinterpret<u32>(x), static_cast<size_t>(Index), rvl));
    else                                  return vla_reinterpret<Norm>(__riscv_vrgather_vx_u64m1(vla_reinterpret<u64>(x), static_cast<size_t>(Index), rvl));
#else
    (void)x; return x;
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_slide_left_impl(Vec x, i32 shift) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const sizetype vl = vla_ptrue_cnt<Norm>();
    if (shift <= 0) return x;
    if (static_cast<sizetype>(shift) >= vl) return vla_broadcast<Norm>(Norm(0));
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
    const sizetype sh = static_cast<sizetype>(shift);
#endif
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg_keep = [=]() raze_always_inline_lambda {
        if constexpr (sizeof(Norm) == 1)      return svwhilelt_b8_u64(0ull, static_cast<u64>(vl - sh));
        else if constexpr (sizeof(Norm) == 2) return svwhilelt_b16_u64(0ull, static_cast<u64>(vl - sh));
        else if constexpr (sizeof(Norm) == 4) return svwhilelt_b32_u64(0ull, static_cast<u64>(vl - sh));
        else                                  return svwhilelt_b64_u64(0ull, static_cast<u64>(vl - sh));
    }();
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(svsel_u8(pg_keep, svtbl_u8(vla_reinterpret<u8>(x), svadd_n_u8_x(pg_keep, svindex_u8(0, 1), static_cast<u8>(sh))), svdup_n_u8(0)));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(svsel_u16(pg_keep, svtbl_u16(vla_reinterpret<u16>(x), svadd_n_u16_x(pg_keep, svindex_u16(0, 1), static_cast<u16>(sh))), svdup_n_u16(0)));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(svsel_u32(pg_keep, svtbl_u32(vla_reinterpret<u32>(x), svadd_n_u32_x(pg_keep, svindex_u32(0, 1), static_cast<u32>(sh))), svdup_n_u32(0)));
    else                                  return vla_reinterpret<Norm>(svsel_u64(pg_keep, svtbl_u64(vla_reinterpret<u64>(x), svadd_n_u64_x(pg_keep, svindex_u64(0, 1), static_cast<u64>(sh))), svdup_n_u64(0)));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t rvl = static_cast<size_t>(vl);
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(__riscv_vslidedown_vx_u8m1(vla_reinterpret<u8>(x), sh, rvl));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(__riscv_vslidedown_vx_u16m1(vla_reinterpret<u16>(x), sh, rvl));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(__riscv_vslidedown_vx_u32m1(vla_reinterpret<u32>(x), sh, rvl));
    else                                  return vla_reinterpret<Norm>(__riscv_vslidedown_vx_u64m1(vla_reinterpret<u64>(x), sh, rvl));
#else
    return x;
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_slide_right_impl(Vec x, i32 shift) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const sizetype vl = vla_ptrue_cnt<Norm>();
    if (shift <= 0) return x;
    if (static_cast<sizetype>(shift) >= vl) return vla_broadcast<Norm>(Norm(0));
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
    const sizetype sh = static_cast<sizetype>(shift);
#endif
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg_lo = [=]() raze_always_inline_lambda {
        if constexpr (sizeof(Norm) == 1)      return svwhilelt_b8_u64(0ull, static_cast<u64>(sh));
        else if constexpr (sizeof(Norm) == 2) return svwhilelt_b16_u64(0ull, static_cast<u64>(sh));
        else if constexpr (sizeof(Norm) == 4) return svwhilelt_b32_u64(0ull, static_cast<u64>(sh));
        else                                  return svwhilelt_b64_u64(0ull, static_cast<u64>(sh));
    }();
    const svbool_t pg_hi = svnot_b_z(vla_ptrue<Norm>(), pg_lo);
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(svsel_u8(pg_hi, svtbl_u8(vla_reinterpret<u8>(x), svsub_n_u8_x(pg_hi, svindex_u8(0, 1), static_cast<u8>(sh))), svdup_n_u8(0)));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(svsel_u16(pg_hi, svtbl_u16(vla_reinterpret<u16>(x), svsub_n_u16_x(pg_hi, svindex_u16(0, 1), static_cast<u16>(sh))), svdup_n_u16(0)));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(svsel_u32(pg_hi, svtbl_u32(vla_reinterpret<u32>(x), svsub_n_u32_x(pg_hi, svindex_u32(0, 1), static_cast<u32>(sh))), svdup_n_u32(0)));
    else                                  return vla_reinterpret<Norm>(svsel_u64(pg_hi, svtbl_u64(vla_reinterpret<u64>(x), svsub_n_u64_x(pg_hi, svindex_u64(0, 1), static_cast<u64>(sh))), svdup_n_u64(0)));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t rvl = static_cast<size_t>(vl);
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(__riscv_vslideup_vx_u8m1(__riscv_vmv_v_x_u8m1(0, rvl), vla_reinterpret<u8>(x), sh, rvl));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(__riscv_vslideup_vx_u16m1(__riscv_vmv_v_x_u16m1(0, rvl), vla_reinterpret<u16>(x), sh, rvl));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(__riscv_vslideup_vx_u32m1(__riscv_vmv_v_x_u32m1(0, rvl), vla_reinterpret<u32>(x), sh, rvl));
    else                                  return vla_reinterpret<Norm>(__riscv_vslideup_vx_u64m1(__riscv_vmv_v_x_u64m1(0, rvl), vla_reinterpret<u64>(x), sh, rvl));
#else
    return x;
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_slide_right_merge_impl(Vec x, Vec y, i32 shift) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const sizetype vl = vla_ptrue_cnt<Norm>();
    if (shift <= 0) return x;
    if (static_cast<sizetype>(shift) >= vl) return y;
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
    const sizetype sh = static_cast<sizetype>(shift);
    const sizetype tail = vl - sh;
#endif
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg_lo = [=]() raze_always_inline_lambda {
        if constexpr (sizeof(Norm) == 1)      return svwhilelt_b8_u64(0ull, static_cast<u64>(sh));
        else if constexpr (sizeof(Norm) == 2) return svwhilelt_b16_u64(0ull, static_cast<u64>(sh));
        else if constexpr (sizeof(Norm) == 4) return svwhilelt_b32_u64(0ull, static_cast<u64>(sh));
        else                                  return svwhilelt_b64_u64(0ull, static_cast<u64>(sh));
    }();
    const svbool_t pg_hi = svnot_b_z(vla_ptrue<Norm>(), pg_lo);
    if constexpr (sizeof(Norm) == 1) {
        const svuint8_t ids = svindex_u8(0, 1);
        return vla_reinterpret<Norm>(svsel_u8(pg_lo,
            svtbl_u8(vla_reinterpret<u8>(y), svadd_n_u8_x(pg_lo, ids, static_cast<u8>(tail))),
            svtbl_u8(vla_reinterpret<u8>(x), svsub_n_u8_x(pg_hi, ids, static_cast<u8>(sh)))));
    }
    else if constexpr (sizeof(Norm) == 2) {
        const svuint16_t ids = svindex_u16(0, 1);
        return vla_reinterpret<Norm>(svsel_u16(pg_lo,
            svtbl_u16(vla_reinterpret<u16>(y), svadd_n_u16_x(pg_lo, ids, static_cast<u16>(tail))),
            svtbl_u16(vla_reinterpret<u16>(x), svsub_n_u16_x(pg_hi, ids, static_cast<u16>(sh)))));
    }
    else if constexpr (sizeof(Norm) == 4) {
        const svuint32_t ids = svindex_u32(0, 1);
        return vla_reinterpret<Norm>(svsel_u32(pg_lo,
            svtbl_u32(vla_reinterpret<u32>(y), svadd_n_u32_x(pg_lo, ids, static_cast<u32>(tail))),
            svtbl_u32(vla_reinterpret<u32>(x), svsub_n_u32_x(pg_hi, ids, static_cast<u32>(sh)))));
    }
    else {
        const svuint64_t ids = svindex_u64(0, 1);
        return vla_reinterpret<Norm>(svsel_u64(pg_lo,
            svtbl_u64(vla_reinterpret<u64>(y), svadd_n_u64_x(pg_lo, ids, static_cast<u64>(tail))),
            svtbl_u64(vla_reinterpret<u64>(x), svsub_n_u64_x(pg_hi, ids, static_cast<u64>(sh)))));
    }
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t rvl = static_cast<size_t>(vl);
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(__riscv_vslideup_vx_u8m1(__riscv_vslidedown_vx_u8m1(vla_reinterpret<u8>(y), tail, rvl), vla_reinterpret<u8>(x), sh, rvl));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(__riscv_vslideup_vx_u16m1(__riscv_vslidedown_vx_u16m1(vla_reinterpret<u16>(y), tail, rvl), vla_reinterpret<u16>(x), sh, rvl));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(__riscv_vslideup_vx_u32m1(__riscv_vslidedown_vx_u32m1(vla_reinterpret<u32>(y), tail, rvl), vla_reinterpret<u32>(x), sh, rvl));
    else                                  return vla_reinterpret<Norm>(__riscv_vslideup_vx_u64m1(__riscv_vslidedown_vx_u64m1(vla_reinterpret<u64>(y), tail, rvl), vla_reinterpret<u64>(x), sh, rvl));
#else
    return x;
#endif
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_slide_left_merge_impl(Vec x, Vec y, i32 shift) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const sizetype vl = vla_ptrue_cnt<Norm>();
    return vla_slide_right_merge_impl(y, x, static_cast<i32>(vl) - shift);
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_rotate_left_impl(Vec x, i32 shift) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const sizetype vl = vla_ptrue_cnt<Norm>();
    const sizetype sh = static_cast<sizetype>(shift) % vl;
    if (sh == 0) return x;
    return vla_slide_right_merge_impl(x, x, static_cast<i32>(vl - sh));
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_rotate_right_impl(Vec x, i32 shift) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const sizetype vl = vla_ptrue_cnt<Norm>();
    const sizetype sh = static_cast<sizetype>(shift) % vl;
    if (sh == 0) return x;
    return vla_slide_right_merge_impl(x, x, static_cast<i32>(sh));
}

template <vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_swap_adjacent_dyn(Vec x, sizetype group_size) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    const sizetype vl = vla_ptrue_cnt<Norm>();
    if (group_size == 0 || (group_size * 2u) > vl)
        return x;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(svtbl_u8(vla_reinterpret<u8>(x), sveor_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(group_size))));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(svtbl_u16(vla_reinterpret<u16>(x), sveor_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(group_size))));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(svtbl_u32(vla_reinterpret<u32>(x), sveor_n_u32_x(pg, svindex_u32(0, 1), static_cast<u32>(group_size))));
    else                                  return vla_reinterpret<Norm>(svtbl_u64(vla_reinterpret<u64>(x), sveor_n_u64_x(pg, svindex_u64(0, 1), static_cast<u64>(group_size))));
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t rvl = static_cast<size_t>(vl);
    if constexpr (sizeof(Norm) == 1)      return vla_reinterpret<Norm>(__riscv_vrgather_vv_u8m1(vla_reinterpret<u8>(x), __riscv_vxor_vx_u8m1(__riscv_vid_v_u8m1(rvl), static_cast<u8>(group_size), rvl), rvl));
    else if constexpr (sizeof(Norm) == 2) return vla_reinterpret<Norm>(__riscv_vrgather_vv_u16m1(vla_reinterpret<u16>(x), __riscv_vxor_vx_u16m1(__riscv_vid_v_u16m1(rvl), static_cast<u16>(group_size), rvl), rvl));
    else if constexpr (sizeof(Norm) == 4) return vla_reinterpret<Norm>(__riscv_vrgather_vv_u32m1(vla_reinterpret<u32>(x), __riscv_vxor_vx_u32m1(__riscv_vid_v_u32m1(rvl), static_cast<u32>(group_size), rvl), rvl));
    else                                  return vla_reinterpret<Norm>(__riscv_vrgather_vv_u64m1(vla_reinterpret<u64>(x), __riscv_vxor_vx_u64m1(__riscv_vid_v_u64m1(rvl), static_cast<u64>(group_size), rvl), rvl));
#else
    return x;
#endif
}

template <class Options, bool Uniform, vla_simd_type Vec, class F>
raze_nodiscard raze_always_inline auto vla_fold_impl(const auto& opts, Vec x, F& f) noexcept {
    using Norm [[maybe_unused]] = vla_value_type_t<Vec>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            x = vla_select_impl(condition.mask(), x, vla_reinterpret<Norm>(condition.alternative()));
        else
            x = vla_selectz_impl(condition.mask(), x);
    }
    const sizetype vl = vla_ptrue_cnt<Norm>();
    for (sizetype step = 1; step < vl; step <<= 1) {
        x = f(x, vla_swap_adjacent_dyn(x, step));
    }
    if constexpr (Uniform)
        return x;
    else
        return vla_extract0(x);
}

__RAZE_VX_NAMESPACE_END
#endif
