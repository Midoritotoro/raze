#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CEIL_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Ceil.h>
#endif // defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

struct ceil_kernel_t {
    using expr_op = ::raze::vx::expr_ops::ceil_op;

    template <arch::ISA ISA, class T, class ... Args>
    raze_static_operator raze_always_inline auto operator()(Args&& ... args) raze_const_operator noexcept {
        return ceil_<ISA, T>(std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_vx_arith
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise ceiling (smallest integer not less than `x`) of a floating-point SIMD vector.
 *
 * ### Declarations
 * ```cpp
 * template <floating_point_simd V>
 * V operator()(const V& x) const noexcept;
 * ```
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
*/
constexpr inline auto ceil = make_unary_op<ceil_kernel_t, floating_element>;

__RAZE_VX_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
