#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_REVERSE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_REVERSE_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/Reverse.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> reverse_(armsve_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept
    requires (sve_native_simd<pattern_vector_t<Pattern>>)
{
    if constexpr (!RAZE_SVE_FIXED_VLEN) return reverse_(armneon_tag{}, x, p);

    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    using Intrin = std::remove_cvref_t<decltype(s)>;

    if constexpr (sizeof(T) == 1) s = sve_ret<Intrin>(svrev_u8(sve_u8(s)));
    else if constexpr (sizeof(T) == 2) s = sve_ret<Intrin>(svrev_u16(sve_u16(s)));
    else if constexpr (sizeof(T) == 4) s = sve_ret<Intrin>(svrev_u32(sve_u32(s)));
    else s = sve_ret<Intrin>(svrev_u64(sve_u64(s)));

    return r;
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V>
raze_nodiscard raze_always_inline V reverse_(armsve_tag, V x) noexcept {
    if constexpr (sizeof(T) == 1) return sve_ret<V>(svrev_u8(sve_u8(x)));
    else if constexpr (sizeof(T) == 2) return sve_ret<V>(svrev_u16(sve_u16(x)));
    else if constexpr (sizeof(T) == 4) return sve_ret<V>(svrev_u32(sve_u32(x)));
    else return sve_ret<V>(svrev_u64(sve_u64(x)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
