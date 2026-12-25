#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_NEGATE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_NEGATE_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/arithmetic/SaturatedOption.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Negate.h>
#    include <src/raze/vx/hw/arm/neon/arithmetic/Saturated.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Negate.h>
#    include <src/raze/vx/hw/arm/sve/arithmetic/Saturated.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Negate.h>
#  include <src/raze/vx/hw/ppc/arithmetic/Saturated.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Negate.h>
#  include <src/raze/vx/hw/riscv/arithmetic/Saturated.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Negate.h>
#  include <src/raze/vx/hw/wasm/arithmetic/Saturated.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Negate.h>
#  include <src/raze/vx/hw/x86/arithmetic/Saturated.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_neg_t: options::conditional_callable<configurable_neg_t, Options, saturated_option> {
    using expr_op = std::conditional_t<Options::contains(saturated), ::raze::meta::expr_ops::neg_sat_op, ::raze::meta::expr_ops::neg_op>;
    template <::raze::meta::expr_node E>
    raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x);
    }

    template <scalar_arithmetic_type T>
    raze_nodiscard raze_always_inline constexpr T operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            if constexpr (Options::contains(saturated)) return cpu_scalar_ops<T>::neg_sat(x);
            else return cpu_scalar_ops<T>::neg(x);
        });
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vla_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        auto call = [&]<class ... Args>(Args&& ... args) raze_always_inline_lambda {
            if constexpr (Options::contains(saturated)) return negate_sat_<isa, Elem>(arch_tag<isa>, std::forward<Args>(args)...);
            else return negate_<isa, Elem>(arch_tag<isa>, std::forward<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return call(x, condition.mask(), vla_cast_alt<V>(condition.alternative()));
            else
                return call(x, condition.mask());
        }
        else return call(x);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            if constexpr (Options::contains(saturated)) chunk = negate_sat_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
            else chunk = negate_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
        };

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
};

/**
 * @ingroup raze_vx_arith
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise arithmetic negation of a SIMD vector or scalar.
 *
 * Returns a vector of type `V` where each lane is the arithmetic negation of the corresponding lane in `x`.
 * Also supports variable-length (VLA) SIMD vectors, scalar arithmetic operands (excluding `bool`,
 * using two's-complement unsigned negation for integral types), and lazy expression nodes.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector
 * template <simd_type V>
 * V operator()(const V& x) const noexcept;
 *
 * // (2) VLA Vector
 * template <vla_simd_type V>
 * V operator()(const V& x) const noexcept;
 *
 * // (3) Scalar
 * template <scalar_arithmetic_type T>
 * constexpr T operator()(const T& x) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD (or VLA SIMD) type. Defines the lane count, element type, and ABI.
 * - `T` — Scalar arithmetic operand type (excluding `bool`).
 *
 * ### Parameters
 * - `x` — The input vector or scalar.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors and VLA;
 * `[cond]`, `[cond, alt]` for scalars).
 *
 * ### Return value
 * A vector of type `V` (or `T` for scalar calls) with `r[i] == -x[i]` for every selected lane.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{10, -20, 30, -40};
 *     const V alt{99, 98, 97, 96};
 *     const auto mask = vx > 0;
 *
 *     const auto r1 = raze::vx::neg(vx);
 *     const auto r2 = raze::vx::neg[mask](vx);
 *     const auto r3 = raze::vx::neg[mask, alt](vx);
 *
 *     std::cout << "unmasked: " << r1 << '\n';
 *     std::cout << "maskz   : " << r2 << '\n';
 *     std::cout << "merged  : " << r3 << '\n';
 *     std::cout << "scalar  : " << raze::vx::neg[true, 99](7)
 *               << ", " << raze::vx::neg[false, 99](7) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: [-10, 20, -30, 40]
 * maskz   : [-10, 0, -30, 0]
 * merged  : [-10, 98, -30, 96]
 * scalar  : -7, 99
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::sub`
 * - `raze::vx::add`
*/
constexpr inline auto neg = options::functor<configurable_neg_t>;

__RAZE_VX_NAMESPACE_END
#endif
