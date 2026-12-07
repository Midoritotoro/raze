#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_SLIDERIGHTMERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_SLIDERIGHTMERGE_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V, sizetype Slide>
    requires (native<V> && sizeof(V) == 16)
raze_nodiscard raze_always_inline V slide_right_merge_(ppc_tag, const V& x, const V& y, std::integral_constant<sizetype, Slide>) noexcept {
    using T = typename V::value_type;
    if constexpr (Slide == 0) {
        return x;
    }
    else if constexpr (Slide >= V::size()) {
        return y;
    }
    else {
        const u8 offset = static_cast<u8>(16 - Slide * sizeof(T));
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        const auto idx = vec_add(ppc_iota_u8(), vec_splats(offset));
        s = as<std::remove_cvref_t<decltype(s)>>(vec_perm(ppc_u8(ustorage(meta::get<0>(y))), ppc_u8(s), idx));
        return r;
    }
}

template <simd_type V>
    requires (native<V> && sizeof(V) == 16)
raze_nodiscard raze_always_inline V slide_right_merge_(ppc_tag, const V& x, const V& y, i32 sh) noexcept {
    using T = typename V::value_type;
    const i32 N = static_cast<i32>(V::size());
    if (sh <= 0)
        return x;
    if (sh >= N)
        return y;
    const u8 offset = static_cast<u8>(16 - sh * static_cast<i32>(sizeof(T)));
    const auto idx = vec_add(ppc_iota_u8(), vec_splats(offset));
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    s = as<std::remove_cvref_t<decltype(s)>>(vec_perm(ppc_u8(ustorage(meta::get<0>(y))), ppc_u8(s), idx));
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

