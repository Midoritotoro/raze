#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_ASTERNARYMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_ASTERNARYMASK_H_
#include <src/raze/vx/AsTernaryMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <ternary_mask_expression_type Expression>
struct as_ternary_mask_t {
	raze_always_inline constexpr auto operator()() const noexcept {
		return as_ternary_mask_impl<Expression>();
	}
};

/**
 * @ingroup raze_vx_bitwise
 * @memberof raze::vx
 * @hideinitializer
 * @brief Generates a compile-time truth table immediate for `ternarylogic` from a symbolic logical expression.
 *
 * Allows computing the 8-bit `u8` truth-table immediate required by `ternarylogic` using
 * standard bitwise operators (`&`, `|`, `^`, `~`) over the symbolic variables `raze::vx::A`, `raze::vx::B`,
 * and `raze::vx::C`. The expression is evaluated for all 8 input combinations at compile time.
 *
 * ### Declarations
 * ```cpp
 * template <ternary_mask_expression_type Expression>
 * constexpr inline as_ternary_mask_t<Expression> as_ternary_mask;
 * ```
 *
 * ### Template parameters
 * - `Expression` — A compile-time expression type representing the logical function (e.g., `decltype(raze::vx::A & raze::vx::B)`).
 *
 * ### Mask semantics
 * **Not applicable.** Produces a compile-time `u8` truth-table immediate rather than a vector operation.
 *
 * ### Return value
 * Calling `as_ternary_mask<Expression>()` returns a `constexpr raze::u8` encoding the
 * 8-bit truth table of `Expression`. Wrap it in `std::integral_constant<raze::u8, imm>{}` when calling `raze::vx::ternarylogic`.
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <cstdint>
 * #include <iostream>
 * #include <type_traits>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<std::uint32_t, raze::vx::fixed_abi<4>>;
 *
 *     const std::array<std::uint32_t, 4> a{0xF0u, 0x0Fu, 0xFFu, 0x00u};
 *     const std::array<std::uint32_t, 4> b{0xAAu, 0xAAu, 0x12u, 0x12u};
 *     const std::array<std::uint32_t, 4> c{0x55u, 0x55u, 0x34u, 0x34u};
 *
 *     const auto vx = raze::vx::load<V>(a.data());
 *     const auto vy = raze::vx::load<V>(b.data());
 *     const auto vz = raze::vx::load<V>(c.data());
 *
 *     constexpr raze::u8 imm = raze::vx::as_ternary_mask<
 *         decltype((raze::vx::A & raze::vx::B) | (~raze::vx::A & raze::vx::C))>();
 *     constexpr std::integral_constant<raze::u8, imm> op{};
 *     const auto r = raze::vx::ternarylogic(vx, vy, vz, op);
 *
 *     std::cout << std::hex;
 *     std::cout << "imm   : " << static_cast<unsigned>(imm) << '\n';
 *     std::cout << "result: ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r[i] << (i + 1 < V::size() ? ' ' : '\n');
 * }
 * ```
 *
 * Possible output:
 * ```text
 * imm   : ca
 * result: a5 5a 12 34
 * ```
 *
 * ### See also
 * - `raze::vx::ternarylogic`
*/
template <ternary_mask_expression_type Expression>
constexpr inline as_ternary_mask_t<Expression> as_ternary_mask;

__RAZE_VX_NAMESPACE_END
#endif
