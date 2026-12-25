#ifndef RAZE_GUARD_SRC_RAZE_MATH_RAD2DEG_H_
#define RAZE_GUARD_SRC_RAZE_MATH_RAD2DEG_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct rad2deg_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::rad2deg_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr T apply_scalar(T x) noexcept { return vx::cpu_scalar_rad2deg(x); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::rad2deg_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Converts angles from radians to degrees (`x * 180 / π`).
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
 * `raze::math::deg2rad`, `raze::math::pi`
*/
constexpr inline auto rad2deg = options::functor<unary_fp_value_factory<rad2deg_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

