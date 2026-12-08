#ifndef RAZE_GUARD_SRC_RAZE_MATH_RCP_H_
#define RAZE_GUARD_SRC_RAZE_MATH_RCP_H_
#include <src/raze/math/MathDispatch.h>
#include <src/raze/math/Options.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Rcp.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Rcp.h>
#include <src/raze/vx/hw/ppc/arithmetic/Rcp.h>
#include <src/raze/vx/hw/riscv/arithmetic/Rcp.h>
#include <src/raze/vx/hw/wasm/arithmetic/Rcp.h>
#include <src/raze/vx/hw/x86/arithmetic/Rcp.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct rcp_kernel {
    static constexpr vx::vla_fp_val_op vla_op = vx::vla_fp_val_op::rcp;

    template <class Options>
    static constexpr bool vla_raw_v = Options::contains(raw);

    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::rcp_op<Options::contains(raw)>;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr T apply_scalar(T x) noexcept {
        return static_cast<T>(T(1) / x);
    }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::rcp_<ISA, Value, Options::contains(raw)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise reciprocal (`1 / x`) of a floating-point scalar or SIMD vector.
 *
 * By default computes full-precision `1 / x`. Attach `[raze::math::raw]` to use the fast hardware
 * approximation (`rcpps` / `rcp14ps` / `rcp14pd`) on SIMD vectors.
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
constexpr inline auto rcp = options::functor<unary_fp_value_factory<rcp_kernel, raw_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
