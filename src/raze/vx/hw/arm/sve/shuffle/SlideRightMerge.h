#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SLIDERIGHTMERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SLIDERIGHTMERGE_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/SlideRightMerge.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V, sizetype Slide>
raze_nodiscard raze_always_inline V slide_right_merge_(armsve_tag, const V& x, const V& y, 
    std::integral_constant<sizetype, Slide> s_c) noexcept
        requires (sve_native_simd<V>)
{
    if constexpr (!RAZE_SVE_FIXED_VLEN) return slide_right_merge_(armneon_tag{}, x, y, s_c);
    
    using T = typename V::value_type;

    if constexpr (Slide == 0) return x;
    else if constexpr (Slide >= V::size()) return y;
    else {
        constexpr u64 bytes = static_cast<u64>(sizeof(V) - Slide * sizeof(T));
        auto r = x;
        auto& s = ustorage(meta::get<0>(r));

        s = sve_ret<std::remove_cvref_t<decltype(s)>>(svext_u8(sve_u8(ustorage(meta::get<0>(y))), sve_u8(s), bytes));
        return r;
    }
}

template <simd_type V>
raze_nodiscard raze_always_inline V slide_right_merge_(armsve_tag, const V& x, const V& y, i32 sh) noexcept 
    requires (sve_native_simd<V>)
{
    if constexpr (!RAZE_SVE_FIXED_VLEN) return slide_right_merge_(armneon_tag{}, x, y, sh);

    using T = typename V::value_type;
    using Abi = abi_t<V>;

    constexpr u32 N = static_cast<u32>(V::size());
    
    if (sh <= 0) return x;
    if (static_cast<u32>(sh) >= N) return y;

    V r = x;
    
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;
    
    const u32 start = N - static_cast<u32>(sh);
    const auto pg = sve_ptrue<T>();

#if __RAZE_CUR_HAS_SVE2
    if constexpr (has_sve2<Abi::isa>) {
        if constexpr (sizeof(T) == 1) {
            const auto hi_m = svcmplt_n_u8(pg, svindex_u8(0, 1), static_cast<u8>(sh));
            const auto idx = svsel_u8(hi_m, svadd_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(start)),
                svsub_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(sh)));
            s = sve_ret<Intrin>(svsel_u8(hi_m, svtbl_u8(sve_u8(ustorage(meta::get<0>(y))), idx), svtbl_u8(sve_u8(s), idx)));
            return r;
        }
        else if constexpr (sizeof(T) == 2) {
            s = sve_ret<Intrin>(svtbl2_u16(svcreate2_u16(sve_u16(ustorage(meta::get<0>(y))), sve_u16(s)),
                svadd_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(start))));
            return r;
        }
        else if constexpr (sizeof(T) == 4) {
            s = sve_ret<Intrin>(svtbl2_u32(svcreate2_u32(sve_u32(ustorage(meta::get<0>(y))), sve_u32(s)),
                svadd_n_u32_x(pg, svindex_u32(0, 1), start)));
            return r;
        }
        else {
            s = sve_ret<Intrin>(svtbl2_u64(svcreate2_u64(sve_u64(ustorage(meta::get<0>(y))), sve_u64(s)),
                svadd_n_u64_x(pg, svindex_u64(0, 1), static_cast<u64>(start))));
            return r;
        }
    }
#endif
    (void)Abi{};
    const auto hi_m = sve_whilelt<T>(0u, static_cast<u32>(sh));

    if constexpr (sizeof(T) == 1) {
        const auto iy = svadd_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(start));
        const auto ix = svsub_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(sh));
        s = sve_ret<Intrin>(svsel_u8(hi_m, svtbl_u8(sve_u8(ustorage(meta::get<0>(y))), iy), svtbl_u8(sve_u8(s), ix)));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto iy = svadd_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(start));
        const auto ix = svsub_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(sh));
        s = sve_ret<Intrin>(svsel_u16(hi_m, svtbl_u16(sve_u16(ustorage(meta::get<0>(y))), iy), svtbl_u16(sve_u16(s), ix)));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto iy = svadd_n_u32_x(pg, svindex_u32(0, 1), start);
        const auto ix = svsub_n_u32_x(pg, svindex_u32(0, 1), static_cast<u32>(sh));
        s = sve_ret<Intrin>(svsel_u32(hi_m, svtbl_u32(sve_u32(ustorage(meta::get<0>(y))), iy), svtbl_u32(sve_u32(s), ix)));
    }
    else {
        const auto iy = svadd_n_u64_x(pg, svindex_u64(0, 1), static_cast<u64>(start));
        const auto ix = svsub_n_u64_x(pg, svindex_u64(0, 1), static_cast<u64>(sh));
        s = sve_ret<Intrin>(svsel_u64(hi_m, svtbl_u64(sve_u64(ustorage(meta::get<0>(y))), iy), svtbl_u64(sve_u64(s), ix)));
    }

    return r;
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V>
raze_nodiscard raze_always_inline V slide_right_merge_(armsve_tag, V x, V y, i32 sh) noexcept {
    const u64 n = sve_vl_for<V, T>();
    if (sh <= 0) return x;
    if (static_cast<u64>(sh) >= n) return y;

    const u64 start = n - static_cast<u64>(sh);
    const svbool_t pg = sve_ptrue_for<V, T>();

#if __RAZE_CUR_HAS_SVE2
    if constexpr (has_sve2<ISA>) {
        if constexpr (sizeof(T) == 2) {
            return sve_reinterpret<T>(svtbl2_u16(svcreate2_u16(sve_reinterpret<u16>(y), sve_reinterpret<u16>(x)),
                svadd_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(start))));
        }
        else if constexpr (sizeof(T) == 4) {
            return sve_reinterpret<T>(svtbl2_u32(svcreate2_u32(sve_reinterpret<u32>(y), sve_reinterpret<u32>(x)),
                svadd_n_u32_x(pg, svindex_u32(0, 1), static_cast<u32>(start))));
        }
        else if constexpr (sizeof(T) == 8) {
            return sve_reinterpret<T>(svtbl2_u64(svcreate2_u64(sve_reinterpret<u64>(y), sve_reinterpret<u64>(x)),
                svadd_n_u64_x(pg, svindex_u64(0, 1), start)));
        }
    }
#endif

    const svbool_t hi_m = sve_whilelt_for<V, T>(0ull, static_cast<u64>(sh));

    if constexpr (sizeof(T) == 1) {
        const auto iy = svadd_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(start));
        const auto ix = svsub_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(sh));
        return sve_reinterpret<T>(svsel_u8(hi_m, svtbl_u8(sve_reinterpret<u8>(y), iy), svtbl_u8(sve_reinterpret<u8>(x), ix)));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto iy = svadd_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(start));
        const auto ix = svsub_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(sh));
        return sve_reinterpret<T>(svsel_u16(hi_m, svtbl_u16(sve_reinterpret<u16>(y), iy), svtbl_u16(sve_reinterpret<u16>(x), ix)));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto iy = svadd_n_u32_x(pg, svindex_u32(0, 1), static_cast<u32>(start));
        const auto ix = svsub_n_u32_x(pg, svindex_u32(0, 1), static_cast<u32>(sh));
        return sve_reinterpret<T>(svsel_u32(hi_m, svtbl_u32(sve_reinterpret<u32>(y), iy), svtbl_u32(sve_reinterpret<u32>(x), ix)));
    }
    else {
        const auto iy = svadd_n_u64_x(pg, svindex_u64(0, 1), start);
        const auto ix = svsub_n_u64_x(pg, svindex_u64(0, 1), static_cast<u64>(sh));
        return sve_reinterpret<T>(svsel_u64(hi_m, svtbl_u64(sve_reinterpret<u64>(y), iy), svtbl_u64(sve_reinterpret<u64>(x), ix)));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V, sizetype Slide>
raze_nodiscard raze_always_inline V slide_right_merge_(armsve_tag, V x, V y, std::integral_constant<sizetype, Slide>) noexcept {
    if constexpr (Slide == 0) return x;
    else if constexpr (Slide >= 256) return y;
    else return slide_right_merge_<ISA, T>(armsve_tag{}, x, y, static_cast<i32>(Slide));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
