#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_REDUCE_FOLD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_REDUCE_FOLD_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/access/Extract.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, class Reduce>
raze_nodiscard raze_always_inline T mirror_fold_(ppc_tag, V x, Reduce reduce) noexcept {
    const auto z = ppc_zero_u8();
    if constexpr (sizeof(T) <= 8)
        x = reduce(x, as<V>(vec_perm(ppc_u8(x), z, vec_add(ppc_iota_u8(), vec_splats(u8(8))))));
    if constexpr (sizeof(T) <= 4)
        x = reduce(x, as<V>(vec_perm(ppc_u8(x), z, vec_add(ppc_iota_u8(), vec_splats(u8(4))))));
    if constexpr (sizeof(T) <= 2)
        x = reduce(x, as<V>(vec_perm(ppc_u8(x), z, vec_add(ppc_iota_u8(), vec_splats(u8(2))))));
    if constexpr (sizeof(T) == 1)
        x = reduce(x, as<V>(vec_perm(ppc_u8(x), z, vec_add(ppc_iota_u8(), vec_splats(u8(1))))));
    return extract_<ISA, T>(ppc_tag{}, x, std::integral_constant<sizetype, 0>{});
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

