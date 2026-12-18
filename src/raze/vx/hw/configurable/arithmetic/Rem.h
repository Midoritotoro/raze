#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_REM_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_REM_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Rem.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Rem.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Rem.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Rem.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Rem.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Rem.h>
#endif

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_rem_t : options::conditional_callable<configurable_rem_t, Options> {
    RAZE_LAZY_BINARY_OP(rem_op)

    template <scalar_integral_type A, scalar_integral_type B>
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
        using T = std::common_type_t<A, B>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
    }

    template <scalar_integral_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return cpu_scalar_ops<T>::rem(x, y);
        });
    }

    template <vla_integral_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_integral_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, vla_value_type_t<V> y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_integral_simd_type V>
    raze_nodiscard raze_always_inline V operator()(vla_value_type_t<V> x, const V& y) const noexcept {
        return options::dispatch_call(*this, broadcast_<target_isa(), V>(arch_tag<target_isa()>, x), y);
    }

    template <vla_integral_simd_type V, class Rhs>
    static raze_always_inline V deferred_call(auto opts, const V& x, const Rhs& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return rem_<isa, Elem>(arch_tag<isa>, x, y, condition.mask(), vla_cast_alt<V>(condition.alternative()));
            else
                return rem_<isa, Elem>(arch_tag<isa>, x, y, condition.mask());
        }
        else {
            return rem_<isa, Elem>(arch_tag<isa>, x, y);
        }
    }

    template <integral_simd V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <integral_simd V>
    raze_nodiscard raze_always_inline V operator()(const V& x, typename V::value_type y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <integral_simd V>
    raze_nodiscard raze_always_inline V operator()(typename V::value_type x, const V& y) const noexcept {
        return options::dispatch_call(*this, V(x), y);
    }

    template <integral_simd V, std::integral Divisor>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const Divisor& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        const auto divisor = static_cast<Value>(y);

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = rem_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), divisor, ustorage(std::forward<Args>(args))...);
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

    template <integral_simd V, integral_simd Divisor>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const Divisor& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = rem_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(std::forward<Args>(args))...);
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
 * @brief Computes the element-wise remainder of integer division of two SIMD vectors or scalars.
 *
 * Returns a vector of type `V` where each lane is the remainder `x[i] % y[i]` of the corresponding lanes.
 * Restricted to integral element types (`integral_simd`, `vla_integral_simd_type`, and `scalar_integral_type`,
 * excluding `bool`). Also supports lazy expression nodes.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector-Vector
 * template <integral_simd V>
 * V operator()(const V& x, const V& y) const noexcept;
 *
 * // (2) Vector-Scalar
 * template <integral_simd V>
 * V operator()(const V& x, typename V::value_type y) const noexcept;
 *
 * // (3) Scalar-Vector
 * template <integral_simd V>
 * V operator()(typename V::value_type x, const V& y) const noexcept;
 *
 * // (4) VLA Vector-Vector / Vector-Scalar / Scalar-Vector
 * template <vla_integral_simd_type V>
 * V operator()(const V& x, const V& y) const noexcept;
 * template <vla_integral_simd_type V>
 * V operator()(const V& x, vla_value_type_t<V> y) const noexcept;
 * template <vla_integral_simd_type V>
 * V operator()(vla_value_type_t<V> x, const V& y) const noexcept;
 *
 * // (5) Scalar-Scalar
 * template <scalar_integral_type A, scalar_integral_type B>
 * constexpr std::common_type_t<A, B> operator()(const A& x, const B& y) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target integral SIMD (or VLA integral SIMD) type. Defines the lane count, element type, and ABI.
 * - `A`, `B` — Scalar integral operand types (excluding `bool`).
 *
 * ### Parameters
 * - `x` — The dividend (vector or scalar).
 * - `y` — The divisor (vector or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors and VLA;
 * `[cond]`, `[cond, alt]` for scalars). Masked-out scalar calls short-circuit before computing the remainder.
 *
 * ### Return value
 * A vector of type `V` (or `std::common_type_t<A, B>` for scalar calls) with `r[i] == x[i] % y[i]`
 * for every selected lane.
 *
 * ### Notes
 * - Division by `0` and signed `min() % -1` evaluate to `0`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{10, 23, 35, 42};
 *     const V vy{3, 5, 6, 8};
 *     const V alt{-1, -2, -3, -4};
 *     const auto mask = vx > 25;
 *
 *     const auto r1 = raze::vx::rem(vx, vy);
 *     const auto r2 = raze::vx::rem[mask](vx, vy);
 *     const auto r3 = raze::vx::rem[mask, alt](vx, vy);
 *
 *     std::cout << "unmasked: ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r1[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "maskz   : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r2[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "merged  : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r3[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "scalar  : " << raze::vx::rem[true, -1](17, 5)
 *               << ", " << raze::vx::rem[false, -1](17, 0) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: 1 3 5 2
 * maskz   : 0 0 5 2
 * merged  : -1 -2 5 2
 * scalar  : 2, -1
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::div`
*/
constexpr inline auto rem = options::functor<configurable_rem_t>;

__RAZE_VX_NAMESPACE_END
#endif
