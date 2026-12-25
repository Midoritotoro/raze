#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_CONVERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_CONVERT_H_
#include <src/raze/meta/tuple/algorithm/Cat.h>
#include <src/raze/meta/tuple/storage/Apply.h>
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Convert.h>
#include <limits>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class R>
consteval bool rvv_convert_ret_is_rvv_() noexcept {
    if constexpr (meta::tuple_like<R>) return is_rvv_intrin_type_v<meta::element_t<0, R>>;
    else return is_rvv_intrin_type_v<R>;
}

template <class DstReg>
raze_nodiscard raze_always_inline auto rvv_widen_s8_s16(vint8m1_t x) noexcept {
    constexpr std::size_t vl16 = rvv_vl<i16>();
    return meta::make_tuple(rvv_ret<DstReg>(__riscv_vsext_vf2_i16m1(
        __riscv_vlmul_trunc_v_i8m1_i8mf2(x), vl16)),
        rvv_ret<DstReg>(__riscv_vsext_vf2_i16m1(__riscv_vlmul_trunc_v_i8m1_i8mf2(
            __riscv_vslidedown_vx_i8m1(x, vl16, rvv_vl<i8>())), vl16)));
}

template <class DstReg>
raze_nodiscard raze_always_inline auto rvv_widen_u8_u16(vuint8m1_t x) noexcept {
    constexpr std::size_t vl16 = rvv_vl<u16>();
    return meta::make_tuple(rvv_ret<DstReg>(__riscv_vzext_vf2_u16m1(__riscv_vlmul_trunc_v_u8m1_u8mf2(x), vl16)), 
        rvv_ret<DstReg>(__riscv_vzext_vf2_u16m1(__riscv_vlmul_trunc_v_u8m1_u8mf2(
            __riscv_vslidedown_vx_u8m1(x, vl16, rvv_vl<u8>())), vl16)));
}

template <class DstReg>
raze_nodiscard raze_always_inline auto rvv_widen_s16_s32(vint16m1_t x) noexcept {
    constexpr std::size_t vl32 = rvv_vl<i32>();
    return meta::make_tuple(rvv_ret<DstReg>(__riscv_vsext_vf2_i32m1(__riscv_vlmul_trunc_v_i16m1_i16mf2(x),
        vl32)), rvv_ret<DstReg>(__riscv_vsext_vf2_i32m1(__riscv_vlmul_trunc_v_i16m1_i16mf2(
            __riscv_vslidedown_vx_i16m1(x, vl32, rvv_vl<i16>())), vl32)));
}

template <class DstReg>
raze_nodiscard raze_always_inline auto rvv_widen_u16_u32(vuint16m1_t x) noexcept {
    constexpr std::size_t vl32 = rvv_vl<u32>();
    return meta::make_tuple(rvv_ret<DstReg>(__riscv_vzext_vf2_u32m1(__riscv_vlmul_trunc_v_u16m1_u16mf2(x), vl32)),
        rvv_ret<DstReg>(__riscv_vzext_vf2_u32m1(__riscv_vlmul_trunc_v_u16m1_u16mf2(
            __riscv_vslidedown_vx_u16m1(x, vl32, rvv_vl<u16>())), vl32)));
}

template <class DstReg>
raze_nodiscard raze_always_inline auto rvv_widen_s32_s64(vint32m1_t x) noexcept {
    constexpr std::size_t vl64 = rvv_vl<i64>();
    return meta::make_tuple(rvv_ret<DstReg>(__riscv_vsext_vf2_i64m1(__riscv_vlmul_trunc_v_i32m1_i32mf2(x), vl64)), 
        rvv_ret<DstReg>(__riscv_vsext_vf2_i64m1(__riscv_vlmul_trunc_v_i32m1_i32mf2(__riscv_vslidedown_vx_i32m1(x, 
            vl64, rvv_vl<i32>())), vl64)));
}

template <class DstReg>
raze_nodiscard raze_always_inline auto rvv_widen_u32_u64(vuint32m1_t x) noexcept {
    constexpr std::size_t vl64 = rvv_vl<u64>();
    return meta::make_tuple(rvv_ret<DstReg>(__riscv_vzext_vf2_u64m1(__riscv_vlmul_trunc_v_u32m1_u32mf2(x), vl64)),
        rvv_ret<DstReg>(__riscv_vzext_vf2_u64m1(__riscv_vlmul_trunc_v_u32m1_u32mf2(__riscv_vslidedown_vx_u32m1(x, 
            vl64, rvv_vl<u32>())), vl64)));
}

template <arch::ISA ISA, bool Saturated, arithmetic_type From, arithmetic_type To, rvv_intrin_type V>
raze_nodiscard raze_always_inline deduce_convert_return_type<ISA, From, To, V> convert_(riscv_tag, V x) noexcept 
    requires ((sizeof(To) >= sizeof(From)) && rvv_convert_ret_is_rvv_<deduce_convert_return_type<ISA, From, To, V>>())
{
    using R = deduce_convert_return_type<ISA, From, To, V>;
    constexpr std::size_t vl_from = rvv_vl<From>();

    if constexpr (std::same_as<From, To>) return as<R>(x);
    else if constexpr (std::is_integral_v<From> && std::is_integral_v<To>) {
        constexpr bool frm_sgn = std::is_signed_v<From>;
        constexpr bool to_sgn  = std::is_signed_v<To>;

        if constexpr (sizeof(From) == sizeof(To)) {
            if constexpr (!Saturated || frm_sgn == to_sgn) return as<R>(x);
            else if constexpr (frm_sgn && !to_sgn) {
                if constexpr (sizeof(From) == 1) return rvv_ret<R>(__riscv_vmax_vx_i8m1(rvv_s8(x), 0, vl_from));
                else if constexpr (sizeof(From) == 2) return rvv_ret<R>(__riscv_vmax_vx_i16m1(rvv_s16(x), 0, vl_from));
                else if constexpr (sizeof(From) == 4) return rvv_ret<R>(__riscv_vmax_vx_i32m1(rvv_s32(x), 0, vl_from));
                else return rvv_ret<R>(__riscv_vmax_vx_i64m1(rvv_s64(x), 0, vl_from));
            }
            else {
                if constexpr (sizeof(From) == 1) return rvv_ret<R>(__riscv_vminu_vx_u8m1(rvv_u8(x), static_cast<u8>(std::numeric_limits<i8>::max()), vl_from));
                else if constexpr (sizeof(From) == 2) return rvv_ret<R>(__riscv_vminu_vx_u16m1(rvv_u16(x), static_cast<u16>(std::numeric_limits<i16>::max()), vl_from));
                else if constexpr (sizeof(From) == 4) return rvv_ret<R>(__riscv_vminu_vx_u32m1(rvv_u32(x), static_cast<u32>(std::numeric_limits<i32>::max()), vl_from));
                else return rvv_ret<R>(__riscv_vminu_vx_u64m1(rvv_u64(x), static_cast<u64>(std::numeric_limits<i64>::max()), vl_from));
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 2) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = rvv_s8(x);
                if constexpr (Saturated && !to_sgn) src = __riscv_vmax_vx_i8m1(src, 0, vl_from);
                return rvv_widen_s8_s16<Reg>(src);
            }
            else return rvv_widen_u8_u16<Reg>(rvv_u8(x));
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 4) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = rvv_s8(x);
                if constexpr (Saturated && !to_sgn) src = __riscv_vmax_vx_i8m1(src, 0, vl_from);

                const auto [w0, w1] = rvv_widen_s8_s16<traits::rvv_s16_t>(src);
                const auto [a, b] = rvv_widen_s16_s32<Reg>(rvv_s16(w0));
                const auto [c, d] = rvv_widen_s16_s32<Reg>(rvv_s16(w1));
                return meta::make_tuple(a, b, c, d);
            }
            else {
                const auto [w0, w1] = rvv_widen_u8_u16<traits::rvv_u16_t>(rvv_u8(x));
                const auto [a, b] = rvv_widen_u16_u32<Reg>(rvv_u16(w0));
                const auto [c, d] = rvv_widen_u16_u32<Reg>(rvv_u16(w1));
                return meta::make_tuple(a, b, c, d);
            }
        }
        else if constexpr (sizeof(From) == 1 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = rvv_s8(x);
                if constexpr (Saturated && !to_sgn) src = __riscv_vmax_vx_i8m1(src, 0, vl_from);

                const auto r32 = convert_<ISA, false, i8, i32>(riscv_tag{}, rvv_ret<traits::rvv_s8_t>(src));
                auto w = [](auto v) raze_always_inline_lambda {
                    return rvv_widen_s32_s64<Reg>(rvv_s32(v));
                };

                return meta::cat(w(meta::get<0>(r32)), w(meta::get<1>(r32)), w(meta::get<2>(r32)), w(meta::get<3>(r32)));
            }
            else {
                const auto r32 = convert_<ISA, false, u8, u32>(riscv_tag{}, rvv_ret<traits::rvv_u8_t>(rvv_u8(x)));
                auto w = [](auto v) raze_always_inline_lambda {
                    return rvv_widen_u32_u64<Reg>(rvv_u32(v));
                };

                return meta::cat(w(meta::get<0>(r32)), w(meta::get<1>(r32)), w(meta::get<2>(r32)), w(meta::get<3>(r32)));
            }
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 4) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = rvv_s16(x);
                if constexpr (Saturated && !to_sgn) src = __riscv_vmax_vx_i16m1(src, 0, vl_from);
                return rvv_widen_s16_s32<Reg>(src);
            }
            else return rvv_widen_u16_u32<Reg>(rvv_u16(x));
        }
        else if constexpr (sizeof(From) == 2 && sizeof(To) == 8) {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = rvv_s16(x);
                if constexpr (Saturated && !to_sgn) src = __riscv_vmax_vx_i16m1(src, 0, vl_from);

                const auto [w0, w1] = rvv_widen_s16_s32<traits::rvv_s32_t>(src);
                const auto [a, b] = rvv_widen_s32_s64<Reg>(rvv_s32(w0));
                const auto [c, d] = rvv_widen_s32_s64<Reg>(rvv_s32(w1));
                
                return meta::make_tuple(a, b, c, d);
            }
            else {
                const auto [w0, w1] = rvv_widen_u16_u32<traits::rvv_u32_t>(rvv_u16(x));
                const auto [a, b] = rvv_widen_u32_u64<Reg>(rvv_u32(w0));
                const auto [c, d] = rvv_widen_u32_u64<Reg>(rvv_u32(w1));
                return meta::make_tuple(a, b, c, d);
            }
        }
        else {
            using Reg = meta::element_t<0, R>;

            if constexpr (frm_sgn) {
                auto src = rvv_s32(x);
                if constexpr (Saturated && !to_sgn) src = __riscv_vmax_vx_i32m1(src, 0, vl_from);
                return rvv_widen_s32_s64<Reg>(src);
            }
            else return rvv_widen_u32_u64<Reg>(rvv_u32(x));
        }
    }
    else if constexpr (std::is_integral_v<From> && std::is_floating_point_v<To>) {
        if constexpr (sizeof(To) == 4) {
            if constexpr (sizeof(From) == 4) {
                if constexpr (std::is_signed_v<From>) return rvv_ret<R>(__riscv_vfcvt_f_x_v_f32m1(rvv_s32(x), vl_from));
                else return rvv_ret<R>(__riscv_vfcvt_f_xu_v_f32m1(rvv_u32(x), vl_from));
            }
            else {
                using Wide = std::conditional_t<std::is_signed_v<From>, i32, u32>;
                const auto w = convert_<ISA, false, From, Wide>(riscv_tag{}, x);

                return meta::apply([](auto... chunks) raze_always_inline_lambda {
                    return meta::make_tuple(convert_<ISA, false, Wide, To>(riscv_tag{}, chunks)...);
                }, w);
            }
        }
        else {
            if constexpr (sizeof(From) == 8) {
                if constexpr (std::is_signed_v<From>) return rvv_ret<R>(__riscv_vfcvt_f_x_v_f64m1(rvv_s64(x), vl_from));
                else return rvv_ret<R>(__riscv_vfcvt_f_xu_v_f64m1(rvv_u64(x), vl_from));
            }
            else {
                using Wide = std::conditional_t<std::is_signed_v<From>, i64, u64>;
                const auto w = convert_<ISA, false, From, Wide>(riscv_tag{}, x);

                return meta::apply([](auto... chunks) raze_always_inline_lambda {
                    return meta::make_tuple(convert_<ISA, false, Wide, To>(riscv_tag{}, chunks)...);
                }, w);
            }
        }
    }
    else if constexpr (std::is_floating_point_v<From> && std::is_integral_v<To>) {
        if constexpr (sizeof(From) == 4) {
            const auto fx = rvv_f32(x);
            const auto is_nan = __riscv_vmfne_vv_f32m1_b32(fx, fx, vl_from);

            if constexpr (sizeof(To) == 4) {
                if constexpr (std::is_signed_v<To>) {
                    auto iv = __riscv_vfcvt_rtz_x_f_v_i32m1(fx, vl_from);
                    if constexpr (Saturated) iv = __riscv_vmerge_vxm_i32m1(iv, 0, is_nan, vl_from);
                    return rvv_ret<R>(iv);
                }
                else {
                    auto uv = __riscv_vfcvt_rtz_xu_f_v_u32m1(fx, vl_from);
                    if constexpr (Saturated) uv = __riscv_vmerge_vxm_u32m1(uv, 0u, is_nan, vl_from);
                    return rvv_ret<R>(uv);
                }
            }
            else {
                using Reg = meta::element_t<0, R>;

                const auto f_lo = __riscv_vlmul_trunc_v_f32m1_f32mf2(fx);
                const auto f_hi = __riscv_vlmul_trunc_v_f32m1_f32mf2(__riscv_vslidedown_vx_f32m1(fx, vl_from / 2, vl_from));
                const std::size_t vl64 = vl_from / 2;

                const auto nan_lo = __riscv_vmfne_vv_f32mf2_b64(f_lo, f_lo, vl64);
                const auto nan_hi = __riscv_vmfne_vv_f32mf2_b64(f_hi, f_hi, vl64);
                
                if constexpr (std::is_signed_v<To>) {
                    auto r0 = __riscv_vfwcvt_rtz_x_f_v_i64m1(f_lo, vl64);
                    auto r1 = __riscv_vfwcvt_rtz_x_f_v_i64m1(f_hi, vl64);

                    if constexpr (Saturated) {
                        r0 = __riscv_vmerge_vxm_i64m1(r0, 0, nan_lo, vl64);
                        r1 = __riscv_vmerge_vxm_i64m1(r1, 0, nan_hi, vl64);
                    }
                    
                    return meta::make_tuple(rvv_ret<Reg>(r0), rvv_ret<Reg>(r1));
                }
                else {
                    auto r0 = __riscv_vfwcvt_rtz_xu_f_v_u64m1(f_lo, vl64);
                    auto r1 = __riscv_vfwcvt_rtz_xu_f_v_u64m1(f_hi, vl64);

                    if constexpr (Saturated) {
                        r0 = __riscv_vmerge_vxm_u64m1(r0, 0ull, nan_lo, vl64);
                        r1 = __riscv_vmerge_vxm_u64m1(r1, 0ull, nan_hi, vl64);
                    }
                    
                    return meta::make_tuple(rvv_ret<Reg>(r0), rvv_ret<Reg>(r1));
                }
            }
        }
        else {
            const auto dx = rvv_f64(x);
            const auto is_nan = __riscv_vmfne_vv_f64m1_b64(dx, dx, vl_from);

            if constexpr (std::is_signed_v<To>) {
                auto iv = __riscv_vfcvt_rtz_x_f_v_i64m1(dx, vl_from);
                if constexpr (Saturated) iv = __riscv_vmerge_vxm_i64m1(iv, 0, is_nan, vl_from);
                return rvv_ret<R>(iv);
            }
            else {
                auto uv = __riscv_vfcvt_rtz_xu_f_v_u64m1(dx, vl_from);
                if constexpr (Saturated) uv = __riscv_vmerge_vxm_u64m1(uv, 0ull, is_nan, vl_from);
                return rvv_ret<R>(uv);
            }
        }
    }
    else {
        using Reg = meta::element_t<0, R>;
        const auto fx = rvv_f32(x);
        const std::size_t vl64 = vl_from / 2;

        return meta::make_tuple(rvv_ret<Reg>(__riscv_vfwcvt_f_f_v_f64m1(__riscv_vlmul_trunc_v_f32m1_f32mf2(fx), vl64)),
            rvv_ret<Reg>(__riscv_vfwcvt_f_f_v_f64m1(__riscv_vlmul_trunc_v_f32m1_f32mf2(__riscv_vslidedown_vx_f32m1(fx, vl64, vl_from)), vl64)));
    }
}

template <arch::ISA ISA, bool Saturated, arithmetic_type From, arithmetic_type To, rvv_sizeless_type V>
    requires (sizeof(From) == sizeof(To))
raze_nodiscard raze_always_inline vla_raw_simd_t<To> convert_(riscv_tag, V x, std::size_t vl) noexcept {
    using R = vla_raw_simd_t<To>;

    if constexpr (std::same_as<From, To>) return rvv_ret<R>(x);
    else if constexpr (std::is_integral_v<From> && std::is_integral_v<To>) {
        constexpr bool frm_sgn = std::is_signed_v<From>;
        constexpr bool to_sgn  = std::is_signed_v<To>;

        if constexpr (!Saturated || frm_sgn == to_sgn) return rvv_ret<R>(x);
        else if constexpr (frm_sgn && !to_sgn) {
            if constexpr (sizeof(From) == 1) return rvv_ret<R>(__riscv_vmax_vx_i8m1(rvv_s8(x), 0, vl));
            else if constexpr (sizeof(From) == 2) return rvv_ret<R>(__riscv_vmax_vx_i16m1(rvv_s16(x), 0, vl));
            else if constexpr (sizeof(From) == 4) return rvv_ret<R>(__riscv_vmax_vx_i32m1(rvv_s32(x), 0, vl));
            else return rvv_ret<R>(__riscv_vmax_vx_i64m1(rvv_s64(x), 0, vl));
        }
        else {
            if constexpr (sizeof(From) == 1) return rvv_ret<R>(__riscv_vminu_vx_u8m1(rvv_u8(x), static_cast<std::uint8_t>(std::numeric_limits<i8>::max()), vl));
            else if constexpr (sizeof(From) == 2) return rvv_ret<R>(__riscv_vminu_vx_u16m1(rvv_u16(x), static_cast<std::uint16_t>(std::numeric_limits<i16>::max()), vl));
            else if constexpr (sizeof(From) == 4) return rvv_ret<R>(__riscv_vminu_vx_u32m1(rvv_u32(x), static_cast<std::uint32_t>(std::numeric_limits<i32>::max()), vl));
            else return rvv_ret<R>(__riscv_vminu_vx_u64m1(rvv_u64(x), static_cast<std::uint64_t>(std::numeric_limits<i64>::max()), vl));
        }
    }
    else if constexpr (std::is_integral_v<From> && std::is_floating_point_v<To>) {
        if constexpr (sizeof(To) == 4) {
            if constexpr (std::is_signed_v<From>) return rvv_ret<R>(__riscv_vfcvt_f_x_v_f32m1(rvv_s32(x), vl));
            else return rvv_ret<R>(__riscv_vfcvt_f_xu_v_f32m1(rvv_u32(x), vl));
        }
        else {
            if constexpr (std::is_signed_v<From>) return rvv_ret<R>(__riscv_vfcvt_f_x_v_f64m1(rvv_s64(x), vl));
            else return rvv_ret<R>(__riscv_vfcvt_f_xu_v_f64m1(rvv_u64(x), vl));
        }
    }
    else {
        if constexpr (sizeof(From) == 4) {
            const auto fx = rvv_f32(x);
            const auto is_nan = __riscv_vmfne_vv_f32m1_b32(fx, fx, vl);

            if constexpr (std::is_signed_v<To>) {
                auto iv = __riscv_vfcvt_rtz_x_f_v_i32m1(fx, vl);
                if constexpr (Saturated) iv = __riscv_vmerge_vxm_i32m1(iv, 0, is_nan, vl);
                return rvv_ret<R>(iv);
            }
            else {
                auto uv = __riscv_vfcvt_rtz_xu_f_v_u32m1(fx, vl);
                if constexpr (Saturated) uv = __riscv_vmerge_vxm_u32m1(uv, 0u, is_nan, vl);
                return rvv_ret<R>(uv);
            }
        }
        else {
            const auto dx = rvv_f64(x);
            const auto is_nan = __riscv_vmfne_vv_f64m1_b64(dx, dx, vl);

            if constexpr (std::is_signed_v<To>) {
                auto iv = __riscv_vfcvt_rtz_x_f_v_i64m1(dx, vl);
                if constexpr (Saturated) iv = __riscv_vmerge_vxm_i64m1(iv, 0, is_nan, vl);
                return rvv_ret<R>(iv);
            }
            else {
                auto uv = __riscv_vfcvt_rtz_xu_f_v_u64m1(dx, vl);
                if constexpr (Saturated) uv = __riscv_vmerge_vxm_u64m1(uv, 0ull, is_nan, vl);
                return rvv_ret<R>(uv);
            }
        }
    }
}

template <arch::ISA ISA, bool Saturated, arithmetic_type From, arithmetic_type To, rvv_sizeless_type V>
    requires (sizeof(From) == sizeof(To))
raze_nodiscard raze_always_inline vla_raw_simd_t<To> convert_(riscv_tag, V x) noexcept {
    if constexpr (std::same_as<From, To>)
        return rvv_ret<vla_raw_simd_t<To>>(x);
    else
        return convert_<ISA, Saturated, From, To>(riscv_tag{}, x, rvv_vlmax<From>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
