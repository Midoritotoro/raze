#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_CONVERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_CONVERT_H_
#include <src/raze/meta/tuple/algorithm/Cat.h>
#include <src/raze/meta/tuple/storage/Apply.h>
#include <src/raze/math/SaturatingCast.h>
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Convert.h>
#include <limits>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class R>
consteval bool wasm_convert_ret_is_wasm_() noexcept {
    if constexpr (meta::tuple_like<R>) return is_wasm_intrin_type_v<meta::element_t<0, R>>;
    else return is_wasm_intrin_type_v<R>;
}

template <bool Saturated, arithmetic_type From, arithmetic_type To>
raze_nodiscard raze_always_inline auto wasm_narrow_32_to_small(auto v) noexcept {
    if constexpr (sizeof(To) == 2) {
        if constexpr (!Saturated) return wasm_i8x16_shuffle(v, v, 0, 1, 4, 5, 8, 9, 12, 13, 0, 1, 4, 5, 8, 9, 12, 13);
        else if constexpr (std::is_signed_v<From> && std::is_signed_v<To>) return wasm_i16x8_narrow_i32x4(v, v);
        else if constexpr (std::is_signed_v<From> && !std::is_signed_v<To>)  return wasm_u16x8_narrow_i32x4(v, v);
        else if constexpr (!std::is_signed_v<From> && !std::is_signed_v<To>) {
            const auto cl = wasm_u32x4_min(v, wasm_u32x4_splat(static_cast<u32>(std::numeric_limits<u16>::max())));
            return wasm_i8x16_shuffle(cl, cl,  0, 1, 4, 5, 8, 9, 12, 13, 0, 1, 4, 5, 8, 9, 12, 13);
        }
        else {
            const auto cl = wasm_u32x4_min(v, wasm_u32x4_splat(static_cast<u32>(std::numeric_limits<i16>::max())));
            return wasm_i8x16_shuffle(cl, cl, 0, 1, 4, 5, 8, 9, 12, 13, 0, 1, 4, 5, 8, 9, 12, 13);
        }
    }
    else {
        if constexpr (!Saturated) return wasm_i8x16_shuffle(v, v, 0, 4, 8, 12, 0, 4, 8, 12, 0, 4, 8, 12, 0, 4, 8, 12);
        else if constexpr (std::is_signed_v<From> && std::is_signed_v<To>) {
            const auto n16 = wasm_i16x8_narrow_i32x4(v, v);
            return wasm_i8x16_narrow_i16x8(n16, n16);
        }
        else if constexpr (std::is_signed_v<From> && !std::is_signed_v<To>) {
            const auto n16 = wasm_i16x8_narrow_i32x4(v, v);
            return wasm_u8x16_narrow_i16x8(n16, n16);
        }
        else if constexpr (!std::is_signed_v<From> && !std::is_signed_v<To>) {
            const auto cl = wasm_u32x4_min(v, wasm_u32x4_splat(static_cast<u32>(std::numeric_limits<u8>::max())));
            return wasm_i8x16_shuffle(cl, cl, 0, 4, 8, 12, 0, 4, 8, 12, 0, 4, 8, 12, 0, 4, 8, 12);
        }
        else {
            const auto cl = wasm_u32x4_min(v, wasm_u32x4_splat(static_cast<u32>(std::numeric_limits<i8>::max())));
            return wasm_i8x16_shuffle(cl, cl, 0, 4, 8, 12, 0, 4, 8, 12, 0, 4, 8, 12, 0, 4, 8, 12);
        }
    }
}

template <arch::ISA ISA, bool Saturated, arithmetic_type From, arithmetic_type To, wasm_intrin_type V>
    requires (wasm_convert_ret_is_wasm_<deduce_convert_return_type<ISA, From, To, V>>())
raze_nodiscard raze_always_inline deduce_convert_return_type<ISA, From, To, V> convert_(wasm_tag, V x) noexcept {
    using R = deduce_convert_return_type<ISA, From, To, V>;

    if constexpr (std::same_as<From, To>) {
        return x;
    }
    else if constexpr (std::is_integral_v<From> && std::is_integral_v<To>) {
        constexpr bool frm_sgn = std::is_signed_v<From>;
        constexpr bool to_sgn  = std::is_signed_v<To>;

        if constexpr (sizeof(From) == sizeof(To)) {
            if constexpr (!Saturated || frm_sgn == to_sgn) return x;
            else if constexpr (frm_sgn && !to_sgn) {
                if constexpr (sizeof(From) == 1) return wasm_i8x16_max(x, wasm_zero());
                else if constexpr (sizeof(From) == 2) return wasm_i16x8_max(x, wasm_zero());
                else if constexpr (sizeof(From) == 4) return wasm_i32x4_max(x, wasm_zero());
                else return wasm_v128_and(x, wasm_i64x2_gt(x, wasm_zero()));
            }
            else {
                if constexpr (sizeof(From) == 1)      return wasm_u8x16_min(x, wasm_u8x16_splat(static_cast<u8>(std::numeric_limits<i8>::max())));
                else if constexpr (sizeof(From) == 2) return wasm_u16x8_min(x, wasm_u16x8_splat(static_cast<u16>(std::numeric_limits<i16>::max())));
                else if constexpr (sizeof(From) == 4) return wasm_u32x4_min(x, wasm_u32x4_splat(static_cast<u32>(std::numeric_limits<i32>::max())));
                else {
                    const auto mx = wasm_u64x2_splat(static_cast<u64>(std::numeric_limits<i64>::max()));
                    const auto bias = wasm_u64x2_splat(0x8000000000000000ull);
                    return wasm_v128_bitselect(mx, x, wasm_i64x2_gt(wasm_v128_xor(x, bias), wasm_v128_xor(mx, bias)));
                }
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 2) {
            if constexpr (frm_sgn) {
                v128_t vx;

                if constexpr (Saturated && !to_sgn) vx = wasm_i8x16_max(x, wasm_zero());
                else vx = x;

                return meta::make_tuple(wasm_i16x8_extend_low_i8x16(vx), wasm_i16x8_extend_high_i8x16(vx));
            }
            else return meta::make_tuple(wasm_u16x8_extend_low_u8x16(x), wasm_u16x8_extend_high_u8x16(x));
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 4) {
            if constexpr (frm_sgn) {
                v128_t src;

				if constexpr (Saturated && !to_sgn) src = wasm_i8x16_max(x, wasm_zero());
				else src = x;

                const auto w0 = wasm_i16x8_extend_low_i8x16(src);
                const auto w1 = wasm_i16x8_extend_high_i8x16(src);

                return meta::make_tuple(wasm_i32x4_extend_low_i16x8(w0), wasm_i32x4_extend_high_i16x8(w0),
                    wasm_i32x4_extend_low_i16x8(w1), wasm_i32x4_extend_high_i16x8(w1));
            }
            else {
                const auto w0 = wasm_u16x8_extend_low_u8x16(x);
                const auto w1 = wasm_u16x8_extend_high_u8x16(x);

                return meta::make_tuple(wasm_u32x4_extend_low_u16x8(w0), wasm_u32x4_extend_high_u16x8(w0),
                    wasm_u32x4_extend_low_u16x8(w1), wasm_u32x4_extend_high_u16x8(w1));
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 8) {
            if constexpr (frm_sgn) {
                v128_t src;

				if constexpr (Saturated && !to_sgn) src = wasm_i8x16_max(x, wasm_zero());
				else src = x;

                const auto r32 = convert_<ISA, false, i8, i32>(wasm_tag{}, src);
                auto w = [] (v128_t v) raze_always_inline_lambda { return meta::make_tuple(wasm_i64x2_extend_low_i32x4(v), wasm_i64x2_extend_high_i32x4(v)); };
                return meta::cat(w(meta::get<0>(r32)), w(meta::get<1>(r32)), w(meta::get<2>(r32)), w(meta::get<3>(r32)));
            }
            else {
                const auto r32 = convert_<ISA, false, u8, u32>(wasm_tag{}, x);
                auto w = [] (v128_t v) raze_always_inline_lambda { return meta::make_tuple(wasm_u64x2_extend_low_u32x4(v), wasm_u64x2_extend_high_u32x4(v)); };
                return meta::cat(w(meta::get<0>(r32)), w(meta::get<1>(r32)), w(meta::get<2>(r32)), w(meta::get<3>(r32)));
            }
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 4) {
            if constexpr (frm_sgn) {
                v128_t src;

				if constexpr (Saturated && !to_sgn) src = wasm_i16x8_max(x, wasm_zero());
				else src = x;

                return meta::make_tuple(wasm_i32x4_extend_low_i16x8(src), wasm_i32x4_extend_high_i16x8(src));
            }
            else return meta::make_tuple(wasm_u32x4_extend_low_u16x8(x), wasm_u32x4_extend_high_u16x8(x));
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 8) {
            if constexpr (frm_sgn) {
                v128_t src;

				if constexpr (Saturated && !to_sgn) src = wasm_i16x8_max(x, wasm_zero());
				else src = x;

                const auto w0 = wasm_i32x4_extend_low_i16x8(src);
                const auto w1 = wasm_i32x4_extend_high_i16x8(src);

                return meta::make_tuple(wasm_i64x2_extend_low_i32x4(w0), wasm_i64x2_extend_high_i32x4(w0),
                    wasm_i64x2_extend_low_i32x4(w1), wasm_i64x2_extend_high_i32x4(w1));
            }
            else {
                const auto w0 = wasm_u32x4_extend_low_u16x8(x);
                const auto w1 = wasm_u32x4_extend_high_u16x8(x);
                return meta::make_tuple(wasm_u64x2_extend_low_u32x4(w0), wasm_u64x2_extend_high_u32x4(w0),
                    wasm_u64x2_extend_low_u32x4(w1), wasm_u64x2_extend_high_u32x4(w1));
            }
        }
        else if constexpr (sizeof(From) == 4 && sizeof(To) == 8) {
            if constexpr (frm_sgn) {
                v128_t src;

				if constexpr (Saturated && !to_sgn) src = wasm_i32x4_max(x, wasm_zero());
				else src = x;

                return meta::make_tuple(wasm_i64x2_extend_low_i32x4(src), wasm_i64x2_extend_high_i32x4(src));
            }
            else return meta::make_tuple(wasm_u64x2_extend_low_u32x4(x), wasm_u64x2_extend_high_u32x4(x));
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 1) {
            if constexpr (!Saturated) return wasm_i8x16_shuffle(x, x, 0, 2, 4, 6, 8, 10, 12, 14, 0, 2, 4, 6, 8, 10, 12, 14);
            else if constexpr (frm_sgn && to_sgn) return wasm_i8x16_narrow_i16x8(x, x);
            else if constexpr (frm_sgn && !to_sgn) return wasm_u8x16_narrow_i16x8(x, x);
            else if constexpr (!frm_sgn && !to_sgn) {
                const auto cl = wasm_u16x8_min(x, wasm_u16x8_splat(static_cast<u16>(std::numeric_limits<u8>::max())));
                return wasm_i8x16_shuffle(cl, cl, 0, 2, 4, 6, 8, 10, 12, 14, 0, 2, 4, 6, 8, 10, 12, 14);
            }
            else {
                const auto cl = wasm_u16x8_min(x, wasm_u16x8_splat(static_cast<u16>(std::numeric_limits<i8>::max())));
                return wasm_i8x16_shuffle(cl, cl, 0, 2, 4, 6, 8, 10, 12, 14, 0, 2, 4, 6, 8, 10, 12, 14);
            }
        }
        else if constexpr (sizeof(From) == 4 && sizeof(To) <= 2) return wasm_narrow_32_to_small<Saturated, From, To>(x);
        else if constexpr (sizeof(From) == 8 && sizeof(To) == 4) {
            if constexpr (!Saturated) return wasm_i32x4_shuffle(x, x, 0, 2, 0, 2);
            else if constexpr (frm_sgn && to_sgn) {
                const auto lo = wasm_i64x2_splat(static_cast<i64>(std::numeric_limits<i32>::min()));
                const auto hi = wasm_i64x2_splat(static_cast<i64>(std::numeric_limits<i32>::max()));
                const auto c = wasm_v128_bitselect(hi, wasm_v128_bitselect(lo, x, wasm_i64x2_lt(x, lo)), wasm_i64x2_gt(x, hi));
                return wasm_i32x4_shuffle(c, c, 0, 2, 0, 2);
            }
            else if constexpr (!frm_sgn && !to_sgn) {
                const auto hi = wasm_u64x2_splat(static_cast<u64>(std::numeric_limits<u32>::max()));
                const auto bias = wasm_u64x2_splat(0x8000000000000000ull);
                const auto gt = wasm_i64x2_gt(wasm_v128_xor(x, bias), wasm_v128_xor(hi, bias));
                const auto c = wasm_v128_bitselect(hi, x, gt);
                return wasm_i32x4_shuffle(c, c, 0, 2, 0, 2);
            }
            else if constexpr (frm_sgn && !to_sgn) {
                const auto lo = wasm_zero();
                const auto hi = wasm_i64x2_splat(static_cast<i64>(std::numeric_limits<u32>::max()));
                const auto c = wasm_v128_bitselect(hi, wasm_v128_bitselect(lo, x, wasm_i64x2_lt(x, lo)), wasm_i64x2_gt(x, hi));
                return wasm_i32x4_shuffle(c, c, 0, 2, 0, 2);
            }
            else {
                const auto hi = wasm_u64x2_splat(static_cast<u64>(std::numeric_limits<i32>::max()));
                const auto bias = wasm_u64x2_splat(0x8000000000000000ull);
                const auto gt = wasm_i64x2_gt(wasm_v128_xor(x, bias), wasm_v128_xor(hi, bias));
                const auto c = wasm_v128_bitselect(hi, x, gt);
                return wasm_i32x4_shuffle(c, c, 0, 2, 0, 2);
            }
        }
        else {
            if constexpr (!Saturated) return wasm_narrow_32_to_small<false, u32, To>(wasm_i32x4_shuffle(x, x, 0, 2, 0, 2));
            else if constexpr (frm_sgn && !to_sgn) return wasm_narrow_32_to_small<true, u32, To>(convert_<ISA, true, i64, u32>(wasm_tag{}, x));
            else if constexpr (frm_sgn) return wasm_narrow_32_to_small<true, i32, To>(convert_<ISA, true, i64, i32>(wasm_tag{}, x));
            else return wasm_narrow_32_to_small<true, u32, To>(convert_<ISA, true, u64, u32>(wasm_tag{}, x));
        }
    }
    else if constexpr (std::is_integral_v<From> && std::is_floating_point_v<To>) {
        if constexpr (sizeof(To) == 4) {
            if constexpr (sizeof(From) == 4) {
                if constexpr (std::is_signed_v<From>) return wasm_f32x4_convert_i32x4(x);
                else return wasm_f32x4_convert_u32x4(x);
            }
            else if constexpr (sizeof(From) == 8) {
                if constexpr (std::is_signed_v<From>) return wasm_f32x4_make(static_cast<f32>(wasm_i64x2_extract_lane(x, 0)),
                    static_cast<f32>(wasm_i64x2_extract_lane(x, 1)), 0.0f, 0.0f);
                else return wasm_f32x4_make(static_cast<f32>(wasm_u64x2_extract_lane(x, 0)), 
                    static_cast<f32>(wasm_u64x2_extract_lane(x, 1)), 0.0f, 0.0f);
            }
            else {
                using Wide = std::conditional_t<std::is_signed_v<From>, i32, u32>;
                const auto w = convert_<ISA, false, From, Wide>(wasm_tag{}, x);

                return meta::apply([](auto... chunks) raze_always_inline_lambda {
                    return meta::make_tuple(convert_<ISA, false, Wide, To>(wasm_tag{}, chunks)...);
                }, w);
            }
        }
        else {
            if constexpr (sizeof(From) == 8) {
                if constexpr (std::is_signed_v<From>) return wasm_f64x2_make(static_cast<f64>(wasm_i64x2_extract_lane(x, 0)),
                    static_cast<f64>(wasm_i64x2_extract_lane(x, 1)));
                else return wasm_f64x2_make(static_cast<f64>(wasm_u64x2_extract_lane(x, 0)), 
                    static_cast<f64>(wasm_u64x2_extract_lane(x, 1)));
            }
            else if constexpr (sizeof(From) == 4) {
                const auto hi_in = wasm_i32x4_shuffle(x, x, 2, 3, 2, 3);

                if constexpr (std::is_signed_v<From>) return meta::make_tuple(wasm_f64x2_convert_low_i32x4(x), wasm_f64x2_convert_low_i32x4(hi_in));
                else return meta::make_tuple(wasm_f64x2_convert_low_u32x4(x), wasm_f64x2_convert_low_u32x4(hi_in));
            }
            else {
                using Wide = std::conditional_t<std::is_signed_v<From>, i32, u32>;
                const auto w = convert_<ISA, false, From, Wide>(wasm_tag{}, x);

                return meta::apply([](auto... chunks) raze_always_inline_lambda {
                    return meta::cat(convert_<ISA, false, Wide, To>(wasm_tag{}, chunks)...);
                }, w);
            }
        }
    }
    else if constexpr (std::is_floating_point_v<From> && std::is_integral_v<To>) {
        if constexpr (sizeof(From) == 4) {
            if constexpr (sizeof(To) == 4) {
                if constexpr (std::is_signed_v<To>) return wasm_i32x4_trunc_sat_f32x4(x);
                else return wasm_u32x4_trunc_sat_f32x4(x);
            }
            else if constexpr (sizeof(To) == 8) {
                return meta::make_tuple(convert_<ISA, Saturated, f64, To>(wasm_tag{}, wasm_f64x2_promote_low_f32x4(x)),
                    convert_<ISA, Saturated, f64, To>(wasm_tag{}, wasm_f64x2_promote_low_f32x4(wasm_i32x4_shuffle(x, x, 2, 3, 2, 3))));
            }
            else {
                if constexpr (std::is_signed_v<To>) return wasm_narrow_32_to_small<Saturated, i32, To>(wasm_i32x4_trunc_sat_f32x4(x));
                else return wasm_narrow_32_to_small<Saturated, u32, To>(wasm_u32x4_trunc_sat_f32x4(x));
            }
        }
        else {
            if constexpr (sizeof(To) == 8) {
                const f64 d0 = wasm_f64x2_extract_lane(x, 0);
                const f64 d1 = wasm_f64x2_extract_lane(x, 1);
                if constexpr (Saturated) {
                    if constexpr (std::is_signed_v<To>) return wasm_i64x2_make(math::saturating_cast<i64>(d0), math::saturating_cast<i64>(d1));
                    else return wasm_u64x2_make(math::saturating_cast<u64>(d0), math::saturating_cast<u64>(d1));
                }
                else {
                    if constexpr (std::is_signed_v<To>) return wasm_i64x2_make(static_cast<i64>(d0), static_cast<i64>(d1));
                    else return wasm_u64x2_make(static_cast<u64>(d0), static_cast<u64>(d1));
                }
            }
            else if constexpr (sizeof(To) == 4) {
                if constexpr (std::is_signed_v<To>) return wasm_i32x4_trunc_sat_f64x2_zero(x);
                else return wasm_u32x4_trunc_sat_f64x2_zero(x);
            }
            else {
                if constexpr (std::is_signed_v<To>) return wasm_narrow_32_to_small<Saturated, i32, To>(wasm_i32x4_trunc_sat_f64x2_zero(x));
                else return wasm_narrow_32_to_small<Saturated, u32, To>(wasm_u32x4_trunc_sat_f64x2_zero(x));
            }
        }
    }
    else {
        if constexpr (sizeof(From) == 4 && sizeof(To) == 8)
            return meta::make_tuple(wasm_f64x2_promote_low_f32x4(x), wasm_f64x2_promote_low_f32x4(wasm_i32x4_shuffle(x, x, 2, 3, 2, 3)));
        else {
            auto dx = x;

            if constexpr (Saturated) {
                const auto fmax = wasm_f64x2_splat(static_cast<f64>(std::numeric_limits<f32>::max()));
                const auto fmin = wasm_f64x2_splat(static_cast<f64>(std::numeric_limits<f32>::lowest()));

                const auto is_ord = wasm_f64x2_eq(dx, dx);
                const auto hi_msk = wasm_v128_and(is_ord, wasm_f64x2_gt(dx, fmax));
                const auto lo_msk = wasm_v128_and(is_ord, wasm_f64x2_lt(dx, fmin));

                dx = wasm_v128_bitselect(fmax, wasm_v128_bitselect(fmin, dx, lo_msk), hi_msk);
            }

            return wasm_f32x4_demote_f64x2_zero(dx);
        }
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
