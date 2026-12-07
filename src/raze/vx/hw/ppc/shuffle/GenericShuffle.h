#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_GENERICSHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_SHUFFLE_GENERICSHUFFLE_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/ppc/shuffle/Reverse.h>
#include <src/raze/vx/hw/ppc/shuffle/Splat.h>
#include <src/raze/vx/hw/ppc/shuffle/RotateLeft.h>
#include <src/raze/vx/hw/ppc/shuffle/RotateRight.h>
#include <src/raze/vx/hw/ppc/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/ppc/shuffle/SlideRight.h>
#include <src/raze/vx/hw/ppc/compare/Equal.h>
#include <src/raze/vx/hw/ppc/memory/Load.h>
#include <array>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
consteval auto ppc_make_shuffle_bytes_() noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype N = V::size();
    constexpr sizetype esz = sizeof(T);
    std::array<u8, 16> bytes{};
    for (sizetype i = 0; i < N; ++i) {
        const sizetype src = Pattern::idxs[i];
        if (src >= N) {
            for (sizetype b = 0; b < esz; ++b)
                bytes[i * esz + b] = 0x10u;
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
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> generic_shuffle_(ppc_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    if constexpr (is_identity(p))          return x;
    else if constexpr (is_reverse(p))     return reverse_(ppc_tag{}, x, p);
    else if constexpr (is_splat(p))       return splat_(ppc_tag{}, x, p);
    else if constexpr (is_rotate_left(p)) return rotate_left_(ppc_tag{}, x, p);
    else if constexpr (is_rotate_right(p))return rotate_right_(ppc_tag{}, x, p);
    else if constexpr (is_slide_left(p))  return slide_left_(ppc_tag{}, x, p);
    else if constexpr (is_slide_right(p)) return slide_right_(ppc_tag{}, x, p);
    else {
        alignas(16) static constexpr auto tbl = ppc_make_shuffle_bytes_<Pattern>();
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        const auto perm = loada_<V::abi_type::isa, traits::ppc_u8_t>(ppc_tag{}, tbl.data());
        s = as<std::remove_cvref_t<decltype(s)>>(vec_perm(ppc_u8(s), ppc_zero_u8(), perm));
        return r;
    }
}

template <simd_type V, index_simd_type Index>
    requires (native<V> && sizeof(V) == 16 && index_type_for<Index, V>)
raze_nodiscard raze_always_inline V generic_shuffle_(ppc_tag, const V& x, const Index& idx) noexcept {
    using T = typename V::value_type;
    const auto sx = ustorage(meta::get<0>(x));
    const auto sidx = ustorage(meta::get<0>(idx));
    V r = x;
    auto& dst = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(dst)>;
    const auto z = ppc_zero_u8();

    if constexpr (sizeof(T) == 1) {
        const auto clamped = vec_min(ppc_u8(sidx), vec_splats(u8(16)));
        dst = as<Intrin>(vec_perm(ppc_u8(sx), z, clamped));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto u = ppc_u16(sidx);
        const auto oob = (traits::ppc_u16_t)vec_cmpge(u, vec_splats(u16(8)));
#if raze_byte_order == raze_little_endian
        const auto raw = vec_add(vec_mladd(u, vec_splats(u16(0x0202u)), as<traits::ppc_u16_t>(z)), vec_splats(u16(0x0100u)));
#else
        const auto raw = vec_add(vec_mladd(u, vec_splats(u16(0x0202u)), as<traits::ppc_u16_t>(z)), vec_splats(u16(0x0001u)));
#endif
        const auto byte_idx = vec_sel(raw, vec_splats(u16(0x1010u)), oob);
        dst = as<Intrin>(vec_perm(ppc_u8(sx), z, ppc_u8(byte_idx)));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto u = ppc_u32(sidx);
        const auto oob = (traits::ppc_u32_t)vec_cmpge(u, vec_splats(u32(4)));
#if raze_byte_order == raze_little_endian
        const auto raw = vec_add(u * vec_splats(u32(0x04040404u)), vec_splats(u32(0x03020100u)));
#else
        const auto raw = vec_add(u * vec_splats(u32(0x04040404u)), vec_splats(u32(0x00010203u)));
#endif
        const auto byte_idx = vec_sel(raw, vec_splats(u32(0x10101010u)), oob);
        dst = as<Intrin>(vec_perm(ppc_u8(sx), z, ppc_u8(byte_idx)));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const auto ux = ppc_u64(sx);
        const auto uidx = ppc_u64(sidx);
        const auto x0 = vec_splats(ux[0]);
        const auto x1 = vec_splats(ux[1]);
        const auto m0 = equal_<V::abi_type::isa, u64>(ppc_tag{}, uidx, as<traits::ppc_u64_t>(z));
        const auto m1 = equal_<V::abi_type::isa, u64>(ppc_tag{}, uidx, vec_splats(1ull));
        dst = as<Intrin>(vec_sel(vec_sel(as<traits::ppc_u64_t>(z), x1, m1), x0, m0));
#endif
    }
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

