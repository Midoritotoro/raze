#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_SPLAT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_SPLAT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> splat_(ppc_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype idx = Pattern::template at<0>();

    if constexpr (idx >= V::size()) {
        V r{};
        auto& s = ustorage(meta::get<0>(r));
        s = as<std::remove_cvref_t<decltype(s)>>(ppc_zero_u8());
        return r;
    }
    else {
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        using Intrin = std::remove_cvref_t<decltype(s)>;
        constexpr int lane = static_cast<int>(idx);

        if constexpr (sizeof(T) == 1)      s = as<Intrin>(vec_splat(ppc_u8(s), lane));
        else if constexpr (sizeof(T) == 2) s = as<Intrin>(vec_splat(ppc_u16(s), lane));
        else if constexpr (sizeof(T) == 4) s = as<Intrin>(vec_splat(ppc_u32(s), lane));
        else {
            constexpr u8 base = static_cast<u8>(lane * 8);
            const traits::ppc_u8_t perm = {
                base, static_cast<u8>(base + 1), static_cast<u8>(base + 2), static_cast<u8>(base + 3),
                static_cast<u8>(base + 4), static_cast<u8>(base + 5), static_cast<u8>(base + 6), static_cast<u8>(base + 7),
                base, static_cast<u8>(base + 1), static_cast<u8>(base + 2), static_cast<u8>(base + 3),
                static_cast<u8>(base + 4), static_cast<u8>(base + 5), static_cast<u8>(base + 6), static_cast<u8>(base + 7)
            };
            s = as<Intrin>(vec_perm(ppc_u8(s), ppc_u8(s), perm));
        }
        return r;
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

