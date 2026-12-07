#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_SLIDERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_SLIDERIGHT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> slide_right_(ppc_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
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
        s = as<std::remove_cvref_t<decltype(s)>>(ppc_zero_u8());
        return r;
    }
    else {
        const u8 bytes = static_cast<u8>(16 - shift * sizeof(T));
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        const auto idx = vec_add(ppc_iota_u8(), vec_splats(bytes));
        s = as<std::remove_cvref_t<decltype(s)>>(vec_perm(ppc_zero_u8(), ppc_u8(s), idx));
        return r;
    }
}

template <simd_type V>
    requires (native<V> && sizeof(V) == 16)
raze_nodiscard raze_always_inline V slide_right_(ppc_tag, const V& x, i32 shift) noexcept {
    using T = typename V::value_type;
    if (shift <= 0)
        return x;
    const i32 byte_shift = shift * static_cast<i32>(sizeof(T));
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;
    if (byte_shift >= 16) {
        s = as<Intrin>(ppc_zero_u8());
    }
    else {
        const auto idx = vec_add(ppc_iota_u8(), vec_splats(static_cast<u8>(16 - byte_shift)));
        s = as<Intrin>(vec_perm(ppc_zero_u8(), ppc_u8(s), idx));
    }
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

