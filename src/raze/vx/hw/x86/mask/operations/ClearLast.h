#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_CLEARLAST_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/mask/operations/NoneOf.h>
#include <src/raze/vx/hw/x86/mask/operations/ToVector.h>
#include <src/raze/vx/hw/x86/mask/operations/ToMask.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAndnot.h>
#include <src/raze/math/CountLeadingZeros.h>
#include <src/raze/math/SignBit.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, raw_mask_type M>
raze_always_inline M clear_last_(M x) noexcept {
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
		return mask_andnot_<ISA, T>(static_cast<M>(M(1) << pos), x);
	}
	else if constexpr (intrin_type<M>) {
		return to_vector_<ISA, M, T>(clear_last_<ISA, T, N, Unsafe>(to_mask_<ISA, T>(x)));
	}
}


__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
