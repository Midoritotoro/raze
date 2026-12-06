#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_GENERICSHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_GENERICSHUFFLE_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/neon/shuffle/Reverse.h>
#include <src/raze/vx/hw/arm/neon/shuffle/Splat.h>
#include <src/raze/vx/hw/arm/neon/shuffle/RotateLeft.h>
#include <src/raze/vx/hw/arm/neon/shuffle/RotateRight.h>
#include <src/raze/vx/hw/arm/neon/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/arm/neon/shuffle/SlideRight.h>
#include <array>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
consteval auto neon_make_shuffle_bytes_() noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype N = V::size();
    constexpr sizetype esz = sizeof(T);
    std::array<u8, 16> bytes{};
    for (sizetype i = 0; i < N; ++i) {
        const sizetype src = Pattern::idxs[i];
        if (src >= N) {
            for (sizetype b = 0; b < esz; ++b)
                bytes[i * esz + b] = 0xFFu;
        }
        else {
            for (sizetype b = 0; b < esz; ++b)
                bytes[i * esz + b] = static_cast<u8>(src * esz + b);
        }
    }
    return bytes;
}

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> generic_shuffle_(armneon_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;

    if constexpr (is_identity(p)) {
        return x;
    }
    else if constexpr (is_reverse(p)) {
        return reverse_(armneon_tag{}, x, p);
    }
    else if constexpr (is_splat(p)) {
        return splat_(armneon_tag{}, x, p);
    }
    else if constexpr (is_rotate_left(p)) {
        return rotate_left_(armneon_tag{}, x, p);
    }
    else if constexpr (is_rotate_right(p)) {
        return rotate_right_(armneon_tag{}, x, p);
    }
    else if constexpr (is_slide_left(p)) {
        return slide_left_(armneon_tag{}, x, p);
    }
    else if constexpr (is_slide_right(p)) {
        return slide_right_(armneon_tag{}, x, p);
    }
    else if constexpr (is_interleave_low(p) && sizeof(T) >= 1) {
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        using Intrin = std::remove_cvref_t<decltype(s)>;
        if constexpr (sizeof(T) == 1)      s = as<Intrin>(vzip1q_u8(neon_u8(s), vextq_u8(neon_u8(s), neon_u8(s), 8)));
        else if constexpr (sizeof(T) == 2) s = as<Intrin>(vzip1q_u16(neon_u16(s), vextq_u16(neon_u16(s), neon_u16(s), 4)));
        else if constexpr (sizeof(T) == 4) s = as<Intrin>(vzip1q_u32(neon_u32(s), vextq_u32(neon_u32(s), neon_u32(s), 2)));
        else                               return x;
        return r;
    }
    else {
        alignas(16) static constexpr auto tbl = neon_make_shuffle_bytes_<Pattern>();
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        s = as<std::remove_cvref_t<decltype(s)>>(vqtbl1q_u8(neon_u8(s), vld1q_u8(tbl.data())));
        return r;
    }
}

template <simd_type V, index_simd_type Index>
    requires (native<V> && sizeof(V) == 16 && index_type_for<Index, V>)
raze_nodiscard raze_always_inline V generic_shuffle_(armneon_tag, const V& x, const Index& idx) noexcept {
    using T = typename V::value_type;
    const auto sx = ustorage(meta::get<0>(x));
    const auto sidx = ustorage(meta::get<0>(idx));
    V r = x;
    auto& dst = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(dst)>;

    if constexpr (sizeof(T) == 1) {
        dst = as<Intrin>(vqtbl1q_u8(neon_u8(sx), neon_u8(sidx)));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto oob = vcgeq_u16(neon_u16(sidx), vdupq_n_u16(8u));
        const auto byte_idx = vorrq_u16(vaddq_u16(vmulq_n_u16(neon_u16(sidx), 0x0202u), vdupq_n_u16(0x0100u)), oob);
        dst = as<Intrin>(vqtbl1q_u8(neon_u8(sx), vreinterpretq_u8_u16(byte_idx)));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto oob = vcgeq_u32(neon_u32(sidx), vdupq_n_u32(4u));
        const auto byte_idx = vorrq_u32(vaddq_u32(vmulq_n_u32(neon_u32(sidx), 0x04040404u), vdupq_n_u32(0x03020100u)), oob);
        dst = as<Intrin>(vqtbl1q_u8(neon_u8(sx), vreinterpretq_u8_u32(byte_idx)));
    }
    else {
        const auto ux = neon_u64(sx);
        const auto uidx = neon_u64(sidx);
        const auto x0 = vdupq_laneq_u64(ux, 0);
        const auto x1 = vdupq_laneq_u64(ux, 1);
        const auto m0 = vceqq_u64(uidx, vdupq_n_u64(0));
        const auto m1 = vceqq_u64(uidx, vdupq_n_u64(1));
        dst = as<Intrin>(vbslq_u64(m0, x0, vbslq_u64(m1, x1, vdupq_n_u64(0))));
    }
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_SHUFFLE_GENERICSHUFFLE_H_
