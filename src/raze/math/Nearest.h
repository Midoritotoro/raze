#ifndef RAZE_GUARD_SRC_RAZE_MATH_NEAREST_H_
#define RAZE_GUARD_SRC_RAZE_MATH_NEAREST_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Nearest.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Nearest.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Nearest.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Nearest.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Nearest.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Nearest.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

struct nearest_kernel {
    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::nearest_op;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept {
        return std::nearbyint(x);
    }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::nearest_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Rounds element-wise to the nearest integer using round-to-nearest-even (IEEE-754 default).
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
 * Element-wise nearest integral floating-point value (ties rounded to even in the default
 * IEEE-754 rounding mode). Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Evaluates `std::nearbyint` for scalar inputs without raising `FE_INEXACT`. Preserves `±0.0`,
 * `±Inf`, and `NaN` per IEEE-754. For round-half-away-from-zero, use `raze::math::round`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-2.5f, 1.5f, 2.5f, 3.5f};
 *     const V alt{0.0f, 0.0f, 99.0f, 99.0f};
 *     const auto m = (x > 2.0f);
 *
 *     const V r1 = raze::math::nearest(x);
 *     const V r2 = raze::math::nearest[m, alt](x);
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::nearest(2.5f)
 *               << ' ' << raze::math::nearest[false, 42.0f](2.5f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * -2 2 2 4 | 0 0 2 4 | 2 42
 * ```
 *
 * ### See also
 * `raze::math::round`, `raze::math::floor`, `raze::math::ceil`, `raze::math::trunc`
*/
constexpr inline auto nearest = options::functor<unary_fp_value_factory<nearest_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
