#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_ANDNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_ANDNOT_H_
#include <src/raze/vx/hw/configurable/bitwise/NotAnd.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_andnot_t : options::conditional_callable<configurable_andnot_t, Options> {
    RAZE_LAZY_BINARY_OP(bit_andnot_op)

    template <scalar_bitwise_type A, scalar_bitwise_type B>
        requires (compatible_scalar_bitwise<A, B>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
        using T = std::conditional_t<std::same_as<A, bool>, bool, std::common_type_t<A, B>>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
    }

    template <scalar_bitwise_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return apply_scalar_bitwise_bin(x, y, [](auto a, auto b) raze_always_inline_lambda {
                if constexpr (std::same_as<decltype(a), bool>) return a && !b;
                else return static_cast<decltype(a)>(a & ~b);
            });
        });
    }

    template <vla_simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, const T& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, vla_value_type_t<T> y) const noexcept {
        return options::dispatch_call(*this, x, broadcast_<target_isa(), T>(arch_tag<target_isa()>, y));
    }

    template <vla_simd_type T>
    raze_nodiscard raze_always_inline T operator()(vla_value_type_t<T> x, const T& y) const noexcept {
        return options::dispatch_call(*this, broadcast_<target_isa(), T>(arch_tag<target_isa()>, x), y);
    }

    template <vla_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, bool y) const noexcept {
        using Elem = std::conditional_t<std::is_void_v<vla_value_type_t<T>>, u8, vla_value_type_t<T>>;
        return options::dispatch_call(*this, x, mask_broadcast_<target_isa(), 0, T, Elem>(arch_tag<target_isa()>, y));
    }

    template <vla_mask_type T>
    raze_nodiscard raze_always_inline T operator()(bool x, const T& y) const noexcept {
        using Elem = std::conditional_t<std::is_void_v<vla_value_type_t<T>>, u8, vla_value_type_t<T>>;
        return options::dispatch_call(*this, mask_broadcast_<target_isa(), 0, T, Elem>(arch_tag<target_isa()>, x), y);
    }

    template <vla_mask_or_pred_type A, vla_mask_or_pred_type B>
        requires (vla_pred_type<A> || vla_pred_type<B>) && (!vla_mask_type<A> || !vla_mask_type<B>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y) const noexcept {
        return options::dispatch_call(*this, vla_to_raw_mask(x), vla_to_raw_mask(y));
    }

    template <vla_pred_type P>
    raze_nodiscard raze_always_inline auto operator()(const P& x, bool y) const noexcept {
        const auto m = vla_to_raw_mask(x);
        return options::dispatch_call(*this, m, mask_broadcast_<target_isa(), 0, decltype(m), typename P::value_type>(arch_tag<target_isa()>, y));
    }

    template <vla_pred_type P>
    raze_nodiscard raze_always_inline auto operator()(bool x, const P& y) const noexcept {
        const auto m = vla_to_raw_mask(y);
        return options::dispatch_call(*this, mask_broadcast_<target_isa(), 0, decltype(m), typename P::value_type>(arch_tag<target_isa()>, x), m);
    }

    template <vla_simd_or_mask_type T>
    static raze_always_inline T deferred_call(auto opts, const T& x, const T& y) noexcept {
        return bit_notand[opts](y, x);
    }

    template <simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, const T& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, typename T::value_type y) const noexcept {
        return options::dispatch_call(*this, x, T(y));
    }
        
    template <simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(typename T::value_type x, const T& y) const noexcept {
        return options::dispatch_call(*this, T(x), y);
    }

    template <simd_or_mask_type T>
    static raze_always_inline auto deferred_call(auto opts, const T& x, const T& y) noexcept {
        return bit_notand[opts](y, x);
    }
};

/**
 * @ingroup raze_vx_bitwise
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise bitwise AND NOT (`x & ~y`) of two SIMD vectors, masks, or scalars.
 *
 * Returns a value of type `T` where each lane is the bitwise AND of `x` and the bitwise NOT of `y`
 * (i.e., `x[i] & ~y[i]`). Overloaded for fixed-size SIMD vectors (`simd`), SIMD masks (`simd_mask`),
 * variable-length (VLA) vectors and predicates, compatible scalar bitwise operands (including `bool`,
 * computing `x && !y`), and lazy expression nodes.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector/Mask-Vector/Mask
 * template <simd_or_mask_type T>
 * T operator()(const T& x, const T& y) const noexcept;
 *
 * // (2) Vector/Mask-Scalar
 * template <simd_or_mask_type T>
 * T operator()(const T& x, typename T::value_type y) const noexcept;
 *
 * // (3) Scalar-Vector/Mask
 * template <simd_or_mask_type T>
 * T operator()(typename T::value_type x, const T& y) const noexcept;
 *
 * // (4) VLA Vector/Mask-Vector/Mask (and scalar / bool broadcast overloads)
 * template <vla_simd_or_mask_type T>
 * T operator()(const T& x, const T& y) const noexcept;
 *
 * // (5) Scalar-Scalar
 * template <scalar_bitwise_type A, scalar_bitwise_type B>
 *     requires (compatible_scalar_bitwise<A, B>)
 * constexpr auto operator()(const A& x, const B& y) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `T` — The target SIMD vector, mask, or VLA type. Defines the lane count, element type, and ABI.
 * - `A`, `B` — Compatible scalar bitwise operand types (`bool`+`bool`, integral+integral, or matching floating-point types).
 *
 * ### Parameters
 * - `x` — The left operand (vector, mask, or scalar).
 * - `y` — The right operand to be inverted (vector, mask, or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors, masks, and VLA;
 * `[cond]`, `[cond, alt]` for scalars).
 *
 * ### Return value
 * A value of type `T` (or common scalar type) with `r[i] == (x[i] & ~y[i])` for every selected lane.
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <cstdint>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<std::uint32_t, raze::vx::fixed_abi<4>>;
 *
 *     const std::array<std::uint32_t, 4> a{0xFFu, 0xF0u, 0xAAu, 0x0Fu};
 *     const std::array<std::uint32_t, 4> b{0x0Fu, 0x30u, 0x0Au, 0xFFu};
 *     const std::array<std::uint32_t, 4> c{0x11u, 0x22u, 0x33u, 0x44u};
 *
 *     const auto vx = raze::vx::load<V>(a.data());
 *     const auto vy = raze::vx::load<V>(b.data());
 *     const auto alt = raze::vx::load<V>(c.data());
 *     const auto mask = vx > 0xA0u;
 *
 *     const auto r1 = raze::vx::bit_andnot(vx, vy);
 *     const auto r2 = raze::vx::bit_andnot[mask](vx, vy);
 *     const auto r3 = raze::vx::bit_andnot[mask, alt](vx, vy);
 *
 *     std::cout << std::hex;
 *     std::cout << "unmasked: ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r1[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "maskz   : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r2[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "merged  : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r3[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "scalar  : " << raze::vx::bit_andnot[true, 0u](0x5Au, 0x3Cu)
 *               << ", " << raze::vx::bit_andnot[false, 0x77u](0x5Au, 0x3Cu) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: f0 c0 a0 0
 * maskz   : f0 c0 a0 0
 * merged  : f0 c0 a0 44
 * scalar  : 42, 77
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::bit_notand`
 * - `raze::vx::bit_and`
 * - `raze::vx::bit_not`
*/
constexpr inline auto bit_andnot = options::functor<configurable_andnot_t>;

__RAZE_VX_NAMESPACE_END
#endif
