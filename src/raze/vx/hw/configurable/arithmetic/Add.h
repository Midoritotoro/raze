#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_ADD_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Add.h>
#endif // defined(raze_processor_x86)


__RAZE_VX_NAMESPACE_BEGIN

struct add_kernel_t {
    using expr_op = ::raze::vx::expr_ops::add_op;

    template <arch::ISA ISA, class T, class ... Args>
    raze_static_operator raze_always_inline auto operator()(Args&& ... args) raze_const_operator noexcept {
        return add_<ISA, T>(std::forward<Args>(args)...);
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

#else
#  undef __RAZE_HDR_ENTER__
#endif
