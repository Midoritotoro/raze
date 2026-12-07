#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_REVERSE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_REVERSE_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> reverse_(ppc_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;

    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;
    const auto u = ppc_u8(s);

    if constexpr (sizeof(T) == 1) {
#if RAZE_HAS_VSX_SUPPORT
        if constexpr (has_vsx_p9<V::abi_type::isa>) {
            s = as<Intrin>(vec_revb(u));
            return r;
        }
#endif
        const traits::ppc_u8_t idx = { 15,14,13,12, 11,10,9,8, 7,6,5,4, 3,2,1,0 };
        s = as<Intrin>(vec_perm(u, u, idx));
    }
    else if constexpr (sizeof(T) == 2) {
        const traits::ppc_u8_t idx = { 14,15, 12,13, 10,11, 8,9, 6,7, 4,5, 2,3, 0,1 };
        s = as<Intrin>(vec_perm(u, u, idx));
    }
    else if constexpr (sizeof(T) == 4) {
        const traits::ppc_u8_t idx = { 12,13,14,15, 8,9,10,11, 4,5,6,7, 0,1,2,3 };
        s = as<Intrin>(vec_perm(u, u, idx));
    }
    else {
        const traits::ppc_u8_t idx = { 8,9,10,11,12,13,14,15, 0,1,2,3,4,5,6,7 };
        s = as<Intrin>(vec_perm(u, u, idx));
    }
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

