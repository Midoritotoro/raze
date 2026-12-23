#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_NOTAND_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_NOTAND_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/bitwise/Andnot.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/MaskAndnot.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/bitwise/Andnot.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/MaskAndnot.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/bitwise/Andnot.h>
#  include <src/raze/vx/hw/ppc/mask/operations/MaskAndnot.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/bitwise/Andnot.h>
#  include <src/raze/vx/hw/riscv/mask/operations/MaskAndnot.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/bitwise/Andnot.h>
#  include <src/raze/vx/hw/wasm/mask/operations/MaskAndnot.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/bitwise/Andnot.h>
#  include <src/raze/vx/hw/x86/mask/operations/MaskAndnot.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

struct bit_notand_kernel_ {
    template <class A, class B>
    raze_always_inline static constexpr auto scalar(A a, B b) noexcept {
        if constexpr (std::same_as<A, bool>) return !a && b;
        else return static_cast<A>(~a & b);
    }
    template <arch::ISA ISA, arithmetic_type Value, class... Args>
    raze_always_inline static auto vec(Args&&... args) noexcept {
        return bit_andnot_<ISA, Value>(arch_tag<ISA>, std::forward<Args>(args)...);
    }
    template <arch::ISA ISA, arithmetic_type Value, class... Args>
    raze_always_inline static auto mask(Args&&... args) noexcept {
        return mask_andnot_<ISA, Value>(arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

template <class Options>
struct configurable_notand_t : bitwise_bin_base<configurable_notand_t, bit_notand_kernel_, ::raze::meta::expr_ops::bit_notand_op, Options> {};

/**
 * @ingroup raze_vx_bitwise
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise bitwise NOT AND (`~x & y`) of two SIMD vectors, masks, or scalars.
 *
 * Returns a value of type `T` where each lane is the bitwise AND of `y` and the bitwise NOT of `x`
 * (i.e., `~x[i] & y[i]`). Overloaded for fixed-size SIMD vectors (`simd`), SIMD masks (`simd_mask`),
 * variable-length (VLA) vectors and predicates, compatible scalar bitwise operands (including `bool`,
 * computing `!x && y`), and lazy expression nodes.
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
 * - `x` — The left operand to be inverted (vector, mask, or scalar).
 * - `y` — The right operand (vector, mask, or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors, masks, and VLA;
 * `[cond]`, `[cond, alt]` for scalars).
 *
 * ### Return value
 * A value of type `T` (or common scalar type) with `r[i] == (~x[i] & y[i])` for every selected lane.
 *
 * ### Example
 * ```cpp
 * #include <cstdint>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<std::uint32_t, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{0x0Fu, 0x30u, 0x0Au, 0xFFu};
 *     const V vy{0xFFu, 0xF0u, 0xAAu, 0x0Fu};
 *     const V alt{0x11u, 0x22u, 0x33u, 0x44u};
 *     const auto mask = vy > 0xA0u;
 *
 *     const auto r1 = raze::vx::bit_notand(vx, vy);
 *     const auto r2 = raze::vx::bit_notand[mask](vx, vy);
 *     const auto r3 = raze::vx::bit_notand[mask, alt](vx, vy);
 *
 *     std::cout << std::hex;
 *     std::cout << "unmasked: " << r1 << '\n';
 *     std::cout << "maskz   : " << r2 << '\n';
 *     std::cout << "merged  : " << r3 << '\n';
 *     std::cout << "scalar  : " << raze::vx::bit_notand[true, 0u](0x3Cu, 0x5Au)
 *               << ", " << raze::vx::bit_notand[false, 0x77u](0x3Cu, 0x5Au) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: [f0, c0, a0, 0]
 * maskz   : [f0, c0, a0, 0]
 * merged  : [f0, c0, a0, 44]
 * scalar  : 42, 77
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::bit_andnot`
 * - `raze::vx::bit_and`
 * - `raze::vx::bit_not`
*/
constexpr inline auto bit_notand = options::functor<configurable_notand_t>;

__RAZE_VX_NAMESPACE_END
#endif
