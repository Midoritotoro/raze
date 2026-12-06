#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_SLIDERIGHTMERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_SLIDERIGHTMERGE_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V, sizetype Slide>
    requires (native<V> && sizeof(V) == 16)
raze_nodiscard raze_always_inline V slide_right_merge_(armneon_tag, const V& x, const V& y, std::integral_constant<sizetype, Slide>) noexcept {
    using T = typename V::value_type;
    if constexpr (Slide == 0) {
        return x;
    }
    else if constexpr (Slide >= V::size()) {
        return y;
    }
    else {
        constexpr i32 bytes = static_cast<i32>(16 - Slide * sizeof(T));
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        s = as<std::remove_cvref_t<decltype(s)>>(vextq_u8(neon_u8(ustorage(meta::get<0>(y))), neon_u8(s), bytes));
        return r;
    }
}

template <simd_type V>
    requires (native<V> && sizeof(V) == 16)
raze_nodiscard raze_always_inline V slide_right_merge_(armneon_tag, const V& x, const V& y, i32 sh) noexcept {
    using T = typename V::value_type;
    const i32 N = static_cast<i32>(V::size());
    if (sh <= 0) return x;
    if (sh >= N) return y;
    const u8 offset = static_cast<u8>(16 - sh * static_cast<i32>(sizeof(T)));
    const uint8x16x2_t tbl_src{ { neon_u8(ustorage(meta::get<0>(y))), neon_u8(ustorage(meta::get<0>(x))) } };
    const auto idx = vaddq_u8(neon_iota_u8(), vdupq_n_u8(offset));
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    s = as<std::remove_cvref_t<decltype(s)>>(vqtbl2q_u8(tbl_src, idx));
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_SLIDERIGHTMERGE_H_
