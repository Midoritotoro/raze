#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/utility/UninitializedTag.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/compare/GreaterEqual.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/compare/GreaterEqual.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/compare/GreaterEqual.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/compare/GreaterEqual.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/compare/GreaterEqual.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/compare/GreaterEqual.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

struct is_greater_equal_kernel_ {
    template <arch::ISA ISA, arithmetic_type Value, class... Args>
    raze_always_inline auto operator()(Args&&... args) const noexcept {
        return greater_equal_<ISA, Value>(arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

template <class Options>
struct configurable_is_greater_equal_t : compare_bin_base<configurable_is_greater_equal_t, is_greater_equal_kernel_, ::raze::meta::expr_ops::ge_op, Options> {};

/**
 * @ingroup raze_vx_compare
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise greater-or-equal comparison of two SIMD vectors.
 *
 * Returns a `simd_mask` where each lane is `true` if the corresponding lane in `x` is greater than or equal to `y`,
 * and `false` otherwise. Scalar operands paired with a vector are automatically broadcast to the vector type.
 * Also supports variable-length (VLA) SIMD vectors and lazy expression nodes.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector-Vector
 * template <simd_type V>
 * simd_mask<typename V::value_type, typename V::abi_type> operator()(const V& x, const V& y) const noexcept;
 *
 * // (2) Vector-Scalar
 * template <simd_type V>
 * simd_mask<typename V::value_type, typename V::abi_type> operator()(const V& x, typename V::value_type y) const noexcept;
 *
 * // (3) Scalar-Vector
 * template <simd_type V>
 * simd_mask<typename V::value_type, typename V::abi_type> operator()(typename V::value_type x, const V& y) const noexcept;
 *
 * // (4) VLA Vector-Vector / Vector-Scalar / Scalar-Vector
 * template <vla_simd_type V>
 * auto operator()(const V& x, const V& y) const noexcept;
 * template <vla_simd_type V>
 * auto operator()(const V& x, vla_value_type_t<V> y) const noexcept;
 * template <vla_simd_type V>
 * auto operator()(vla_value_type_t<V> x, const V& y) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD (or VLA SIMD) type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The left operand (vector or scalar).
 * - `y` — The right operand (vector or scalar).
 *
 * ### Mask semantics
 * Supports **only** the zero-masked form (`[m]`, or scalar `[cond]`). If the mask lane `m[i]` is `false`,
 * the corresponding lane in the resulting `simd_mask` is `false`.
 *
 * **Merge semantics (`[m, src]`) are not supported** because the result type is a mask, not a vector.
 *
 * ### Return value
 * A `simd_mask` of type `simd_mask<typename V::value_type, typename V::abi_type>` (or VLA mask) where
 * `r[i] == (x[i] >= y[i])` for every selected lane, and `false` elsewhere.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{10, 20, 30, 40};
 *     const V vy{10, 25, 30, 15};
 *     const auto mask = vx > 15;
 *
 *     const auto r1 = raze::vx::is_greater_equal(vx, vy);
 *     const auto r2 = raze::vx::is_greater_equal[mask](vx, vy);
 *
 *     std::cout << std::boolalpha;
 *     std::cout << "unmasked: " << r1 << '\n';
 *     std::cout << "maskz   : " << r2 << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: [true, false, true, true]
 * maskz   : [false, false, true, true]
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::is_greater`
 * - `raze::vx::is_less_equal`
 * - `raze::vx::is_equal`
*/
constexpr inline auto is_greater_equal = options::functor<configurable_is_greater_equal_t>;

__RAZE_VX_NAMESPACE_END
#endif
