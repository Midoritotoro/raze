#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_SLIDERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_SLIDERIGHT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> slide_right_(armneon_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;

    constexpr sizetype raw_shift = get_slide_right_shift(p);
    constexpr sizetype shift = (raw_shift == shuffle_zero) ? V::size() : raw_shift;

    if constexpr (shift == 0) {
        return x;
    }
    else if constexpr (shift >= V::size()) {
        V r{};
        auto& s = ustorage(meta::get<0>(r));
        s = as<std::remove_cvref_t<decltype(s)>>(vdupq_n_u8(0));
        return r;
    }
    else {
        constexpr i32 bytes = static_cast<i32>(16 - shift * sizeof(T));
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        s = as<std::remove_cvref_t<decltype(s)>>(vextq_u8(vdupq_n_u8(0), neon_u8(s), bytes));
        return r;
    }
}

template <simd_type V>
    requires (native<V> && sizeof(V) == 16)
raze_nodiscard raze_always_inline V slide_right_(armneon_tag, const V& x, i32 shift) noexcept {
    using T = typename V::value_type;
    if (shift <= 0) return x;
    const i32 byte_shift = shift * static_cast<i32>(sizeof(T));
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;
    if (byte_shift >= 16) {
        s = as<Intrin>(vdupq_n_u8(0));
    }
    else {
        const auto idx = vsubq_u8(neon_iota_u8(), vdupq_n_u8(static_cast<u8>(byte_shift)));
        s = as<Intrin>(vqtbl1q_u8(neon_u8(s), idx));
    }
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_SLIDERIGHT_H_
