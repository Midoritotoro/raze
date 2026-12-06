#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_SPLAT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_SPLAT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> splat_(armneon_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype idx = Pattern::template at<0>();

    if constexpr (idx >= V::size()) {
        V r{};
        auto& s = ustorage(meta::get<0>(r));
        s = as<std::remove_cvref_t<decltype(s)>>(vdupq_n_u8(0));
        return r;
    }
    else {
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        using Intrin = std::remove_cvref_t<decltype(s)>;
        constexpr int lane = static_cast<int>(idx);

        if constexpr (std::is_same_v<T, f32>)      s = as<Intrin>(vdupq_laneq_f32(neon_f32(s), lane));
        else if constexpr (std::is_same_v<T, f64>) s = as<Intrin>(vdupq_laneq_f64(neon_f64(s), lane));
        else if constexpr (sizeof(T) == 1)         s = as<Intrin>(vdupq_laneq_u8(neon_u8(s), lane));
        else if constexpr (sizeof(T) == 2)         s = as<Intrin>(vdupq_laneq_u16(neon_u16(s), lane));
        else if constexpr (sizeof(T) == 4)         s = as<Intrin>(vdupq_laneq_u32(neon_u32(s), lane));
        else                                       s = as<Intrin>(vdupq_laneq_u64(neon_u64(s), lane));
        return r;
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_SPLAT_H_
