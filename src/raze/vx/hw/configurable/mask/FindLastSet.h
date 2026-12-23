#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDLASTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDLASTSET_H_
#include <src/raze/meta/tuple/algorithm/AllOf.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/mask/Options.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/mask/operations/FindLastSet.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/NoneOf.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/mask/operations/FindLastSet.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/NoneOf.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/mask/operations/FindLastSet.h>
#  include <src/raze/vx/hw/ppc/mask/operations/NoneOf.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/mask/operations/FindLastSet.h>
#  include <src/raze/vx/hw/riscv/mask/operations/NoneOf.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/mask/operations/FindLastSet.h>
#  include <src/raze/vx/hw/wasm/mask/operations/NoneOf.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/FindLastSet.h>
#  include <src/raze/vx/hw/x86/mask/operations/NoneOf.h>
#endif

#include <src/raze/algorithm/TailMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_find_last_set_t: options::conditional_callable<configurable_find_last_set_t, Options, not_null_option> {
    template <vla_mask_or_pred_type M>
    raze_nodiscard raze_always_inline i32 operator()(const M& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vla_mask_or_pred_type M>
    static raze_always_inline i32 deferred_call(const auto& opts, const M& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();
        constexpr bool is_unsafe = Options::contains(not_null);
        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");
            const auto& condition = opts[options::condition_key];
            using CondT = std::remove_cvref_t<decltype(condition.mask())>;
            using Elem = std::conditional_t<
                !std::is_void_v<vla_value_type_t<M>>, vla_value_type_t<M>, vla_value_type_t<CondT>>;
            static_assert(!std::is_void_v<Elem>, "find_last_set on VLA svbool_t requires a typed predicate mask");
            return find_last_set_<isa, 0, Elem, is_unsafe>(arch_tag<isa>, x, condition.mask());
        }
        else {
            using Elem = vla_value_type_t<M>;
            static_assert(!std::is_void_v<Elem>, "unmasked find_last_set on VLA svbool_t requires typed predicate");
            return find_last_set_<isa, 0, Elem, is_unsafe>(arch_tag<isa>, x);
        }
    }

    template <simd_mask_type M>
    raze_nodiscard raze_always_inline i32 operator()(const M& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    raze_nodiscard raze_always_inline auto operator()(algorithm::tail_mask_type auto const& x) const noexcept {
        return (*this)(x());
    }

    template <simd_mask_type M>
    static raze_always_inline auto deferred_call(const auto& opts, const M& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename M::value_type;
        using Abi = typename M::abi_type;

        constexpr auto is_unsafe = Options::contains(not_null) && meta::size_v<M> == 1;

        if constexpr (meta::size_v<M> == 1) {
            if constexpr (options::complete_mask<Mask>) {
                static_assert(!Mask::has_alternative, "Not supported. ");
                const auto& condition = opts[options::condition_key];
                return find_last_set_<Abi::isa, M::size(), Value, is_unsafe>(arch_tag<Abi::isa>, 
                    ustorage(meta::front(x)),
                    ustorage(meta::front(condition.mask())));
            }
            else {
                return find_last_set_<Abi::isa, M::size(), Value, is_unsafe>(arch_tag<Abi::isa>, 
                    ustorage(meta::front(x)));
            }
        }
        else {
            auto index = 0;

            auto chunk_op = [&] <class Chunk, class ... Args> (const Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
                auto r = find_last_set_<Abi::isa, Chunk::size, Value, is_unsafe>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
                index += r;
                return r == Chunk::size;
            };

            if constexpr (options::complete_mask<Mask>) {
                static_assert(!Mask::has_alternative, "Not supported. ");
                const auto& condition = opts[options::condition_key];
                static_cast<void>(meta::all_of_reversed(chunk_op, x, condition.mask()));
            }
            else {
                static_cast<void>(meta::all_of_reversed(chunk_op, x));
            }

            return index;
        }
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Finds the reverse index of the highest set lane in a SIMD mask.
 *
 * Scans the input mask `x` from the highest lane downwards and returns the reverse index
 * (where `0` corresponds to the highest lane `M::size() - 1`, `1` to `M::size() - 2`, and so on)
 * of the first lane that is `true`. If all active lanes are `false`, returns `M::size()`.
 * Also accepts `algorithm::tail_mask_type` by delegating to its underlying mask.
 *
 * ### Declarations
 * ```cpp
 * // (1) Standard mask
 * template <simd_mask_type M>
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
 * ### Options
 * - `raze::vx::not_null` — Assumes there is at least one active set lane.
 *   This skips the internal emptiness check and uses a faster, unsafe implementation.
 *   If applied to a mask where all active lanes are `false`, behavior is undefined.
 *
 * ### Mask semantics
 * Supports **only** the maskz form (`[m]`). If a control mask is provided, only lanes where `m[i]` is `true`
 * are considered during the search.
 *
 * **Merge semantics (`[m, src]` / `[m][src]`) are not supported** (triggers a `static_assert`).
 *
 * ### Return value
 * The reverse 0-based index (`M::size() - 1 - lane`) of the highest active `true` lane,
 * or `M::size()` if no such lane exists.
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
 *     const std::array<bool, 4> mb{true, true, false, false};
 *     const std::array<bool, 4> cb{true, false, true, true};
 *     const Mask m(mb.data());
 *     const Mask ctrl(cb.data());
 *     const Mask empty(false);
 *
 *     std::cout << "find_last_set(m)          : " << raze::vx::find_last_set(m) << '\n'
 *               << "find_last_set[not_null](m): " << raze::vx::find_last_set[raze::vx::not_null](m) << '\n'
 *               << "find_last_set[ctrl](m)    : " << raze::vx::find_last_set[ctrl](m) << '\n'
 *               << "find_last_set(empty)      : " << raze::vx::find_last_set(empty) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * find_last_set(m)          : 2
 * find_last_set[not_null](m): 2
 * find_last_set[ctrl](m)    : 3
 * find_last_set(empty)      : 4
 * ```
 *
 * ### See also
 * - `raze::vx::find_last_not_set`
 * - `raze::vx::find_first_set`
 * - `raze::vx::clear_last`
 * - `raze::vx::not_null`
 * - @ref mask_semantics
*/
constexpr inline auto find_last_set = options::functor<configurable_find_last_set_t>;

__RAZE_VX_NAMESPACE_END
#endif
