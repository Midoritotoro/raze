#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SLIDERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SLIDERIGHT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/SlideRight.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (sve_native_simd<pattern_vector_t<Pattern>>)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> slide_right_(armsve_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    if constexpr (!RAZE_SVE_FIXED_VLEN) {
        return slide_right_(armneon_tag{}, x, p);
    }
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
        s = sve_ret<std::remove_cvref_t<decltype(s)>>(svdup_n_u8(0));
        return r;
    }
    else {
        constexpr u64 bytes = static_cast<u64>(sizeof(V) - shift * sizeof(T));
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        s = sve_ret<std::remove_cvref_t<decltype(s)>>(svext_u8(svdup_n_u8(0), sve_u8(s), bytes));
        return r;
    }
}

template <simd_type V>
    requires (sve_native_simd<V>)
raze_nodiscard raze_always_inline V slide_right_(armsve_tag, const V& x, i32 shift) noexcept {
    using T = typename V::value_type;
    constexpr u32 N = static_cast<u32>(V::size());
    if (shift <= 0) return x;
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;

    if (static_cast<u32>(shift) >= N) {
        s = sve_ret<Intrin>(svdup_n_u8(0));
        return r;
    }

    const svbool_t pg = sve_ptrue<T>();
    const svbool_t valid = svnot_b_z(pg, sve_whilelt<T>(0u, static_cast<u32>(shift)));
    if constexpr (sizeof(T) == 1) {
        const auto idx = svsub_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(shift));
        s = sve_ret<Intrin>(svsel_u8(valid, svtbl_u8(sve_u8(s), idx), svdup_n_u8(0)));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto idx = svsub_n_u16_x(pg, svindex_u16(0, 1), static_cast<u16>(shift));
        s = sve_ret<Intrin>(svsel_u16(valid, svtbl_u16(sve_u16(s), idx), svdup_n_u16(0)));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto idx = svsub_n_u32_x(pg, svindex_u32(0, 1), static_cast<u32>(shift));
        s = sve_ret<Intrin>(svsel_u32(valid, svtbl_u32(sve_u32(s), idx), svdup_n_u32(0)));
    }
    else {
        const auto idx = svsub_n_u64_x(pg, svindex_u64(0, 1), static_cast<u64>(shift));
        s = sve_ret<Intrin>(svsel_u64(valid, svtbl_u64(sve_u64(s), idx), svdup_n_u64(0)));
    }
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
