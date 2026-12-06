#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_GREATER_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_GREATER_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/cast/As.h>
#include <src/raze/vx/hw/x86/compare/Less.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline auto greater_(x86_tag, V x, V y) noexcept {
	return less_<ISA, T>(x86_tag{}, y, x);
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type Mask>
raze_always_inline auto greater_(x86_tag, V x, V y, Mask mask) noexcept {
	return less_<ISA, T>(x86_tag{}, y, x, mask);
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
