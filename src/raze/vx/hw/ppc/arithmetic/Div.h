#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_DIV_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_DIV_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <limits>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V div_(ppc_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        if constexpr (has_vsx<ISA>) {
            return as<V>(vec_div(ppc_f32(x), ppc_f32(y)));
        }
        else {
            const auto fx = ppc_f32(x);
            const auto fy = ppc_f32(y);
            return as<V>(traits::ppc_f32_t{ fx[0] / fy[0], fx[1] / fy[1], fx[2] / fy[2], fx[3] / fy[3] });
        }
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        return as<V>(vec_div(ppc_f64(x), ppc_f64(y)));
#else
        return x;
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V div_(ppc_tag, V x, T y) noexcept {
    return div_<ISA, T>(ppc_tag{}, x, as<V>(vec_splats(y)));
}

template <arch::ISA ISA, std::integral T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V div_(ppc_tag, V x, V y) noexcept {
    auto safe_lane_div = [](T a, T b) raze_always_inline_lambda -> T {
        if (b == 0)
            return T(0);
        if constexpr (std::is_signed_v<T>) {
            if (a == std::numeric_limits<T>::min() && b == T(-1))
                return a;
        }
        return static_cast<T>(a / b);
    };

#if RAZE_HAS_VSX_SUPPORT
    if constexpr (has_vsx_p10<ISA> && sizeof(T) == 4) {
        if constexpr (std::is_signed_v<T>) {
            const auto sx = ppc_s32(x);
            const auto sy = ppc_s32(y);
            const auto nz = vec_nor((traits::ppc_u32_t)vec_cmpeq(sy, vec_splats(i32(0))),
                                    (traits::ppc_u32_t)vec_cmpeq(sy, vec_splats(i32(0))));
            const auto ov = vec_and((traits::ppc_u32_t)vec_cmpeq(sx, vec_splats(std::numeric_limits<i32>::min())),
                                    (traits::ppc_u32_t)vec_cmpeq(sy, vec_splats(i32(-1))));
            const auto safe_y = vec_sel(sy, vec_splats(i32(1)), vec_or((traits::ppc_u32_t)vec_cmpeq(sy, vec_splats(i32(0))), ov));
            return as<V>(vec_and((traits::ppc_u32_t)(sx / safe_y), nz));
        }
        else {
            const auto ux = ppc_u32(x);
            const auto uy = ppc_u32(y);
            const auto eq0 = (traits::ppc_u32_t)vec_cmpeq(uy, vec_splats(u32(0)));
            const auto safe_y = vec_sel(uy, vec_splats(u32(1)), eq0);
            return as<V>(vec_andc(ux / safe_y, eq0));
        }
    }
    else if constexpr (has_vsx_p10<ISA> && sizeof(T) == 8) {
        if constexpr (std::is_signed_v<T>) {
            const auto sx = ppc_s64(x);
            const auto sy = ppc_s64(y);
            const auto eq0 = (traits::ppc_u64_t)vec_cmpeq(sy, vec_splats(static_cast<long long>(0)));
            const auto ov = vec_and((traits::ppc_u64_t)vec_cmpeq(sx, vec_splats(static_cast<long long>(std::numeric_limits<i64>::min()))),
                                    (traits::ppc_u64_t)vec_cmpeq(sy, vec_splats(static_cast<long long>(-1))));
            const auto safe_y = vec_sel(sy, vec_splats(static_cast<long long>(1)), vec_or(eq0, ov));
            return as<V>(vec_andc((traits::ppc_u64_t)(sx / safe_y), eq0));
        }
        else {
            const auto ux = ppc_u64(x);
            const auto uy = ppc_u64(y);
            const auto eq0 = (traits::ppc_u64_t)vec_cmpeq(uy, vec_splats(0ull));
            const auto safe_y = vec_sel(uy, vec_splats(1ull), eq0);
            return as<V>(vec_andc(ux / safe_y, eq0));
        }
    }
    else
#endif
    {
        const auto sx = cpu_unpack<T>(x);
        const auto sy = cpu_unpack<T>(y);
        std::array<T, 16 / sizeof(T)> out{};
        for (sizetype i = 0; i < (16 / sizeof(T)); ++i)
            out[i] = safe_lane_div(sx[i], sy[i]);
        return cpu_pack<V>(out);
    }
}

template <arch::ISA ISA, std::integral T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V div_(ppc_tag, V x, T y) noexcept {
    if constexpr (sizeof(T) == 1)      return div_<ISA, T>(ppc_tag{}, x, as<V>(vec_splats(static_cast<u8>(y))));
    else if constexpr (sizeof(T) == 2) return div_<ISA, T>(ppc_tag{}, x, as<V>(vec_splats(static_cast<u16>(y))));
    else if constexpr (sizeof(T) == 4) return div_<ISA, T>(ppc_tag{}, x, as<V>(vec_splats(static_cast<u32>(y))));
    else {
#if RAZE_HAS_VSX_SUPPORT
        return div_<ISA, T>(ppc_tag{}, x, as<V>(vec_splats(static_cast<unsigned long long>(y))));
#else
        return x;
#endif
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V div_(ppc_tag, V x, V y, M mask) noexcept {
    return ppc_selectz_raw(div_<ISA, T>(ppc_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V div_(ppc_tag, V x, V y, M mask, V src) noexcept {
    return ppc_select_raw(div_<ISA, T>(ppc_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V div_(ppc_tag, V x, T y, M mask) noexcept {
    return ppc_selectz_raw(div_<ISA, T>(ppc_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V div_(ppc_tag, V x, T y, M mask, V src) noexcept {
    return ppc_select_raw(div_<ISA, T>(ppc_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

