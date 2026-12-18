#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/bitwise/Ternarylogic.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/MaskTernarylogic.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/bitwise/Ternarylogic.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/MaskTernarylogic.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/bitwise/Ternarylogic.h>
#  include <src/raze/vx/hw/ppc/mask/operations/MaskTernarylogic.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/bitwise/Ternarylogic.h>
#  include <src/raze/vx/hw/riscv/mask/operations/MaskTernarylogic.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/bitwise/Ternarylogic.h>
#  include <src/raze/vx/hw/wasm/mask/operations/MaskTernarylogic.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/bitwise/Ternarylogic.h>
#  include <src/raze/vx/hw/x86/mask/operations/MaskTernarylogic.h>
#endif

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_ternarylogic_t: options::conditional_callable<configurable_ternarylogic_t, Options> {
    template <class A, class B, class C, u8 Op>
        requires (::raze::meta::any_expr_node_v<A, B, C> &&
            !::raze::vx::simd_or_mask_type<A> &&
            !::raze::vx::simd_or_mask_type<B> &&
            !::raze::vx::simd_or_mask_type<C> &&
            !::raze::vx::vla_simd_or_mask_type<A> &&
            !::raze::vx::vla_simd_or_mask_type<B> &&
            !::raze::vx::vla_simd_or_mask_type<C>)
        raze_nodiscard raze_always_inline constexpr auto operator()(
            const A& x, const B& y, const C& z, std::integral_constant<u8, Op>) const noexcept
    {
        return ::raze::meta::make_expr<::raze::meta::expr_ops::ternarylogic_op<Op>>(x, y, z);
    }

    template <scalar_bitwise_type A, scalar_bitwise_type B, scalar_bitwise_type C, u8 Op>
        requires (compatible_scalar_bitwise<A, B> && compatible_scalar_bitwise<A, C>)
    raze_nodiscard raze_always_inline constexpr auto operator()(
        const A& x, const B& y, const C& z, std::integral_constant<u8, Op> op) const noexcept
    {
        using T = std::conditional_t<std::same_as<A, bool>, bool, std::common_type_t<A, B, C>>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y), static_cast<T>(z), op);
    }

    template <scalar_bitwise_type T, u8 Op>
    static raze_always_inline constexpr T deferred_call(
        auto opts, const T& x, const T& y, const T& z, std::integral_constant<u8, Op>) noexcept
    {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return apply_scalar_ternarylogic<Op>(x, y, z);
        });
    }

    template <vla_simd_or_mask_type T, u8 Op>
    raze_nodiscard raze_always_inline T operator()(
        const T& x, const T& y, const T& z, std::integral_constant<u8, Op> op) const noexcept
    {
        return options::dispatch_call(*this, x, y, z, op);
    }

    template <vla_simd_or_mask_type T, u8 Op>
    static raze_always_inline T deferred_call(
        auto opts, const T& x, const T& y, const T& z, std::integral_constant<u8, Op> op) noexcept
    {
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();

        if constexpr (vla_mask_type<T>) {
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                using CondT = std::remove_cvref_t<decltype(condition.mask())>;
                using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<T>>, vla_value_type_t<T>,
                    std::conditional_t<!std::is_void_v<vla_value_type_t<CondT>>, vla_value_type_t<CondT>, u8>>;
                if constexpr (Mask::has_alternative)
                    return mask_ternarylogic_<isa, 0, Elem>(arch_tag<isa>, x, y, z, op, condition.mask(), vla_cast_mask_alt<T, Elem>(condition.alternative()));
                else
                    return mask_ternarylogic_<isa, 0, Elem>(arch_tag<isa>, x, y, z, op, condition.mask());
            }
            else {
                using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<T>>, vla_value_type_t<T>, u8>;
                return mask_ternarylogic_<isa, 0, Elem>(arch_tag<isa>, x, y, z, op);
            }
        }
        else {
            using Elem = vla_value_type_t<T>;
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    return ternarylogic_<isa, Elem>(arch_tag<isa>, x, y, z, op, condition.mask(), vla_cast_alt<T>(condition.alternative()));
                else
                    return ternarylogic_<isa, Elem>(arch_tag<isa>, x, y, z, op, condition.mask());
            }
            else {
                return ternarylogic_<isa, Elem>(arch_tag<isa>, x, y, z, op);
            }
        }
    }

    template <simd_or_mask_type T, u8 Op>
    raze_nodiscard raze_always_inline T operator()(const T& x, 
        const T& y, const T& z, std::integral_constant<u8, Op> op) const noexcept
    {
        return options::dispatch_call(*this, x, y, z, op);
    }

    template <simd_or_mask_type T, u8 Op>
    static raze_always_inline auto deferred_call(auto opts, const T& x, 
        const T& y, const T& z, std::integral_constant<u8, Op>) noexcept
    {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename T::value_type;
        using Abi = typename T::abi_type;

        T r = x;

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each([&] <class Chunk> (Chunk& chunk, auto ch2, auto ch3, auto cond, auto src) raze_always_inline_lambda {
                    if constexpr (simd_type<T>) chunk = vx::ternarylogic_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond), ustorage(src));
                    else chunk = vx::mask_ternarylogic_<Abi::isa, Chunk::size, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond), ustorage(src));
                }, r, y, z, condition.mask(), condition.alternative());
            else
                meta::for_each([&] <class Chunk> (Chunk& chunk, auto ch2, auto ch3, auto cond) raze_always_inline_lambda {
                    if constexpr (simd_type<T>) chunk = vx::ternarylogic_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond));
                    else chunk = vx::mask_ternarylogic_<Abi::isa, Chunk::size, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond));
                }, r, y, z, condition.mask());
        }
        else {
            meta::for_each([&] <class Chunk> (Chunk& chunk, auto ch2, auto ch3) raze_always_inline_lambda {
                if constexpr (simd_type<T>) chunk = vx::ternarylogic_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2), ustorage(ch3), std::integral_constant<u8, Op>{});
                else chunk = vx::mask_ternarylogic_<Abi::isa, Chunk::size, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2), ustorage(ch3), std::integral_constant<u8, Op>{});
            }, r, y, z);
        }

        return r;
    }
};

/**
 * @ingroup raze_vx_bitwise
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes an arbitrary bitwise ternary logic operation across SIMD vectors, masks, or scalars.
 *
 * Evaluates a bitwise boolean function of three inputs (`x`, `y`, `z`) based on an 8-bit
 * truth table `Op`. Overloaded for fixed-size SIMD vectors (`simd`), SIMD masks (`simd_mask`),
 * variable-length (VLA) vectors and masks, compatible scalar bitwise operands (including `bool`),
 * and lazy expression nodes.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector or Mask
 * template <simd_or_mask_type T, u8 Op>
 * T operator()(const T& x, const T& y, const T& z,
 *              std::integral_constant<u8, Op> op) const noexcept;
 *
 * // (2) VLA Vector or Mask
 * template <vla_simd_or_mask_type T, u8 Op>
 * T operator()(const T& x, const T& y, const T& z,
 *              std::integral_constant<u8, Op> op) const noexcept;
 *
 * // (3) Scalar
 * template <scalar_bitwise_type A, scalar_bitwise_type B, scalar_bitwise_type C, u8 Op>
 *     requires (compatible_scalar_bitwise<A, B> && compatible_scalar_bitwise<A, C>)
 * constexpr auto operator()(const A& x, const B& y, const C& z,
 *                           std::integral_constant<u8, Op> op) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `T` — The target SIMD vector, mask, or VLA type. Defines the lane count, element type, and ABI.
 * - `A`, `B`, `C` — Compatible scalar bitwise operand types (`bool`+`bool`, integral+integral, or matching floating-point types).
 * - `Op` — An 8-bit compile-time immediate representing the truth table.
 *
 * ### Parameters
 * - `x` — The first input vector, mask, or scalar.
 * - `y` — The second input vector, mask, or scalar.
 * - `z` — The third input vector, mask, or scalar.
 * - `op` — A compile-time `std::integral_constant<u8, Op>` carrying the truth table `Op`.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors, masks, and VLA;
 * `[cond]`, `[cond, alt]` for scalars).
 *
 * ### Return value
 * A value of type `T` (or common scalar type) resulting from the bitwise ternary logic evaluation
 * for every selected lane.
 *
 * ### Notes
 * - To avoid manually calculating the `Op` immediate, use `raze::vx::as_ternary_mask` with a logical
 *   expression involving `raze::vx::A`, `raze::vx::B`, and `raze::vx::C`.
 *
 * ### Example
 * ```cpp
 * #include <cstdint>
 * #include <iostream>
 * #include <type_traits>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<std::uint32_t, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{0xF0u, 0x0Fu, 0xFFu, 0x00u};
 *     const V vy{0xAAu, 0xAAu, 0x12u, 0x12u};
 *     const V vz{0x55u, 0x55u, 0x34u, 0x34u};
 *     const V alt{0x99u, 0x99u, 0x99u, 0x99u};
 *     const auto mask = vx > 0x50u;
 *
 *     constexpr raze::u8 imm = raze::vx::as_ternary_mask<
 *         decltype((raze::vx::A & raze::vx::B) | (~raze::vx::A & raze::vx::C))>();
 *     constexpr std::integral_constant<raze::u8, imm> op{};
 *
 *     const auto r1 = raze::vx::ternarylogic(vx, vy, vz, op);
 *     const auto r2 = raze::vx::ternarylogic[mask](vx, vy, vz, op);
 *     const auto r3 = raze::vx::ternarylogic[mask, alt](vx, vy, vz, op);
 *
 *     std::cout << std::hex;
 *     std::cout << "unmasked: ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r1[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "maskz   : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r2[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "merged  : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r3[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "scalar  : " << raze::vx::ternarylogic[true, 0u](0xF0u, 0xAAu, 0x55u, op)
 *               << ", " << raze::vx::ternarylogic[false, 0x77u](0xF0u, 0xAAu, 0x55u, op) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: a5 5a 12 34
 * maskz   : a5 0 12 0
 * merged  : a5 99 12 99
 * scalar  : a5, 77
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::as_ternary_mask`
*/
constexpr inline auto ternarylogic = options::functor<configurable_ternarylogic_t>;

__RAZE_VX_NAMESPACE_END
#endif
