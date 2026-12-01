#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_DIVISOR_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/arch/CpuFeature.h>
#include <src/raze/math/BitTestAndReset.h>

raze_disable_warning_msvc(4310)

__RAZE_VX_NAMESPACE_BEGIN

raze_always_inline u32 scan_reverse_(u32 v) noexcept {
#if defined(raze_cpp_msvc)
    ulong index;
    _BitScanReverse(&index, static_cast<unsigned long>(v));
    return static_cast<u32>(index);
#else
    return 31 - static_cast<u32>(__builtin_clz(static_cast<i32>(v)));
#endif
}

template <class	T>
class vector_divisor;

template <>
class vector_divisor<i32> {
public:
	vector_divisor() noexcept = default;

	vector_divisor(i32 divisor) noexcept {
		from_divisor(divisor);
	}

	vector_divisor(i32 multiplier, i32 shift, i32 sign) noexcept {
		init(multiplier, shift, sign);
	}

	raze_nodiscard raze_always_inline __m128i sign() const noexcept {
		return _sign;
	}

	raze_nodiscard raze_always_inline __m128i shift() const noexcept {
		return _shift;
	}

	raze_nodiscard raze_always_inline __m128i multiplier() const noexcept {
		return _multiplier;
	}
private:
	raze_always_inline void from_divisor(i32 divisor) noexcept {
		auto shift = i32(0), multiplier = i32(0);

		if (static_cast<u32>(divisor) == 0x80000000u) {
			multiplier = 0x80000001;
			shift = 30;
		}
		else if (const auto absolute_divisor = std::abs(divisor); absolute_divisor > 1) {
			const auto log2 = scan_reverse_(static_cast<u32>(absolute_divisor - 1));

			shift = log2;
			multiplier = i32((i64(1) << (32 + shift)) / absolute_divisor - ((i64(1) << 32) - 1));
		}
		else {
			multiplier = 1;
			shift = 0;

			if (divisor == 0) multiplier /= divisor;
		}

		init(multiplier, shift, (divisor < 0) ? -1 : 0);
	}

	raze_always_inline void init(i32 multiplier, i32 shift, i32 sign) noexcept {
		_multiplier = _mm_set1_epi32(multiplier);
		_sign		= _mm_set1_epi32(sign);
		_shift		= _mm_cvtsi32_si128(shift);
	}

	__m128i _sign;
	__m128i _shift;
	__m128i _multiplier;
};

template <>
class vector_divisor<u32> {
public:
	vector_divisor() noexcept = default;

	vector_divisor(u32 divisor) noexcept {
		from_divisor(divisor);
	}

	vector_divisor(u32 multiplier, i32 shift1, i32 shift2) noexcept {
		init(multiplier, shift1, shift2);
	}

	raze_nodiscard raze_always_inline __m128i shift1() const noexcept {
		return _shift1;
	}

	raze_nodiscard raze_always_inline __m128i shift2() const noexcept {
		return _shift2;
	}

	raze_nodiscard raze_always_inline __m128i multiplier() const noexcept {
		return _multiplier;
	}
private:
	raze_always_inline void from_divisor(u32 divisor) noexcept {
		auto shift1		= u32(0);
		auto shift2		= u32(0);
		auto multiplier	= u32(0);

		switch (divisor) {
			case 0:
				multiplier = shift1 = shift2 = 1 / divisor;
				break;
			case 1:
				multiplier = 1;
				shift1 = shift2 = 0;
				break;
			case 2:
				multiplier = 1;
				shift1 = 1;
				shift2 = 0;
				break;
			default:
				{
					const auto log2 = scan_reverse_(static_cast<u32>(divisor - 1u)) + 1;

					multiplier = 1 + u32((u64(u32(
						log2 < 32 ? (1u << log2) : 0u) - divisor) << 32) / divisor);

					shift1 = 1; 
					shift2 = log2 - 1;
				}
		}
		
		init(multiplier, shift1, shift2);
	}

	raze_always_inline void init(u32 multiplier, i32 shift1, i32 shift2) noexcept {
		_multiplier = _mm_set1_epi32(static_cast<i32>(multiplier));
		_shift1		= _mm_cvtsi32_si128(shift1);
		_shift2		= _mm_cvtsi32_si128(shift2);
	}

	__m128i _shift2;
	__m128i _shift1;
	__m128i _multiplier;
};

template <>
class vector_divisor<i16> {
public:
	vector_divisor() noexcept = default;

	vector_divisor(i16 divisor) noexcept {
		from_divisor(divisor);
	}

	vector_divisor(i16 multiplier, i16 shift, i16 sign) noexcept {
		init(multiplier, shift, sign);
	}

	raze_nodiscard raze_always_inline __m128i sign() const noexcept {
		return _sign;
	}

	raze_nodiscard raze_always_inline __m128i shift() const noexcept {
		return _shift;
	}

	raze_nodiscard raze_always_inline __m128i multiplier() const noexcept {
		return _multiplier;
	}
private:
	raze_always_inline void from_divisor(i16 divisor) noexcept {
		auto shift = i32(0), multiplier = i32(0);
		const auto absolute_divisor = std::abs(divisor);

		if (static_cast<u16>(divisor) == 0x8000u) {
			multiplier = 0x8001;
			shift = 14;
		}
		else if (absolute_divisor > 1) {
			const auto log2 = scan_reverse_(static_cast<u16>(absolute_divisor - 1));

			shift = log2;
			multiplier = i32((i32(1) << (16 + shift)) / absolute_divisor - ((i64(1) << 16) - 1));
		}
		else {
			multiplier = 1;
			shift = 0;

			if (divisor == 0) multiplier /= divisor;
		}

		init(multiplier, shift, (divisor < 0) ? -1 : 0);
	}

	raze_always_inline void init(i16 multiplier, i16 shift, i16 sign) noexcept {
		_multiplier = _mm_set1_epi16(multiplier);
		_sign		= _mm_set1_epi32(sign);
		_shift		= _mm_cvtsi32_si128(shift);
	}

	__m128i _sign;
	__m128i _shift;
	__m128i _multiplier;
};

template <>
class vector_divisor<u16> {
public:
	vector_divisor() noexcept = default;

	vector_divisor(u16 divisor) noexcept {
		from_divisor(divisor);
	}

	vector_divisor(u16 multiplier, i32 shift1, i32 shift2) noexcept {
		init(multiplier, shift1, shift2);
	}

	raze_nodiscard raze_always_inline __m128i shift1() const noexcept {
		return _shift1;
	}

	raze_nodiscard raze_always_inline __m128i shift2() const noexcept {
		return _shift2;
	}

	raze_nodiscard raze_always_inline __m128i multiplier() const noexcept {
		return _multiplier;
	}
private:
	raze_always_inline void from_divisor(u16 divisor) noexcept {
		auto shift1		= u16(0);
		auto shift2		= u16(0);
		auto multiplier	= u16(0);

		switch (divisor) {
			case 0:
				multiplier = shift1 = shift2 = 1u / divisor;
				break;
			case 1:
				multiplier = 1;
				break;
			case 2:
				multiplier = 1;
				shift1 = 1;
				break;
			default:
				{
					const auto log2 = scan_reverse_(static_cast<u16>(divisor - 1u)) + 1;

					const auto power = u16(1u << log2);

					multiplier = 1u + u16((u32(u16(power - divisor)) << 16) / divisor);
					shift1 = 1; 
					shift2 = log2 - 1;
				}
		}
		
		init(multiplier, shift1, shift2);
	}

	raze_always_inline void init(u32 multiplier, i32 shift1, i32 shift2) noexcept {
		_multiplier = _mm_set1_epi16(static_cast<i16>(multiplier));
		_shift1		= _mm_cvtsi32_si128(shift1);
		_shift2		= _mm_cvtsi32_si128(shift2);
	}

	__m128i _shift1;
	__m128i _shift2;
	__m128i _multiplier;
};

__RAZE_VX_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
