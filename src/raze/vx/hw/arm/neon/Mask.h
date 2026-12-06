#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline auto neon_to_bitmask_impl(M m) noexcept {
    constexpr sizetype N = 16 / sizeof(T);
    using MaskType = mmask_for_elements_t<N>;

    if constexpr (sizeof(T) == 1) {
        const auto weights = vreinterpretq_u8_u64(vdupq_n_u64(0x8040201008040201ull));
        const auto t0 = vandq_u8(neon_u8(m), weights);
        const auto t1 = vpaddq_u8(t0, t0);
        const auto t2 = vpaddq_u8(t1, t1);
        const auto t3 = vpaddq_u8(t2, t2);
        return static_cast<MaskType>(vgetq_lane_u16(vreinterpretq_u16_u8(t3), 0));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto weights = vreinterpretq_u16_u64(vdupq_n_u64(0x0008000400020001ull));
        const auto t0 = vandq_u16(neon_u16(m), weights);
        const auto t1 = vpaddq_u16(t0, t0);
        const auto t2 = vpaddq_u16(t1, t1);
        const u32 r = vgetq_lane_u32(vreinterpretq_u32_u16(t2), 0);
        return static_cast<MaskType>((r | (r >> 12)) & 0xFFu);
    }
    else if constexpr (sizeof(T) == 4) {
        const auto weights = vreinterpretq_u32_u64(vdupq_n_u64(0x0000000200000001ull));
        const auto t0 = vandq_u32(neon_u32(m), weights);
        const auto t1 = vpaddq_u32(t0, t0);
        const u64 r = vgetq_lane_u64(vreinterpretq_u64_u32(t1), 0);
        return static_cast<MaskType>((r | (r >> 30)) & 0xFu);
    }
    else {
        const u64 packed = vget_lane_u64(vreinterpret_u64_u32(vmovn_u64(neon_u64(m))), 0);
        return static_cast<MaskType>((packed >> 31) & 3u);
    }
}

template <arch::ISA ISA, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_zero_(armneon_tag) noexcept {
    return as<M>(vdupq_n_u8(0));
}

template <arch::ISA ISA, u32 N, neon_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M mask_broadcast_(armneon_tag, bool v) noexcept {
    return as<M>(vdupq_n_u8(static_cast<u8>(-static_cast<i8>(v))));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline auto to_mask_(armneon_tag, M x) noexcept {
    return neon_to_bitmask_impl<T>(x);
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline auto to_bitmask_(armneon_tag, M x) noexcept {
    return neon_to_bitmask_impl<T>(x);
}

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline V to_vector_(armneon_tag, M mask) noexcept {
    return as<V>(mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_and_(armneon_tag, M x, M y) noexcept {
    return as<M>(vandq_u8(neon_u8(x), neon_u8(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_and_(armneon_tag, M x, M y, ControlMask mask) noexcept {
    return as<M>(vandq_u8(vandq_u8(neon_u8(x), neon_u8(y)), neon_u8(mask)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_and_(armneon_tag, M x, M y, ControlMask mask, M src) noexcept {
    return as<M>(vbslq_u8(neon_u8(mask), vandq_u8(neon_u8(x), neon_u8(y)), neon_u8(src)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_or_(armneon_tag, M x, M y) noexcept {
    return as<M>(vorrq_u8(neon_u8(x), neon_u8(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_or_(armneon_tag, M x, M y, ControlMask mask) noexcept {
    return as<M>(vandq_u8(vorrq_u8(neon_u8(x), neon_u8(y)), neon_u8(mask)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_or_(armneon_tag, M x, M y, ControlMask mask, M src) noexcept {
    return as<M>(vbslq_u8(neon_u8(mask), vorrq_u8(neon_u8(x), neon_u8(y)), neon_u8(src)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_xor_(armneon_tag, M x, M y) noexcept {
    return as<M>(veorq_u8(neon_u8(x), neon_u8(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_xor_(armneon_tag, M x, M y, ControlMask mask) noexcept {
    return as<M>(vandq_u8(veorq_u8(neon_u8(x), neon_u8(y)), neon_u8(mask)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_xor_(armneon_tag, M x, M y, ControlMask mask, M src) noexcept {
    return as<M>(vbslq_u8(neon_u8(mask), veorq_u8(neon_u8(x), neon_u8(y)), neon_u8(src)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_andnot_(armneon_tag, M x, M y) noexcept {
    return as<M>(vbicq_u8(neon_u8(y), neon_u8(x)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_andnot_(armneon_tag, M x, M y, ControlMask mask) noexcept {
    return as<M>(vandq_u8(vbicq_u8(neon_u8(y), neon_u8(x)), neon_u8(mask)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_andnot_(armneon_tag, M x, M y, ControlMask mask, M src) noexcept {
    return as<M>(vbslq_u8(neon_u8(mask), vbicq_u8(neon_u8(y), neon_u8(x)), neon_u8(src)));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_not_(armneon_tag, M x) noexcept {
    return as<M>(vmvnq_u8(neon_u8(x)));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_not_(armneon_tag, M x, ControlMask mask) noexcept {
    return as<M>(vbicq_u8(neon_u8(mask), neon_u8(x)));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_not_(armneon_tag, M x, ControlMask mask, M src) noexcept {
    return as<M>(vbslq_u8(neon_u8(mask), vmvnq_u8(neon_u8(x)), neon_u8(src)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_bitselect_(armneon_tag, M x, M src, M mask) noexcept {
    return as<M>(vbslq_u8(neon_u8(mask), neon_u8(x), neon_u8(src)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_bitselectz_(armneon_tag, M x, M mask) noexcept {
    return as<M>(vandq_u8(neon_u8(x), neon_u8(mask)));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, u8 Op>
raze_nodiscard raze_always_inline M mask_ternarylogic_(armneon_tag, M x, M y, M z, std::integral_constant<u8, Op>) noexcept {
    return ternarylogic_emulated_<Op>(x, y, z,
        [] (auto a, auto b) raze_always_inline_lambda { return mask_or_<ISA, T>(armneon_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_xor_<ISA, T>(armneon_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_and_<ISA, T>(armneon_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_andnot_<ISA, T>(armneon_tag{}, a, b); },
        [] (auto a) raze_always_inline_lambda { return mask_not_<ISA, N, T>(armneon_tag{}, a); },
        [] () raze_always_inline_lambda { return mask_zero_<ISA, M>(armneon_tag{}); });
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, u8 Op, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_ternarylogic_(armneon_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask) noexcept {
    return mask_and_<ISA, T>(armneon_tag{}, mask_ternarylogic_<ISA, N, T>(armneon_tag{}, x, y, z, op), as<M>(mask));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, u8 Op, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_ternarylogic_(armneon_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(armneon_tag{}, mask_ternarylogic_<ISA, N, T>(armneon_tag{}, x, y, z, op), src, as<M>(mask));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline bool all_of_(armneon_tag, M x) noexcept {
    constexpr sizetype total = sizeof(M) / sizeof(T);
    if constexpr (N == 0)
        return true;
    else if constexpr (N == 1) {
        if constexpr (sizeof(T) == 1)      return vgetq_lane_u8(neon_u8(x), 0) != 0;
        else if constexpr (sizeof(T) == 2) return vgetq_lane_u16(neon_u16(x), 0) != 0;
        else if constexpr (sizeof(T) == 4) return vgetq_lane_u32(neon_u32(x), 0) != 0;
        else                               return vgetq_lane_u64(neon_u64(x), 0) != 0;
    }
    else if constexpr (N < total) {
        if constexpr (N * sizeof(T) == 8) {
            if constexpr (sizeof(T) == 1)      return vminv_u8(vget_low_u8(neon_u8(x))) != 0;
            else if constexpr (sizeof(T) == 2) return vminv_u16(vget_low_u16(neon_u16(x))) != 0;
            else                               return vminv_u32(vget_low_u32(neon_u32(x))) != 0;
        }
        else {
            const auto padded = vextq_u8(vdupq_n_u8(0xFFu), neon_u8(x), N * sizeof(T));
            if constexpr (sizeof(T) == 1)      return vminvq_u8(padded) != 0;
            else if constexpr (sizeof(T) == 2) return vminvq_u16(vreinterpretq_u16_u8(padded)) != 0;
            else                               return vminvq_u32(vreinterpretq_u32_u8(padded)) != 0;
        }
    }
    else if constexpr (sizeof(T) == 1) return vminvq_u8(neon_u8(x)) != 0;
    else if constexpr (sizeof(T) == 2) return vminvq_u16(neon_u16(x)) != 0;
    else                               return vminvq_u32(neon_u32(x)) != 0;
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline bool any_of_(armneon_tag, M x) noexcept {
    return vmaxvq_u32(neon_u32(x)) != 0;
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline bool none_of_(armneon_tag, M x) noexcept {
    return !any_of_<ISA, T>(armneon_tag{}, x);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline sizetype count_set_(armneon_tag, M x) noexcept {
    constexpr sizetype total = sizeof(M) / sizeof(T);
    if constexpr (N == 0)
        return 0;
    else if constexpr (N == 1) {
        if constexpr (sizeof(T) == 1)      return static_cast<sizetype>(vgetq_lane_u8(neon_u8(x), 0) & 1u);
        else if constexpr (sizeof(T) == 2) return static_cast<sizetype>(vgetq_lane_u16(neon_u16(x), 0) & 1u);
        else if constexpr (sizeof(T) == 4) return static_cast<sizetype>(vgetq_lane_u32(neon_u32(x), 0) & 1u);
        else                               return static_cast<sizetype>(vgetq_lane_u64(neon_u64(x), 0) & 1u);
    }
    else if constexpr (N < total) {
        if constexpr (N * sizeof(T) == 8) {
            if constexpr (sizeof(T) == 1)      return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddv_s8(vget_low_s8(neon_s8(x)))));
            else if constexpr (sizeof(T) == 2) return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddv_s16(vget_low_s16(neon_s16(x)))));
            else                               return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddv_s32(vget_low_s32(neon_s32(x)))));
        }
        else {
            const auto masked = vextq_u8(vdupq_n_u8(0), neon_u8(x), N * sizeof(T));
            if constexpr (sizeof(T) == 1)      return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s8(vreinterpretq_s8_u8(masked))));
            else if constexpr (sizeof(T) == 2) return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s16(vreinterpretq_s16_u8(masked))));
            else                               return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s32(vreinterpretq_s32_u8(masked))));
        }
    }
    else if constexpr (sizeof(T) == 1) return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s8(neon_s8(x))));
    else if constexpr (sizeof(T) == 2) return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s16(neon_s16(x))));
    else if constexpr (sizeof(T) == 4) return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s32(neon_s32(x))));
    else                               return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s64(neon_s64(x))));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline bool all_of_(armneon_tag, M x, ControlMask mask) noexcept {
    return all_of_<ISA, N, T>(armneon_tag{}, as<M>(vornq_u8(neon_u8(x), neon_u8(mask))));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline bool any_of_(armneon_tag, M x, ControlMask mask) noexcept {
    return any_of_<ISA, T>(armneon_tag{}, mask_and_<ISA, T>(armneon_tag{}, x, as<M>(mask)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline bool none_of_(armneon_tag, M x, ControlMask mask) noexcept {
    return !any_of_<ISA, T>(armneon_tag{}, x, mask);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline sizetype count_set_(armneon_tag, M x, ControlMask mask) noexcept {
    return count_set_<ISA, N, T>(armneon_tag{}, mask_and_<ISA, T>(armneon_tag{}, x, as<M>(mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif