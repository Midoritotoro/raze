#ifndef RAZE_GUARD_SRC_RAZE_MATH_FRACT_H_
#define RAZE_GUARD_SRC_RAZE_MATH_FRACT_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct fract_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::fract_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return vx::cpu_scalar_fract(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::fract_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise fractional part `x - floor(x)` in `[0, 1)`.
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
 * Returns `+0.0` for `±0.0` and exact integers, and `NaN` for `±Inf` and `NaN`.
 *
 * ### See also
 * `raze::math::modf`, `raze::math::floor`, `raze::math::trunc`
*/
constexpr inline auto fract = options::functor<unary_fp_value_factory<fract_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

