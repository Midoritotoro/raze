#ifndef RAZE_GUARD_INCLUDE_RAZE_VX_DYNAMICSIMD_H_
#define RAZE_GUARD_INCLUDE_RAZE_VX_DYNAMICSIMD_H_
#include <raze/vx/Simd.h>
#include <raze/vx/Mask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class T, arch::ISA ISA = target_isa()>
using dabi = runtime_abi<ISA, (default_width<ISA> / 8) / sizeof(T)>;

template <class T, arch::ISA ISA = target_isa()>
using dsimd = simd<T, dabi<T, ISA>>;

template <class T, arch::ISA ISA = target_isa()>
using dmask = simd_mask<T, dabi<T, ISA>>;

template <class T, sizetype MaxBytes, arch::ISA ISA = target_isa()>
using capped_dsimd = simd<T, runtime_abi<ISA,
    ((default_width<ISA> / 8 < MaxBytes) ? (default_width<ISA> / 8) : MaxBytes) / sizeof(T)>>;

template <class T, sizetype MaxBytes, arch::ISA ISA = target_isa()>
using capped_dmask = simd_mask<T, runtime_abi<ISA,
    ((default_width<ISA> / 8 < MaxBytes) ? (default_width<ISA> / 8) : MaxBytes) / sizeof(T)>>;

__RAZE_VX_NAMESPACE_END
#endif
