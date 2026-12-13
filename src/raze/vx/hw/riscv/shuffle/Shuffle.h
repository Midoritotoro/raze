#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_SHUFFLE_SHUFFLE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/riscv/shuffle/Reverse.h>
#include <src/raze/vx/hw/riscv/shuffle/Splat.h>
#include <src/raze/vx/hw/riscv/shuffle/GenericShuffle.h>
#include <src/raze/vx/hw/riscv/shuffle/SwapAdjacent.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> shuffle_(riscv_tag, 
    const pattern_vector_t<Pattern>& x, Pattern p) noexcept
        requires (rvv_native_simd<pattern_vector_t<Pattern>>)
{
    if constexpr (is_reverse(p)) return reverse_(riscv_tag{}, x, p);
    else if constexpr (is_splat(p)) return splat_(riscv_tag{}, x, p);
    else return generic_shuffle_(riscv_tag{}, x, p);
}

template <simd_type V, index_simd_type Index>
raze_nodiscard raze_always_inline V shuffle_(riscv_tag, const V& x, const Index& idx) noexcept 
    requires (rvv_native_simd<V>&& index_type_for<Index, V>)
{
    return generic_shuffle_(riscv_tag{}, x, idx);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
