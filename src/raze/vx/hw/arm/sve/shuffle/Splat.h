#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SPLAT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SPLAT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/Splat.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (sve_native_simd<pattern_vector_t<Pattern>>)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> splat_(armsve_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype idx = Pattern::template at<0>();

    if constexpr (idx >= V::size()) {
        V r{};
        auto& s = ustorage(meta::get<0>(r));
        s = sve_ret<std::remove_cvref_t<decltype(s)>>(svdup_n_u8(0));
        return r;
    }
    else {
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        using Intrin = std::remove_cvref_t<decltype(s)>;
        if constexpr (sizeof(T) == 1) {
            if constexpr (idx < 64) s = sve_ret<Intrin>(svdup_lane_u8(sve_u8(s), static_cast<uint64_t>(idx)));
            else s = sve_ret<Intrin>(svtbl_u8(sve_u8(s), svdup_n_u8(static_cast<u8>(idx))));
        }
        else if constexpr (sizeof(T) == 2) {
            if constexpr (idx < 32) s = sve_ret<Intrin>(svdup_lane_u16(sve_u16(s), static_cast<uint64_t>(idx)));
            else s = sve_ret<Intrin>(svtbl_u16(sve_u16(s), svdup_n_u16(static_cast<u16>(idx))));
        }
        else if constexpr (sizeof(T) == 4) {
            if constexpr (idx < 16) s = sve_ret<Intrin>(svdup_lane_u32(sve_u32(s), static_cast<uint64_t>(idx)));
            else s = sve_ret<Intrin>(svtbl_u32(sve_u32(s), svdup_n_u32(static_cast<u32>(idx))));
        }
        else {
            if constexpr (idx < 8) s = sve_ret<Intrin>(svdup_lane_u64(sve_u64(s), static_cast<uint64_t>(idx)));
            else s = sve_ret<Intrin>(svtbl_u64(sve_u64(s), svdup_n_u64(static_cast<u64>(idx))));
        }
        return r;
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SPLAT_H_
