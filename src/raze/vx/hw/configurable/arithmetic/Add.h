#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Add.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Add.h>
#include <src/raze/vx/hw/ppc/arithmetic/Add.h>
#include <src/raze/vx/hw/riscv/arithmetic/Add.h>
#include <src/raze/vx/hw/wasm/arithmetic/Add.h>
#include <src/raze/vx/hw/x86/arithmetic/Add.h>


__RAZE_VX_NAMESPACE_BEGIN

struct add_kernel_t {
    using expr_op = ::raze::meta::expr_ops::add_op;

    template <arch::ISA ISA, class T, class ... Args>
    raze_static_operator raze_always_inline auto operator()(Args&& ... args) raze_const_operator noexcept {
        return add_<ISA, T>(arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_vx_arith
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise sum of two SIMD vectors.
 *
 * Returns a vector of type `V` where each lane is the sum of the corresponding lanes in `x` and `y`.
 * Scalar operands are automatically broadcast to the vector type `V`.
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
 * ```
 *
 * ### Template Parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The left operand (vector or scalar).
 * - `y` — The right operand (vector or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
 *
 * ### Return value
 * A vector of type `V` with `r[i] == x[i] + y[i]` for every selected lane.
*/
constexpr inline auto add = make_binary_op<add_kernel_t>;
 
__RAZE_VX_NAMESPACE_END
#endif
