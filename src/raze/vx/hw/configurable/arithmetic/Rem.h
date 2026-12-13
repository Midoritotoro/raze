#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_REM_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_REM_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Rem.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Rem.h>
#include <src/raze/vx/hw/ppc/arithmetic/Rem.h>
#include <src/raze/vx/hw/riscv/arithmetic/Rem.h>
#include <src/raze/vx/hw/wasm/arithmetic/Rem.h>
#include <src/raze/vx/hw/x86/arithmetic/Rem.h>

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
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise remainder of integer division of two SIMD vectors.
 *
 * Returns a vector of type `V` where each lane is the remainder `x[i] % y[i]` of the corresponding lanes.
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
 * ```
 *
 * ### Template Parameters
 * - `V` — The target integral SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The dividend (vector or scalar).
 * - `y` — The divisor (vector or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
 *
 * ### Return value
 * A vector of type `V` with `r[i] == x[i] % y[i]` for every selected lane.
*/
constexpr inline auto rem = options::functor<configurable_rem_t>;

__RAZE_VX_NAMESPACE_END
#endif
