#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_REVERSE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_REVERSE_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> reverse_(armneon_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;

    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;

    if constexpr (sizeof(T) == 1) {
        const auto rev64 = vrev64q_u8(neon_u8(s));
        s = as<Intrin>(vextq_u8(rev64, rev64, 8));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto rev64 = vrev64q_u16(neon_u16(s));
        s = as<Intrin>(vextq_u16(rev64, rev64, 4));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto rev64 = vrev64q_u32(neon_u32(s));
        s = as<Intrin>(vextq_u32(rev64, rev64, 2));
    }
    else {
        const auto u = neon_u64(s);
        s = as<Intrin>(vextq_u64(u, u, 1));
    }
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_REVERSE_H_
