#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKANDNOT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/cast/As.h>
#include <src/raze/vx/hw/x86/merge/Select.h>
#include <src/raze/vx/hw/x86/bitwise/Andnot.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAnd.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M1, raw_mask_type M2>
raze_always_inline M1 mask_andnot_(M1 x, M2 y) noexcept {
	if constexpr (std::is_same_v<std::remove_cvref_t<M1>, bool> && std::is_same_v<std::remove_cvref_t<M2>, bool>) return !x && y;
	else if constexpr (intrin_type<M1> && intrin_type<M2>) return bit_andnot_<ISA, T>(x, as<M1>(y));
#if defined(raze_cpp_msvc_only)
	else if constexpr (sizeof(M1) == 1 && has_avx512dq<ISA>) return _kandn_mask8(x, y);
	else if constexpr (sizeof(M1) == 2 && has_avx512f<ISA>) return _kandn_mask16(x, y);
	else if constexpr (sizeof(M1) == 4 && has_avx512bw<ISA>) return _kandn_mask32(x, y);
	else if constexpr (sizeof(M1) == 8 && has_avx512bw<ISA>) return _kandn_mask64(x, y);
#endif
	else return static_cast<M1>(~x & y);
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M1, raw_mask_type M2, raw_mask_type ControlMask>
raze_always_inline M1 mask_andnot_(M1 x, M2 y, ControlMask mask) noexcept {
	return mask_and_<ISA, T>(mask_andnot_<ISA, T>(x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
