#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_REM_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_REM_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Div.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::integral T, neon_intrin_type V>
raze_nodiscard raze_always_inline V rem_(armneon_tag, V x, V y) noexcept {
    if constexpr (sizeof(T) <= 4) {
        const V q = div_<ISA, T>(armneon_tag{}, x, y);
        if constexpr (sizeof(T) == 1) {
            const auto nz = vmvnq_u8(vceqzq_u8(neon_u8(y)));
            return as<V>(vandq_u8(vmlsq_u8(neon_u8(x), neon_u8(q), neon_u8(y)), nz));
        }
        else if constexpr (sizeof(T) == 2) {
            const auto nz = vmvnq_u16(vceqzq_u16(neon_u16(y)));
            return as<V>(vandq_u16(vmlsq_u16(neon_u16(x), neon_u16(q), neon_u16(y)), nz));
        }
        else {
            const auto nz = vmvnq_u32(vceqzq_u32(neon_u32(y)));
            return as<V>(vandq_u32(vmlsq_u32(neon_u32(x), neon_u32(q), neon_u32(y)), nz));
        }
    }
    else {
        if constexpr (std::is_signed_v<T>) {
            const auto sx = neon_s64(x);
            const auto sy = neon_s64(y);
            auto lane_rem = [](T a, T b) raze_always_inline_lambda -> T {
                if (b == 0) return T(0);
                if (a == std::numeric_limits<T>::min() && b == T(-1)) return T(0);
                return static_cast<T>(a % b);
            };
            const auto r0 = lane_rem(static_cast<T>(vgetq_lane_s64(sx, 0)), static_cast<T>(vgetq_lane_s64(sy, 0)));
            const auto r1 = lane_rem(static_cast<T>(vgetq_lane_s64(sx, 1)), static_cast<T>(vgetq_lane_s64(sy, 1)));
            return as<V>(vsetq_lane_s64(static_cast<int64_t>(r1), vdupq_n_s64(static_cast<int64_t>(r0)), 1));
        }
        else {
            const auto ux = neon_u64(x);
            const auto uy = neon_u64(y);
            const u64 b0 = vgetq_lane_u64(uy, 0);
            const u64 b1 = vgetq_lane_u64(uy, 1);
            const u64 r0 = b0 ? (vgetq_lane_u64(ux, 0) % b0) : 0ull;
            const u64 r1 = b1 ? (vgetq_lane_u64(ux, 1) % b1) : 0ull;
            return as<V>(vsetq_lane_u64(r1, vdupq_n_u64(r0), 1));
        }
    }
}

template <arch::ISA ISA, std::integral T, neon_intrin_type V>
raze_nodiscard raze_always_inline V rem_(armneon_tag, V x, T y) noexcept {
    if constexpr (sizeof(T) == 1)      return rem_<ISA, T>(armneon_tag{}, x, as<V>(vdupq_n_u8(static_cast<u8>(y))));
    else if constexpr (sizeof(T) == 2) return rem_<ISA, T>(armneon_tag{}, x, as<V>(vdupq_n_u16(static_cast<u16>(y))));
    else if constexpr (sizeof(T) == 4) return rem_<ISA, T>(armneon_tag{}, x, as<V>(vdupq_n_u32(static_cast<u32>(y))));
    else                               return rem_<ISA, T>(armneon_tag{}, x, as<V>(vdupq_n_u64(static_cast<u64>(y))));
}

template <arch::ISA ISA, std::integral T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V rem_(armneon_tag, V x, V y, M mask) noexcept {
    return neon_selectz_raw(rem_<ISA, T>(armneon_tag{}, x, y), mask);
}

template <arch::ISA ISA, std::integral T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V rem_(armneon_tag, V x, V y, M mask, V src) noexcept {
    return neon_select_raw(rem_<ISA, T>(armneon_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, std::integral T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V rem_(armneon_tag, V x, T y, M mask) noexcept {
    return neon_selectz_raw(rem_<ISA, T>(armneon_tag{}, x, y), mask);
}

template <arch::ISA ISA, std::integral T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V rem_(armneon_tag, V x, T y, M mask, V src) noexcept {
    return neon_select_raw(rem_<ISA, T>(armneon_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_REM_H_
