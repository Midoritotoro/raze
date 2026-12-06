#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ACCESS_INSERT_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/construct/Broadcast.h>

#include <raze/math/BitCast.h>
#include <src/raze/vx/hw/x86/access/InsertMask.h>

#include <src/raze/vx/hw/x86/memory/Load.h>
#include <src/raze/vx/hw/x86/merge/Select.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA	ISA, intrin_or_arithmetic_type V, arithmetic_type T>
raze_always_inline void insert_(x86_tag, V& v, u8 i, T x) noexcept {
	if constexpr (arithmetic_type<V>) {
		v = x;
	}
	else {
		constexpr auto mask = make_insert_mask<V, typename IntegerForSizeof<T>::Unsigned>();

		const auto broadcasted = broadcast_<ISA, V>(x86_tag{}, x);
		const auto insert_mask = load_<ISA, V>(x86_tag{}, mask.array + mask.offset - i);

		v = select_<ISA, T>(x86_tag{}, broadcasted, v, insert_mask);
	}
}

template <arch::ISA ISA, intrin_type V, sizetype I, intrin_type Insert>
raze_always_inline void insert_vector_(x86_tag, V& v, std::integral_constant<sizetype, I>, Insert ins) noexcept {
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
#endif // defined(raze_processor_x86)
#endif
