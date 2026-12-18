#ifndef RAZE_GUARD_SRC_RAZE_MATH_RCP_H_
#define RAZE_GUARD_SRC_RAZE_MATH_RCP_H_
#include <src/raze/math/MathDispatch.h>
#include <src/raze/math/Options.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Rcp.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Rcp.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Rcp.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Rcp.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Rcp.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Rcp.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

struct rcp_kernel {
    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::rcp_op<Options::contains(raw)>;

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr T apply_scalar(T x) noexcept {
        return static_cast<T>(T(1) / x);
    }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::rcp_<ISA, Value, Options::contains(raw)>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise reciprocal (`1 / x`) of a floating-point scalar or SIMD vector.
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
 * ### Options
 * - `raze::math::raw` — Uses fast hardware reciprocal approximations
 *   (`rcpps` / `rcp14ps` / `rcp14pd`) on SIMD vectors instead of full-precision `1 / x`.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `1 / x`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * By default computes full-precision `1 / x`. Attaching `[raze::math::raw]` trades full IEEE-754
 * precision for single-instruction hardware throughput on SIMD vectors (~12-bit precision on
 * SSE/AVX, ~14-bit precision on AVX-512); scalar calls still evaluate `1 / x`.
 * Follows IEEE-754 semantics: `rcp(±0.0) == ±Inf`, `rcp(±Inf) == ±0.0`, and `rcp(NaN)` is `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{1.0f, 2.0f, -4.0f, 0.5f};
 *     const V alt{0.0f, 0.0f, -1.0f, 0.0f};
 *     const auto m = (x > 0.0f);
 *
 *     const V r1 = raze::math::rcp(x);
 *     const V r2 = raze::math::rcp[m, alt](x);
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::rcp(4.0f)
 *               << ' ' << raze::math::rcp[false, -1.0f](0.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * 1 0.5 -0.25 2 | 1 0.5 -1 2 | 0.25 -1
 * ```
 *
 * ### See also
 * `raze::math::rsqrt`, `raze::math::sqrt`, `raze::math::raw`
*/
constexpr inline auto rcp = options::functor<unary_fp_value_factory<rcp_kernel, raw_option>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
