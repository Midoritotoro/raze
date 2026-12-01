#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_)
#    define RAZE_P10_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_)
#    define RAZE_P20_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_)
#    define RAZE_P30_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_)
#    define RAZE_P40_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_)
#    define RAZE_P50_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_REFERENCE_SIMDELEMENTREFERENCE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/Cast.h>
#include <src/raze/utility/Assert.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class V> 
class simd_element_reference {
public:
	using value_type = typename V::value_type;

	simd_element_reference(V& v, sizetype i) noexcept:
		_reference(v), _index(i)
	{
		raze_debug_assert_log(i < static_cast<sizetype>(V::size()), "Index out of range. ");
	}

	raze_always_inline operator value_type() const noexcept {
		return read();
	}

	raze_always_inline simd_element_reference operator=(value_type value) && noexcept {
		write(value);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator=(simd_element_reference&& ref) && noexcept {
		write(ref);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator=(const simd_element_reference& ref) && noexcept {
		write(ref);
		return { _reference, _index };
	}

	raze_always_inline value_type operator++(int) && noexcept {
		auto value = read();
		const auto old_value = value;
		write(++value);
		return old_value;
	}

	raze_always_inline simd_element_reference operator++() && noexcept {
		auto value = read();
		write(++value);
		return { _reference, _index };
	}

	raze_always_inline value_type operator--(int) && noexcept {
		auto value = read();
		const auto old_value = value;
		write(--value);
		return old_value;
	}

	raze_always_inline simd_element_reference operator--() && noexcept {
		auto value = read();
		write(--value);
		return { _reference, _index };
	}
	
	raze_always_inline simd_element_reference operator&=(value_type other) && noexcept {
		write(read() & other);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator|=(value_type other) && noexcept {
		write(read() | other);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator^=(value_type other) && noexcept {
		write(read() ^ other);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator>>=(i32 shift) && noexcept {
		write(read() >> shift);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator<<=(i32 shift) && noexcept {
		write(read() << shift);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator-=(value_type other) && noexcept {
		write(read() - other);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator+=(value_type other) && noexcept {
		write(read() + other);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator*=(value_type other) && noexcept {
		write(read() * other);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator/=(value_type other) && noexcept {
		write(read() / other);
		return { _reference, _index };
	}

	raze_always_inline simd_element_reference operator%=(value_type other) && noexcept {
		write(read() % other);
		return { _reference, _index };
	}

	raze_always_inline friend void swap(simd_element_reference& left,  simd_element_reference& right) noexcept {
		value_type temp = static_cast<simd_element_reference&&>(left);
		static_cast<simd_element_reference&&>(left) = static_cast<value_type>(right);
		static_cast<simd_element_reference&&>(right) = std::move(temp);
	}

	raze_always_inline friend void swap(simd_element_reference& left, value_type& right) noexcept {
		value_type temp = static_cast<simd_element_reference&&>(left);
		static_cast<simd_element_reference&&>(left) = std::move(right);
		right = std::move(temp);
	}

	raze_always_inline friend void swap(value_type&	left, simd_element_reference& right) noexcept {
		value_type temp = static_cast<simd_element_reference&&>(right);
		static_cast<simd_element_reference&&>(right) = std::move(left);
		left = std::move(temp);
	}
private:
	raze_always_inline value_type read() const noexcept {
		return _reference.__extract(_index);
	}
	
	raze_always_inline void write(value_type value) noexcept {
		_reference.__insert(_index, value);
	}

	V& _reference;
	sizetype _index = 0;
};

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
