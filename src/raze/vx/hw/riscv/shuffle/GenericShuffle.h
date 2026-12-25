#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_GENERICSHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_GENERICSHUFFLE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/riscv/shuffle/Reverse.h>
#include <src/raze/vx/hw/riscv/shuffle/Splat.h>
#include <src/raze/vx/hw/riscv/shuffle/RotateLeft.h>
#include <src/raze/vx/hw/riscv/shuffle/RotateRight.h>
#include <src/raze/vx/hw/riscv/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/riscv/shuffle/SlideRight.h>
#include <array>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern, class IdxType>
consteval auto rvv_make_shuffle_indices_() noexcept {
    using V = pattern_vector_t<Pattern>;
    constexpr sizetype N = V::size();

    std::array<IdxType, N> indices{};

    for (sizetype i = 0; i < N; ++i) {
        const sizetype src = Pattern::idxs[i];
        indices[i] = (src >= N) ? static_cast<IdxType>(~IdxType(0)) : static_cast<IdxType>(src);
    }

    return indices;
}

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> generic_shuffle_(riscv_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept
    requires (rvv_native_simd<pattern_vector_t<Pattern>>)
{
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    if constexpr (is_identity(p)) return x;
    else if constexpr (is_reverse(p)) return reverse_(riscv_tag{}, x, p);
    else if constexpr (is_splat(p)) return splat_(riscv_tag{}, x, p);
    else if constexpr (is_rotate_left(p)) return rotate_left_(riscv_tag{}, x, p);
    else if constexpr (is_rotate_right(p)) return rotate_right_(riscv_tag{}, x, p);
    else if constexpr (is_slide_left(p)) return slide_left_(riscv_tag{}, x, p);
    else if constexpr (is_slide_right(p)) return slide_right_(riscv_tag{}, x, p);
    else {
        using IdxType = typename IntegerForSizeof<T>::Unsigned;
        alignas(64) static constexpr auto tbl = rvv_make_shuffle_indices_<Pattern, IdxType>();
        constexpr std::size_t vl = rvv_vl<T>();

        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        using Intrin = std::remove_cvref_t<decltype(s)>;

        if constexpr (sizeof(T) == 1 && vl < 256) {
            const auto idx = __riscv_vle8_v_u8m1(tbl.data(), vl);
            s = rvv_ret<Intrin>(__riscv_vrgather_vv_u8m1_mu(__riscv_vmsltu_vx_u8m1_b8(idx,
                static_cast<u8>(vl), vl), rvv_zero_u8(), rvv_u8(s), idx, vl));
        }
        else if constexpr (sizeof(T) == 1) {
            alignas(64) static constexpr auto tbl16 = rvv_make_shuffle_indices_<Pattern, u16>();
            const auto idx = __riscv_vle16_v_u16m2(tbl16.data(), vl);
            s = rvv_ret<Intrin>(__riscv_vrgatherei16_vv_u8m1_mu(__riscv_vmsltu_vx_u16m2_b8(idx,
                static_cast<u16>(vl), vl), rvv_zero_u8(), rvv_u8(s), idx, vl));
        }
        else if constexpr (sizeof(T) == 2) {
            const auto idx = __riscv_vle16_v_u16m1(tbl.data(), vl);
            s = rvv_ret<Intrin>(__riscv_vrgather_vv_u16m1_mu(__riscv_vmsltu_vx_u16m1_b16(idx, 
                static_cast<u16>(vl), vl), __riscv_vmv_v_x_u16m1(0, vl), rvv_u16(s), idx, vl));
        }
        else if constexpr (sizeof(T) == 4) {
            const auto idx = __riscv_vle32_v_u32m1(tbl.data(), vl);
            s = rvv_ret<Intrin>(__riscv_vrgather_vv_u32m1_mu(__riscv_vmsltu_vx_u32m1_b32(idx, 
                static_cast<u32>(vl), vl), __riscv_vmv_v_x_u32m1(0, vl), rvv_u32(s), idx, vl));
        }
        else {
            const auto idx = __riscv_vle64_v_u64m1(tbl.data(), vl);
            s = rvv_ret<Intrin>(__riscv_vrgather_vv_u64m1_mu(__riscv_vmsltu_vx_u64m1_b64(idx, 
                static_cast<u64>(vl), vl), __riscv_vmv_v_x_u64m1(0, vl), rvv_u64(s), idx, vl));
        }

        return r;
    }
}

template <simd_type V, index_simd_type Index>
raze_nodiscard raze_always_inline V generic_shuffle_(riscv_tag, const V& x, const Index& idx) noexcept 
    requires (rvv_native_simd<V> && index_type_for<Index, V>)
{
    using T = typename V::value_type;
    constexpr std::size_t vl = rvv_vl<T>();

    const auto sx = ustorage(meta::get<0>(x));
    const auto sidx = ustorage(meta::get<0>(idx));
    auto r = x;

    auto& dst = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(dst)>;

    if constexpr (sizeof(T) == 1 && vl < 256) {
        dst = rvv_ret<Intrin>(__riscv_vrgather_vv_u8m1_mu(__riscv_vmsltu_vx_u8m1_b8(rvv_u8(sidx),
            static_cast<u8>(vl), vl), rvv_zero_u8(), rvv_u8(sx), rvv_u8(sidx), vl));
    }
    else if constexpr (sizeof(T) == 1) {
        const auto idx16 = __riscv_vzext_vf2_u16m2(rvv_u8(sidx), vl);
        dst = rvv_ret<Intrin>(__riscv_vrgatherei16_vv_u8m1_mu(__riscv_vmsltu_vx_u16m2_b8(idx16,
            static_cast<u16>(vl), vl), rvv_zero_u8(), rvv_u8(sx), idx16, vl));
    }
    else if constexpr (sizeof(T) == 2) {
        dst = rvv_ret<Intrin>(__riscv_vrgather_vv_u16m1_mu(__riscv_vmsltu_vx_u16m1_b16(rvv_u16(sidx),
            static_cast<u16>(vl), vl), __riscv_vmv_v_x_u16m1(0, vl), rvv_u16(sx), rvv_u16(sidx), vl));
    }
    else if constexpr (sizeof(T) == 4) {
        dst = rvv_ret<Intrin>(__riscv_vrgather_vv_u32m1_mu(__riscv_vmsltu_vx_u32m1_b32(rvv_u32(sidx),
            static_cast<u32>(vl), vl), __riscv_vmv_v_x_u32m1(0, vl), rvv_u32(sx), rvv_u32(sidx), vl));
    }
    else {
        dst = rvv_ret<Intrin>(__riscv_vrgather_vv_u64m1_mu(__riscv_vmsltu_vx_u64m1_b64(rvv_u64(sidx), 
            static_cast<u64>(vl), vl), __riscv_vmv_v_x_u64m1(0, vl), rvv_u64(sx), rvv_u64(sidx), vl));
    }

    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
