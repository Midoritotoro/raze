#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_ANYOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_ANYOF_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/AnyOf.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/AnyOf.h>
#include <src/raze/vx/hw/ppc/mask/operations/AnyOf.h>
#include <src/raze/vx/hw/riscv/mask/operations/AnyOf.h>
#include <src/raze/vx/hw/wasm/mask/operations/AnyOf.h>
#include <src/raze/vx/hw/x86/mask/operations/AnyOf.h>

#include <src/raze/algorithm/TailMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_any_of_t: options::conditional_callable<configurable_any_of_t, Options> {
    template <class V>
        requires (simd_mask_type<V> || vla_mask_or_pred_type<V>)
    raze_nodiscard raze_always_inline bool operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    raze_nodiscard raze_always_inline auto operator()(algorithm::tail_mask_type auto const& x) const noexcept {
        return (*this)(x());
    }

    template <vla_mask_or_pred_type M>
    static raze_always_inline bool deferred_call(auto opts, const M& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");
            const auto& condition = opts[options::condition_key];
            using CondT = std::remove_cvref_t<decltype(condition.mask())>;
            using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<M>>, vla_value_type_t<M>,
                std::conditional_t<!std::is_void_v<vla_value_type_t<CondT>>, vla_value_type_t<CondT>, u8>>;
            return any_of_<isa, Elem>(arch_tag<isa>, x, condition.mask());
        }
        else {
            using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<M>>, vla_value_type_t<M>, u8>;
            return any_of_<isa, Elem>(arch_tag<isa>, x);
        }
    }

    template <simd_mask_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        auto chunk_op = [&] <class Chunk, class ... Args> (const Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            return any_of_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");

            auto condition = opts[options::condition_key];
            return meta::any_of(chunk_op, x, condition.mask());
        }
        else {
            return meta::any_of(chunk_op, x);
        }
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @memberof raze::vx
 * @hideinitializer
 * @brief Checks if any active lanes of a SIMD mask are `true`.
 *
 * Returns `true` if at least one active lane in the input mask `x` evaluates to `true`.
 * If the mask is entirely `false`, the result is `false`.
 * Also accepts `algorithm::tail_mask_type` by delegating to its underlying mask.
 *
 * ### Declarations
 * ```cpp
 * // (1) Standard mask
 * template <simd_mask_type V>
 * bool operator()(const V& x) const noexcept;
 *
 * // (2) Tail mask
 * auto operator()(algorithm::tail_mask_type auto const& x) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `V` — The source SIMD mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input mask to inspect.
 *
 * ### Mask semantics
 * Supports **only** the maskz form (`[m]`). If a mask is provided, only the lanes where `m[i]` is `true`
 * are checked against the input mask.
 *
 * **Merge semantics (`[m, src]`) are not supported** (a `static_assert` will trigger).
 *
 * ### Return value
 * `true` if at least one active lane is `true`, `false` otherwise.
*/
constexpr inline auto any_of = options::functor<configurable_any_of_t>;

__RAZE_VX_NAMESPACE_END
#endif
