#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_VERTICALMAX_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_VERTICALMAX_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/VerticalMax.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/VerticalMax.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/VerticalMax.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/VerticalMax.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/VerticalMax.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/VerticalMax.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_vmax_t: options::conditional_callable<configurable_vmax_t, Options> {
    RAZE_LAZY_BINARY_OP(vmax_op)

    template <scalar_arithmetic_type A, scalar_arithmetic_type B>
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
        using T = std::common_type_t<A, B>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
    }

    template <scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(const auto& opts, const T& x, const T& y) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return cpu_scalar_ops<T>::vmax(x, y);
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
        return options::dispatch_call(*this, x, y);
    }

    template <class A, class B>
        requires (vla_simd_type<A> || vla_simd_type<B>)
    static raze_always_inline auto deferred_call(const auto& opts, const A& x, const B& y) noexcept {
        using V = std::conditional_t<vla_simd_type<A>, A, B>;
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vertical_max_<isa, Elem>(arch_tag<isa>, x, y, condition.mask(), vla_cast_alt<V>(condition.alternative()));
            else
                return vertical_max_<isa, Elem>(arch_tag<isa>, x, y, condition.mask());
        }
        else {
            return vertical_max_<isa, Elem>(arch_tag<isa>, x, y);
        }
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, typename V::value_type y) const noexcept {
        return options::dispatch_call(*this, x, V(y));
    }
        
    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(typename V::value_type x, const V& y) const noexcept {
        return options::dispatch_call(*this, V(x), y);
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(const auto& opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vertical_max_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];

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
 * @brief Computes the element-wise maximum of two SIMD vectors or scalars.
 *
 * Returns a vector of type `V` where each lane is the maximum of the corresponding lanes in `x` and `y`.
 * Scalar operands paired with a vector are automatically broadcast to the vector type.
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
 * - `x` — The left operand (vector or scalar).
 * - `y` — The right operand (vector or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors and VLA;
 * `[cond]`, `[cond, alt]` for scalars).
 *
 * ### Return value
 * A vector of type `V` (or `std::common_type_t<A, B>` for scalar calls) with `r[i] == max(x[i], y[i])`
 * for every selected lane.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{10, 50, 20, 40};
 *     const V vy{30, 20, 25, 10};
 *     const V alt{-1, -2, -3, -4};
 *     const auto mask = vx > 25;
 *
 *     const auto r1 = raze::vx::vertical_max(vx, vy);
 *     const auto r2 = raze::vx::vertical_max[mask](vx, vy);
 *     const auto r3 = raze::vx::vertical_max[mask, alt](vx, vy);
 *
 *     std::cout << "unmasked: ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r1[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "maskz   : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r2[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "merged  : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r3[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "scalar  : " << raze::vx::vertical_max[true, -1](12, 19)
 *               << ", " << raze::vx::vertical_max[false, -1](12, 19) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: 30 50 25 40
 * maskz   : 0 50 0 40
 * merged  : -1 50 -3 40
 * scalar  : 19, -1
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::vertical_min`
 * - `raze::vx::vmax`
 */
constexpr inline auto vertical_max = options::functor<configurable_vmax_t>;

/**
 * @ingroup raze_vx_arith
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Alias for `raze::vx::vertical_max`.
*/
constexpr inline auto vmax = vertical_max;

__RAZE_VX_NAMESPACE_END
#endif
