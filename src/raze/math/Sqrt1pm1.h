#ifndef RAZE_GUARD_SRC_RAZE_MATH_SQRT1PM1_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SQRT1PM1_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct sqrt1pm1_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::sqrt1pm1_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return vx::cpu_scalar_sqrt1pm1(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::sqrt1pm1_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes `sqrt(1 + x) - 1` accurately near `x = 0` (matching `boost::math::sqrt1pm1`).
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
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Notes
 * Uses `x / (sqrt(1 + x) + 1)` for `|x| < 0.75` to eliminate subtraction cancellation near zero.
 * Preserves `±0.0`, returns `+Inf` for `+Inf`, and `NaN` for `x < -1.0` or `NaN`.
 *
 * ### See also
 * `raze::math::sqrt`, `raze::math::log1pmx`, `raze::math::powm1`
*/
constexpr inline auto sqrt1pm1 = options::functor<unary_fp_value_factory<sqrt1pm1_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

