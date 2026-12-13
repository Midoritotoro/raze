#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SHUFFLE_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/Shuffle.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>
#include <src/raze/vx/hw/arm/sve/shuffle/Reverse.h>
#include <src/raze/vx/hw/arm/sve/shuffle/Splat.h>
#include <src/raze/vx/hw/arm/sve/shuffle/GenericShuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SwapAdjacent.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> shuffle_(armsve_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept 
    requires (sve_native_simd<pattern_vector_t<Pattern>>)
{
    if constexpr (is_reverse(p)) return reverse_(armsve_tag{}, x, p);
    else if constexpr (is_splat(p)) return splat_(armsve_tag{}, x, p);
    else return generic_shuffle_(armsve_tag{}, x, p);
}

template <simd_type V, index_simd_type Index>
raze_nodiscard raze_always_inline V shuffle_(armsve_tag, const V& x, const Index& idx) noexcept
    requires (sve_native_simd<V>&& index_type_for<Index, V>)
{
    return generic_shuffle_(armsve_tag{}, x, idx);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
