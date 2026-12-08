#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_DIV_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_DIV_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/vla/VlaOps.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Div.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Div.h>
#include <src/raze/vx/hw/ppc/arithmetic/Div.h>
#include <src/raze/vx/hw/riscv/arithmetic/Div.h>
#include <src/raze/vx/hw/wasm/arithmetic/Div.h>
#include <src/raze/vx/hw/x86/arithmetic/Div.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_div_t : options::conditional_callable<configurable_div_t, Options> {
    RAZE_LAZY_BINARY_OP(div_op)

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, vla_value_type_t<V> y) const noexcept {
        return options::dispatch_call(*this, x, vla_broadcast<vla_value_type_t<V>>(y));
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(vla_value_type_t<V> x, const V& y) const noexcept {
        return options::dispatch_call(*this, vla_broadcast<vla_value_type_t<V>>(x), y);
    }

    template <vla_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x, const V& y) noexcept {
        return vla_apply_bin<vla_bin_kind::div, Options>(opts, x, y);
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
            chunk = div_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), y, ustorage(std::forward<Args>(args))...);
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
            chunk = div_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(std::forward<Args>(args))...);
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
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise quotient of two SIMD vectors.
 *
 * Returns a vector of type `V` where each lane is the quotient of the corresponding lanes in `x` and `y`.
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
 * - `x` — The dividend (vector or scalar).
 * - `y` — The divisor (vector or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
 *
 * ### Return value
 * A vector of type `V` with `r[i] == x[i] / y[i]` for every selected lane.
*/
constexpr inline auto div = options::functor<configurable_div_t>;

__RAZE_VX_NAMESPACE_END
#endif
