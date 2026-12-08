#ifndef RAZE_GUARD_SRC_RAZE_MATH_ISZERO_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ISZERO_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#include <src/raze/vx/hw/arm/neon/compare/IsZero.h>
#include <src/raze/vx/hw/arm/sve/compare/IsZero.h>
#include <src/raze/vx/hw/ppc/compare/IsZero.h>
#include <src/raze/vx/hw/riscv/compare/IsZero.h>
#include <src/raze/vx/hw/wasm/compare/IsZero.h>
#include <src/raze/vx/hw/x86/compare/IsZero.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct is_zero_kernel {
    static constexpr vx::vla_fp_pred_op vla_op = vx::vla_fp_pred_op::is_zero;

    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::is_zero_op;

    template <std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr bool apply_scalar(T x) noexcept {
        if constexpr (sizeof(T) == 4 || sizeof(T) == 8) {
            using Bits = fp_bits<T>;
            return Bits::abs_bits(x) == 0;
        }
        else {
            return x == T(0);
        }
    }

    template <arch::ISA ISA, std::floating_point Value, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::is_zero_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @memberof raze::math
 * @hideinitializer
 * @brief Checks element-wise whether a floating-point scalar or SIMD lane is zero (`+0.0` or `-0.0`).
 *
 * ### Mask semantics
 * Supports **only** maskz forms (`[m]` for vectors, `[cond]` for scalars).
*/
constexpr inline auto is_zero = options::functor<unary_fp_predicate_factory<is_zero_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
