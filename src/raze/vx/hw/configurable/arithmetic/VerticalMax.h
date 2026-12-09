#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_VERTICALMAX_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_VERTICALMAX_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/vla/VlaOps.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/ppc/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/riscv/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/wasm/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/x86/arithmetic/VerticalMax.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_vmax_t: options::conditional_callable<configurable_vmax_t, Options> {
    RAZE_LAZY_BINARY_OP(vmax_op)

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, vla_value_type_t<V> y) const noexcept {
        if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, Options>>)
            return vla_bin_vs<vla_bin_kind::vmax>(x, y);
        else
            return options::dispatch_call(*this, x, vla_broadcast<vla_value_type_t<V>>(y));
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(vla_value_type_t<V> x, const V& y) const noexcept {
        if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, Options>>)
            return vla_bin_sv<vla_bin_kind::vmax>(x, y);
        else
            return options::dispatch_call(*this, vla_broadcast<vla_value_type_t<V>>(x), y);
    }

    template <vla_simd_type V>
    static raze_always_inline V deferred_call(const auto& opts, const V& x, const V& y) noexcept {
        return vla_apply_bin<vla_bin_kind::vmax, Options>(opts, x, y);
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
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise maximum of two SIMD vectors.
 *
 * Returns a vector of type `V` where each lane is the maximum of the corresponding lanes in `x` and `y`.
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
 * A vector of type `V` with `r[i] == max(x[i], y[i])` for every selected lane.
 */
constexpr inline auto vertical_max = options::functor<configurable_vmax_t>;

/**
 * @ingroup raze_vx_arith
 * @memberof raze::vx
 * @hideinitializer
 * @brief Alias for `raze::vx::vertical_max`.
*/
constexpr inline auto vmax = vertical_max;

__RAZE_VX_NAMESPACE_END
#endif
