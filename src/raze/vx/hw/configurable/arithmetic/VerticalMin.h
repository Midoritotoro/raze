#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_VERTICALMIN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_VERTICALMIN_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/ppc/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/riscv/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/wasm/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/x86/arithmetic/VerticalMin.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_vmin_t: options::conditional_callable<configurable_vmin_t, Options> {
    RAZE_LAZY_BINARY_OP(vmin_op)

    template <scalar_arithmetic_type A, scalar_arithmetic_type B>
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
        using T = std::common_type_t<A, B>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
    }

    template <scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(const auto& opts, const T& x, const T& y) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return cpu_scalar_ops<T>::vmin(x, y);
        });
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, vla_value_type_t<V> y) const noexcept {
        if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, Options>>)
            return vertical_min_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x, y);
        else
            return options::dispatch_call(*this, x, broadcast_<target_isa(), V>(arch_tag<target_isa()>, y));
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(vla_value_type_t<V> x, const V& y) const noexcept {
        if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, Options>>)
            return vertical_min_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x, y);
        else
            return options::dispatch_call(*this, broadcast_<target_isa(), V>(arch_tag<target_isa()>, x), y);
    }

    template <vla_simd_type V>
    static raze_always_inline V deferred_call(const auto& opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vertical_min_<isa, Elem>(arch_tag<isa>, x, y, condition.mask(), vla_cast_alt<V>(condition.alternative()));
            else
                return vertical_min_<isa, Elem>(arch_tag<isa>, x, y, condition.mask());
        }
        else {
            return vertical_min_<isa, Elem>(arch_tag<isa>, x, y);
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
            chunk = vertical_min_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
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
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise minimum of two SIMD vectors.
 *
 * Returns a vector of type `V` where each lane is the minimum of the corresponding lanes in `x` and `y`.
 * Scalar operands are automatically broadcast to the vector type `V`.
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
 * ```
 *
 * ### Template Parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The left operand (vector or scalar).
 * - `y` — The right operand (vector or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
 *
 * ### Return value
 * A vector of type `V` with `r[i] == min(x[i], y[i])` for every selected lane.
*/
constexpr inline auto vertical_min = options::functor<configurable_vmin_t>;


/**
 * @ingroup raze_vx_arith
 * @memberof raze::vx
 * @hideinitializer
 * @brief Alias for `raze::vx::vertical_min`.
*/
constexpr inline auto vmin = vertical_min;

__RAZE_VX_NAMESPACE_END
#endif
