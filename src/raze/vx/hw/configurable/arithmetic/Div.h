#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_DIV_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_DIV_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/arithmetic/SaturatedOption.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Div.h>
#    include <src/raze/vx/hw/arm/neon/arithmetic/Saturated.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Div.h>
#    include <src/raze/vx/hw/arm/sve/arithmetic/Saturated.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Div.h>
#  include <src/raze/vx/hw/ppc/arithmetic/Saturated.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Div.h>
#  include <src/raze/vx/hw/riscv/arithmetic/Saturated.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Div.h>
#  include <src/raze/vx/hw/wasm/arithmetic/Saturated.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Div.h>
#  include <src/raze/vx/hw/x86/arithmetic/Saturated.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_div_t : options::conditional_callable<configurable_div_t, Options, saturated_option> {
    using expr_op = std::conditional_t<Options::contains(saturated), ::raze::meta::expr_ops::div_sat_op, ::raze::meta::expr_ops::div_op>;
    template <class A, class B>
        requires (::raze::meta::any_expr_node_v<A, B> &&
                  !::raze::vx::simd_or_mask_type<A> && !::raze::vx::simd_or_mask_type<B> &&
                  !::raze::vx::vla_simd_or_mask_type<A> && !::raze::vx::vla_simd_or_mask_type<B>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x, y);
    }

    template <scalar_arithmetic_type A, scalar_arithmetic_type B>
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
        using T = std::common_type_t<A, B>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
    }

    template <scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            if constexpr (Options::contains(saturated)) return cpu_scalar_ops<T>::div_sat(x, y);
            else return cpu_scalar_ops<T>::div(x, y);
        });
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, vla_value_type_t<V> y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(vla_value_type_t<V> x, const V& y) const noexcept {
        return options::dispatch_call(*this, broadcast_<target_isa(), V>(arch_tag<target_isa()>, x), y);
    }

    template <vla_simd_type V, class Rhs>
    static raze_always_inline V deferred_call(auto opts, const V& x, const Rhs& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        auto call = [&]<class ... Args>(Args&& ... args) raze_always_inline_lambda {
            if constexpr (Options::contains(saturated)) return div_sat_<isa, Elem>(arch_tag<isa>, std::forward<Args>(args)...);
            else return div_<isa, Elem>(arch_tag<isa>, std::forward<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return call(x, y, condition.mask(), vla_cast_alt<V>(condition.alternative()));
            else
                return call(x, y, condition.mask());
        }
        else return call(x, y);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, typename V::value_type y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(typename V::value_type x, const V& y) const noexcept {
        return options::dispatch_call(*this, V(x), y);
    }

    template <simd_type V, arithmetic_type Divisor>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const Divisor& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            if constexpr (Options::contains(saturated)) chunk = div_sat_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), y, ustorage(std::forward<Args>(args))...);
            else chunk = div_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), y, ustorage(std::forward<Args>(args))...);
        };

        V r = x;

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, condition.mask(), condition.alternative());
            else
                meta::for_each(chunk_op, r, condition.mask());
        }
        else {
            meta::for_each(chunk_op, r);
        }

        return r;
    }

    template <simd_type V, simd_type Divisor>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const Divisor& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            if constexpr (Options::contains(saturated)) chunk = div_sat_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(std::forward<Args>(args))...);
            else chunk = div_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(std::forward<Args>(args))...);
        };

        V r = x;

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, y, condition.mask(), condition.alternative());
            else
                meta::for_each(chunk_op, r, y, condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, y);
        }

        return r;
    }
};

/**
 * @ingroup raze_vx_arith
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise quotient of two SIMD vectors or scalars.
 *
 * Returns a vector of type `V` where each lane is the quotient of the corresponding lanes in `x` and `y`.
 * Scalar operands paired with a vector are broadcast or passed directly to the divisor path.
 * Also supports variable-length (VLA) SIMD vectors, pure scalar arithmetic operands (excluding `bool`),
 * and lazy expression nodes.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector-Vector
 * template <simd_type V>
 * V operator()(const V& x, const V& y) const noexcept;
 *
 * // (2) Vector-Scalar
 * template <simd_type V>
 * V operator()(const V& x, typename V::value_type y) const noexcept;
 *
 * // (3) Scalar-Vector
 * template <simd_type V>
 * V operator()(typename V::value_type x, const V& y) const noexcept;
 *
 * // (4) VLA Vector-Vector / Vector-Scalar / Scalar-Vector
 * template <vla_simd_type V>
 * V operator()(const V& x, const V& y) const noexcept;
 * template <vla_simd_type V>
 * V operator()(const V& x, vla_value_type_t<V> y) const noexcept;
 * template <vla_simd_type V>
 * V operator()(vla_value_type_t<V> x, const V& y) const noexcept;
 *
 * // (5) Scalar-Scalar
 * template <scalar_arithmetic_type A, scalar_arithmetic_type B>
 * constexpr std::common_type_t<A, B> operator()(const A& x, const B& y) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD (or VLA SIMD) type. Defines the lane count, element type, and ABI.
 * - `A`, `B` — Scalar arithmetic operand types (excluding `bool`).
 *
 * ### Parameters
 * - `x` — The dividend (vector or scalar).
 * - `y` — The divisor (vector or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors and VLA;
 * `[cond]`, `[cond, alt]` for scalars). Masked-out scalar calls short-circuit before dividing.
 *
 * ### Return value
 * A vector of type `V` (or `std::common_type_t<A, B>` for scalar calls) with `r[i] == x[i] / y[i]`
 * for every selected lane.
 *
 * ### Notes
 * - Masked-out lanes (and masked vector-scalar calls with a `0` divisor on all-false masks) do not trap.
 * - Unmasked integral division by `0` or signed `min() / -1` is domain-restricted on hardware SIMD backends
 *   (the pure scalar/CPU backend returns `0` and `min()` respectively).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{10, 25, 30, 45};
 *     const V vy{2, 5, 6, 9};
 *     const V alt{-1, -2, -3, -4};
 *     const auto mask = vx > 25;
 *
 *     const auto r1 = raze::vx::div(vx, vy);
 *     const auto r2 = raze::vx::div[mask](vx, vy);
 *     const auto r3 = raze::vx::div[mask, alt](vx, vy);
 *
 *     std::cout << "unmasked: " << r1 << '\n';
 *     std::cout << "maskz   : " << r2 << '\n';
 *     std::cout << "merged  : " << r3 << '\n';
 *     std::cout << "scalar  : " << raze::vx::div[true, -1](20, 4)
 *               << ", " << raze::vx::div[false, -1](20, 0) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: [5, 5, 5, 5]
 * maskz   : [0, 0, 5, 5]
 * merged  : [-1, -2, 5, 5]
 * scalar  : 5, -1
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::rem`
 * - `raze::vx::mul`
*/
constexpr inline auto div = options::functor<configurable_div_t>;

__RAZE_VX_NAMESPACE_END
#endif
