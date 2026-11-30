#if !defined(RAZE_PASS_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_)
#  define RAZE_PASS_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_)
#  define RAZE_GUARD_SRC_RAZE_MATH_INTEGRALTYPESCONVERSIONS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/Inline.h>
#include <concepts>
#include <type_traits>

__RAZE_MATH_NAMESPACE_BEGIN

template <std::integral T>
raze_always_inline constexpr T min_limit() noexcept {
	if constexpr (std::is_unsigned_v<T>) {
		return static_cast<T>(0);
	}
	else {
		constexpr auto umax = static_cast<std::make_unsigned_t<T>>(-1);
		return static_cast<T>((umax >> 1) + 1);
	}
}

template <class T>
raze_always_inline constexpr T max_limit() noexcept {
	if constexpr (std::same_as<T, bool>) {
		return true;
	}
	else if constexpr (std::is_unsigned_v<T>) {
		return static_cast<T>(-1);
	}
	else {
		constexpr auto umax = static_cast<std::make_unsigned_t<T>>(-1);
		return static_cast<T>(umax >> 1);
	}
}

__RAZE_MATH_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
