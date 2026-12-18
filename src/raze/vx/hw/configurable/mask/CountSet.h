#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_COUNTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_COUNTSET_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/mask/operations/CountSet.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/mask/operations/CountSet.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/mask/operations/CountSet.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/mask/operations/CountSet.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/mask/operations/CountSet.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/CountSet.h>
#endif

#include <src/raze/algorithm/TailMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_count_set_t: options::conditional_callable<configurable_count_set_t, Options> {
    template <class M>
        requires (simd_mask_type<M> || vla_mask_or_pred_type<M>)
    raze_nodiscard raze_always_inline i32 operator()(const M& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    raze_nodiscard raze_always_inline auto operator()(algorithm::tail_mask_type auto const& x) const noexcept {
        return (*this)(x());
    }

    template <vla_mask_or_pred_type M>
    static raze_always_inline i32 deferred_call(auto opts, const M& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");
            const auto& condition = opts[options::condition_key];
            using CondT = std::remove_cvref_t<decltype(condition.mask())>;
            using Elem = std::conditional_t<
                !std::is_void_v<vla_value_type_t<M>>, vla_value_type_t<M>, vla_value_type_t<CondT>>;
            static_assert(!std::is_void_v<Elem>, "count_set on VLA svbool_t requires a typed predicate mask");
            return count_set_<isa, 0, Elem>(arch_tag<isa>, x, condition.mask());
        }
        else {
            using Elem = vla_value_type_t<M>;
            static_assert(!std::is_void_v<Elem>, "unmasked count_set on VLA svbool_t requires typed predicate");
            return count_set_<isa, 0, Elem>(arch_tag<isa>, x);
        }
    }

    template <simd_mask_type M>
    static raze_always_inline auto deferred_call(auto opts, const M& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename M::value_type;
        using Abi = typename M::abi_type;

        auto count = 0;

        auto chunk_op = [&] <class Chunk, class ... Args> (const Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            count += count_set_<Abi::isa, Chunk::size, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");
            auto condition = opts[options::condition_key];
            meta::for_each(chunk_op, x, condition.mask());
        }
        else {
            meta::for_each(chunk_op, x);
        }

        return count;
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Counts the number of set lanes in a SIMD mask.
 *
 * Returns the number of `true` values in the input mask `x`.
 * Also accepts `algorithm::tail_mask_type` by delegating to its underlying mask.
 *
 * ### Declarations
 * ```cpp
 * // (1) Standard mask
 * template <class M>
 *     requires (simd_mask_type<M> || vla_mask_or_pred_type<M>)
 * i32 operator()(const M& x) const noexcept;
 *
 * // (2) Tail mask
 * auto operator()(algorithm::tail_mask_type auto const& x) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `M` — The source SIMD mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input mask to inspect.
 *
 * ### Mask semantics
 * Supports **only** the maskz form (`[m]`). If a control mask is provided, only lanes where `m[i]` is `true`
 * are counted.
 *
 * **Merge semantics (`[m, src]` / `[m][src]`) are not supported** (triggers a `static_assert`).
 *
 * ### Return value
 * An `i32` representing the number of active lanes that are `true`.
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using Mask = raze::vx::simd_mask<int, raze::vx::fixed_abi<4>>;
 *
 *     const std::array<bool, 4> mb{true, false, true, true};
 *     const std::array<bool, 4> cb{true, true, false, false};
 *     const Mask m(mb.data());
 *     const Mask ctrl(cb.data());
 *
 *     std::cout << "count_set(m)      : " << raze::vx::count_set(m) << '\n'
 *               << "count_set[ctrl](m): " << raze::vx::count_set[ctrl](m) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * count_set(m)      : 3
 * count_set[ctrl](m): 1
 * ```
 *
 * ### See also
 * - `raze::vx::all_of`
 * - `raze::vx::any_of`
 * - `raze::vx::none_of`
 * - @ref mask_semantics
*/
constexpr inline auto count_set = options::functor<configurable_count_set_t>;

__RAZE_VX_NAMESPACE_END
#endif
