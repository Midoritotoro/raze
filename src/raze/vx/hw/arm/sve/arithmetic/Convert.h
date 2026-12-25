#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_CONVERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_CONVERT_H_
#include <src/raze/meta/tuple/algorithm/Cat.h>
#include <src/raze/meta/tuple/storage/Apply.h>
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Convert.h>
#include <src/raze/vx/hw/cpu/Convert.h>
#include <limits>
#include <cstring>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <class R, sizetype SrcBytes>
raze_nodiscard raze_always_inline R sve_extract_packed_target(svuint8_t packed) noexcept {
    if constexpr (is_sve_intrin_type_v<R>) return sve_ret<R>(packed);
    else {
        alignas(64) u8 buf[SrcBytes];
        svst1_u8(sve_ptrue<u8>(), buf, packed);

        if constexpr (meta::tuple_like<R>) {
            auto load_chunk = [&] <sizetype I> () raze_always_inline_lambda {
                using Chunk = meta::element_t<I, R>;
                static_assert(is_neon_intrin_type_v<Chunk>);
                return as<Chunk>(vld1q_u8(buf + I * 16));
            };

            return [&] <sizetype... Is> (std::index_sequence<Is...>) raze_always_inline_lambda {
                return meta::make_tuple(load_chunk.template operator()<Is>()...);
            } (std::make_index_sequence<meta::size_v<R>>{});
        }
        else return as<R>(vld1q_u8(buf));
    }
}

template <bool Saturated, arithmetic_type To, class DstReg>
raze_nodiscard raze_always_inline svuint8_t sve_narrow_s32_to_small_bytes(svint32_t v) noexcept {
    if constexpr (sizeof(To) == 2) {
        if constexpr (std::is_signed_v<To>) {
            if constexpr (Saturated) {
                v = svmin_n_s32_x(sve_ptrue<u32>(), v, std::numeric_limits<i16>::max());
                v = svmax_n_s32_x(sve_ptrue<u32>(), v, std::numeric_limits<i16>::min());
            }
            return svreinterpret_u8_s16(svuzp1_s16(svreinterpret_s16_s32(v), svreinterpret_s16_s32(v)));
        }
        else {
            if constexpr (Saturated) {
                v = svmax_n_s32_x(sve_ptrue<u32>(), v, 0);
                v = svmin_n_s32_x(sve_ptrue<u32>(), v, static_cast<i32>(std::numeric_limits<u16>::max()));
            }
            return svreinterpret_u8_u16(svuzp1_u16(svreinterpret_u16_s32(v), svreinterpret_u16_s32(v)));
        }
    }
    else {
        if constexpr (std::is_signed_v<To>) {
            if constexpr (Saturated) {
                v = svmin_n_s32_x(sve_ptrue<u32>(), v, std::numeric_limits<i8>::max());
                v = svmax_n_s32_x(sve_ptrue<u32>(), v, std::numeric_limits<i8>::min());
            }
            const auto n16 = svuzp1_s16(svreinterpret_s16_s32(v), svreinterpret_s16_s32(v));
            return svreinterpret_u8_s8(svuzp1_s8(svreinterpret_s8_s16(n16), svreinterpret_s8_s16(n16)));
        }
        else {
            if constexpr (Saturated) {
                v = svmax_n_s32_x(sve_ptrue<u32>(), v, 0);
                v = svmin_n_s32_x(sve_ptrue<u32>(), v, static_cast<i32>(std::numeric_limits<u8>::max()));
            }
            const auto n16 = svuzp1_u16(svreinterpret_u16_s32(v), svreinterpret_u16_s32(v));
            return svuzp1_u8(svreinterpret_u8_u16(n16), svreinterpret_u8_u16(n16));
        }
    }
}

template <bool Saturated, arithmetic_type To>
raze_nodiscard raze_always_inline svuint8_t sve_narrow_u32_to_small_bytes(svuint32_t v) noexcept {
    if constexpr (sizeof(To) == 2) {
        if constexpr (std::is_signed_v<To>) {
            if constexpr (Saturated) v = svmin_n_u32_x(sve_ptrue<u32>(), v, static_cast<u32>(std::numeric_limits<i16>::max()));
        }
        else {
            if constexpr (Saturated)
                v = svmin_n_u32_x(sve_ptrue<u32>(), v, static_cast<u32>(std::numeric_limits<u16>::max()));
        }
        return svreinterpret_u8_u16(svuzp1_u16(svreinterpret_u16_u32(v), svreinterpret_u16_u32(v)));
    }
    else {
        if constexpr (std::is_signed_v<To>) {
            if constexpr (Saturated)
                v = svmin_n_u32_x(sve_ptrue<u32>(), v, static_cast<u32>(std::numeric_limits<i8>::max()));
        }
        else {
            if constexpr (Saturated)
                v = svmin_n_u32_x(sve_ptrue<u32>(), v, static_cast<u32>(std::numeric_limits<u8>::max()));
        }
        const svuint16_t n16 = svuzp1_u16(svreinterpret_u16_u32(v), svreinterpret_u16_u32(v));
        return svuzp1_u8(svreinterpret_u8_u16(n16), svreinterpret_u8_u16(n16));
    }
}

template <arch::ISA ISA, bool Saturated, arithmetic_type From, arithmetic_type To, sve_intrin_type V>
raze_nodiscard raze_always_inline deduce_convert_return_type<ISA, From, To, V> convert_(armsve_tag, V x) noexcept {
    if constexpr (!RAZE_SVE_FIXED_VLEN) return convert_<ISA, Saturated, From, To>(armneon_tag{}, x);
    
    using R = deduce_convert_return_type<ISA, From, To, V>;
    constexpr sizetype VBytes = sizeof(V);

    if constexpr (std::same_as<From, To>) return as<R>(x);
    else if constexpr (std::is_integral_v<From> && std::is_integral_v<To>) {
        constexpr bool frm_sgn = std::is_signed_v<From>;
        constexpr bool to_sgn  = std::is_signed_v<To>;

        if constexpr (sizeof(From) == sizeof(To)) {
            if constexpr (!Saturated || frm_sgn == to_sgn) return as<R>(x);
            else if constexpr (frm_sgn && !to_sgn) {
                if constexpr (sizeof(From) == 1) return sve_ret<R>(svmax_n_s8_x(sve_ptrue<u8>(), sve_s8(x), 0));
                else if constexpr (sizeof(From) == 2) return sve_ret<R>(svmax_n_s16_x(sve_ptrue<u16>(), sve_s16(x), 0));
                else if constexpr (sizeof(From) == 4) return sve_ret<R>(svmax_n_s32_x(sve_ptrue<u32>(), sve_s32(x), 0));
                else return sve_ret<R>(svmax_n_s64_x(sve_ptrue<u64>(), sve_s64(x), 0));
            }
            else {
                if constexpr (sizeof(From) == 1) return sve_ret<R>(svmin_n_u8_x(sve_ptrue<u8>(), sve_u8(x), static_cast<u8>(std::numeric_limits<i8>::max())));
                else if constexpr (sizeof(From) == 2) return sve_ret<R>(svmin_n_u16_x(sve_ptrue<u16>(), sve_u16(x), static_cast<u16>(std::numeric_limits<i16>::max())));
                else if constexpr (sizeof(From) == 4) return sve_ret<R>(svmin_n_u32_x(sve_ptrue<u32>(), sve_u32(x), static_cast<u32>(std::numeric_limits<i32>::max())));
                else return sve_ret<R>(svmin_n_u64_x(sve_ptrue<u64>(), sve_u64(x), static_cast<u64>(std::numeric_limits<i64>::max())));
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 2) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = sve_s8(x);
                if constexpr (Saturated && !to_sgn)
                    src = svmax_n_s8_x(sve_ptrue<u8>(), src, 0);
                return meta::make_tuple(sve_ret<Reg>(svunpklo_s16(src)), sve_ret<Reg>(svunpkhi_s16(src)));
            }
            else return meta::make_tuple(sve_ret<Reg>(svunpklo_u16(sve_u8(x))), sve_ret<Reg>(svunpkhi_u16(sve_u8(x))));
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 4) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = sve_s8(x);
                if constexpr (Saturated && !to_sgn)
                    src = svmax_n_s8_x(sve_ptrue<u8>(), src, 0);

                const auto w0 = svunpklo_s16(src);
                const auto w1 = svunpkhi_s16(src);

                return meta::make_tuple(sve_ret<Reg>(svunpklo_s32(w0)), sve_ret<Reg>(svunpkhi_s32(w0)),
                    sve_ret<Reg>(svunpklo_s32(w1)), sve_ret<Reg>(svunpkhi_s32(w1)));
            }
            else {
                const auto w0 = svunpklo_u16(sve_u8(x));
                const auto w1 = svunpkhi_u16(sve_u8(x));
                return meta::make_tuple(sve_ret<Reg>(svunpklo_u32(w0)), sve_ret<Reg>(svunpkhi_u32(w0)),
                    sve_ret<Reg>(svunpklo_u32(w1)), sve_ret<Reg>(svunpkhi_u32(w1)));
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = sve_s8(x);
                if constexpr (Saturated && !to_sgn)
                    src = svmax_n_s8_x(sve_ptrue<u8>(), src, 0);

                const auto r32 = convert_<ISA, false, i8, i32>(armsve_tag{}, sve_ret<traits::sve_s8_t>(src));

                auto w = [](auto v) raze_always_inline_lambda {
                    return meta::make_tuple(sve_ret<Reg>(svunpklo_s64(sve_s32(v))), sve_ret<Reg>(svunpkhi_s64(sve_s32(v))));
                };

                return meta::cat(w(meta::get<0>(r32)), w(meta::get<1>(r32)), w(meta::get<2>(r32)), w(meta::get<3>(r32)));
            }
            else {
                const auto r32 = convert_<ISA, false, u8, u32>(armsve_tag{}, sve_ret<traits::sve_u8_t>(sve_u8(x)));

                auto w = [](auto v) raze_always_inline_lambda {
                    return meta::make_tuple(sve_ret<Reg>(svunpklo_u64(sve_u32(v))), sve_ret<Reg>(svunpkhi_u64(sve_u32(v))));
                };
                return meta::cat(w(meta::get<0>(r32)), w(meta::get<1>(r32)), w(meta::get<2>(r32)), w(meta::get<3>(r32)));
            }
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 4) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = sve_s16(x);
                if constexpr (Saturated && !to_sgn)
                    src = svmax_n_s16_x(sve_ptrue<u16>(), src, 0);
                return meta::make_tuple(sve_ret<Reg>(svunpklo_s32(src)), sve_ret<Reg>(svunpkhi_s32(src)));
            }
            else return meta::make_tuple(sve_ret<Reg>(svunpklo_u32(sve_u16(x))), sve_ret<Reg>(svunpkhi_u32(sve_u16(x))));
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = sve_s16(x);
                if constexpr (Saturated && !to_sgn)
                    src = svmax_n_s16_x(sve_ptrue<u16>(), src, 0);

                const auto w0 = svunpklo_s32(src);
                const auto w1 = svunpkhi_s32(src);
                return meta::make_tuple(sve_ret<Reg>(svunpklo_s64(w0)), sve_ret<Reg>(svunpkhi_s64(w0)),
                    sve_ret<Reg>(svunpklo_s64(w1)), sve_ret<Reg>(svunpkhi_s64(w1)));
            }
            else {
                const auto w0 = svunpklo_u32(sve_u16(x));
                const auto w1 = svunpkhi_u32(sve_u16(x));
                return meta::make_tuple(sve_ret<Reg>(svunpklo_u64(w0)), sve_ret<Reg>(svunpkhi_u64(w0)),
                    sve_ret<Reg>(svunpklo_u64(w1)), sve_ret<Reg>(svunpkhi_u64(w1)));
            }
        }
        else if constexpr (sizeof(From) == 4 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = sve_s32(x);
                if constexpr (Saturated && !to_sgn)
                    src = svmax_n_s32_x(sve_ptrue<u32>(), src, 0);
                return meta::make_tuple(sve_ret<Reg>(svunpklo_s64(src)), sve_ret<Reg>(svunpkhi_s64(src)));
            }
            else return meta::make_tuple(sve_ret<Reg>(svunpklo_u64(sve_u32(x))), sve_ret<Reg>(svunpkhi_u64(sve_u32(x))));
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 1) {
            if constexpr (frm_sgn) {
                auto s = sve_s16(x);
                if constexpr (Saturated) {
                    if constexpr (to_sgn) {
                        s = svmin_n_s16_x(sve_ptrue<u16>(), s, std::numeric_limits<i8>::max());
                        s = svmax_n_s16_x(sve_ptrue<u16>(), s, std::numeric_limits<i8>::min());
                    }
                    else {
                        s = svmax_n_s16_x(sve_ptrue<u16>(), s, 0);
                        s = svmin_n_s16_x(sve_ptrue<u16>(), s, static_cast<i16>(std::numeric_limits<u8>::max()));
                    }
                }

                return sve_extract_packed_target<R, VBytes>(svreinterpret_u8_s8(svuzp1_s8(svreinterpret_s8_s16(s), svreinterpret_s8_s16(s))));
            }
            else {
                auto u = sve_u16(x);

                if constexpr (Saturated) {
                    constexpr u16 lim = to_sgn ? static_cast<u16>(std::numeric_limits<i8>::max()) : std::numeric_limits<u8>::max();
                    u = svmin_n_u16_x(sve_ptrue<u16>(), u, lim);
                }

                return sve_extract_packed_target<R, VBytes>(svuzp1_u8(svreinterpret_u8_u16(u), svreinterpret_u8_u16(u)));
            }
        }
        else if constexpr (sizeof(From) == 4 && sizeof(To) <= 2) {
            svuint8_t packed;
            
            if constexpr (frm_sgn) packed = sve_narrow_s32_to_small_bytes<Saturated, To, void>(sve_s32(x));
            else packed = sve_narrow_u32_to_small_bytes<Saturated, To>(sve_u32(x));

            return sve_extract_packed_target<R, VBytes>(packed);
        }
        else if constexpr (sizeof(From) == 8 && sizeof(To) == 4) {
            if constexpr (frm_sgn) {
                svint64_t s = sve_s64(x);
                if constexpr (Saturated) {
                    if constexpr (to_sgn) {
                        s = svmin_n_s64_x(sve_ptrue<u64>(), s, std::numeric_limits<i32>::max());
                        s = svmax_n_s64_x(sve_ptrue<u64>(), s, std::numeric_limits<i32>::min());
                    }
                    else {
                        s = svmax_n_s64_x(sve_ptrue<u64>(), s, 0);
                        s = svmin_n_s64_x(sve_ptrue<u64>(), s, static_cast<i64>(std::numeric_limits<u32>::max()));
                    }
                }

                return sve_extract_packed_target<R, VBytes>(svreinterpret_u8_s32(svuzp1_s32(
                    svreinterpret_s32_s64(s), svreinterpret_s32_s64(s))));
            }
            else {
                auto u = sve_u64(x);

                if constexpr (Saturated) {
                    constexpr u64 lim = to_sgn ? static_cast<u64>(std::numeric_limits<i32>::max()) : std::numeric_limits<u32>::max();
                    u = svmin_n_u64_x(sve_ptrue<u64>(), u, lim);
                }

                return sve_extract_packed_target<R, VBytes>(svreinterpret_u8_u32(svuzp1_u32(
                    svreinterpret_u32_u64(u), svreinterpret_u32_u64(u))));
            }
        }
        else {
            if constexpr (frm_sgn) {
                auto s = sve_s64(x);

                if constexpr (Saturated) {
                    if constexpr (!to_sgn) {
                        s = svmax_n_s64_x(sve_ptrue<u64>(), s, 0);
                        s = svmin_n_s64_x(sve_ptrue<u64>(), s, static_cast<i64>(std::numeric_limits<u32>::max()));
                    }
                    else {
                        s = svmin_n_s64_x(sve_ptrue<u64>(), s, std::numeric_limits<i32>::max());
                        s = svmax_n_s64_x(sve_ptrue<u64>(), s, std::numeric_limits<i32>::min());
                    }
                }

                const auto s32 = svuzp1_s32(svreinterpret_s32_s64(s), svreinterpret_s32_s64(s));
                svuint8_t packed;
                
                if constexpr (Saturated && !to_sgn) packed = sve_narrow_u32_to_small_bytes<true, To>(svreinterpret_u32_s32(s32));
                else packed = sve_narrow_s32_to_small_bytes<Saturated, To, void>(s32);

                return sve_extract_packed_target<R, VBytes>(packed);
            }
            else {
                auto u = sve_u64(x);

                if constexpr (Saturated)
                    u = svmin_n_u64_x(sve_ptrue<u64>(), u, static_cast<u64>(std::numeric_limits<u32>::max()));

                const auto u32v = svuzp1_u32(svreinterpret_u32_u64(u), svreinterpret_u32_u64(u));
                return sve_extract_packed_target<R, VBytes>(sve_narrow_u32_to_small_bytes<Saturated, To>(u32v));
            }
        }
    }
    else if constexpr (std::is_integral_v<From> && std::is_floating_point_v<To>) {
        if constexpr (sizeof(To) == 4) {
            if constexpr (sizeof(From) == 4) {
                if constexpr (std::is_signed_v<From>) return sve_ret<R>(svcvt_f32_s32_x(sve_ptrue<u32>(), sve_s32(x)));
                else return sve_ret<R>(svcvt_f32_u32_x(sve_ptrue<u32>(), sve_u32(x)));
            }
            else if constexpr (sizeof(From) == 8) {
                svfloat32_t even;

                if constexpr (std::is_signed_v<From>) even = svcvt_f32_s64_x(sve_ptrue<u64>(), sve_s64(x));
                else even = svcvt_f32_u64_x(sve_ptrue<u64>(), sve_u64(x));

                return sve_extract_packed_target<R, VBytes>(svreinterpret_u8_f32(svuzp1_f32(even, even)));
            }
            else {
                using Wide = std::conditional_t<std::is_signed_v<From>, i32, u32>;
                const auto w = convert_<ISA, false, From, Wide>(armsve_tag{}, x);

                return meta::apply([](auto... chunks) raze_always_inline_lambda {
                    return meta::make_tuple(convert_<ISA, false, Wide, To>(armsve_tag{}, chunks)...);
                }, w);
            }
        }
        else {
            if constexpr (sizeof(From) == 8) {
                if constexpr (std::is_signed_v<From>) return sve_ret<R>(svcvt_f64_s64_x(sve_ptrue<u64>(), sve_s64(x)));
                else return sve_ret<R>(svcvt_f64_u64_x(sve_ptrue<u64>(), sve_u64(x)));
            }
            else {
                using Wide = std::conditional_t<std::is_signed_v<From>, i64, u64>;
                const auto w = convert_<ISA, false, From, Wide>(armsve_tag{}, x);

                return meta::apply([](auto... chunks) raze_always_inline_lambda {
                    return meta::make_tuple(convert_<ISA, false, Wide, To>(armsve_tag{}, chunks)...);
                }, w);
            }
        }
    }
    else if constexpr (std::is_floating_point_v<From> && std::is_integral_v<To>) {
        if constexpr (sizeof(From) == 4) {
            const auto fx = sve_f32(x);

            if constexpr (sizeof(To) == 4) {
                if constexpr (std::is_signed_v<To>) return sve_ret<R>(svcvt_s32_f32_x(sve_ptrue<u32>(), fx));
                else return sve_ret<R>(svcvt_u32_f32_x(sve_ptrue<u32>(), fx));
            }
            else if constexpr (sizeof(To) == 8) {
                using Reg = meta::element_t<0, R>;
                const svfloat32_t lo_z = svzip1_f32(fx, fx);
                const svfloat32_t hi_z = svzip2_f32(fx, fx);

                if constexpr (std::is_signed_v<To>) return meta::make_tuple(sve_ret<Reg>(svcvt_s64_f32_x(sve_ptrue<u64>(), lo_z)), sve_ret<Reg>(svcvt_s64_f32_x(sve_ptrue<u64>(), hi_z)));
                else return meta::make_tuple(sve_ret<Reg>(svcvt_u64_f32_x(sve_ptrue<u64>(), lo_z)), sve_ret<Reg>(svcvt_u64_f32_x(sve_ptrue<u64>(), hi_z)));
            }
            else {
                if constexpr (std::is_signed_v<To>) return sve_extract_packed_target<R, VBytes>(sve_narrow_s32_to_small_bytes<Saturated, To, void>(svcvt_s32_f32_x(sve_ptrue<u32>(), fx)));
                else return sve_extract_packed_target<R, VBytes>(sve_narrow_u32_to_small_bytes<Saturated, To>(svcvt_u32_f32_x(sve_ptrue<u32>(), fx)));
            }
        }
        else {
            const auto dx = sve_f64(x);

            if constexpr (sizeof(To) == 8) {
                if constexpr (std::is_signed_v<To>) return sve_ret<R>(svcvt_s64_f64_x(sve_ptrue<u64>(), dx));
                else return sve_ret<R>(svcvt_u64_f64_x(sve_ptrue<u64>(), dx));
            }
            else if constexpr (sizeof(To) == 4) {
                if constexpr (std::is_signed_v<To>) {
                    const svint32_t s32e = svcvt_s32_f64_x(sve_ptrue<u64>(), dx);
                    return sve_extract_packed_target<R, VBytes>(svreinterpret_u8_s32(svuzp1_s32(s32e, s32e)));
                }
                else {
                    const svuint32_t u32e = svcvt_u32_f64_x(sve_ptrue<u64>(), dx);
                    return sve_extract_packed_target<R, VBytes>(svreinterpret_u8_u32(svuzp1_u32(u32e, u32e)));
                }
            }
            else {
                if constexpr (std::is_signed_v<To>) {
                    const svint32_t s32e = svcvt_s32_f64_x(sve_ptrue<u64>(), dx);
                    const svint32_t s32p = svuzp1_s32(s32e, s32e);
                    return sve_extract_packed_target<R, VBytes>(sve_narrow_s32_to_small_bytes<Saturated, To, void>(s32p));
                }
                else {
                    const svuint32_t u32e = svcvt_u32_f64_x(sve_ptrue<u64>(), dx);
                    const svuint32_t u32p = svuzp1_u32(u32e, u32e);
                    return sve_extract_packed_target<R, VBytes>(sve_narrow_u32_to_small_bytes<Saturated, To>(u32p));
                }
            }
        }
    }
    else {
        if constexpr (sizeof(From) == 4 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;
            const auto fx = sve_f32(x);

            return meta::make_tuple(sve_ret<Reg>(svcvt_f64_f32_x(sve_ptrue<u64>(), svzip1_f32(fx, fx))),
                sve_ret<Reg>(svcvt_f64_f32_x(sve_ptrue<u64>(), svzip2_f32(fx, fx))));
        }
        else {
            auto dx = sve_f64(x);

            if constexpr (Saturated) {
                const auto pg = sve_ptrue<u64>();
                const auto ord = svcmpuo_f64(pg, dx, dx);
                const auto not_nan = svnot_b_z(pg, ord);
                const auto hi_m = svcmpgt_n_f64(not_nan, dx, static_cast<f64>(std::numeric_limits<f32>::max()));
                const auto lo_m = svcmplt_n_f64(not_nan, dx, static_cast<f64>(std::numeric_limits<f32>::lowest()));
                dx = svsel_f64(hi_m, svdup_n_f64(static_cast<f64>(std::numeric_limits<f32>::max())), dx);
                dx = svsel_f64(lo_m, svdup_n_f64(static_cast<f64>(std::numeric_limits<f32>::lowest())), dx);
            }

            const auto even = svcvt_f32_f64_x(sve_ptrue<u64>(), dx);
            return sve_extract_packed_target<R, VBytes>(svreinterpret_u8_f32(svuzp1_f32(even, even)));
        }
    }
}

template <arch::ISA ISA, bool Saturated, arithmetic_type From, arithmetic_type To, sve_sizeless_type V>
    requires (sizeof(From) == sizeof(To))
raze_nodiscard raze_always_inline vla_raw_simd_t<To> convert_(armsve_tag, V x) noexcept {
    using R = vla_raw_simd_t<To>;
    const svbool_t pg = sve_vla_ptrue<From>();

    if constexpr (std::same_as<From, To>) return sve_ret<R>(x);
    else if constexpr (std::is_integral_v<From> && std::is_integral_v<To>) {
        constexpr bool frm_sgn = std::is_signed_v<From>;
        constexpr bool to_sgn  = std::is_signed_v<To>;

        if constexpr (!Saturated || frm_sgn == to_sgn) return sve_ret<R>(x);
        else if constexpr (frm_sgn && !to_sgn) {
            if constexpr (sizeof(From) == 1) return sve_ret<R>(svmax_n_s8_x(pg, sve_s8(x), 0));
            else if constexpr (sizeof(From) == 2) return sve_ret<R>(svmax_n_s16_x(pg, sve_s16(x), 0));
            else if constexpr (sizeof(From) == 4) return sve_ret<R>(svmax_n_s32_x(pg, sve_s32(x), 0));
            else return sve_ret<R>(svmax_n_s64_x(pg, sve_s64(x), 0));
        }
        else {
            if constexpr (sizeof(From) == 1) return sve_ret<R>(svmin_n_u8_x(pg, sve_u8(x), static_cast<std::uint8_t>(std::numeric_limits<i8>::max())));
            else if constexpr (sizeof(From) == 2) return sve_ret<R>(svmin_n_u16_x(pg, sve_u16(x), static_cast<std::uint16_t>(std::numeric_limits<i16>::max())));
            else if constexpr (sizeof(From) == 4) return sve_ret<R>(svmin_n_u32_x(pg, sve_u32(x), static_cast<std::uint32_t>(std::numeric_limits<i32>::max())));
            else return sve_ret<R>(svmin_n_u64_x(pg, sve_u64(x), static_cast<std::uint64_t>(std::numeric_limits<i64>::max())));
        }
    }
    else if constexpr (std::is_integral_v<From> && std::is_floating_point_v<To>) {
        if constexpr (sizeof(To) == 4) {
            if constexpr (std::is_signed_v<From>) return sve_ret<R>(svcvt_f32_s32_x(pg, sve_s32(x)));
            else return sve_ret<R>(svcvt_f32_u32_x(pg, sve_u32(x)));
        }
        else {
            if constexpr (std::is_signed_v<From>) return sve_ret<R>(svcvt_f64_s64_x(pg, sve_s64(x)));
            else return sve_ret<R>(svcvt_f64_u64_x(pg, sve_u64(x)));
        }
    }
    else {
        if constexpr (sizeof(From) == 4) {
            const svfloat32_t fx = sve_f32(x);
            if constexpr (std::is_signed_v<To>) {
                auto iv = svcvt_s32_f32_x(pg, fx);
                if constexpr (Saturated) iv = svsel_s32(svcmpuo_f32(pg, fx, fx), svdup_n_s32(0), iv);
                return sve_ret<R>(iv);
            }
            else {
                auto uv = svcvt_u32_f32_x(pg, fx);
                if constexpr (Saturated) uv = svsel_u32(svcmpuo_f32(pg, fx, fx), svdup_n_u32(0u), uv);
                return sve_ret<R>(uv);
            }
        }
        else {
            const svfloat64_t dx = sve_f64(x);
            if constexpr (std::is_signed_v<To>) {
                auto iv = svcvt_s64_f64_x(pg, dx);
                if constexpr (Saturated) iv = svsel_s64(svcmpuo_f64(pg, dx, dx), svdup_n_s64(0), iv);
                return sve_ret<R>(iv);
            }
            else {
                auto uv = svcvt_u64_f64_x(pg, dx);
                if constexpr (Saturated) uv = svsel_u64(svcmpuo_f64(pg, dx, dx), svdup_n_u64(0ull), uv);
                return sve_ret<R>(uv);
            }
        }
    }
}

#if RAZE_SVE_FIXED_VLEN
template <arch::ISA ISA, bool Saturated, arithmetic_type From, arithmetic_type To, neon_intrin_type V>
raze_nodiscard raze_always_inline deduce_convert_return_type<ISA, From, To, V> convert_(armsve_tag, V x) noexcept
    requires (!neon_convert_ret_is_neon_<deduce_convert_return_type<ISA, From, To, V>>())
{
    alignas(64) From buf[16 / sizeof(From)];
    vst1q_u8(reinterpret_cast<uint8_t*>(buf), neon_u8(x));

    const traits::sve_u8_t s = svld1_u8(svptrue_pat_b8(SV_VL16), reinterpret_cast<const uint8_t*>(buf));
    using R = deduce_convert_return_type<ISA, From, To, V>;
    constexpr sizetype total_bytes = (16 / sizeof(From)) * sizeof(To);

    if constexpr (sizeof(From) == 4 && sizeof(To) == 8 && std::is_floating_point_v<From> && std::is_floating_point_v<To>) {
        const svfloat32_t fx = sve_f32(s);
        return sve_ret<R>(svcvt_f64_f32_x(sve_ptrue<u64>(), svzip1_f32(fx, fx)));
    }
    else {
        const auto full = convert_<ISA, Saturated, From, To>(armsve_tag{}, s);

        if constexpr (meta::tuple_like<decltype(full)> && !meta::tuple_like<R>) return as<R>(meta::get<0>(full));
        else if constexpr (meta::tuple_like<decltype(full)> && meta::tuple_like<R>) {
            static_assert(meta::size_v<R> <= meta::size_v<decltype(full)>);
            return [&] <sizetype... Is> (std::index_sequence<Is...>) raze_always_inline_lambda {
                return meta::make_tuple(as<meta::element_t<Is, R>>(meta::get<Is>(full))...);
            }(std::make_index_sequence<meta::size_v<R>>{});
        }
        else {
            static_assert(total_bytes > 0);
            return as<R>(full);
        }
    }
}
#endif // RAZE_SVE_FIXED_VLEN

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
