#ifndef RAZE_GUARD_SRC_RAZE_MATH_SQRT_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SQRT_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Sqrt.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Sqrt.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Sqrt.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Sqrt.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Sqrt.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Sqrt.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

struct sqrt_kernel {
    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::sqrt_op;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept {
        return std::sqrt(x);
    }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::sqrt_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise square root of a floating-point scalar or SIMD vector.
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
 * ### Parameters
 * - `x` — Floating-point scalar or SIMD vector.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `sqrt(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Follows IEEE-754 semantics: `sqrt(+0.0) == +0.0`, `sqrt(-0.0) == -0.0`, `sqrt(+Inf) == +Inf`,
 * and negative finite operands or `NaN` return `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{1.0f, 4.0f, -9.0f, 16.0f};
 *     const V alt{0.0f, 0.0f, -1.0f, 0.0f};
 *     const auto m = (x > 0.0f);
 *
 *     const V r1 = raze::math::sqrt(raze::math::abs(x));
 *     const V r2 = raze::math::sqrt[m, alt](x);
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::sqrt(9.0f)
 *               << ' ' << raze::math::sqrt[false, -1.0f](-4.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * 1 2 3 4 | 1 2 -1 4 | 3 -1
 * ```
 *
 * ### See also
 * `raze::math::rsqrt`, `raze::math::abs`
*/
constexpr inline auto sqrt = options::functor<unary_fp_value_factory<sqrt_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
