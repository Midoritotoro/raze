#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_DIV_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_DIV_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vdivq_f32(neon_f32(x), neon_f32(y)));
    else                                  return as<V>(vdivq_f64(neon_f64(x), neon_f64(y)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, T y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vdivq_f32(neon_f32(x), vdupq_n_f32(y)));
    else                                  return as<V>(vdivq_f64(neon_f64(x), vdupq_n_f64(y)));
}

template <arch::ISA ISA, std::integral T, neon_intrin_type V>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, V y) noexcept {
    if constexpr (sizeof(T) == 1) {
        if constexpr (std::is_signed_v<T>) {
            const auto nz = vmvnq_u8(vceqzq_s8(neon_s8(y)));
            const auto x16_lo = vmovl_s8(vget_low_s8(neon_s8(x)));
            const auto x16_hi = vmovl_high_s8(neon_s8(x));
            const auto y16_lo = vmovl_s8(vget_low_s8(neon_s8(y)));
            const auto y16_hi = vmovl_high_s8(neon_s8(y));

            const auto q0 = vcvtq_s32_f32(vdivq_f32(vcvtq_f32_s32(vmovl_s16(vget_low_s16(x16_lo))),  vcvtq_f32_s32(vmovl_s16(vget_low_s16(y16_lo)))));
            const auto q1 = vcvtq_s32_f32(vdivq_f32(vcvtq_f32_s32(vmovl_high_s16(x16_lo)),             vcvtq_f32_s32(vmovl_high_s16(y16_lo))));
            const auto q2 = vcvtq_s32_f32(vdivq_f32(vcvtq_f32_s32(vmovl_s16(vget_low_s16(x16_hi))),  vcvtq_f32_s32(vmovl_s16(vget_low_s16(y16_hi)))));
            const auto q3 = vcvtq_s32_f32(vdivq_f32(vcvtq_f32_s32(vmovl_high_s16(x16_hi)),             vcvtq_f32_s32(vmovl_high_s16(y16_hi))));

            const auto p_lo = vcombine_s16(vmovn_s32(q0), vmovn_s32(q1));
            const auto p_hi = vcombine_s16(vmovn_s32(q2), vmovn_s32(q3));
            const auto res  = vcombine_s8(vmovn_s16(p_lo), vmovn_s16(p_hi));
            return as<V>(vandq_u8(vreinterpretq_u8_s8(res), nz));
        }
        else {
            const auto nz = vmvnq_u8(vceqzq_u8(neon_u8(y)));
            const auto x16_lo = vmovl_u8(vget_low_u8(neon_u8(x)));
            const auto x16_hi = vmovl_high_u8(neon_u8(x));
            const auto y16_lo = vmovl_u8(vget_low_u8(neon_u8(y)));
            const auto y16_hi = vmovl_high_u8(neon_u8(y));

            const auto q0 = vcvtq_u32_f32(vdivq_f32(vcvtq_f32_u32(vmovl_u16(vget_low_u16(x16_lo))),  vcvtq_f32_u32(vmovl_u16(vget_low_u16(y16_lo)))));
            const auto q1 = vcvtq_u32_f32(vdivq_f32(vcvtq_f32_u32(vmovl_high_u16(x16_lo)),             vcvtq_f32_u32(vmovl_high_u16(y16_lo))));
            const auto q2 = vcvtq_u32_f32(vdivq_f32(vcvtq_f32_u32(vmovl_u16(vget_low_u16(x16_hi))),  vcvtq_f32_u32(vmovl_u16(vget_low_u16(y16_hi)))));
            const auto q3 = vcvtq_u32_f32(vdivq_f32(vcvtq_f32_u32(vmovl_high_u16(x16_hi)),             vcvtq_f32_u32(vmovl_high_u16(y16_hi))));

            const auto p_lo = vcombine_u16(vmovn_u32(q0), vmovn_u32(q1));
            const auto p_hi = vcombine_u16(vmovn_u32(q2), vmovn_u32(q3));
            const auto res  = vcombine_u8(vmovn_u16(p_lo), vmovn_u16(p_hi));
            return as<V>(vandq_u8(res, nz));
        }
    }
    else if constexpr (sizeof(T) == 2) {
        if constexpr (std::is_signed_v<T>) {
            const auto nz = vmvnq_u16(vceqzq_s16(neon_s16(y)));
            const auto q0 = vcvtq_s32_f32(vdivq_f32(vcvtq_f32_s32(vmovl_s16(vget_low_s16(neon_s16(x)))), vcvtq_f32_s32(vmovl_s16(vget_low_s16(neon_s16(y))))));
            const auto q1 = vcvtq_s32_f32(vdivq_f32(vcvtq_f32_s32(vmovl_high_s16(neon_s16(x))),            vcvtq_f32_s32(vmovl_high_s16(neon_s16(y)))));
            const auto res = vcombine_s16(vmovn_s32(q0), vmovn_s32(q1));
            return as<V>(vandq_u16(vreinterpretq_u16_s16(res), nz));
        }
        else {
            const auto nz = vmvnq_u16(vceqzq_u16(neon_u16(y)));
            const auto q0 = vcvtq_u32_f32(vdivq_f32(vcvtq_f32_u32(vmovl_u16(vget_low_u16(neon_u16(x)))), vcvtq_f32_u32(vmovl_u16(vget_low_u16(neon_u16(y))))));
            const auto q1 = vcvtq_u32_f32(vdivq_f32(vcvtq_f32_u32(vmovl_high_u16(neon_u16(x))),            vcvtq_f32_u32(vmovl_high_u16(neon_u16(y)))));
            const auto res = vcombine_u16(vmovn_u32(q0), vmovn_u32(q1));
            return as<V>(vandq_u16(res, nz));
        }
    }
    else if constexpr (sizeof(T) == 4) {
        if constexpr (std::is_signed_v<T>) {
            const auto nz = vmvnq_u32(vceqzq_s32(neon_s32(y)));
            const auto q0 = vcvtq_s64_f64(vdivq_f64(vcvtq_f64_s64(vmovl_s32(vget_low_s32(neon_s32(x)))), vcvtq_f64_s64(vmovl_s32(vget_low_s32(neon_s32(y))))));
            const auto q1 = vcvtq_s64_f64(vdivq_f64(vcvtq_f64_s64(vmovl_high_s32(neon_s32(x))),            vcvtq_f64_s64(vmovl_high_s32(neon_s32(y)))));
            const auto res = vcombine_s32(vmovn_s64(q0), vmovn_s64(q1));
            return as<V>(vandq_u32(vreinterpretq_u32_s32(res), nz));
        }
        else {
            const auto nz = vmvnq_u32(vceqzq_u32(neon_u32(y)));
            const auto q0 = vcvtq_u64_f64(vdivq_f64(vcvtq_f64_u64(vmovl_u32(vget_low_u32(neon_u32(x)))), vcvtq_f64_u64(vmovl_u32(vget_low_u32(neon_u32(y))))));
            const auto q1 = vcvtq_u64_f64(vdivq_f64(vcvtq_f64_u64(vmovl_high_u32(neon_u32(x))),            vcvtq_f64_u64(vmovl_high_u32(neon_u32(y)))));
            const auto res = vcombine_u32(vmovn_u64(q0), vmovn_u64(q1));
            return as<V>(vandq_u32(res, nz));
        }
    }
    else {
        if constexpr (std::is_signed_v<T>) {
            const auto sx = neon_s64(x);
            const auto sy = neon_s64(y);
            auto lane_div = [](T a, T b) raze_always_inline_lambda -> T {
                if (b == 0) return T(0);
                if (a == std::numeric_limits<T>::min() && b == T(-1)) return a;
                return static_cast<T>(a / b);
            };
            const auto r0 = lane_div(static_cast<T>(vgetq_lane_s64(sx, 0)), static_cast<T>(vgetq_lane_s64(sy, 0)));
            const auto r1 = lane_div(static_cast<T>(vgetq_lane_s64(sx, 1)), static_cast<T>(vgetq_lane_s64(sy, 1)));
            return as<V>(vsetq_lane_s64(static_cast<int64_t>(r1), vdupq_n_s64(static_cast<int64_t>(r0)), 1));
        }
        else {
            const auto ux = neon_u64(x);
            const auto uy = neon_u64(y);
            const u64 b0 = vgetq_lane_u64(uy, 0);
            const u64 b1 = vgetq_lane_u64(uy, 1);
            const u64 r0 = b0 ? (vgetq_lane_u64(ux, 0) / b0) : 0ull;
            const u64 r1 = b1 ? (vgetq_lane_u64(ux, 1) / b1) : 0ull;
            return as<V>(vsetq_lane_u64(r1, vdupq_n_u64(r0), 1));
        }
    }
}

template <arch::ISA ISA, std::integral T, neon_intrin_type V>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, T y) noexcept {
    if constexpr (sizeof(T) == 1)      return div_<ISA, T>(armneon_tag{}, x, as<V>(vdupq_n_u8(static_cast<u8>(y))));
    else if constexpr (sizeof(T) == 2) return div_<ISA, T>(armneon_tag{}, x, as<V>(vdupq_n_u16(static_cast<u16>(y))));
    else if constexpr (sizeof(T) == 4) return div_<ISA, T>(armneon_tag{}, x, as<V>(vdupq_n_u32(static_cast<u32>(y))));
    else                               return div_<ISA, T>(armneon_tag{}, x, as<V>(vdupq_n_u64(static_cast<u64>(y))));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, V y, M mask) noexcept {
    return neon_selectz_raw(div_<ISA, T>(armneon_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, V y, M mask, V src) noexcept {
    return neon_select_raw(div_<ISA, T>(armneon_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, T y, M mask) noexcept {
    return neon_selectz_raw(div_<ISA, T>(armneon_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, T y, M mask, V src) noexcept {
    return neon_select_raw(div_<ISA, T>(armneon_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_DIV_H_
