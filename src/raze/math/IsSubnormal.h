#ifndef RAZE_GUARD_SRC_RAZE_MATH_ISSUBNORMAL_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ISSUBNORMAL_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/compare/IsSubnormal.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/compare/IsSubnormal.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/compare/IsSubnormal.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/compare/IsSubnormal.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/compare/IsSubnormal.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/compare/IsSubnormal.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

struct is_subnormal_kernel {
    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::is_subnormal_op;

    template <std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr bool apply_scalar(T x) noexcept {
        if constexpr (sizeof(T) == 4 || sizeof(T) == 8) {
            using Bits = fp_bits<T>;
            const auto abs = Bits::abs_bits(x);
            return abs != 0 && (abs & Bits::exp_mask) == 0;
        }
        else {
            return std::fpclassify(x) == FP_SUBNORMAL;
        }
    }

    template <arch::ISA ISA, std::floating_point Value, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::is_subnormal_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Checks element-wise whether a floating-point scalar or SIMD lane is subnormal (denormalized).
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
 * lanes are `true` for non-zero numbers with a zero biased exponent, and `false` otherwise.
 *
 * ### Notes
 * Returns `false` for `±0.0`, normal numbers, `±Inf`, and `NaN`.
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
 *     const float sub = std::numeric_limits<float>::denorm_min();
 *     const V x{0.0f, sub, 1.0f, -sub};
 *     const std::array<bool, 4> mask_arr{true, true, true, false};
 *     const typename V::mask_type m(mask_arr.data());
 *
 *     const auto r1 = raze::math::is_subnormal(x);
 *     const auto r2 = raze::math::is_subnormal[m](x);
 *     std::cout << std::boolalpha;
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::is_subnormal(sub)
 *               << ' ' << raze::math::is_subnormal[false](sub) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * false true false true | false true false false | true false
 * ```
 *
 * ### See also
 * `raze::math::is_normal`, `raze::math::is_zero`, `raze::math::is_finite`
*/
constexpr inline auto is_subnormal = options::functor<unary_fp_predicate_factory<is_subnormal_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
