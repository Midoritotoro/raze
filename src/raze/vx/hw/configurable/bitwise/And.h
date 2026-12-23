#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_AND_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_AND_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/bitwise/BitAnd.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/bitwise/BitAnd.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/MaskAnd.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/bitwise/BitAnd.h>
#  include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/bitwise/BitAnd.h>
#  include <src/raze/vx/hw/riscv/mask/operations/MaskAnd.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/bitwise/BitAnd.h>
#  include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/bitwise/BitAnd.h>
#  include <src/raze/vx/hw/x86/mask/operations/MaskAnd.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

struct bit_and_kernel_ {
    template <class A, class B>
    raze_always_inline static constexpr auto scalar(A a, B b) noexcept { return a & b; }
    template <arch::ISA ISA, arithmetic_type Value, class... Args>
    raze_always_inline static auto vec(Args&&... args) noexcept {
        return bit_and_<ISA, Value>(arch_tag<ISA>, std::forward<Args>(args)...);
    }
    template <arch::ISA ISA, arithmetic_type Value, class... Args>
    raze_always_inline static auto mask(Args&&... args) noexcept {
        return mask_and_<ISA, Value>(arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

template <class Options>
struct configurable_and_t : bitwise_bin_base<configurable_and_t, bit_and_kernel_, ::raze::meta::expr_ops::bit_and_op, Options> {};

/**
 * @ingroup raze_vx_bitwise
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise bitwise AND of two SIMD vectors, masks, or scalars.
 *
 * Returns a value of type `T` where each lane is the bitwise AND of the corresponding lanes in `x` and `y`.
 * Overloaded for fixed-size SIMD vectors (`simd`), SIMD masks (`simd_mask`), variable-length (VLA)
 * vectors and predicates, compatible scalar bitwise operands (including `bool`), and lazy expression nodes.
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
 * - `y` — The right operand (vector, mask, or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors, masks, and VLA;
 * `[cond]`, `[cond, alt]` for scalars).
 *
 * ### Return value
 * A value of type `T` (or common scalar type) with `r[i] == (x[i] & y[i])` for every selected lane.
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
 *     const V vx{0xFFu, 0x0Fu, 0xF0u, 0xAAu};
 *     const V vy{0x0Fu, 0x33u, 0x55u, 0x0Fu};
 *     const V alt{0x11u, 0x22u, 0x33u, 0x44u};
 *     const auto mask = vx > 0xA0u;
 *
 *     const auto r1 = raze::vx::bit_and(vx, vy);
 *     const auto r2 = raze::vx::bit_and[mask](vx, vy);
 *     const auto r3 = raze::vx::bit_and[mask, alt](vx, vy);
 *
 *     std::cout << std::hex;
 *     std::cout << "unmasked: " << r1 << '\n';
 *     std::cout << "maskz   : " << r2 << '\n';
 *     std::cout << "merged  : " << r3 << '\n';
 *     std::cout << "scalar  : " << raze::vx::bit_and[true, 0u](0x3Cu, 0x0Fu)
 *               << ", " << raze::vx::bit_and[false, 0x77u](0x3Cu, 0x0Fu) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: [f, 3, 50, a]
 * maskz   : [f, 0, 50, a]
 * merged  : [f, 22, 50, a]
 * scalar  : c, 77
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::bit_andnot`
 * - `raze::vx::bit_notand`
 * - `raze::vx::bit_or`
 * - `raze::vx::bit_xor`
*/
constexpr inline auto bit_and = options::functor<configurable_and_t>;

__RAZE_VX_NAMESPACE_END
#endif
