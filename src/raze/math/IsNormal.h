#ifndef RAZE_GUARD_SRC_RAZE_MATH_ISNORMAL_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ISNORMAL_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#include <src/raze/vx/hw/arm/neon/compare/IsNormal.h>
#include <src/raze/vx/hw/arm/sve/compare/IsNormal.h>
#include <src/raze/vx/hw/ppc/compare/IsNormal.h>
#include <src/raze/vx/hw/riscv/compare/IsNormal.h>
#include <src/raze/vx/hw/wasm/compare/IsNormal.h>
#include <src/raze/vx/hw/x86/compare/IsNormal.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct is_normal_kernel {
    static constexpr vx::vla_fp_pred_op vla_op = vx::vla_fp_pred_op::is_normal;

    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::is_normal_op;

    template <std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr bool apply_scalar(T x) noexcept {
        if constexpr (sizeof(T) == 4 || sizeof(T) == 8) {
            using Bits = fp_bits<T>;
            const auto exp = Bits::abs_bits(x) & Bits::exp_mask;
            return exp != 0 && exp != Bits::exp_mask;
        }
        else {
            return std::isnormal(x);
        }
    }

    template <arch::ISA ISA, std::floating_point Value, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::is_normal_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @memberof raze::math
 * @hideinitializer
 * @brief Checks element-wise whether a floating-point scalar or SIMD lane is normal (neither zero, subnormal, Inf, nor NaN).
 *
 * ### Mask semantics
 * Supports **only** maskz forms (`[m]` for vectors, `[cond]` for scalars).
*/
constexpr inline auto is_normal = options::functor<unary_fp_predicate_factory<is_normal_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
