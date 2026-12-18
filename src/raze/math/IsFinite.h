#ifndef RAZE_GUARD_SRC_RAZE_MATH_ISFINITE_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ISFINITE_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/compare/IsFinite.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/compare/IsFinite.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/compare/IsFinite.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/compare/IsFinite.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/compare/IsFinite.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/compare/IsFinite.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

struct is_finite_kernel {
    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::is_finite_op;

    template <std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr bool apply_scalar(T x) noexcept {
        if constexpr (sizeof(T) == 4 || sizeof(T) == 8) {
            using Bits = fp_bits<T>;
            return Bits::abs_bits(x) < Bits::exp_mask;
        }
        else {
            return std::isfinite(x);
        }
    }

    template <arch::ISA ISA, std::floating_point Value, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::is_finite_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Checks element-wise whether a floating-point scalar or SIMD lane is finite (not Inf or NaN).
 *
 * ### Declarations
 * ```cpp
 * template <vx::floating_point_simd V>
 * vx::simd_mask<typename V::value_type, vx::abi_t<V>> operator()(const V& x) const noexcept;
 *
 * template <std::floating_point T>
 * constexpr bool operator()(const T& x) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — Floating-point scalar or SIMD vector.
 *
 * ### Mask semantics
 * Supports **only** zero-masking forms (`[m]` for vectors, `[cond]` for scalars). Unselected
 * vector lanes become `false`; when `cond == false`, scalar calls return `false`. Merge/alternative
 * forms (`[m, src]`, `[cond, fallback]`) are **not** supported. See @ref mask_semantics.
 *
 * ### Return value
 * A `vx::simd_mask<typename V::value_type, vx::abi_t<V>>` (or `bool` for scalars) whose active
 * lanes are `true` for zero, subnormal, and normal values, and `false` for `±Inf` and `NaN`.
 *
 * ### Notes
 * Equivalent to `!is_not_finite(x)` on active lanes.
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <iostream>
 * #include <limits>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const float inf = std::numeric_limits<float>::infinity();
 *     const float qnan = std::numeric_limits<float>::quiet_NaN();
 *     const V x{1.0f, inf, -0.0f, qnan};
 *     const std::array<bool, 4> mask_arr{true, true, false, true};
 *     const typename V::mask_type m(mask_arr.data());
 *
 *     const auto r1 = raze::math::is_finite(x);
 *     const auto r2 = raze::math::is_finite[m](x);
 *     std::cout << std::boolalpha;
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::is_finite(1.0f)
 *               << ' ' << raze::math::is_finite[false](1.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * true false true false | true false false false | true false
 * ```
 *
 * ### See also
 * `raze::math::is_not_finite`, `raze::math::is_inf`, `raze::math::is_nan`, `raze::math::is_normal`
*/
constexpr inline auto is_finite = options::functor<unary_fp_predicate_factory<is_finite_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
