#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_REM_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_REM_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/arithmetic/Div.h>
#include <src/raze/vx/hw/ppc/arithmetic/Mul.h>
#include <src/raze/vx/hw/ppc/arithmetic/Sub.h>
#include <limits>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::integral T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V rem_(ppc_tag, V x, V y) noexcept {
#if RAZE_HAS_VSX_SUPPORT
    if constexpr (has_vsx_p10<ISA> && (sizeof(T) == 4 || sizeof(T) == 8)) {
        const V q = div_<ISA, T>(ppc_tag{}, x, y);
        const V prod = mul_<ISA, T>(ppc_tag{}, q, y);
        const V r = sub_<ISA, T>(ppc_tag{}, x, prod);
        if constexpr (sizeof(T) == 4) {
            const auto eq0 = (traits::ppc_u32_t)vec_cmpeq(ppc_u32(y), vec_splats(u32(0)));
            return as<V>(vec_andc(ppc_u32(r), eq0));
        }
        else {
            const auto eq0 = (traits::ppc_u64_t)vec_cmpeq(ppc_u64(y), vec_splats(0ull));
            return as<V>(vec_andc(ppc_u64(r), eq0));
        }
    }
    else
#endif
    {
        const auto sx = cpu_unpack<T>(x);
        const auto sy = cpu_unpack<T>(y);
        std::array<T, 16 / sizeof(T)> out{};
        for (sizetype i = 0; i < (16 / sizeof(T)); ++i) {
            const T a = sx[i];
            const T b = sy[i];
            if (b == 0) {
                out[i] = T(0);
            }
            else if constexpr (std::is_signed_v<T>) {
                out[i] = (a == std::numeric_limits<T>::min() && b == T(-1)) ? T(0) : static_cast<T>(a % b);
            }
            else {
                out[i] = static_cast<T>(a % b);
            }
        }
        return cpu_pack<V>(out);
    }
}

template <arch::ISA ISA, std::integral T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V rem_(ppc_tag, V x, T y) noexcept {
    if constexpr (sizeof(T) == 1)      return rem_<ISA, T>(ppc_tag{}, x, as<V>(vec_splats(static_cast<u8>(y))));
    else if constexpr (sizeof(T) == 2) return rem_<ISA, T>(ppc_tag{}, x, as<V>(vec_splats(static_cast<u16>(y))));
    else if constexpr (sizeof(T) == 4) return rem_<ISA, T>(ppc_tag{}, x, as<V>(vec_splats(static_cast<u32>(y))));
    else {
#if RAZE_HAS_VSX_SUPPORT
        return rem_<ISA, T>(ppc_tag{}, x, as<V>(vec_splats(static_cast<unsigned long long>(y))));
#else
        return x;
#endif
    }
}

template <arch::ISA ISA, std::integral T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V rem_(ppc_tag, V x, V y, M mask) noexcept {
    return ppc_selectz_raw(rem_<ISA, T>(ppc_tag{}, x, y), mask);
}

template <arch::ISA ISA, std::integral T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V rem_(ppc_tag, V x, V y, M mask, V src) noexcept {
    return ppc_select_raw(rem_<ISA, T>(ppc_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, std::integral T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V rem_(ppc_tag, V x, T y, M mask) noexcept {
    return ppc_selectz_raw(rem_<ISA, T>(ppc_tag{}, x, y), mask);
}

template <arch::ISA ISA, std::integral T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V rem_(ppc_tag, V x, T y, M mask, V src) noexcept {
    return ppc_select_raw(rem_<ISA, T>(ppc_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

