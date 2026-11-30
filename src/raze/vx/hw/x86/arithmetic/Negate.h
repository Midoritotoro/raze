#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_NEGATE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/arithmetic/Sub.h>
#include <src/raze/vx/hw/x86/construct/Zero.h>
#include <src/raze/vx/hw/x86/bitwise/BitXor.h>
#include <src/raze/math/SignBit.h>


__RAZE_VX_NAMESPACE_BEGIN 

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline V negate_(V x) noexcept {
	if constexpr (arithmetic_type<V>) return -x;
	else if constexpr (std::floating_point<T>) return bit_xor_<ISA, T>(x, broadcast_<ISA, V>(
		math::sign_bit<typename IntegerForSizeof<T>::Signed>()));
	else return sub_<ISA, T>(zero_<ISA, V, T>(), x);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline V negate_(V x, M mask) noexcept {
	if constexpr (arithmetic_type<V>) return mask ? -x : 0;
	else if constexpr (std::floating_point<T>) return bit_xor_<ISA, T>(x, broadcast_<ISA, V>(
		math::sign_bit<typename IntegerForSizeof<T>::Signed>()), mask);
	else return sub_<ISA, T>(zero_<ISA, V, T>(), x, mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline V negate_(V x, M mask, V src) noexcept {
	if constexpr (arithmetic_type<V>) return mask ? -x : src;
	else if constexpr (std::floating_point<T>) return bit_xor_<ISA, T>(x, broadcast_<ISA, V>(
		math::sign_bit<typename IntegerForSizeof<T>::Signed>()), mask, src);
	else return sub_<ISA, T>(zero_<ISA, V, T>(), x, mask, src);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
