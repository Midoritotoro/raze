#ifndef RAZE_GUARD_SRC_RAZE_MATH_TANPI_H_
#define RAZE_GUARD_SRC_RAZE_MATH_TANPI_H_
#include <src/raze/math/MathBackendIncludes.h>
#include <src/raze/math/Options.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct tanpi_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::tanpi_op>, ::raze::meta::expr_ops::tanpi_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return vx::cpu_scalar_tanpi(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::tanpi_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise half-turn tangent `tan(π * x)` (C23 `tanpi`).
 *
 * ### Declarations
 * ```cpp
 * template <vx::floating_point_simd V>
 * V operator()(const V& x) const noexcept;
 *
 * template <std::floating_point T>
 * T operator()(const T& x) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — Input in half-revolutions (floating-point scalar or SIMD vector).
 *
 * ### Options
 * - `raze::math::fast` — Skips exact pole, integer-limit, and non-finite checks.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `tan(π * x)`, exact zeros at integers and `±Inf` at half-integer poles.
 *
 * ### See also
 * `raze::math::sinpi`, `raze::math::cospi`, `raze::math::sincospi`, `raze::math::tan`
*/
constexpr inline auto tanpi = options::functor<unary_fp_value_factory<tanpi_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

