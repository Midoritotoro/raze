#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SPLAT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SPLAT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/Splat.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> splat_(armsve_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept 
    requires (sve_native_simd<pattern_vector_t<Pattern>>)
{
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype idx = Pattern::template at<0>();

    if constexpr (idx >= V::size()) {
        V r{};
        auto& s = ustorage(meta::get<0>(r));
        s = sve_ret<std::remove_cvref_t<decltype(s)>>(svdup_n_u8(0));
        return r;
    }
    else {
        auto r = x;
        auto& s = ustorage(meta::get<0>(r));
        using Intrin = std::remove_cvref_t<decltype(s)>;

        if constexpr (sizeof(T) == 1) {
            if constexpr (idx < 64) s = sve_ret<Intrin>(svdup_lane_u8(sve_u8(s), static_cast<uint64_t>(idx)));
            else s = sve_ret<Intrin>(svtbl_u8(sve_u8(s), svdup_n_u8(static_cast<u8>(idx))));
        }
        else if constexpr (sizeof(T) == 2) {
            if constexpr (idx < 32) s = sve_ret<Intrin>(svdup_lane_u16(sve_u16(s), static_cast<uint64_t>(idx)));
            else s = sve_ret<Intrin>(svtbl_u16(sve_u16(s), svdup_n_u16(static_cast<u16>(idx))));
        }
        else if constexpr (sizeof(T) == 4) {
            if constexpr (idx < 16) s = sve_ret<Intrin>(svdup_lane_u32(sve_u32(s), static_cast<uint64_t>(idx)));
            else s = sve_ret<Intrin>(svtbl_u32(sve_u32(s), svdup_n_u32(static_cast<u32>(idx))));
        }
        else {
            if constexpr (idx < 8) s = sve_ret<Intrin>(svdup_lane_u64(sve_u64(s), static_cast<uint64_t>(idx)));
            else s = sve_ret<Intrin>(svtbl_u64(sve_u64(s), svdup_n_u64(static_cast<u64>(idx))));
        }
        
        return r;
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V, sizetype Index>
raze_nodiscard raze_always_inline V splat_(armsve_tag, V x, std::integral_constant<sizetype, Index>) noexcept {
    if constexpr (sizeof(T) == 1) {
        if constexpr (Index < 64) return sve_ret<V>(svdup_lane_u8(sve_u8(x), static_cast<std::uint64_t>(Index)));
        else return sve_ret<V>(svtbl_u8(sve_u8(x), svdup_n_u8(static_cast<std::uint8_t>(Index))));
    }
    else if constexpr (sizeof(T) == 2) {
        if constexpr (Index < 32) return sve_ret<V>(svdup_lane_u16(sve_u16(x), static_cast<std::uint64_t>(Index)));
        else return sve_ret<V>(svtbl_u16(sve_u16(x), svdup_n_u16(static_cast<std::uint16_t>(Index))));
    }
    else if constexpr (sizeof(T) == 4) {
        if constexpr (Index < 16) return sve_ret<V>(svdup_lane_u32(sve_u32(x), static_cast<std::uint64_t>(Index)));
        else return sve_ret<V>(svtbl_u32(sve_u32(x), svdup_n_u32(static_cast<std::uint32_t>(Index))));
    }
    else {
        if constexpr (Index < 8) return sve_ret<V>(svdup_lane_u64(sve_u64(x), static_cast<std::uint64_t>(Index)));
        else return sve_ret<V>(svtbl_u64(sve_u64(x), svdup_n_u64(static_cast<std::uint64_t>(Index))));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
