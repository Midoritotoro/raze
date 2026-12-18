#ifndef RAZE_GUARD_SRC_RAZE_MATH_ISNORMAL_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ISNORMAL_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/compare/IsNormal.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/compare/IsNormal.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/compare/IsNormal.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/compare/IsNormal.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/compare/IsNormal.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/compare/IsNormal.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

struct is_normal_kernel {
    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::is_normal_op;

    template <std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr bool apply_scalar(T x) noexcept {
        if constexpr (sizeof(T) == 4 || sizeof(T) == 8) {
            using Bits = fp_bits<T>;
            const auto exp = Bits::abs_bits(x) & Bits::exp_mask;
            return exp != 0 && exp != Bits::exp_mask;
        }
        else {
            return std::isnormal(x);
        }
    }

    template <arch::ISA ISA, std::floating_point Value, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::is_normal_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Checks element-wise whether a floating-point scalar or SIMD lane is normal (neither zero, subnormal, Inf, nor NaN).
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
 * lanes are `true` when `x` is a normal IEEE-754 floating-point number, and `false` otherwise.
 *
 * ### Notes
 * Returns `false` for `±0.0`, subnormal values, `±Inf`, and `NaN`.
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
 *     const V x{1.0f, -2.5f, sub, 0.0f};
 *     const std::array<bool, 4> mask_arr{true, false, true, true};
 *     const typename V::mask_type m(mask_arr.data());
 *
 *     const auto r1 = raze::math::is_normal(x);
 *     const auto r2 = raze::math::is_normal[m](x);
 *     std::cout << std::boolalpha;
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::is_normal(1.0f)
 *               << ' ' << raze::math::is_normal[false](1.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * true true false false | true false false false | true false
 * ```
 *
 * ### See also
 * `raze::math::is_subnormal`, `raze::math::is_finite`, `raze::math::is_zero`
*/
constexpr inline auto is_normal = options::functor<unary_fp_predicate_factory<is_normal_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
