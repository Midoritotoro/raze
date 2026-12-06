#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/arithmetic/Sub.h>
#include <src/raze/vx/hw/x86/construct/Zero.h>
#include <src/raze/vx/hw/x86/bitwise/BitXor.h>
#include <src/raze/math/SignBitMask.h>


__RAZE_VX_NAMESPACE_BEGIN 

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline V negate_(x86_tag, V x) noexcept {
	if constexpr (arithmetic_type<V>) return -x;
	else if constexpr (std::floating_point<T>) return bit_xor_<ISA, T>(x86_tag{}, x, broadcast_<ISA, V>(x86_tag{}, 
		math::sign_bit<typename IntegerForSizeof<T>::Signed>()));
	else return sub_<ISA, T>(x86_tag{}, zero_<ISA, V, T>(x86_tag{}), x);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline V negate_(x86_tag, V x, M mask) noexcept {
	if constexpr (arithmetic_type<V>) return mask ? -x : 0;
	else if constexpr (std::floating_point<T>) return bit_xor_<ISA, T>(x86_tag{}, x, broadcast_<ISA, V>(x86_tag{}, 
		math::sign_bit<typename IntegerForSizeof<T>::Signed>()), mask);
	else return sub_<ISA, T>(x86_tag{}, zero_<ISA, V, T>(x86_tag{}), x, mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline V negate_(x86_tag, V x, M mask, V src) noexcept {
	if constexpr (arithmetic_type<V>) return mask ? -x : src;
	else if constexpr (std::floating_point<T>) return bit_xor_<ISA, T>(x86_tag{}, x, broadcast_<ISA, V>(x86_tag{}, 
		math::sign_bit<typename IntegerForSizeof<T>::Signed>()), mask, src);
	else return sub_<ISA, T>(x86_tag{}, zero_<ISA, V, T>(x86_tag{}), x, mask, src);
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
