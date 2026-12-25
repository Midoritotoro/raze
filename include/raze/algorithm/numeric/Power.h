#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_POWER_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_POWER_H_
#include <raze/options/Options.h>
#include <src/raze/utility/Assert.h>
#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct power_t : Traits {
	template <class T, std::integral Integer, class BinaryOp>
	raze_nodiscard constexpr raze_always_inline T
	operator()(T x, Integer n, BinaryOp op, T identity) const
		requires(!std::same_as<std::remove_cvref_t<Integer>, bool>)
	{
		raze_assert(n >= 0);
		if (n == 0) return identity;
		using U = std::make_unsigned_t<Integer>;
		U exp = static_cast<U>(n);
		T result = std::move(identity);
		while (exp != 0) {
			if ((exp & 1u) != 0) result = algorithm::invoke(op, result, x);
			exp >>= 1;
			if (exp != 0) x = algorithm::invoke(op, x, x);
		}
		return result;
	}

	template <class T, std::integral Integer, class BinaryOp>
	raze_nodiscard constexpr raze_always_inline T
	operator()(T x, Integer n, BinaryOp op) const
		requires(!std::same_as<std::remove_cvref_t<Integer>, bool>)
	{
		if constexpr (std::same_as<std::remove_cvref_t<BinaryOp>, std::multiplies<>> ||
			std::same_as<std::remove_cvref_t<BinaryOp>, std::multiplies<std::remove_cvref_t<T>>>)
		{
			if (n == 0) return T(1);
		}
		raze_assert(n > 0);
		using U = std::make_unsigned_t<Integer>;
		U exp = static_cast<U>(n);
		if (exp == 0) return x;
		while ((exp & 1u) == 0) {
			x = algorithm::invoke(op, x, x);
			exp >>= 1;
		}
		T result = x;
		exp >>= 1;
		while (exp != 0) {
			x = algorithm::invoke(op, x, x);
			if ((exp & 1u) != 0) result = algorithm::invoke(op, result, x);
			exp >>= 1;
		}
		return result;
	}

	template <class T, std::integral Integer>
	raze_nodiscard constexpr raze_always_inline T
	operator()(T x, Integer n) const
		requires(!std::same_as<std::remove_cvref_t<Integer>, bool>)
	{
		return (*this)(std::move(x), n, std::multiplies<>{}, T(1));
	}
};

/**
 * @ingroup raze_algo_numeric
 * @razeheader{raze/algorithm/numeric/Power.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Computes `x` raised to non-negative integer power `n` under an associative binary operation (`O(log n)`).
 */
constexpr inline auto power = options::function_with_traits<power_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
