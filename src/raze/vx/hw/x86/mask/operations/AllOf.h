#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ALLOF_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/compare/Equal.h>
#include <src/raze/vx/hw/x86/mask/operations/ToBitmask.h>
#include <src/raze/vx/hw/x86/construct/AllBits.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAndnot.h>
#include <src/raze/vx/hw/x86/mask/operations/NoneOf.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u64 N, arithmetic_type T, raw_mask_type M>
raze_always_inline bool all_of_(x86_tag, M x) noexcept {
	if constexpr (intrin_type<M>) {
		constexpr auto size = (sizeof(M) == 64) ? math::max_limit<u64>() : u64((u64(1) << sizeof(M)) - 1);
		return to_bitmask_<ISA, i8>(x86_tag{}, x) == size;
	}
	else if constexpr (std::is_integral_v<M> && !std::is_same_v<M, bool>) {
		[[maybe_unused]] constexpr auto max_for_bits = (raze_sizeof_in_bits(M) == N)
			? math::max_limit<M>() : M(((M(1) << N) - 1));

#if !defined(raze_cpp_nvhpc)
		if constexpr (N >= 8 && sizeof(M) == 1 && has_avx512dq<ISA>) return _kortestc_mask8_u8(x, x);
		else if constexpr (sizeof(M) == 2 && has_avx512f<ISA>) return _kortestc_mask16_u8(x, x);
		else if constexpr (sizeof(M) == 4 && has_avx512bw<ISA>) return _kortestc_mask32_u8(x, x);
		else if constexpr (sizeof(M) == 8 && has_avx512bw<ISA>) return _kortestc_mask64_u8(x, x);
#endif
		return (x == max_for_bits);
	}
	else return x;
}

template <arch::ISA ISA, u64 N, arithmetic_type T, raw_mask_type M, raw_mask_type Mask>
raze_always_inline bool all_of_(x86_tag, M x, Mask mask) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
        return !mask || x;
    }
    else if constexpr (std::is_integral_v<M> && !std::is_same_v<M, bool>) {
#if !defined(raze_cpp_nvhpc)
        if constexpr (N >= 8 && sizeof(M) == 1 && has_avx512dq<ISA>) return _ktestc_mask8_u8(x, mask);
        else if constexpr (sizeof(M) == 2 && has_avx512dq<ISA>) return _ktestc_mask16_u8(x, mask);
        else if constexpr (sizeof(M) == 4 && has_avx512bw<ISA>) return _ktestc_mask32_u8(x, mask);
        else if constexpr (sizeof(M) == 8 && has_avx512bw<ISA>) return _ktestc_mask64_u8(x, mask);
#endif
        return (x & mask) == mask;
    }

	return none_of_<ISA, T>(x86_tag{}, mask_andnot_<ISA, T>(x86_tag{}, x, mask));
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
