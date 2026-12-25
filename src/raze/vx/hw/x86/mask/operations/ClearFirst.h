#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARFIRST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARFIRST_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/mask/operations/NoneOf.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAndnot.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/x86/mask/operations/ToVector.h>
#include <src/raze/vx/hw/x86/mask/operations/ToMask.h>
#include <src/raze/math/SignBitMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, raw_mask_type M>
raze_always_inline M clear_first_(x86_tag, M x) noexcept {
	if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
		return false;
	}
	else if constexpr (std::integral<M>) {
		if constexpr (has_bmi2<ISA>) {
			if constexpr (N == 64) {
#if defined(raze_processor_x86_64)
				return _blsr_u64(x);
#else
				return x & (x - 1);
#endif
			}
			else return _blsr_u32(x);
		}
		else return x & (x - 1);
	}
	else if constexpr (intrin_type<M>) {
		return to_vector_<ISA, M, T>(x86_tag{}, clear_first_<ISA, T, N, Unsafe>(x86_tag{}, to_mask_<ISA, T>(x86_tag{}, x)));
	}
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
