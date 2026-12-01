#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/compare/Equal.h>
#include <src/raze/vx/hw/x86/mask/operations/ToBitmask.h>
#include <src/raze/vx/hw/x86/construct/AllBits.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAndnot.h>
#include <src/raze/vx/hw/x86/mask/operations/NoneOf.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u64 N, arithmetic_type T, raw_mask_type M>
raze_always_inline bool all_of_(M x) noexcept {
	if constexpr (intrin_type<M>) {
		constexpr auto size = (sizeof(M) == 64) ? math::max_limit<u64>() : u64((u64(1) << sizeof(M)) - 1);
		return to_bitmask_<ISA, i8>(x) == size;
	}
	else if constexpr (std::is_integral_v<M> && !std::is_same_v<M, bool>) {
		[[maybe_unused]] constexpr auto max_for_bits = (raze_sizeof_in_bits(M) == N)
			? math::max_limit<M>() : M(((M(1) << N) - 1));

		if constexpr (N >= 8 && sizeof(M) == 1 && has_avx512dq<ISA>) return _kortestc_mask8_u8(x, x);
		else if constexpr (sizeof(M) == 2 && has_avx512f<ISA>) return _kortestc_mask16_u8(x, x);
		else if constexpr (sizeof(M) == 4 && has_avx512bw<ISA>) return _kortestc_mask32_u8(x, x);
		else if constexpr (sizeof(M) == 8 && has_avx512bw<ISA>) return _kortestc_mask64_u8(x, x);
		return (x == max_for_bits);
	}
	else return x;
}

template <arch::ISA ISA, u64 N, arithmetic_type T, raw_mask_type M, raw_mask_type Mask>
raze_always_inline bool all_of_(M x, Mask mask) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
        return !mask || x;
    }
    else if constexpr (std::is_integral_v<M> && !std::is_same_v<M, bool>) {
        if constexpr (N >= 8 && sizeof(M) == 1 && has_avx512dq<ISA>) return _ktestc_mask8_u8(x, mask);
        else if constexpr (sizeof(M) == 2 && has_avx512dq<ISA>) return _ktestc_mask16_u8(x, mask);
        else if constexpr (sizeof(M) == 4 && has_avx512bw<ISA>) return _ktestc_mask32_u8(x, mask);
        else if constexpr (sizeof(M) == 8 && has_avx512bw<ISA>) return _ktestc_mask64_u8(x, mask);
        return (x & mask) == mask;
    }

	return none_of_<ISA, T>(mask_andnot_<ISA, T>(x, mask));
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
