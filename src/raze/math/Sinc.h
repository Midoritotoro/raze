#ifndef RAZE_GUARD_SRC_RAZE_MATH_SINC_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SINC_H_
#include <src/raze/math/MathBackendIncludes.h>
#include <src/raze/math/Options.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct sinc_kernel {
    template <class Options> using expr_op_t = std::conditional_t<Options::contains(fast), ::raze::meta::expr_ops::fast_math_op<::raze::meta::expr_ops::sinc_op>, ::raze::meta::expr_ops::sinc_op>;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return vx::cpu_scalar_sinc(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::sinc_<ISA, Value, Options::contains(fast)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise normalized cardinal sine `sinc(x) = sin(π * x) / (π * x)`.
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
 * ### Options
 * - `raze::math::fast` — Uses `sinpi[fast]` and skips `Inf`/`NaN` checks.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `sin(π * x) / (π * x)`, returning `1.0` at `x == ±0.0`, exact `0.0` at non-zero
 * integers, `0.0` at `±Inf`, and propagating `NaN`.
 *
 * ### See also
 * `raze::math::sinc_pi`, `raze::math::sinpi`
*/
constexpr inline auto sinc = options::functor<unary_fp_value_factory<sinc_kernel, fast_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

