#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_FOLD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_FOLD_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/traits/FunctionPass.h>
#include <src/raze/algorithm/VectorizablePredicate.h>
#include <src/raze/vx/hw/configurable/arithmetic/Add.h>
#include <src/raze/vx/hw/configurable/reduce/HorizontalSum.h>
#include <src/raze/vx/hw/configurable/shuffle/SwapAdjacent.h>
#include <src/raze/vx/hw/configurable/merge/Select.h>
#include <src/raze/vx/hw/cpu/Access.h>
#include <src/raze/vx/hw/arm/sve/access/Extract.h>
#include <src/raze/vx/hw/riscv/access/Extract.h>
#include <bit>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Reduce.h>
#include <src/raze/vx/hw/arm/neon/reduce/Fold.h>
#include <src/raze/vx/hw/arm/sve/reduce/Fold.h>
#include <src/raze/vx/hw/ppc/reduce/Fold.h>
#include <src/raze/vx/hw/riscv/reduce/Fold.h>
#include <src/raze/vx/hw/wasm/reduce/Fold.h>
#include <src/raze/vx/hw/x86/reduce/Fold.h>


__RAZE_VX_NAMESPACE_BEGIN

struct uniform_mode {};

/**
 * @ingroup raze_vx_reduce
 * @memberof raze::vx
 * @hideinitializer
 * @brief Option for `fold` returning a uniform SIMD vector instead of a scalar.
 *
 * When `[raze::vx::uniform]` is applied, `fold` returns a vector of type `V` with the reduced
 * result broadcast to every lane rather than a single `V::value_type` scalar.
 * @see fold
*/
constexpr inline auto uniform = options::flag(uniform_mode{});
struct uniform_option : options::exact_option<uniform> {};

template <class Options>
struct configurable_fold_t : options::conditional_callable<configurable_fold_t, Options, uniform_option> {
    template <vla_simd_type V, class F>
    raze_nodiscard raze_always_inline V operator()(const V& x, F f) const noexcept
        requires(Options::contains(uniform))
    {
        return options::dispatch_call(*this, x, traits::fwd_fn(f));
    }

    template <vla_simd_type V, class F>
    raze_nodiscard raze_always_inline vla_value_type_t<V> operator()(const V& x, F f) const noexcept
        requires(!Options::contains(uniform))
    {
        return options::dispatch_call(*this, x, traits::fwd_fn(f));
    }

    template <vla_simd_type V, class F>
    static raze_always_inline auto deferred_call(const auto& opts, const V& x, F) noexcept
        requires(std::is_same_v<traits::function_unwrapped<std::remove_cvref_t<F>>, std::remove_cvref_t<decltype(add)>>)
    {
        using Norm = vla_value_type_t<V>;
        const auto s = static_cast<Norm>(hsum[opts](x));
        if constexpr (Options::contains(uniform)) return broadcast_<target_isa(), V>(arch_tag<target_isa()>, s);
        else return s;
    }

    template <vla_simd_type V, class F>
    static raze_always_inline auto deferred_call(const auto& opts, V x, F f) noexcept
        requires(!std::is_same_v<traits::function_unwrapped<std::remove_cvref_t<F>>, std::remove_cvref_t<decltype(add)>>)
    {
        using Norm = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        x = select[opts](x);
        const sizetype vl = vla_ptrue_cnt<Norm>();
        for (sizetype step = 1; step < vl; step <<= 1) {
            x = f(x, swap_adjacent_<isa, Norm>(arch_tag<isa>, x, step));
        }
        if constexpr (Options::contains(uniform)) return x;
        else return extract_<isa, Norm>(arch_tag<isa>, x, std::integral_constant<sizetype, 0>{});
    }

    template <simd_type V, class F>
    raze_nodiscard raze_always_inline V operator()(const V& x, F f) const noexcept
        requires(Options::contains(uniform))
    {
        return options::dispatch_call(*this, x, traits::fwd_fn(f));
    }

    template <simd_type V, class F>
    raze_nodiscard raze_always_inline typename V::value_type operator()(const V& x, F f) const noexcept
        requires(!Options::contains(uniform))
    {
        return options::dispatch_call(*this, x, traits::fwd_fn(f));
    }

    template <simd_type V, class F>
    static raze_always_inline auto deferred_call(const auto& opts, const V& x, F) noexcept
        requires(std::is_same_v<traits::function_unwrapped<std::remove_cvref_t<F>>, std::remove_cvref_t<decltype(add)>>)
    {
        return hsum[opts](x);
    }

    template <simd_type V, class F>
    static raze_always_inline auto deferred_call(const auto& opts, V x, F f) noexcept
        requires(!std::is_same_v<traits::function_unwrapped<std::remove_cvref_t<F>>, std::remove_cvref_t<decltype(add)>>)
    {
        using Value = typename V::value_type;

        if constexpr (V::size() == 1) {
            if constexpr (Options::contains(uniform)) return select[opts](x);
            else return Value(select[opts](x)[std::integral_constant<sizetype, 0>{}]);
        }
        else if constexpr ((V::size() & (V::size() - 1)) == 0) {
            using Abi = typename V::abi_type;
            x = select[opts](x);

            const V r = [&]() raze_always_inline_lambda -> V {
                if constexpr (requires { fold_(arch_tag<Abi::isa>, x, f); }) {
                    return fold_(arch_tag<Abi::isa>, x, f);
                }
                else {
                    constexpr auto depth = std::bit_width(sizetype(V::size())) - 1;
                    [&] <sizetype ... Indices> (std::integer_sequence<sizetype, Indices...>) raze_always_inline_lambda {
                        ((x = f(x, swap_adjacent(x, std::integral_constant<sizetype, 1ull << Indices>{}))), ...);
                    } (std::make_integer_sequence<sizetype, depth>{});
                    return x;
                }
            }();

            if constexpr (Options::contains(uniform)) return r;
            else return r[std::integral_constant<sizetype, 0>{}];
        }
        else {
            x = select[opts](x);
            auto acc = V(Value(x[std::integral_constant<sizetype, 0>{}]));
            [&] <sizetype ... Indices> (std::integer_sequence<sizetype, Indices...>) raze_always_inline_lambda {
                ((acc = f(acc, V(Value(x[std::integral_constant<sizetype, Indices + 1>{}])))), ...);
            } (std::make_integer_sequence<sizetype, V::size() - 1>{});

            if constexpr (Options::contains(uniform)) return acc;
            else return Value(acc[std::integral_constant<sizetype, 0>{}]);
        }
    }
};

/**
 * @ingroup raze_vx_reduce
 * @memberof raze::vx
 * @hideinitializer
 * @brief Reduces the elements of a SIMD vector to a single scalar or a uniform vector.
 *
 * Applies a binary operation `f` to all lanes of `x` in a tree-like reduction pattern.
 * By default, returns a scalar. If the `uniform` option is provided, returns a vector
 * with the reduced result broadcast to all lanes.  
 *
 * ### Declarations
 * ```cpp
 * // (1) Uniform vector return
 * template <simd_type V, class F>
 * V operator()(const V& x, F f) const noexcept;
 *
 * // (2) Scalar return
 * template <simd_type V, class F>
 * typename V::value_type operator()(const V& x, F f) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `V` — The source SIMD type. Defines the lane count, element type, and ABI.
 * - `F` — A binary callable object (e.g., `raze::vx::add`, `std::plus`).
 *
 * ### Parameters
 * - `x` — The input vector to reduce.
 * - `f` — The binary reduction function.
 *
 * ### Options
 * - `raze::vx::uniform` — Returns the result as a SIMD vector with the scalar broadcast to all lanes,
 *   instead of a single scalar value.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
 * Masking is applied to the input vector *before* the reduction.  
 *
 * ### Return value
 * A scalar of type `V::value_type` (default), or a vector of type `V` if the `uniform` option is used.
*/
constexpr inline auto fold = options::functor<configurable_fold_t>;

__RAZE_VX_NAMESPACE_END
#endif
