#ifndef RAZE_GUARD_SRC_RAZE_MATH_NEXTAFTER_H_
#define RAZE_GUARD_SRC_RAZE_MATH_NEXTAFTER_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

struct nextafter_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::nextafter_op;
    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x, T y) noexcept { return std::nextafter(x, y); }
    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::nextafter_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Returns the next representable floating-point value of `x` in the direction of `y`.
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
 * ### Notes
 * Branchless IEEE-754 integer bit-stepping on SIMD backends. Returns `y` if `x == y`,
 * `copysign(denorm_min, y)` if `x == 0`, and propagates `NaN`.
 *
 * ### See also
 * `raze::math::ldexp`, `raze::math::frexp`
*/
constexpr inline auto nextafter = options::functor<binary_fp_value_factory<nextafter_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

