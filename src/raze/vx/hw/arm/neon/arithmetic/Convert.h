#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_CONVERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_CONVERT_H_
#include <src/raze/meta/tuple/algorithm/Cat.h>
#include <src/raze/meta/tuple/storage/Apply.h>
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Convert.h>
#include <limits>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class R>
consteval bool neon_convert_ret_is_neon_() noexcept {
    if constexpr (meta::tuple_like<R>) return is_neon_intrin_type_v<meta::element_t<0, R>>;
    else return is_neon_intrin_type_v<R>;
}

template <bool Saturated, arithmetic_type From, arithmetic_type To, class DstReg>
raze_nodiscard raze_always_inline DstReg neon_narrow_32_to_small(int32x4_t v) noexcept {
    if constexpr (sizeof(To) == 2) {
        if constexpr (std::is_signed_v<To>) {
            if constexpr (Saturated) return as<DstReg>(vcombine_s16(vqmovn_s32(v), vqmovn_s32(v)));
            else return as<DstReg>(vcombine_s16(vmovn_s32(v), vmovn_s32(v)));
        }
        else {
            if constexpr (Saturated) return as<DstReg>(vcombine_u16(vqmovun_s32(v), vqmovun_s32(v)));
            else return as<DstReg>(vcombine_u16(vmovn_u32(vreinterpretq_u32_s32(v)), vmovn_u32(vreinterpretq_u32_s32(v))));
        }
    }
    else {
        if constexpr (std::is_signed_v<To>) {
            if constexpr (Saturated) return as<DstReg>(vcombine_s8(vqmovn_s16(vcombine_s16(vqmovn_s32(v), vqmovn_s32(v))), vqmovn_s16(vcombine_s16(vqmovn_s32(v), vqmovn_s32(v)))));
            else return as<DstReg>(vcombine_s8(vmovn_s16(vcombine_s16(vmovn_s32(v), vmovn_s32(v))), vmovn_s16(vcombine_s16(vmovn_s32(v), vmovn_s32(v)))));
        }
        else {
            if constexpr (Saturated) return as<DstReg>(vcombine_u8(vqmovn_u16(vcombine_u16(vqmovun_s32(v), vqmovun_s32(v))), vqmovn_u16(vcombine_u16(vqmovun_s32(v), vqmovun_s32(v)))));
            else {
                const auto n8 = vmovn_u16(vcombine_u16(vmovn_u32(vreinterpretq_u32_s32(v)), vmovn_u32(vreinterpretq_u32_s32(v))));
                return as<DstReg>(vcombine_u8(n8, n8));
            }
        }
    }
}

template <bool Saturated, arithmetic_type From, arithmetic_type To, class DstReg>
raze_nodiscard raze_always_inline DstReg neon_narrow_u32_to_small(uint32x4_t v) noexcept {
    if constexpr (sizeof(To) == 2) {
        if constexpr (std::is_signed_v<To>) {
            if constexpr (Saturated) {
                const auto cl = vminq_u32(v, vdupq_n_u32(static_cast<u32>(std::numeric_limits<i16>::max())));
                return as<DstReg>(vcombine_u16(vmovn_u32(cl), vmovn_u32(cl)));
            }
            else return as<DstReg>(vcombine_u16(vmovn_u32(v), vmovn_u32(v)));
        }
        else {
            if constexpr (Saturated) return as<DstReg>(vcombine_u16(vqmovn_u32(v), vqmovn_u32(v)));
            else return as<DstReg>(vcombine_u16(vmovn_u32(v), vmovn_u32(v)));
        }
    }
    else {
        if constexpr (std::is_signed_v<To>) {
            if constexpr (Saturated) {
                const auto cl = vminq_u32(v, vdupq_n_u32(static_cast<u32>(std::numeric_limits<i8>::max())));
                return as<DstReg>(vcombine_u8(vmovn_u16(vcombine_u16(vmovn_u32(cl), vmovn_u32(cl))), vmovn_u16(vcombine_u16(vmovn_u32(cl), vmovn_u32(cl)))));
            }
            else return as<DstReg>(vcombine_u8(vmovn_u16(vcombine_u16(vmovn_u32(v), vmovn_u32(v))), vmovn_u16(vcombine_u16(vmovn_u32(v), vmovn_u32(v)))));
        }
        else {
            if constexpr (Saturated) return as<DstReg>(vcombine_u8(vqmovn_u16(vcombine_u16(vqmovn_u32(v), vqmovn_u32(v))), vqmovn_u16(vcombine_u16(vqmovn_u32(v), vqmovn_u32(v)))));
            else return as<DstReg>(vcombine_u8(vmovn_u16(vcombine_u16(vmovn_u32(v), vmovn_u32(v))), vmovn_u16(vcombine_u16(vmovn_u32(v), vmovn_u32(v)))));
        }
    }
}

template <arch::ISA ISA, bool Saturated, arithmetic_type From, arithmetic_type To, neon_intrin_type V>
    requires (neon_convert_ret_is_neon_<deduce_convert_return_type<ISA, From, To, V>>())
raze_nodiscard raze_always_inline deduce_convert_return_type<ISA, From, To, V> convert_(armneon_tag, V x) noexcept {
    using R = deduce_convert_return_type<ISA, From, To, V>;

    if constexpr (std::same_as<From, To>) return as<R>(x);
    else if constexpr (std::is_integral_v<From> && std::is_integral_v<To>) {
        constexpr bool frm_sgn = std::is_signed_v<From>;
        constexpr bool to_sgn = std::is_signed_v<To>;

        if constexpr (sizeof(From) == sizeof(To)) {
            if constexpr (!Saturated || frm_sgn == to_sgn) return as<R>(x);
            else if constexpr (frm_sgn && !to_sgn) {
                if constexpr (sizeof(From) == 1) return as<R>(vmaxq_s8(neon_s8(x), vdupq_n_s8(0)));
                else if constexpr (sizeof(From) == 2) return as<R>(vmaxq_s16(neon_s16(x), vdupq_n_s16(0)));
                else if constexpr (sizeof(From) == 4) return as<R>(vmaxq_s32(neon_s32(x), vdupq_n_s32(0)));
                else {
                    const auto s = neon_s64(x);
                    return as<R>(vbslq_s64(vcltzq_s64(s), vdupq_n_s64(0), s));
                }
            }
            else {
                if constexpr (sizeof(From) == 1) return as<R>(vminq_u8(neon_u8(x), vdupq_n_u8(static_cast<u8>(std::numeric_limits<i8>::max()))));
                else if constexpr (sizeof(From) == 2) return as<R>(vminq_u16(neon_u16(x), vdupq_n_u16(static_cast<u16>(std::numeric_limits<i16>::max()))));
                else if constexpr (sizeof(From) == 4) return as<R>(vminq_u32(neon_u32(x), vdupq_n_u32(static_cast<u32>(std::numeric_limits<i32>::max()))));
                else {
                    const auto u = neon_u64(x);
                    const auto mx = vdupq_n_u64(static_cast<u64>(std::numeric_limits<i64>::max()));
                    return as<R>(vbslq_u64(vcgtq_u64(u, mx), mx, u));
                }
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 2) {
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                if constexpr (Saturated && !to_sgn) {
                    const auto src = vmaxq_s8(neon_s8(x), vdupq_n_s8(0));
                    return meta::make_tuple(as<Reg>(vmovl_s8(vget_low_s8(src))), as<Reg>(vmovl_high_s8(src)));
                }
                else return meta::make_tuple(as<Reg>(vmovl_s8(vget_low_s8(neon_s8(x)))), as<Reg>(vmovl_high_s8(neon_s8(x))));
            }
            else return meta::make_tuple(as<Reg>(vmovl_u8(vget_low_u8(neon_u8(x)))), as<Reg>(vmovl_high_u8(neon_u8(x))));
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 4) {
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                auto src = neon_s8(x);
                if constexpr (Saturated && !to_sgn) src = vmaxq_s8(src, vdupq_n_s8(0));
                const auto w0 = vmovl_s8(vget_low_s8(src));
                const auto w1 = vmovl_high_s8(src);
                return meta::make_tuple(
                    as<Reg>(vmovl_s16(vget_low_s16(w0))), as<Reg>(vmovl_high_s16(w0)),
                    as<Reg>(vmovl_s16(vget_low_s16(w1))), as<Reg>(vmovl_high_s16(w1)));
            }
            else {
                const auto w0 = vmovl_u8(vget_low_u8(neon_u8(x)));
                const auto w1 = vmovl_high_u8(neon_u8(x));
                return meta::make_tuple(
                    as<Reg>(vmovl_u16(vget_low_u16(w0))), as<Reg>(vmovl_high_u16(w0)),
                    as<Reg>(vmovl_u16(vget_low_u16(w1))), as<Reg>(vmovl_high_u16(w1)));
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                auto src = neon_s8(x);
                if constexpr (Saturated && !to_sgn) src = vmaxq_s8(src, vdupq_n_s8(0));
                const auto r32 = convert_<ISA, false, i8, i32>(armneon_tag{}, src);
                auto w = [](int32x4_t v) raze_always_inline_lambda{
                    return meta::make_tuple(as<Reg>(vmovl_s32(vget_low_s32(v))), as<Reg>(vmovl_high_s32(v)));
                };
                return meta::cat(w(as<int32x4_t>(meta::get<0>(r32))), w(as<int32x4_t>(meta::get<1>(r32))),
                    w(as<int32x4_t>(meta::get<2>(r32))), w(as<int32x4_t>(meta::get<3>(r32))));
            }
            else {
                const auto r32 = convert_<ISA, false, u8, u32>(armneon_tag{}, neon_u8(x));
                auto w = [](uint32x4_t v) raze_always_inline_lambda{
                    return meta::make_tuple(as<Reg>(vmovl_u32(vget_low_u32(v))), as<Reg>(vmovl_high_u32(v)));
                };
                return meta::cat(w(as<uint32x4_t>(meta::get<0>(r32))), w(as<uint32x4_t>(meta::get<1>(r32))),
                    w(as<uint32x4_t>(meta::get<2>(r32))), w(as<uint32x4_t>(meta::get<3>(r32))));
            }
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 4) {
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                if constexpr (Saturated && !to_sgn) {
                    const auto src = vmaxq_s16(neon_s16(x), vdupq_n_s16(0));
                    return meta::make_tuple(as<Reg>(vmovl_s16(vget_low_s16(src))), as<Reg>(vmovl_high_s16(src)));
                }
                else return meta::make_tuple(as<Reg>(vmovl_s16(vget_low_s16(neon_s16(x)))), as<Reg>(vmovl_high_s16(neon_s16(x))));
            }
            else return meta::make_tuple(as<Reg>(vmovl_u16(vget_low_u16(neon_u16(x)))), as<Reg>(vmovl_high_u16(neon_u16(x))));
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                auto src = neon_s16(x);
                if constexpr (Saturated && !to_sgn) src = vmaxq_s16(src, vdupq_n_s16(0));
                const auto w0 = vmovl_s16(vget_low_s16(src));
                const auto w1 = vmovl_high_s16(src);
                return meta::make_tuple(
                    as<Reg>(vmovl_s32(vget_low_s32(w0))), as<Reg>(vmovl_high_s32(w0)),
                    as<Reg>(vmovl_s32(vget_low_s32(w1))), as<Reg>(vmovl_high_s32(w1)));
            }
            else {
                const auto w0 = vmovl_u16(vget_low_u16(neon_u16(x)));
                const auto w1 = vmovl_high_u16(neon_u16(x));
                return meta::make_tuple(
                    as<Reg>(vmovl_u32(vget_low_u32(w0))), as<Reg>(vmovl_high_u32(w0)),
                    as<Reg>(vmovl_u32(vget_low_u32(w1))), as<Reg>(vmovl_high_u32(w1)));
            }
        }
        else if constexpr (sizeof(From) == 4 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;
            if constexpr (frm_sgn) {
                if constexpr (Saturated && !to_sgn) {
                    const auto src = vmaxq_s32(neon_s32(x), vdupq_n_s32(0));
                    return meta::make_tuple(as<Reg>(vmovl_s32(vget_low_s32(src))), as<Reg>(vmovl_high_s32(src)));
                }
                else return meta::make_tuple(as<Reg>(vmovl_s32(vget_low_s32(neon_s32(x)))), as<Reg>(vmovl_high_s32(neon_s32(x))));
            }
            else return meta::make_tuple(as<Reg>(vmovl_u32(vget_low_u32(neon_u32(x)))), as<Reg>(vmovl_high_u32(neon_u32(x))));
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 1) {
            if constexpr (frm_sgn && to_sgn) {
                if constexpr (Saturated) return as<R>(vcombine_s8(vqmovn_s16(neon_s16(x)), vqmovn_s16(neon_s16(x))));
                else return as<R>(vcombine_s8(vmovn_s16(neon_s16(x)), vmovn_s16(neon_s16(x))));
            }
            else if constexpr (!frm_sgn && !to_sgn) {
                if constexpr (Saturated) return as<R>(vcombine_u8(vqmovn_u16(neon_u16(x)), vqmovn_u16(neon_u16(x))));
                else return as<R>(vcombine_u8(vmovn_u16(neon_u16(x)), vmovn_u16(neon_u16(x))));
            }
            else if constexpr (frm_sgn && !to_sgn) {
                if constexpr (Saturated) return as<R>(vcombine_u8(vqmovun_s16(neon_s16(x)), vqmovun_s16(neon_s16(x))));
                else return as<R>(vcombine_u8(vmovn_u16(neon_u16(x)), vmovn_u16(neon_u16(x))));
            }
            else {
                if constexpr (Saturated) {
                    const auto cl = vminq_u16(neon_u16(x), vdupq_n_u16(static_cast<u16>(std::numeric_limits<i8>::max())));
                    return as<R>(vcombine_u8(vmovn_u16(cl), vmovn_u16(cl)));
                }
                else return as<R>(vcombine_u8(vmovn_u16(neon_u16(x)), vmovn_u16(neon_u16(x))));
            }
        }
        else if constexpr (sizeof(From) == 4 && sizeof(To) <= 2) {
            if constexpr (frm_sgn) return neon_narrow_32_to_small<Saturated, From, To, R>(neon_s32(x));
            else return neon_narrow_u32_to_small<Saturated, From, To, R>(neon_u32(x));
        }
        else if constexpr (sizeof(From) == 8 && sizeof(To) == 4) {
            if constexpr (frm_sgn && to_sgn) {
                if constexpr (Saturated) return as<R>(vcombine_s32(vqmovn_s64(neon_s64(x)), vqmovn_s64(neon_s64(x))));
                else return as<R>(vcombine_s32(vmovn_s64(neon_s64(x)), vmovn_s64(neon_s64(x))));
            }
            else if constexpr (!frm_sgn && !to_sgn) {
                if constexpr (Saturated) return as<R>(vcombine_u32(vqmovn_u64(neon_u64(x)), vqmovn_u64(neon_u64(x))));
                else return as<R>(vcombine_u32(vmovn_u64(neon_u64(x)), vmovn_u64(neon_u64(x))));
            }
            else if constexpr (frm_sgn && !to_sgn) {
                if constexpr (Saturated) return as<R>(vcombine_u32(vqmovun_s64(neon_s64(x)), vqmovun_s64(neon_s64(x))));
                else return as<R>(vcombine_u32(vmovn_u64(neon_u64(x)), vmovn_u64(neon_u64(x))));
            }
            else {
                if constexpr (Saturated) {
                    const auto u = neon_u64(x);
                    const auto mx = vdupq_n_u64(static_cast<u64>(std::numeric_limits<i32>::max()));
                    const auto ux = vbslq_u64(vcgtq_u64(u, mx), mx, u);
                    return as<R>(vcombine_u32(vmovn_u64(ux), vmovn_u64(ux)));
                }
                else return as<R>(vcombine_u32(vmovn_u64(neon_u64(x)), vmovn_u64(neon_u64(x))));
            }
        }
        else {
            if constexpr (frm_sgn && !to_sgn) {
                if constexpr (Saturated) return neon_narrow_u32_to_small<true, u32, To, R>(vcombine_u32(vqmovun_s64(neon_s64(x)), vqmovun_s64(neon_s64(x))));
                else return neon_narrow_u32_to_small<false, u32, To, R>(vcombine_u32(vmovn_u64(neon_u64(x)), vmovn_u64(neon_u64(x))));
            }
            else if constexpr (frm_sgn) {
                if constexpr (Saturated) return neon_narrow_32_to_small<true, i32, To, R>(vcombine_s32(vqmovn_s64(neon_s64(x)), vqmovn_s64(neon_s64(x))));
                else return neon_narrow_32_to_small<false, i32, To, R>(vcombine_s32(vmovn_s64(neon_s64(x)), vmovn_s64(neon_s64(x))));
            }
            else {
                if constexpr (Saturated) return neon_narrow_u32_to_small<true, u32, To, R>(vcombine_u32(vqmovn_u64(neon_u64(x)), vqmovn_u64(neon_u64(x))));
                else return neon_narrow_u32_to_small<false, u32, To, R>(vcombine_u32(vmovn_u64(neon_u64(x)), vmovn_u64(neon_u64(x))));
            }
        }
    }
    else if constexpr (std::is_integral_v<From> && std::is_floating_point_v<To>) {
        if constexpr (sizeof(To) == 4) {
            if constexpr (sizeof(From) == 4) {
                if constexpr (std::is_signed_v<From>) return as<R>(vcvtq_f32_s32(neon_s32(x)));
                else return as<R>(vcvtq_f32_u32(neon_u32(x)));
            }
            else if constexpr (sizeof(From) == 8) {
                if constexpr (std::is_signed_v<From>) {
                    const auto sx = neon_s64(x);
                    return as<R>(vcombine_f32(vset_lane_f32(static_cast<f32>(vgetq_lane_s64(sx, 1)), vdup_n_f32(static_cast<f32>(vgetq_lane_s64(sx, 0))), 1), vdup_n_f32(0.0f)));
                }
                else {
                    const auto ux = neon_u64(x);
                    return as<R>(vcombine_f32(vset_lane_f32(static_cast<f32>(vgetq_lane_u64(ux, 1)), vdup_n_f32(static_cast<f32>(vgetq_lane_u64(ux, 0))), 1), vdup_n_f32(0.0f)));
                }
            }
            else {
                using Wide = std::conditional_t<std::is_signed_v<From>, i32, u32>;
                return meta::apply([](auto... chunks) raze_always_inline_lambda{
                    return meta::make_tuple(convert_<ISA, false, Wide, To>(armneon_tag{}, chunks)...);
                    }, convert_<ISA, false, From, Wide>(armneon_tag{}, x));
            }
        }
        else {
            if constexpr (sizeof(From) == 8) {
                if constexpr (std::is_signed_v<From>) return as<R>(vcvtq_f64_s64(neon_s64(x)));
                else return as<R>(vcvtq_f64_u64(neon_u64(x)));
            }
            else {
                using Wide = std::conditional_t<std::is_signed_v<From>, i64, u64>;
                return meta::apply([](auto... chunks) raze_always_inline_lambda{
                    return meta::make_tuple(convert_<ISA, false, Wide, To>(armneon_tag{}, chunks)...);
                    }, convert_<ISA, false, From, Wide>(armneon_tag{}, x));
            }
        }
    }
    else if constexpr (std::is_floating_point_v<From> && std::is_integral_v<To>) {
        if constexpr (sizeof(From) == 4) {
            const auto fx = neon_f32(x);
            if constexpr (sizeof(To) == 4) {
                if constexpr (std::is_signed_v<To>) return as<R>(vcvtq_s32_f32(fx));
                else return as<R>(vcvtq_u32_f32(fx));
            }
            else if constexpr (sizeof(To) == 8) {
                using Reg = meta::element_t<0, R>;
                const auto d0 = vcvt_f64_f32(vget_low_f32(fx));
                const auto d1 = vcvt_high_f64_f32(fx);
                if constexpr (std::is_signed_v<To>) return meta::make_tuple(as<Reg>(vcvtq_s64_f64(d0)), as<Reg>(vcvtq_s64_f64(d1)));
                else return meta::make_tuple(as<Reg>(vcvtq_u64_f64(d0)), as<Reg>(vcvtq_u64_f64(d1)));
            }
            else {
                if constexpr (std::is_signed_v<To>) return neon_narrow_32_to_small<Saturated, i32, To, R>(vcvtq_s32_f32(fx));
                else return neon_narrow_u32_to_small<Saturated, u32, To, R>(vcvtq_u32_f32(fx));
            }
        }
        else {
            const auto dx = neon_f64(x);
            if constexpr (sizeof(To) == 8) {
                if constexpr (std::is_signed_v<To>) return as<R>(vcvtq_s64_f64(dx));
                else return as<R>(vcvtq_u64_f64(dx));
            }
            else if constexpr (sizeof(To) == 4) {
                if constexpr (std::is_signed_v<To>) {
                    const auto s64 = vcvtq_s64_f64(dx);
                    if constexpr (Saturated) return as<R>(vcombine_s32(vqmovn_s64(s64), vqmovn_s64(s64)));
                    else return as<R>(vcombine_s32(vmovn_s64(s64), vmovn_s64(s64)));
                }
                else {
                    auto u64v = vcvtq_u64_f64(dx);
                    if constexpr (Saturated) {
                        const auto mx = vdupq_n_u64(static_cast<u64>(std::numeric_limits<u32>::max()));
                        u64v = vbslq_u64(vcgtq_u64(u64v, mx), mx, u64v);
                    }
                    return as<R>(vcombine_u32(vmovn_u64(u64v), vmovn_u64(u64v)));
                }
            }
            else {
                if constexpr (std::is_signed_v<To>) {
                    if constexpr (Saturated) return neon_narrow_32_to_small<true, i32, To, R>(vcombine_s32(vqmovn_s64(vcvtq_s64_f64(dx)), vqmovn_s64(vcvtq_s64_f64(dx))));
                    else return neon_narrow_32_to_small<false, i32, To, R>(vcombine_s32(vmovn_s64(vcvtq_s64_f64(dx)), vmovn_s64(vcvtq_s64_f64(dx))));
                }
                else {
                    if constexpr (Saturated) return neon_narrow_u32_to_small<true, u32, To, R>(vcombine_u32(vqmovn_u64(vcvtq_u64_f64(dx)), vqmovn_u64(vcvtq_u64_f64(dx))));
                    else return neon_narrow_u32_to_small<false, u32, To, R>(vcombine_u32(vmovn_u64(vcvtq_u64_f64(dx)), vmovn_u64(vcvtq_u64_f64(dx))));
                }
            }
        }
    }
    else {
        if constexpr (sizeof(From) == 4 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;
            const auto fx = neon_f32(x);
            return meta::make_tuple(as<Reg>(vcvt_f64_f32(vget_low_f32(fx))), as<Reg>(vcvt_high_f64_f32(fx)));
        }
        else {
            auto dx = neon_f64(x);
            if constexpr (Saturated) {
                const auto fmax = vdupq_n_f64(static_cast<f64>(std::numeric_limits<f32>::max()));
                const auto fmin = vdupq_n_f64(static_cast<f64>(std::numeric_limits<f32>::lowest()));
                const auto is_ord = vceqq_f64(dx, dx);
                const auto hi_msk = vandq_u64(is_ord, vcgtq_f64(dx, fmax));
                const auto lo_msk = vandq_u64(is_ord, vcltq_f64(dx, fmin));
                dx = vbslq_f64(hi_msk, fmax, vbslq_f64(lo_msk, fmin, dx));
            }
            return as<R>(vcombine_f32(vcvt_f32_f64(dx), vcvt_f32_f64(dx)));
        }
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif
