#ifndef RAZE_GUARD_SRC_RAZE_MATH_POWM1_H_
#define RAZE_GUARD_SRC_RAZE_MATH_POWM1_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct powm1_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::powm1_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x, T y) noexcept { return vx::cpu_scalar_powm1(x, y); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::powm1_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes `x^y - 1` accurately even when `x` is close to `1` or `y` is close to `0` (matching `boost::math::powm1`).
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B>
 *     requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
 * auto operator()(const A& x, const B& y) const noexcept;
 *
 * template <std::floating_point T1, std::floating_point T2>
 * std::common_type_t<T1, T2> operator()(const T1& x, const T2& y) const noexcept;
 * ```
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### See also
 * `raze::math::pow`, `raze::math::expm1`, `raze::math::log1p`
*/
constexpr inline auto powm1 = options::functor<binary_fp_value_factory<powm1_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

