#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/mask/operations/ToMask.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA	ISA, arithmetic_type T, intrin_type V>
raze_always_inline auto to_bitmask_(x86_tag, V x) noexcept {
	if constexpr (!has_avx512bw<ISA> && sizeof(T) == 2) return to_mask_<ISA, i8>(x86_tag{}, x);
	else return to_mask_<ISA, T>(x86_tag{}, x);
}

template <arch::ISA	ISA, arithmetic_type T, std::unsigned_integral M>
raze_always_inline auto to_bitmask_(x86_tag, M x) noexcept {
	return x;
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
