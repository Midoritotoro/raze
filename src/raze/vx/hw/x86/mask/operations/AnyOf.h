#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/mask/operations/NoneOf.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_always_inline bool any_of_(x86_tag, M x) noexcept {
	return !none_of_<ISA, T>(x86_tag{}, x);
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_always_inline bool any_of_(x86_tag, M x, ControlMask mask) noexcept
	requires((intrin_type<M>&& intrin_type<ControlMask>) || (std::unsigned_integral<M> && std::unsigned_integral<ControlMask>))
{
	return !none_of_<ISA, T>(x86_tag{}, x, mask);
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
