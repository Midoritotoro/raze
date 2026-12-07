#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_REDUCE_REDUCEADD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_REDUCE_REDUCEADD_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/x86/reduce/ReduceAddType.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(ppc_tag, V x) noexcept {
    using R = reduce_type<T>;
    if constexpr (std::is_same_v<T, f32>) {
#if RAZE_HAS_VSX_SUPPORT
        const auto fx = ppc_f32(x);
        const auto dsum = vec_add(vec_doubleh(fx), vec_doublel(fx));
        return static_cast<R>(dsum[0] + dsum[1]);
#else
        const auto fx = ppc_f32(x);
        return static_cast<R>(fx[0]) + static_cast<R>(fx[1]) + static_cast<R>(fx[2]) + static_cast<R>(fx[3]);
#endif
    }
    else if constexpr (std::is_same_v<T, f64>) {
#if RAZE_HAS_VSX_SUPPORT
        const auto dx = ppc_f64(x);
        return static_cast<R>(dx[0] + dx[1]);
#else
        return R{};
#endif
    }
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) {
        const auto s = vec_sum4s(ppc_s8(x), vec_splat_s32(0));
        return static_cast<R>(s[0]) + static_cast<R>(s[1]) + static_cast<R>(s[2]) + static_cast<R>(s[3]);
    }
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) {
        const auto s = vec_sum4s(ppc_u8(x), as<traits::ppc_u32_t>(ppc_zero_u8()));
        return static_cast<R>(s[0]) + static_cast<R>(s[1]) + static_cast<R>(s[2]) + static_cast<R>(s[3]);
    }
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) {
        const auto s = ppc_s16(x);
        const auto sum32 = vec_add(vec_unpackh(s), vec_unpackl(s));
        return static_cast<R>(sum32[0]) + static_cast<R>(sum32[1]) + static_cast<R>(sum32[2]) + static_cast<R>(sum32[3]);
    }
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) {
        const auto z = (traits::ppc_u8_t)ppc_zero_u8();
        const auto u = ppc_u16(x);
#if raze_byte_order == raze_little_endian
        const auto lo = (traits::ppc_u32_t)vec_mergeh(u, (traits::ppc_u16_t)z);
        const auto hi = (traits::ppc_u32_t)vec_mergel(u, (traits::ppc_u16_t)z);
#else
        const auto lo = (traits::ppc_u32_t)vec_mergeh((traits::ppc_u16_t)z, u);
        const auto hi = (traits::ppc_u32_t)vec_mergel((traits::ppc_u16_t)z, u);
#endif
        const auto sum32 = vec_add(lo, hi);
        return static_cast<R>(sum32[0]) + static_cast<R>(sum32[1]) + static_cast<R>(sum32[2]) + static_cast<R>(sum32[3]);
    }
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) {
        const auto s = ppc_s32(x);
        return static_cast<R>(s[0]) + static_cast<R>(s[1]) + static_cast<R>(s[2]) + static_cast<R>(s[3]);
    }
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) {
        const auto u = ppc_u32(x);
        return static_cast<R>(u[0]) + static_cast<R>(u[1]) + static_cast<R>(u[2]) + static_cast<R>(u[3]);
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        if constexpr (std::is_signed_v<T>) {
            const auto s = ppc_s64(x);
            return static_cast<R>(s[0] + s[1]);
        }
        else {
            const auto u = ppc_u64(x);
            return static_cast<R>(u[0] + u[1]);
        }
#else
        return R{};
#endif
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(ppc_tag, V x, M mask) noexcept {
    return reduce_add_<ISA, T>(ppc_tag{}, ppc_selectz_raw(x, mask));
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(ppc_tag, V x, M mask, V src) noexcept {
    return reduce_add_<ISA, T>(ppc_tag{}, ppc_select_raw(x, src, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

