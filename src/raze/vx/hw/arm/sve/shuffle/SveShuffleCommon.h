#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SVESHUFFLECOMMON_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SVESHUFFLECOMMON_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <array>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class V>
concept sve_native_simd = native<V> && sve_intrin_type<typename meta::element_t<0, typename V::tuple_type>::unwrapped_type>;

template <class Pattern, class IdxType>
consteval auto sve_make_shuffle_indices_() noexcept {
    using V = pattern_vector_t<Pattern>;
    constexpr sizetype N = V::size();
    std::array<IdxType, N> indices{};
    for (sizetype i = 0; i < N; ++i) {
        const sizetype src = Pattern::idxs[i];
        indices[i] = (src >= N) ? static_cast<IdxType>(~IdxType(0)) : static_cast<IdxType>(src);
    }
    return indices;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SVESHUFFLECOMMON_H_
