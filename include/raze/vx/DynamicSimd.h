#ifndef RAZE_GUARD_INCLUDE_RAZE_VX_DYNAMICSIMD_H_
#define RAZE_GUARD_INCLUDE_RAZE_VX_DYNAMICSIMD_H_
#include <raze/vx/Simd.h>
#include <raze/vx/Mask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class T, arch::ISA ISA = target_isa()>
using dynamic_abi = runtime_abi<ISA, (default_width<ISA> / 8) / sizeof(T)>;

template <class T, arch::ISA ISA = target_isa()>
using dynamic_simd = simd<T, dynamic_abi<T, ISA>>;

template <class T, arch::ISA ISA = target_isa()>
using dynamic_mask = simd_mask<T, dynamic_abi<T, ISA>>;

template <class T, sizetype MaxBytes, arch::ISA ISA = target_isa()>
using capped_dynamic_simd = simd<T, runtime_abi<ISA,
    ((default_width<ISA> / 8 < MaxBytes) ? (default_width<ISA> / 8) : MaxBytes) / sizeof(T)>>;

template <class T, sizetype MaxBytes, arch::ISA ISA = target_isa()>
using capped_dynamic_mask = simd_mask<T, runtime_abi<ISA,
    ((default_width<ISA> / 8 < MaxBytes) ? (default_width<ISA> / 8) : MaxBytes) / sizeof(T)>>;

__RAZE_VX_NAMESPACE_END
#endif
