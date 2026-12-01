#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/construct/Broadcast.h>

#include <raze/math/BitCast.h>
#include <src/raze/vx/hw/x86/access/InsertMask.h>

#include <src/raze/vx/hw/x86/memory/Load.h>
#include <src/raze/vx/hw/x86/merge/Select.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA	ISA, intrin_or_arithmetic_type V, arithmetic_type T>
raze_always_inline void insert_(V& v, u8 i, T x) noexcept {
	if constexpr (arithmetic_type<V>) {
		v = x;
	}
	else {
		constexpr auto mask = make_insert_mask<V, typename IntegerForSizeof<T>::Unsigned>();

		const auto broadcasted = broadcast_<ISA, V>(x);
		const auto insert_mask = load_<ISA, V>(mask.array + mask.offset - i);

		v = select_<ISA, T>(broadcasted, v, insert_mask);
	}
}

template <arch::ISA ISA, intrin_type V, sizetype I, intrin_type Insert>
raze_always_inline void insert_vector_(V& v, std::integral_constant<sizetype, I>, Insert ins) noexcept {
	if constexpr (sizeof(V) == sizeof(Insert)) v = as<V>(ins);
	else if constexpr (sizeof(V) == 32) {
		if constexpr (sizeof(Insert) == 16) {
			if constexpr (has_avx2<ISA>) v = as<V>(_mm256_inserti128_si256(as<__m256i>(v), as<__m128i>(ins), I));
			else v = as<V>(_mm256_insertf128_si256(as<__m256i>(v), as<__m128i>(ins), I));
		}
	}
	else if constexpr (sizeof(V) == 64) {
		if constexpr (sizeof(Insert) == 16) v = as<V>(_mm512_inserti32x4(as<__m512i>(v), as<__m128i>(ins), I));
		else if constexpr (sizeof(Insert) == 32) v = as<V>(_mm512_inserti64x4(as<__m512i>(v), as<__m256i>(ins), I));
	}
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
