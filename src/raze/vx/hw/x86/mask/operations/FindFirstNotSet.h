#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_FINDFIRSTNOTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_FINDFIRSTNOTSET_H_
#include <src/raze/math/CountTrailingZeros.h>
#include <src/raze/vx/hw/x86/mask/operations/ToMask.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskOr.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskNot.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M>
raze_always_inline i32 find_first_not_set_(M x) noexcept {
	if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return x;
	else return math::ctz_not_n_bits<ISA, N, Unsafe>(to_mask_<ISA, T>(x));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M, raw_mask_type ControlMask>
raze_always_inline i32 find_first_not_set_(M x, ControlMask mask) noexcept {
	if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return !mask || x;
	else return math::ctz_not_n_bits<ISA, N, Unsafe>(to_mask_<ISA, T>(mask_or_<ISA, T>(x, mask_not_<ISA, N, T>(mask))));
}

__RAZE_VX_NAMESPACE_END
#endif
