#ifndef RAZE_GUARD_SRC_RAZE_MATH_LOGB_H_
#define RAZE_GUARD_SRC_RAZE_MATH_LOGB_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct logb_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::logb_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept { return std::logb(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::logb_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Extracts the unbiased base-2 exponent of each floating-point element as a floating-point value.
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
 * Uses single-instruction `vgetexpps`/`vgetexppd` on AVX-512F/VL and handles subnormals on all ISAs.
 * Returns `-Inf` for `±0.0`, `+Inf` for `±Inf`, and propagates `NaN`.
 *
 * ### See also
 * `raze::math::ilogb`, `raze::math::frexp`, `raze::math::ldexp`
*/
constexpr inline auto logb = options::functor<unary_fp_value_factory<logb_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

