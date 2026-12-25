#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_CONVERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_CONVERT_H_
#include <src/raze/meta/tuple/algorithm/Cat.h>
#include <src/raze/meta/tuple/storage/Apply.h>
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Convert.h>
#include <src/raze/vx/hw/ppc/compare/Greater.h>
#include <src/raze/vx/hw/ppc/compare/Less.h>
#include <limits>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class R>
consteval bool ppc_convert_ret_is_ppc_() noexcept {
    if constexpr (meta::tuple_like<R>) return is_ppc_intrin_type_v<meta::element_t<0, R>>;
    else return is_ppc_intrin_type_v<R>;
}

template <class V>
raze_nodiscard raze_always_inline auto ppc_widen_u8_u16(traits::ppc_u8_t x) noexcept {
    const auto z = ppc_zero_u8();
#if raze_byte_order == raze_little_endian
    return meta::make_tuple((V)vec_mergeh(x, z), (V)vec_mergel(x, z));
#else
    return meta::make_tuple((V)vec_mergeh(z, x), (V)vec_mergel(z, x));
#endif
}

template <class V>
raze_nodiscard raze_always_inline auto ppc_widen_u16_u32(traits::ppc_u16_t x) noexcept {
    const auto z = (traits::ppc_u16_t)ppc_zero_u8();
#if raze_byte_order == raze_little_endian
    return meta::make_tuple((V)vec_mergeh(x, z), (V)vec_mergel(x, z));
#else
    return meta::make_tuple((V)vec_mergeh(z, x), (V)vec_mergel(z, x));
#endif
}

template <class V>
raze_nodiscard raze_always_inline auto ppc_widen_u32_u64(traits::ppc_u32_t x) noexcept {
    const auto z = (traits::ppc_u32_t)ppc_zero_u8();
#if raze_byte_order == raze_little_endian
    return meta::make_tuple((V)vec_mergeh(x, z), (V)vec_mergel(x, z));
#else
    return meta::make_tuple((V)vec_mergeh(z, x), (V)vec_mergel(z, x));
#endif
}

template <bool Saturated, arithmetic_type From, arithmetic_type To, class DstReg>
raze_nodiscard raze_always_inline DstReg ppc_narrow_32_to_small(traits::ppc_s32_t v) noexcept {
    if constexpr (sizeof(To) == 2) {
        if constexpr (std::is_signed_v<To>) return as<DstReg>(Saturated ? (traits::ppc_u8_t)vec_packs(v, v) : (traits::ppc_u8_t)vec_pack(v, v));
        else return as<DstReg>(Saturated ? (traits::ppc_u8_t)vec_packsu(v, v) : (traits::ppc_u8_t)vec_pack((traits::ppc_u32_t)v, (traits::ppc_u32_t)v));
    }
    else {
        if constexpr (std::is_signed_v<To>) {
            const auto n16 = Saturated ? vec_packs(v, v) : (traits::ppc_s16_t)vec_pack(v, v);
            const auto n8  = Saturated ? vec_packs(n16, n16) : (traits::ppc_s8_t)vec_pack(n16, n16);
            return as<DstReg>(n8);
        }
        else if constexpr (Saturated) {
            const auto n16 = vec_packs(v, v);
            return as<DstReg>(vec_packsu(n16, n16));
        }
        else {
            const auto n16 = (traits::ppc_u16_t)vec_pack((traits::ppc_u32_t)v, (traits::ppc_u32_t)v);
            return as<DstReg>(vec_pack(n16, n16));
        }
    }
}

template <bool Saturated, arithmetic_type From, arithmetic_type To, class DstReg>
raze_nodiscard raze_always_inline DstReg ppc_narrow_u32_to_small(traits::ppc_u32_t v) noexcept {
    if constexpr (sizeof(To) == 2) {
        if constexpr (std::is_signed_v<To>) {
            const auto cl = Saturated ? vec_min(v, vec_splats(static_cast<u32>(std::numeric_limits<i16>::max()))) : v;
            return as<DstReg>(vec_pack(cl, cl));
        }
        else {
            return as<DstReg>(Saturated ? vec_packsu(v, v) : vec_pack(v, v));
        }
    }
    else {
        if constexpr (std::is_signed_v<To>) {
            const auto cl = Saturated ? vec_min(v, vec_splats(static_cast<u32>(std::numeric_limits<i8>::max()))) : v;
            const auto n16 = (traits::ppc_u16_t)vec_pack(cl, cl);
            return as<DstReg>(vec_pack(n16, n16));
        }
        else {
            const auto n16 = Saturated ? vec_packsu(v, v) : (traits::ppc_u16_t)vec_pack(v, v);
            const auto n8  = Saturated ? vec_packsu(n16, n16) : (traits::ppc_u8_t)vec_pack(n16, n16);
            return as<DstReg>(n8);
        }
    }
}

template <arch::ISA ISA, bool Saturated, arithmetic_type From, arithmetic_type To, ppc_intrin_type V>
    requires (ppc_convert_ret_is_ppc_<deduce_convert_return_type<ISA, From, To, V>>())
raze_nodiscard raze_always_inline deduce_convert_return_type<ISA, From, To, V> convert_(ppc_tag, V x) noexcept {
    using R = deduce_convert_return_type<ISA, From, To, V>;

    if constexpr (std::same_as<From, To>) {
        return as<R>(x);
    }
    else if constexpr (std::is_integral_v<From> && std::is_integral_v<To>) {
        constexpr bool frm_sgn = std::is_signed_v<From>;
        constexpr bool to_sgn  = std::is_signed_v<To>;

        if constexpr (sizeof(From) == sizeof(To)) {
            if constexpr (!Saturated || frm_sgn == to_sgn) {
                return as<R>(x);
            }
            else if constexpr (frm_sgn && !to_sgn) {
                if constexpr (sizeof(From) == 1)      return as<R>(vec_max(ppc_s8(x), vec_splat_s8(0)));
                else if constexpr (sizeof(From) == 2) return as<R>(vec_max(ppc_s16(x), vec_splat_s16(0)));
                else if constexpr (sizeof(From) == 4) return as<R>(vec_max(ppc_s32(x), vec_splat_s32(0)));
                else {
#if RAZE_HAS_VSX_SUPPORT
                    const auto m = greater_<ISA, i64>(ppc_tag{}, ppc_s64(x), as<traits::ppc_s64_t>(ppc_zero_u8()));
                    return as<R>(ppc_selectz_raw(ppc_s64(x), m));
#else
                    return as<R>(x);
#endif
                }
            }
            else {
                if constexpr (sizeof(From) == 1)      return as<R>(vec_min(ppc_u8(x), vec_splats(static_cast<u8>(std::numeric_limits<i8>::max()))));
                else if constexpr (sizeof(From) == 2) return as<R>(vec_min(ppc_u16(x), vec_splats(static_cast<u16>(std::numeric_limits<i16>::max()))));
                else if constexpr (sizeof(From) == 4) return as<R>(vec_min(ppc_u32(x), vec_splats(static_cast<u32>(std::numeric_limits<i32>::max()))));
                else {
#if RAZE_HAS_VSX_SUPPORT
                    const auto ux = ppc_u64(x);
                    const auto mx = vec_splats(static_cast<unsigned long long>(std::numeric_limits<i64>::max()));
                    const auto m = greater_<ISA, u64>(ppc_tag{}, ux, mx);
                    return as<R>(ppc_select_raw(mx, ux, m));
#else
                    return as<R>(x);
#endif
                }
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 2) {
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                const auto src = (Saturated && !to_sgn) ? vec_max(ppc_s8(x), vec_splat_s8(0)) : ppc_s8(x);
                return meta::make_tuple(as<Reg>(vec_unpackh(src)), as<Reg>(vec_unpackl(src)));
            }
            else {
                return ppc_widen_u8_u16<Reg>(ppc_u8(x));
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 4) {
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                const auto src = (Saturated && !to_sgn) ? vec_max(ppc_s8(x), vec_splat_s8(0)) : ppc_s8(x);
                const auto w0 = vec_unpackh(src);
                const auto w1 = vec_unpackl(src);
                return meta::make_tuple(
                    as<Reg>(vec_unpackh(w0)), as<Reg>(vec_unpackl(w0)),
                    as<Reg>(vec_unpackh(w1)), as<Reg>(vec_unpackl(w1)));
            }
            else {
                const auto [w0, w1] = ppc_widen_u8_u16<traits::ppc_u16_t>(ppc_u8(x));
                const auto [a, b]   = ppc_widen_u16_u32<Reg>(w0);
                const auto [c, d]   = ppc_widen_u16_u32<Reg>(w1);
                return meta::make_tuple(a, b, c, d);
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 8) {
#if RAZE_HAS_VSX_SUPPORT
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                const auto src = (Saturated && !to_sgn) ? vec_max(ppc_s8(x), vec_splat_s8(0)) : ppc_s8(x);
                const auto r32 = convert_<ISA, false, i8, i32>(ppc_tag{}, src);
                auto w = [](traits::ppc_s32_t v) raze_always_inline_lambda {
                    if constexpr (has_vsx_p8<ISA>) return meta::make_tuple(as<Reg>(vec_unpackh(v)), as<Reg>(vec_unpackl(v)));
                    else {
                        const auto s = vec_sra(v, vec_splats(31u));
#if raze_byte_order == raze_little_endian
                        return meta::make_tuple(as<Reg>(vec_mergeh(v, s)), as<Reg>(vec_mergel(v, s)));
#else
                        return meta::make_tuple(as<Reg>(vec_mergeh(s, v)), as<Reg>(vec_mergel(s, v)));
#endif
                    }
                };
                return meta::cat(w(as<traits::ppc_s32_t>(meta::get<0>(r32))), w(as<traits::ppc_s32_t>(meta::get<1>(r32))),
                                 w(as<traits::ppc_s32_t>(meta::get<2>(r32))), w(as<traits::ppc_s32_t>(meta::get<3>(r32))));
            }
            else {
                const auto r32 = convert_<ISA, false, u8, u32>(ppc_tag{}, ppc_u8(x));
                auto w = [](traits::ppc_u32_t v) raze_always_inline_lambda {
                    return ppc_widen_u32_u64<Reg>(v);
                };
                return meta::cat(w(as<traits::ppc_u32_t>(meta::get<0>(r32))), w(as<traits::ppc_u32_t>(meta::get<1>(r32))),
                                 w(as<traits::ppc_u32_t>(meta::get<2>(r32))), w(as<traits::ppc_u32_t>(meta::get<3>(r32))));
            }
#else
            return R{};
#endif
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 4) {
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                const auto src = (Saturated && !to_sgn) ? vec_max(ppc_s16(x), vec_splat_s16(0)) : ppc_s16(x);
                return meta::make_tuple(as<Reg>(vec_unpackh(src)), as<Reg>(vec_unpackl(src)));
            }
            else {
                return ppc_widen_u16_u32<Reg>(ppc_u16(x));
            }
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 8) {
#if RAZE_HAS_VSX_SUPPORT
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                const auto src = (Saturated && !to_sgn) ? vec_max(ppc_s16(x), vec_splat_s16(0)) : ppc_s16(x);
                const auto w0 = vec_unpackh(src);
                const auto w1 = vec_unpackl(src);
                if constexpr (has_vsx_p8<ISA>)
                    return meta::make_tuple(
                        as<Reg>(vec_unpackh(w0)), as<Reg>(vec_unpackl(w0)),
                        as<Reg>(vec_unpackh(w1)), as<Reg>(vec_unpackl(w1)));
                else {
                    const auto s0 = vec_sra(w0, vec_splats(31u));
                    const auto s1 = vec_sra(w1, vec_splats(31u));
#if raze_byte_order == raze_little_endian
                    return meta::make_tuple(as<Reg>(vec_mergeh(w0, s0)), as<Reg>(vec_mergel(w0, s0)),
                                            as<Reg>(vec_mergeh(w1, s1)), as<Reg>(vec_mergel(w1, s1)));
#else
                    return meta::make_tuple(as<Reg>(vec_mergeh(s0, w0)), as<Reg>(vec_mergel(s0, w0)),
                                            as<Reg>(vec_mergeh(s1, w1)), as<Reg>(vec_mergel(s1, w1)));
#endif
                }
            }
            else {
                const auto [w0, w1] = ppc_widen_u16_u32<traits::ppc_u32_t>(ppc_u16(x));
                const auto [a, b]   = ppc_widen_u32_u64<Reg>(w0);
                const auto [c, d]   = ppc_widen_u32_u64<Reg>(w1);
                return meta::make_tuple(a, b, c, d);
            }
#else
            return R{};
#endif
        }
        else if constexpr (sizeof(From) == 4 && sizeof(To) == 8) {
#if RAZE_HAS_VSX_SUPPORT
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                const auto src = (Saturated && !to_sgn) ? vec_max(ppc_s32(x), vec_splat_s32(0)) : ppc_s32(x);
                if constexpr (has_vsx_p8<ISA>) return meta::make_tuple(as<Reg>(vec_unpackh(src)), as<Reg>(vec_unpackl(src)));
                else {
                    const auto s = vec_sra(src, vec_splats(31u));
#if raze_byte_order == raze_little_endian
                    return meta::make_tuple(as<Reg>(vec_mergeh(src, s)), as<Reg>(vec_mergel(src, s)));
#else
                    return meta::make_tuple(as<Reg>(vec_mergeh(s, src)), as<Reg>(vec_mergel(s, src)));
#endif
                }
            }
            else {
                return ppc_widen_u32_u64<Reg>(ppc_u32(x));
            }
#else
            return R{};
#endif
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 1) {
            if constexpr (frm_sgn && to_sgn) {
                return as<R>(Saturated ? vec_packs(ppc_s16(x), ppc_s16(x)) : (traits::ppc_s8_t)vec_pack(ppc_s16(x), ppc_s16(x)));
            }
            else if constexpr (!frm_sgn && !to_sgn) {
                return as<R>(Saturated ? vec_packsu(ppc_u16(x), ppc_u16(x)) : (traits::ppc_u8_t)vec_pack(ppc_u16(x), ppc_u16(x)));
            }
            else if constexpr (frm_sgn && !to_sgn) {
                return as<R>(Saturated ? vec_packsu(ppc_s16(x), ppc_s16(x)) : (traits::ppc_u8_t)vec_pack(ppc_u16(x), ppc_u16(x)));
            }
            else {
                const auto cl = Saturated ? vec_min(ppc_u16(x), vec_splats(static_cast<u16>(std::numeric_limits<i8>::max()))) : ppc_u16(x);
                return as<R>(vec_pack(cl, cl));
            }
        }
        else if constexpr (sizeof(From) == 4 && sizeof(To) <= 2) {
            if constexpr (frm_sgn)
                return ppc_narrow_32_to_small<Saturated, From, To, R>(ppc_s32(x));
            else
                return ppc_narrow_u32_to_small<Saturated, From, To, R>(ppc_u32(x));
        }
        else if constexpr (sizeof(From) == 8 && sizeof(To) == 4) {
#if RAZE_HAS_VSX_SUPPORT
            const auto sx = ppc_s64(x);
            const auto ux = ppc_u64(x);
            if constexpr (!Saturated) {
                return as<R>(vec_pack(ux, ux));
            }
            else if constexpr (frm_sgn && to_sgn) {
                const auto lo = vec_splats(static_cast<long long>(std::numeric_limits<i32>::min()));
                const auto hi = vec_splats(static_cast<long long>(std::numeric_limits<i32>::max()));
                const auto c  = vec_sel(vec_sel(sx, lo, less_<ISA, i64>(ppc_tag{}, sx, lo)), hi, greater_<ISA, i64>(ppc_tag{}, sx, hi));
                return as<R>(vec_pack(ppc_u64(c), ppc_u64(c)));
            }
            else if constexpr (!frm_sgn && !to_sgn) {
                const auto hi = vec_splats(static_cast<unsigned long long>(std::numeric_limits<u32>::max()));
                const auto c  = vec_sel(ux, hi, greater_<ISA, u64>(ppc_tag{}, ux, hi));
                return as<R>(vec_pack(c, c));
            }
            else if constexpr (frm_sgn && !to_sgn) {
                const auto lo = as<traits::ppc_s64_t>(ppc_zero_u8());
                const auto hi = vec_splats(static_cast<long long>(std::numeric_limits<u32>::max()));
                const auto c  = vec_sel(vec_sel(sx, lo, less_<ISA, i64>(ppc_tag{}, sx, lo)), hi, greater_<ISA, i64>(ppc_tag{}, sx, hi));
                return as<R>(vec_pack(ppc_u64(c), ppc_u64(c)));
            }
            else {
                const auto hi = vec_splats(static_cast<unsigned long long>(std::numeric_limits<i32>::max()));
                const auto c  = vec_sel(ux, hi, greater_<ISA, u64>(ppc_tag{}, ux, hi));
                return as<R>(vec_pack(c, c));
            }
#else
            return R{};
#endif
        }
        else {
#if RAZE_HAS_VSX_SUPPORT
            const auto sx = ppc_s64(x);
            const auto ux = ppc_u64(x);
            if constexpr (!Saturated) {
                const auto n32 = (traits::ppc_u32_t)vec_pack(ux, ux);
                return ppc_narrow_u32_to_small<false, u32, To, R>(n32);
            }
            else if constexpr (frm_sgn && !to_sgn) {
                const auto lo = as<traits::ppc_s64_t>(ppc_zero_u8());
                const auto hi = vec_splats(static_cast<long long>(std::numeric_limits<u32>::max()));
                const auto c = vec_sel(vec_sel(sx, lo, less_<ISA, i64>(ppc_tag{}, sx, lo)), hi, greater_<ISA, i64>(ppc_tag{}, sx, hi));
                return ppc_narrow_u32_to_small<true, u32, To, R>((traits::ppc_u32_t)vec_pack(ppc_u64(c), ppc_u64(c)));
            }
            else if constexpr (frm_sgn) {
                const auto lo = vec_splats(static_cast<long long>(std::numeric_limits<i32>::min()));
                const auto hi = vec_splats(static_cast<long long>(std::numeric_limits<i32>::max()));
                const auto c = vec_sel(vec_sel(sx, lo, less_<ISA, i64>(ppc_tag{}, sx, lo)), hi, greater_<ISA, i64>(ppc_tag{}, sx, hi));
                return ppc_narrow_32_to_small<true, i32, To, R>((traits::ppc_s32_t)vec_pack(ppc_u64(c), ppc_u64(c)));
            }
            else {
                const auto hi = vec_splats(static_cast<unsigned long long>(std::numeric_limits<u32>::max()));
                const auto c = vec_sel(ux, hi, greater_<ISA, u64>(ppc_tag{}, ux, hi));
                return ppc_narrow_u32_to_small<true, u32, To, R>((traits::ppc_u32_t)vec_pack(c, c));
            }
#else
            return R{};
#endif
        }
    }
    else if constexpr (std::is_integral_v<From> && std::is_floating_point_v<To>) {
        if constexpr (sizeof(To) == 4) {
            if constexpr (sizeof(From) == 4) {
                if constexpr (std::is_signed_v<From>) return as<R>(vec_ctf(ppc_s32(x), 0));
                else return as<R>(vec_ctf(ppc_u32(x), 0));
            }
            else if constexpr (sizeof(From) == 8) {
#if RAZE_HAS_VSX_SUPPORT
                if constexpr (std::is_signed_v<From>) {
                    const auto sx = ppc_s64(x);
                    return as<R>(traits::ppc_f32_t{ static_cast<f32>(sx[0]), static_cast<f32>(sx[1]), 0.0f, 0.0f });
                }
                else {
                    const auto ux = ppc_u64(x);
                    return as<R>(traits::ppc_f32_t{ static_cast<f32>(ux[0]), static_cast<f32>(ux[1]), 0.0f, 0.0f });
                }
#else
                return R{};
#endif
            }
            else {
                using Wide = std::conditional_t<std::is_signed_v<From>, i32, u32>;
                const auto w = convert_<ISA, false, From, Wide>(ppc_tag{}, x);
                return meta::apply([](auto... chunks) raze_always_inline_lambda {
                    return meta::make_tuple(convert_<ISA, false, Wide, To>(ppc_tag{}, chunks)...);
                }, w);
            }
        }
        else {
#if RAZE_HAS_VSX_SUPPORT
            if constexpr (sizeof(From) == 8) {
                if constexpr (std::is_signed_v<From>) return as<R>(vec_double(ppc_s64(x)));
                else return as<R>(vec_double(ppc_u64(x)));
            }
            else {
                using Wide = std::conditional_t<std::is_signed_v<From>, i64, u64>;
                const auto w = convert_<ISA, false, From, Wide>(ppc_tag{}, x);
                return meta::apply([](auto... chunks) raze_always_inline_lambda {
                    return meta::make_tuple(convert_<ISA, false, Wide, To>(ppc_tag{}, chunks)...);
                }, w);
            }
#else
            return R{};
#endif
        }
    }
    else if constexpr (std::is_floating_point_v<From> && std::is_integral_v<To>) {
        if constexpr (sizeof(From) == 4) {
            const auto fx = ppc_f32(x);
            if constexpr (sizeof(To) == 4) {
                if constexpr (std::is_signed_v<To>) {
                    auto r = vec_cts(fx, 0);
                    if constexpr (Saturated) r = vec_and(r, vec_cmpeq(fx, fx));
                    return as<R>(r);
                }
                else return as<R>(vec_ctu(fx, 0));
            }
            else if constexpr (sizeof(To) == 8) {
#if RAZE_HAS_VSX_SUPPORT
                using Reg = meta::element_t<0, R>;
                const traits::ppc_f64_t d0 = vec_doubleh(fx);
                const traits::ppc_f64_t d1 = vec_doublel(fx);

                if constexpr (std::is_signed_v<To>) {
                    auto r0 = vec_signed(d0);
                    auto r1 = vec_signed(d1);
                    if constexpr (Saturated) {
                        r0 = vec_and(r0, vec_cmpeq(d0, d0));
                        r1 = vec_and(r1, vec_cmpeq(d1, d1));
                    }
                    return meta::make_tuple(as<Reg>(r0), as<Reg>(r1));
                }
                else return meta::make_tuple(as<Reg>(vec_unsigned(d0)), as<Reg>(vec_unsigned(d1)));
#else
                return R{};
#endif
            }
            else {
                if constexpr (std::is_signed_v<To>) {
                    auto r = vec_cts(fx, 0);
                    if constexpr (Saturated) r = vec_and(r, vec_cmpeq(fx, fx));
                    return ppc_narrow_32_to_small<Saturated, i32, To, R>(r);
                }
                else return ppc_narrow_u32_to_small<Saturated, u32, To, R>(vec_ctu(fx, 0));
            }
        }
        else {
#if RAZE_HAS_VSX_SUPPORT
            const auto dx = ppc_f64(x);
            if constexpr (sizeof(To) == 8) {
                if constexpr (std::is_signed_v<To>) {
                    auto r = vec_signed(dx);
                    if constexpr (Saturated) r = vec_and(r, vec_cmpeq(dx, dx));
                    return as<R>(r);
                }
                else return as<R>(vec_unsigned(dx));
            }
            else if constexpr (sizeof(To) == 4) {
                if constexpr (std::is_signed_v<To>) {
                    auto r = vec_signed(dx);
                    if constexpr (Saturated) r = vec_and(r, vec_cmpeq(dx, dx));
                    return convert_<ISA, Saturated, i64, i32>(ppc_tag{}, r);
                }
                else return convert_<ISA, Saturated, u64, u32>(ppc_tag{}, vec_unsigned(dx));
            }
            else {
                if constexpr (std::is_signed_v<To>) {
                    auto r = vec_signed(dx);
                    if constexpr (Saturated) r = vec_and(r, vec_cmpeq(dx, dx));
                    return convert_<ISA, Saturated, i64, To>(ppc_tag{}, r);
                }
                else return convert_<ISA, Saturated, u64, To>(ppc_tag{}, vec_unsigned(dx));
            }
#else
            return R{};
#endif
        }
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        if constexpr (sizeof(From) == 4 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;
            const auto fx = ppc_f32(x);
            return meta::make_tuple(as<Reg>(vec_doubleh(fx)), as<Reg>(vec_doublel(fx)));
        }
        else {
            auto dx = ppc_f64(x);
            if constexpr (Saturated) {
                const auto fmax = vec_splats(static_cast<f64>(std::numeric_limits<f32>::max()));
                const auto fmin = vec_splats(static_cast<f64>(std::numeric_limits<f32>::lowest()));
                const auto is_ord = (traits::ppc_u64_t)vec_cmpeq(dx, dx);
                const auto hi_msk = vec_and(is_ord, (traits::ppc_u64_t)vec_cmpgt(dx, fmax));
                const auto lo_msk = vec_and(is_ord, (traits::ppc_u64_t)vec_cmplt(dx, fmin));
                dx = vec_sel(vec_sel(dx, fmin, lo_msk), fmax, hi_msk);
            }
            const traits::ppc_f32_t e = vec_floate(dx);
            const traits::ppc_u8_t idx = { 0,1,2,3, 8,9,10,11, 0,1,2,3, 8,9,10,11 };
            return as<R>(vec_perm(ppc_u8(e), ppc_u8(e), idx));
        }
#else
        return R{};
#endif
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif
