#ifndef RAZE_GUARD_SRC_RAZE_MATH_ROUND_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ROUND_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Round.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Round.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Round.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Round.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Round.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Round.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

struct round_kernel {
    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::round_op;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept {
        return std::round(x);
    }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::round_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Rounds element-wise to the nearest integer with halfway cases rounded away from zero.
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
 * Element-wise `round(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Halfway cases (`±0.5`, `±1.5`, `±2.5`, ...) round away from zero (matching `std::round`).
 * Preserves `±0.0`, `±Inf`, and `NaN` per IEEE-754. For round-to-nearest-even, use `raze::math::nearest`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-2.5f, -1.25f, 1.5f, 2.5f};
 *     const V alt{0.0f, 0.0f, 99.0f, 99.0f};
 *     const auto m = (x > 0.0f);
 *
 *     const V r1 = raze::math::round(x);
 *     const V r2 = raze::math::round[m, alt](x);
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::round(2.5f)
 *               << ' ' << raze::math::round[false, 42.0f](2.5f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * -3 -1 2 3 | 0 0 2 3 | 3 42
 * ```
 *
 * ### See also
 * `raze::math::nearest`, `raze::math::floor`, `raze::math::ceil`, `raze::math::trunc`
*/
constexpr inline auto round = options::functor<unary_fp_value_factory<round_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
