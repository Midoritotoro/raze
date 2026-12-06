#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/mask/operations/NoneOf.h>
#include <src/raze/vx/hw/x86/mask/operations/ToVector.h>
#include <src/raze/vx/hw/x86/mask/operations/ToMask.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAndnot.h>
#include <src/raze/math/CountLeadingZeros.h>
#include <src/raze/math/SignBitMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, raw_mask_type M>
raze_always_inline M clear_last_(x86_tag, M x) noexcept {
	if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
		return false;
	}
	else if constexpr (std::is_integral_v<M>) {
		if constexpr (!Unsafe) {
			if (x == 0)
				return static_cast<M>(0);
		}
		const auto lead = math::clz_n_bits<ISA, N, Unsafe>(x);
		const auto pos = (static_cast<u32>(N) - 1u) - static_cast<u32>(lead);
		return mask_andnot_<ISA, T>(x86_tag{}, static_cast<M>(M(1) << pos), x);
	}
	else if constexpr (intrin_type<M>) {
		return to_vector_<ISA, M, T>(x86_tag{}, clear_last_<ISA, T, N, Unsafe>(x86_tag{}, to_mask_<ISA, T>(x86_tag{}, x)));
	}
}


__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
