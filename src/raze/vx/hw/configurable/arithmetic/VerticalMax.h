#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_VERTICALMAX_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_VERTICALMAX_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/VerticalMax.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/VerticalMax.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/VerticalMax.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/VerticalMax.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/VerticalMax.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/VerticalMax.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

struct vmax_kernel_ {
    template <class T>
    raze_always_inline static constexpr T scalar(T x, T y) noexcept { return cpu_scalar_ops<T>::vmax(x, y); }
    template <arch::ISA ISA, arithmetic_type Value, class... Args>
    raze_always_inline auto operator()(Args&&... args) const noexcept {
        return vertical_max_<ISA, Value>(arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

template <class Options>
struct configurable_vmax_t : arithmetic_bin_base<configurable_vmax_t, vmax_kernel_, ::raze::meta::expr_ops::vmax_op, Options> {};

/**
 * @ingroup raze_vx_arith
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise maximum of two SIMD vectors or scalars.
 *
 * Returns a vector of type `V` where each lane is the maximum of the corresponding lanes in `x` and `y`.
 * Scalar operands paired with a vector are automatically broadcast to the vector type.
 * Also supports variable-length (VLA) SIMD vectors, pure scalar arithmetic operands (excluding `bool`),
 * and lazy expression nodes.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector-Vector
 * template <simd_type V>
 * V operator()(const V& x, const V& y) const noexcept;
 *
 * // (2) Vector-Scalar
 * template <simd_type V>
 * V operator()(const V& x, typename V::value_type y) const noexcept;
 *
 * // (3) Scalar-Vector
 * template <simd_type V>
 * V operator()(typename V::value_type x, const V& y) const noexcept;
 *
 * // (4) VLA Vector-Vector / Vector-Scalar / Scalar-Vector
 * template <vla_simd_type V>
 * V operator()(const V& x, const V& y) const noexcept;
 * template <vla_simd_type V>
 * V operator()(const V& x, vla_value_type_t<V> y) const noexcept;
 * template <vla_simd_type V>
 * V operator()(vla_value_type_t<V> x, const V& y) const noexcept;
 *
 * // (5) Scalar-Scalar
 * template <scalar_arithmetic_type A, scalar_arithmetic_type B>
 * constexpr std::common_type_t<A, B> operator()(const A& x, const B& y) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD (or VLA SIMD) type. Defines the lane count, element type, and ABI.
 * - `A`, `B` — Scalar arithmetic operand types (excluding `bool`).
 *
 * ### Parameters
 * - `x` — The left operand (vector or scalar).
 * - `y` — The right operand (vector or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors and VLA;
 * `[cond]`, `[cond, alt]` for scalars).
 *
 * ### Return value
 * A vector of type `V` (or `std::common_type_t<A, B>` for scalar calls) with `r[i] == max(x[i], y[i])`
 * for every selected lane.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{10, 50, 20, 40};
 *     const V vy{30, 20, 25, 10};
 *     const V alt{-1, -2, -3, -4};
 *     const auto mask = vx > 25;
 *
 *     const auto r1 = raze::vx::vertical_max(vx, vy);
 *     const auto r2 = raze::vx::vertical_max[mask](vx, vy);
 *     const auto r3 = raze::vx::vertical_max[mask, alt](vx, vy);
 *
 *     std::cout << "unmasked: " << r1 << '\n';
 *     std::cout << "maskz   : " << r2 << '\n';
 *     std::cout << "merged  : " << r3 << '\n';
 *     std::cout << "scalar  : " << raze::vx::vertical_max[true, -1](12, 19)
 *               << ", " << raze::vx::vertical_max[false, -1](12, 19) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: [30, 50, 25, 40]
 * maskz   : [0, 50, 0, 40]
 * merged  : [-1, 50, -3, 40]
 * scalar  : 19, -1
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::vertical_min`
 * - `raze::vx::vmax`
 */
constexpr inline auto vertical_max = options::functor<configurable_vmax_t>;

/**
 * @ingroup raze_vx_arith
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Alias for `raze::vx::vertical_max`.
*/
constexpr inline auto vmax = vertical_max;

__RAZE_VX_NAMESPACE_END
#endif
