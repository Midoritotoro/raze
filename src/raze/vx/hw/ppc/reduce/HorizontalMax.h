#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_REDUCE_HORIZONTALMAX_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_REDUCE_HORIZONTALMAX_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/ppc/access/Extract.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline T horizontal_max_(ppc_tag, V x) noexcept {
    if constexpr (sizeof(T) == 8) {
#if RAZE_HAS_VSX_SUPPORT
        if constexpr (std::is_same_v<T, f64>) {
            const auto d = ppc_f64(x);
            const auto swapped = as<traits::ppc_f64_t>(vec_perm(ppc_u8(d), ppc_u8(d),
                traits::ppc_u8_t{ 8,9,10,11,12,13,14,15, 0,1,2,3,4,5,6,7 }));
            return vec_extract(vec_max(d, swapped), 0);
        }
        else if constexpr (std::is_same_v<T, i64>) {
            const auto s = ppc_s64(x);
            return static_cast<T>(s[0] > s[1] ? s[0] : s[1]);
        }
        else {
            const auto u = ppc_u64(x);
            return static_cast<T>(u[0] > u[1] ? u[0] : u[1]);
        }
#else
        return T{};
#endif
    }
    else {
        const auto z = ppc_zero_u8();
        V cur = vertical_max_<ISA, T>(ppc_tag{}, x, as<V>(vec_perm(ppc_u8(x), z, vec_add(ppc_iota_u8(), vec_splats(u8(8))))));
        cur = vertical_max_<ISA, T>(ppc_tag{}, cur, as<V>(vec_perm(ppc_u8(cur), z, vec_add(ppc_iota_u8(), vec_splats(u8(4))))));
        if constexpr (sizeof(T) <= 2)
            cur = vertical_max_<ISA, T>(ppc_tag{}, cur, as<V>(vec_perm(ppc_u8(cur), z, vec_add(ppc_iota_u8(), vec_splats(u8(2))))));
        if constexpr (sizeof(T) == 1)
            cur = vertical_max_<ISA, T>(ppc_tag{}, cur, as<V>(vec_perm(ppc_u8(cur), z, vec_add(ppc_iota_u8(), vec_splats(u8(1))))));
        return extract_<ISA, T>(ppc_tag{}, cur, std::integral_constant<sizetype, 0>{});
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline T horizontal_max_(ppc_tag, V x, M mask) noexcept {
    return horizontal_max_<ISA, T>(ppc_tag{}, ppc_selectz_raw(x, mask));
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline T horizontal_max_(ppc_tag, V x, M mask, V src) noexcept {
    return horizontal_max_<ISA, T>(ppc_tag{}, ppc_select_raw(x, src, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif
