#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_ROTATERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_ROTATERIGHT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> rotate_right_(ppc_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype shift = get_rotate_right_shift(p) % V::size();
    if constexpr (shift == 0) {
        return x;
    }
    else {
        const u8 bytes = static_cast<u8>((16u - shift * sizeof(T)) & 15u);
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        const auto u = ppc_u8(s);
        const auto idx = vec_and(vec_add(ppc_iota_u8(), vec_splats(bytes)), vec_splats(u8(15)));
        s = as<std::remove_cvref_t<decltype(s)>>(vec_perm(u, u, idx));
        return r;
    }
}

template <simd_type V>
    requires (native<V> && sizeof(V) == 16)
raze_nodiscard raze_always_inline V rotate_right_(ppc_tag, const V& x, i32 shift) noexcept {
    using T = typename V::value_type;
    constexpr u32 N = static_cast<u32>(V::size());
    const u32 sh = static_cast<u32>(shift) % N;
    const u8 byte_shift = static_cast<u8>((16u - sh * sizeof(T)) & 15u);
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    const auto u = ppc_u8(s);
    const auto idx = vec_and(vec_add(ppc_iota_u8(), vec_splats(byte_shift)), vec_splats(u8(15)));
    s = as<std::remove_cvref_t<decltype(s)>>(vec_perm(u, u, idx));
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

