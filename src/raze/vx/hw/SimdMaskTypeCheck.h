#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_SIMDMASKTYPECHECK_H_
#include <src/raze/traits/TypeCheck.h>
#include <src/raze/traits/IsVirtualBaseOf.h>
#include <src/raze/vx/Config.h>
#include <src/raze/vx/Config.h>
#if defined(raze_processor_x86)
#  include <immintrin.h>
#endif

__RAZE_VX_NAMESPACE_BEGIN

template <sizetype N>
struct fixed_abi;

#if defined(raze_processor_x86)
template <u64 N>
using mmask_for_elements_helper = std::conditional_t<N <= 8, __mmask8,
    std::conditional_t<N <= 16, __mmask16,
    std::conditional_t<N <= 32, __mmask32,
    std::conditional_t<N <= 64, __mmask64, void>>>>;
#else
template <u64 N>
using mmask_for_elements_helper = std::conditional_t<N <= 8, u8,
    std::conditional_t<N <= 16, u16,
    std::conditional_t<N <= 32, u32,
    std::conditional_t<N <= 64, u64, void>>>>;
#endif

template <u64 N>
using mmask_for_elements_t = mmask_for_elements_helper<N>;

__RAZE_VX_NAMESPACE_END
#endif
