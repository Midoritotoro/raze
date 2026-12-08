#ifndef RAZE_GUARD_SRC_RAZE_MATH_SIGNBIT_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SIGNBIT_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#include <src/raze/vx/hw/arm/neon/compare/SignBit.h>
#include <src/raze/vx/hw/arm/sve/compare/SignBit.h>
#include <src/raze/vx/hw/ppc/compare/SignBit.h>
#include <src/raze/vx/hw/riscv/compare/SignBit.h>
#include <src/raze/vx/hw/wasm/compare/SignBit.h>
#include <src/raze/vx/hw/x86/compare/SignBit.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct signbit_kernel {
    static constexpr vx::vla_fp_pred_op vla_op = vx::vla_fp_pred_op::sign_bit;

    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::signbit_op;

    template <std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr bool apply_scalar(T x) noexcept {
        if constexpr (sizeof(T) == 4 || sizeof(T) == 8) {
            using Bits = fp_bits<T>;
            return (Bits::to_bits(x) >> Bits::sign_shift) != 0;
        }
        else {
            return std::signbit(x);
        }
    }

    template <arch::ISA ISA, std::floating_point Value, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::signbit_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @memberof raze::math
 * @hideinitializer
 * @brief Checks element-wise whether the sign bit of a floating-point scalar or SIMD lane is set (negative, `-0.0`, `-Inf`, or `-NaN`).
 *
 * ### Mask semantics
 * Supports **only** maskz forms (`[m]` for vectors, `[cond]` for scalars).
*/
constexpr inline auto signbit = options::functor<unary_fp_predicate_factory<signbit_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
