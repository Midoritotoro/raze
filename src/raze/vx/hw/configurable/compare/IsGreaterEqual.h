#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/utility/UninitializedTag.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Compare.h>
#include <src/raze/vx/hw/arm/neon/compare/GreaterEqual.h>
#include <src/raze/vx/hw/arm/sve/compare/GreaterEqual.h>
#include <src/raze/vx/hw/ppc/compare/GreaterEqual.h>
#include <src/raze/vx/hw/riscv/compare/GreaterEqual.h>
#include <src/raze/vx/hw/wasm/compare/GreaterEqual.h>
#include <src/raze/vx/hw/x86/compare/GreaterEqual.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_is_greater_equal_t: options::conditional_callable<configurable_is_greater_equal_t, Options> {
    RAZE_LAZY_BINARY_OP(ge_op)

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline auto operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline auto operator()(const V& x, vla_value_type_t<V> y) const noexcept {
        if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, Options>>)
            return greater_equal_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x, y);
        else
            return options::dispatch_call(*this, x, broadcast_<target_isa(), V>(arch_tag<target_isa()>, y));
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline auto operator()(vla_value_type_t<V> x, const V& y) const noexcept {
        if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, Options>>)
            return greater_equal_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x, y);
        else
            return options::dispatch_call(*this, broadcast_<target_isa(), V>(arch_tag<target_isa()>, x), y);
    }

    template <vla_simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>)
            return greater_equal_<isa, Elem>(arch_tag<isa>, x, y, opts[options::condition_key].mask());
        else
            return greater_equal_<isa, Elem>(arch_tag<isa>, x, y);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline simd_mask<typename V::value_type, abi_t<V>> 
        operator()(const V& x, const V& y) const noexcept 
    {
        return options::dispatch_call(*this, x, y);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline simd_mask<typename V::value_type, typename V::abi_type> 
        operator()(const V& x, typename V::value_type y) const noexcept
    {
        return options::dispatch_call(*this, x, V(y));
    }
        
    template <simd_type V>
    raze_nodiscard raze_always_inline simd_mask<typename V::value_type, typename V::abi_type>
        operator()(typename V::value_type x, const V& y) const noexcept
    {
        return options::dispatch_call(*this, V(x), y);
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        simd_mask<Value, Abi> r(uninitialized);

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = greater_equal_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            meta::for_each(chunk_op, r, x, y, condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, x, y);
        }

        return r;
    }
};

/**
 * @ingroup raze_vx_compare
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise greater-or-equal comparison of two SIMD vectors.
 *
 * Returns a `simd_mask` where each lane is `true` if the corresponding lanes in `x` are greater than or equal to `y`,
 * and `false` otherwise.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector-Vector
 * template <simd_type V>
 * simd_mask<typename V::value_type, typename V::abi_type> operator()(const V& x, const V& y) const noexcept;
 *
 * // (2) Vector-Scalar
 * template <simd_type V>
 * simd_mask<typename V::value_type, typename V::abi_type> operator()(const V& x, typename V::value_type y) const noexcept;
 *
 * // (3) Scalar-Vector
 * template <simd_type V>
 * simd_mask<typename V::value_type, typename V::abi_type> operator()(typename V::value_type x, const V& y) const noexcept;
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
 * Supports **only** the maskz form (`[m]`). If the mask `m[i]` is `false`, the corresponding lane
 * in the resulting `simd_mask` is `false`.
 *
 * **Merge semantics (`[m, src]`) are not supported** because the result type is a mask, not a vector.
 *
 * ### Return value
 * A `simd_mask` of type `simd_mask<typename V::value_type, typename V::abi_type>` where
 * `r[i] == (x[i] >= y[i])` for every selected lane.
*/
constexpr inline auto is_greater_equal = options::functor<configurable_is_greater_equal_t>;

__RAZE_VX_NAMESPACE_END
#endif
