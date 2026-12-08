#ifndef RAZE_GUARD_SRC_RAZE_MATH_TRUNC_H_
#define RAZE_GUARD_SRC_RAZE_MATH_TRUNC_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Trunc.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Trunc.h>
#include <src/raze/vx/hw/ppc/arithmetic/Trunc.h>
#include <src/raze/vx/hw/riscv/arithmetic/Trunc.h>
#include <src/raze/vx/hw/wasm/arithmetic/Trunc.h>
#include <src/raze/vx/hw/x86/arithmetic/Trunc.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct trunc_kernel {
    static constexpr vx::vla_fp_val_op vla_op = vx::vla_fp_val_op::trunc;

    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::trunc_op;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept {
        return std::trunc(x);
    }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::trunc_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @memberof raze::math
 * @hideinitializer
 * @brief Rounds element-wise toward zero (truncation) for a floating-point scalar or SIMD vector.
 *
 * ### Declarations
 * ```cpp
 * template <vx::floating_point_simd V>
 * V operator()(const V& x) const noexcept;
 *
 * template <std::floating_point T>
 * constexpr T operator()(const T& x) const noexcept;
 * ```
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
*/
constexpr inline auto trunc = options::functor<unary_fp_value_factory<trunc_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
