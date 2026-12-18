#ifndef RAZE_GUARD_SRC_RAZE_MATH_TRUNC_H_
#define RAZE_GUARD_SRC_RAZE_MATH_TRUNC_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Trunc.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Trunc.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Trunc.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Trunc.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Trunc.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Trunc.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

struct trunc_kernel {
    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::trunc_op;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline T apply_scalar(T x) noexcept {
        return std::trunc(x);
    }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::trunc_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Rounds element-wise toward zero (truncation) for a floating-point scalar or SIMD vector.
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
 * Element-wise `trunc(x)` (nearest integer not greater in magnitude than `x`). Unselected lanes
 * are zero-filled (`[m]`, `[cond]`) or filled from `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Preserves `±0.0`, `±Inf`, and `NaN` per IEEE-754.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-2.75f, -1.25f, 1.25f, 2.75f};
 *     const V alt{0.0f, 0.0f, 99.0f, 99.0f};
 *     const auto m = (x > 0.0f);
 *
 *     const V r1 = raze::math::trunc(x);
 *     const V r2 = raze::math::trunc[m, alt](x);
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::trunc(-1.75f)
 *               << ' ' << raze::math::trunc[false, 42.0f](-1.75f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * -2 -1 1 2 | 0 0 1 2 | -1 42
 * ```
 *
 * ### See also
 * `raze::math::floor`, `raze::math::ceil`, `raze::math::round`, `raze::math::nearest`
*/
constexpr inline auto trunc = options::functor<unary_fp_value_factory<trunc_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
