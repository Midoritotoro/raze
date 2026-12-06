#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_STOREMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_STOREMASK_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/memory/Store.h>
#include <src/raze/vx/hw/x86/arithmetic/Negate.h>
#include <src/raze/vx/hw/x86/mask/operations/ToMask.h>
#include <src/raze/vx/hw/x86/mask/operations/ToVector.h>
#include <src/raze/math/BitTest.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, raw_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_mask_(x86_tag, bool* mem, M mask, Policy policy = Policy{}) noexcept {
	using Signed = typename IntegerForSizeof<T>::Signed;

	if constexpr (intrin_type<M>)
		store_(x86_tag{}, mem, negate_<ISA, Signed>(x86_tag{}, mask), policy);
	else if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>)
		*mem = mask;
	else if constexpr (N >= 16)
		store_(x86_tag{}, mem, negate_<ISA, char>(x86_tag{}, to_vector_<ISA,
			traits::deduce_simd_vector_type<Signed, N * 8>, char>(x86_tag{}, mask)), policy);
	else {
		for (auto i = 0; i < N; ++i)
			*mem++ = static_cast<bool>(math::bit_test(mask, i));
	}
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
