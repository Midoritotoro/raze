#ifndef RAZE_GUARD_SRC_RAZE_MATH_DEG2RAD_H_
#define RAZE_GUARD_SRC_RAZE_MATH_DEG2RAD_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct deg2rad_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::deg2rad_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr T apply_scalar(T x) noexcept { return vx::cpu_scalar_deg2rad(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::deg2rad_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Converts angles from degrees to radians (`x * π / 180`).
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
 * See @ref mask_semantics.
 *
 * ### See also
 * `raze::math::rad2deg`, `raze::math::pi`
*/
constexpr inline auto deg2rad = options::functor<unary_fp_value_factory<deg2rad_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

