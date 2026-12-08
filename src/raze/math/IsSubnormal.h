#ifndef RAZE_GUARD_SRC_RAZE_MATH_ISSUBNORMAL_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ISSUBNORMAL_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#include <src/raze/vx/hw/arm/neon/compare/IsSubnormal.h>
#include <src/raze/vx/hw/arm/sve/compare/IsSubnormal.h>
#include <src/raze/vx/hw/ppc/compare/IsSubnormal.h>
#include <src/raze/vx/hw/riscv/compare/IsSubnormal.h>
#include <src/raze/vx/hw/wasm/compare/IsSubnormal.h>
#include <src/raze/vx/hw/x86/compare/IsSubnormal.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct is_subnormal_kernel {
    static constexpr vx::vla_fp_pred_op vla_op = vx::vla_fp_pred_op::is_subnormal;

    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::is_subnormal_op;

    template <std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr bool apply_scalar(T x) noexcept {
        if constexpr (sizeof(T) == 4 || sizeof(T) == 8) {
            using Bits = fp_bits<T>;
            const auto abs = Bits::abs_bits(x);
            return abs != 0 && (abs & Bits::exp_mask) == 0;
        }
        else {
            return std::fpclassify(x) == FP_SUBNORMAL;
        }
    }

    template <arch::ISA ISA, std::floating_point Value, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::is_subnormal_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @memberof raze::math
 * @hideinitializer
 * @brief Checks element-wise whether a floating-point scalar or SIMD lane is subnormal (denormalized).
 *
 * ### Mask semantics
 * Supports **only** maskz forms (`[m]` for vectors, `[cond]` for scalars).
*/
constexpr inline auto is_subnormal = options::functor<unary_fp_predicate_factory<is_subnormal_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
