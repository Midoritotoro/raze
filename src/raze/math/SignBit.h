#ifndef RAZE_GUARD_SRC_RAZE_MATH_SIGNBIT_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SIGNBIT_H_
#include <src/raze/math/MathDispatch.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/compare/SignBit.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/compare/SignBit.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/compare/SignBit.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/compare/SignBit.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/compare/SignBit.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/compare/SignBit.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

struct signbit_kernel {
    template <class Options>
    using expr_op_t = ::raze::meta::expr_ops::signbit_op;

    template <std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr bool apply_scalar(T x) noexcept {
        if constexpr (sizeof(T) == 4 || sizeof(T) == 8) {
            using Bits = fp_bits<T>;
            return (Bits::to_bits(x) >> Bits::sign_shift) != 0;
        }
        else {
            return std::signbit(x);
        }
    }

    template <arch::ISA ISA, std::floating_point Value, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        return vx::signbit_<ISA, Value>(vx::arch_tag<ISA>, std::forward<Args>(args)...);
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Checks element-wise whether the IEEE-754 sign bit of a floating-point scalar or SIMD lane is set.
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
 * lanes are `true` when the sign bit of `x` is `1`, and `false` otherwise.
 *
 * ### Notes
 * Inspects the raw IEEE-754 sign bit, so `-0.0`, negative subnormals/normals, `-Inf`, and
 * negative-sign `NaN` all produce `true`.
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
 *     const V x{0.0f, -0.0f, 1.5f, -inf};
 *     const std::array<bool, 4> mask_arr{true, true, true, false};
 *     const typename V::mask_type m(mask_arr.data());
 *
 *     const auto r1 = raze::math::signbit(x);
 *     const auto r2 = raze::math::signbit[m](x);
 *     std::cout << std::boolalpha;
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::signbit(-0.0f)
 *               << ' ' << raze::math::signbit[false](-0.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * false true false true | false true false false | true false
 * ```
 *
 * ### See also
 * `raze::math::copysign`, `raze::math::abs`, `raze::math::is_zero`
*/
constexpr inline auto signbit = options::functor<unary_fp_predicate_factory<signbit_kernel>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif
