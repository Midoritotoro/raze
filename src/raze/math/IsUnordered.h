#ifndef RAZE_GUARD_SRC_RAZE_MATH_ISUNORDERED_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ISUNORDERED_H_
#include <src/raze/math/IsNan.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/compare/IsUnordered.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/compare/IsUnordered.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/compare/IsUnordered.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/compare/IsUnordered.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/compare/IsUnordered.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/compare/IsUnordered.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_is_unordered_t : options::conditional_callable<configurable_is_unordered_t, Options> {
    RAZE_LAZY_BINARY_OP(is_unordered_op)

    template <class A, class B>
        requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y) const noexcept {
        using V = vx::__first_vector_t<false, A, B>;
        return options::dispatch_call(*this, vx::__normalize_arg<V>(x), vx::__normalize_arg<V>(y));
    }

    template <std::floating_point T1, std::floating_point T2>
    raze_nodiscard raze_always_inline constexpr bool operator()(const T1& x, const T2& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <std::floating_point T1, std::floating_point T2>
        requires (__no_mask_alternative<Options>)
    static raze_always_inline constexpr bool deferred_call(auto opts, const T1& x, const T2& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        const bool unordered = is_nan_kernel::apply_scalar(x) || is_nan_kernel::apply_scalar(y);

        if constexpr (options::complete_mask<Mask>)
            return opts[options::condition_key].mask() && unordered;
        else
            return unordered;
    }

    template <vx::vla_fp_simd_type V>
        requires (__no_mask_alternative<Options>)
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>)
            return vx::is_unordered_<isa, Elem>(vx::arch_tag<isa>, x, y, opts[options::condition_key].mask());
        else
            return vx::is_unordered_<isa, Elem>(vx::arch_tag<isa>, x, y);
    }

    template <vx::floating_point_simd V>
        requires (__no_mask_alternative<Options>)
    static raze_always_inline vx::simd_mask<typename V::value_type, vx::abi_t<V>>
        deferred_call(auto opts, const V& x, const V& y) noexcept
    {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        vx::simd_mask<Value, Abi> r(uninitialized);

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::is_unordered_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>)
            meta::for_each(chunk_op, r, x, y, opts[options::condition_key].mask());
        else
            meta::for_each(chunk_op, r, x, y);

        return r;
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Checks element-wise whether two floating-point operands are unordered (at least one is NaN).
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B>
 *     requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
 * auto operator()(const A& x, const B& y) const noexcept;
 *
 * template <std::floating_point T1, std::floating_point T2>
 * constexpr bool operator()(const T1& x, const T2& y) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — Left floating-point operand (SIMD vector or scalar).
 * - `y` — Right floating-point operand (SIMD vector or scalar; broadcast when paired with a vector).
 *
 * ### Mask semantics
 * Supports **only** zero-masking forms (`[m]` for vectors, `[cond]` for scalars). Unselected
 * vector lanes become `false`; when `cond == false`, scalar calls return `false`. Merge/alternative
 * forms (`[m, src]`, `[cond, fallback]`) are **not** supported. See @ref mask_semantics.
 *
 * ### Return value
 * A `vx::simd_mask` (or `bool` for scalars) whose active lanes are `true` iff `is_nan(x) || is_nan(y)`.
 *
 * ### Notes
 * In IEEE-754, two floating-point values are unordered precisely when either operand is `NaN`
 * (including comparing `NaN` with `±Inf` or another `NaN`).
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
 *     const float qnan = std::numeric_limits<float>::quiet_NaN();
 *     const V a{1.0f, qnan, 2.0f, qnan};
 *     const V b{3.0f, 4.0f, qnan, qnan};
 *     const std::array<bool, 4> mask_arr{true, true, false, true};
 *     const typename V::mask_type m(mask_arr.data());
 *
 *     const auto r1 = raze::math::is_unordered(a, b);
 *     const auto r2 = raze::math::is_unordered[m](a, b);
 *     std::cout << std::boolalpha;
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::is_unordered(qnan, 1.0f)
 *               << ' ' << raze::math::is_unordered[false](qnan, 1.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * false true true true | false true false true | true false
 * ```
 *
 * ### See also
 * `raze::math::is_nan`, `raze::math::is_finite`
*/
constexpr inline auto is_unordered = options::functor<configurable_is_unordered_t>;

__RAZE_MATH_NAMESPACE_END
#endif
