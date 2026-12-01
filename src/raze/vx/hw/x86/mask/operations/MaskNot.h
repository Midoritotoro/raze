#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKNOT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/cast/As.h>
#include <src/raze/vx/hw/x86/merge/Select.h>
#include <src/raze/vx/hw/x86/bitwise/BitNot.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAnd.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M>
raze_always_inline M mask_not_(M x) noexcept {
	if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) return !x;
	else if constexpr (intrin_type<M>) return bit_not_<ISA, T>(x);
#if defined(raze_cpp_msvc_only)
	else if constexpr (sizeof(M) == 1 && has_avx512dq<ISA>) {
		if constexpr (N < 8) {
			constexpr auto mask = M((M(1) << N) - 1);
			return _kxor_mask8(x, mask);
		}
		else return _knot_mask8(x);
	}
	else if constexpr (sizeof(M) == 2 && has_avx512f<ISA>) {
		if constexpr (N < 16) return _kxor_mask16(x, static_cast<M>((M(1) << N) - 1));
		else return _knot_mask16(x);
	}
	else if constexpr (sizeof(M) == 4 && has_avx512bw<ISA>) {
		if constexpr (N < 32) return _kxor_mask32(x, static_cast<M>((M(1) << N) - 1));
		else return _knot_mask32(x);
	}
	else if constexpr (sizeof(M) == 8 && has_avx512bw<ISA>) {
		if constexpr (N < 64) return _kxor_mask64(x, static_cast<M>((M(1) << N) - 1));
		else return _knot_mask64(x);
	}
#endif
	else {
		if constexpr (N < sizeof(M) * 8) {
			constexpr auto mask = static_cast<M>((M(1) << N) - 1);
			return static_cast<M>(x ^ mask);
		}
		else return static_cast<M>(~x);
	}
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_always_inline M mask_not_(M x, ControlMask mask) noexcept {
	return mask_and_<ISA, T>(mask_not_<ISA, N, T>(x), mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
