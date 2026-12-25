#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARFIRST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARFIRST_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/mask/Options.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/mask/operations/AnyOf.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/ClearFirst.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/mask/operations/MaskAnd.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/AnyOf.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/ClearFirst.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/mask/operations/AnyOf.h>
#  include <src/raze/vx/hw/ppc/mask/operations/ClearFirst.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/mask/operations/MaskAnd.h>
#  include <src/raze/vx/hw/riscv/mask/operations/AnyOf.h>
#  include <src/raze/vx/hw/riscv/mask/operations/ClearFirst.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/mask/operations/AnyOf.h>
#  include <src/raze/vx/hw/wasm/mask/operations/ClearFirst.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/AnyOf.h>
#  include <src/raze/vx/hw/x86/mask/operations/ClearFirst.h>
#endif

#include <src/raze/algorithm/TailMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_clear_first_t: options::conditional_callable<configurable_clear_first_t, Options, not_null_option> {
    template <vla_mask_or_pred_type M>
    raze_nodiscard raze_always_inline auto operator()(const M& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vla_mask_or_pred_type M>
    static raze_always_inline auto deferred_call([[maybe_unused]] auto opts, const M& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();
        constexpr bool is_unsafe = Options::contains(not_null);
        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");
            const auto& condition = opts[options::condition_key];
            using CondT = std::remove_cvref_t<decltype(condition.mask())>;
            using Elem = std::conditional_t<
                !std::is_void_v<vla_value_type_t<M>>, vla_value_type_t<M>, vla_value_type_t<CondT>>;
            static_assert(!std::is_void_v<Elem>, "clear_first on VLA svbool_t requires a typed predicate mask");
            return clear_first_<isa, Elem, 0, is_unsafe>(arch_tag<isa>, mask_and_<isa, Elem>(arch_tag<isa>, x, condition.mask()));
        }
        else {
            using Elem = vla_value_type_t<M>;
            static_assert(!std::is_void_v<Elem>, "unmasked clear_first on VLA svbool_t requires typed predicate");
            return clear_first_<isa, Elem, 0, is_unsafe>(arch_tag<isa>, x);
        }
    }

    template <simd_mask_type M>
    raze_nodiscard raze_always_inline M operator()(const M& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    raze_nodiscard raze_always_inline auto operator()(algorithm::tail_mask_type auto const& x) const noexcept {
        return (*this)(x());
    }

    template <simd_mask_type M>
    static raze_always_inline auto deferred_call([[maybe_unused]] auto opts, const M& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        static_assert(!options::complete_mask<Mask>, "Not supported. ");

        using Value = typename M::value_type;
        using Abi = typename M::abi_type;

        constexpr auto is_unsafe = Options::contains(not_null) && meta::size_v<M> == 1;

        M r = x;
        static_cast<void>(meta::any_of([&] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
            if constexpr (is_unsafe) {
                chunk = clear_first_<Abi::isa, Value, Chunk::size, is_unsafe>(arch_tag<Abi::isa>, ustorage(chunk));
                return true;
            }
            else {
                if (any_of_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk))) {
                    chunk = clear_first_<Abi::isa, Value, Chunk::size, is_unsafe>(arch_tag<Abi::isa>, ustorage(chunk));
                    return true;
                }
                else return false;
            }
        }, r));

        return r;
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Clears the first set lane (lowest index) in a SIMD mask.
 *
 * Scans the input mask `x` from lane `0` upwards, finds the first lane that is `true`, and
 * sets it to `false`. All subsequent lanes remain unchanged. If no lane is `true`,
 * the mask is returned unmodified. Also accepts `algorithm::tail_mask_type` by delegating
 * to its underlying mask.
 *
 * ### Declarations
 * ```cpp
 * // (1) Standard mask
 * template <simd_mask_type M>
 * M operator()(const M& x) const noexcept;
 *
 * // (2) Tail mask
 * auto operator()(algorithm::tail_mask_type auto const& x) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `M` — The source SIMD mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input mask to modify.
 *
 * ### Options
 * - `raze::vx::not_null` — Assumes the input mask contains at least one `true` lane.
 *   This skips the internal emptiness check and uses a faster, unsafe implementation.
 *   If applied to an empty mask, behavior is undefined.
 *
 * ### Mask semantics
 * **Not supported** for `simd_mask`.
 *
 * ### Return value
 * A mask of type `M` with the first `true` lane set to `false`.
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
 *     const std::array<bool, 4> bits{false, true, false, true};
 *     const Mask m(bits.data());
 *     const Mask empty(false);
 *
 *     std::cout << std::boolalpha;
 *     std::cout << "clear_first(m)          : " << raze::vx::clear_first(m) << '\n';
 *     std::cout << "clear_first[not_null](m): " << raze::vx::clear_first[raze::vx::not_null](m) << '\n';
 *     std::cout << "clear_first(empty)      : " << raze::vx::clear_first(empty) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * clear_first(m)          : [false, false, false, true]
 * clear_first[not_null](m): [false, false, false, true]
 * clear_first(empty)      : [false, false, false, false]
 * ```
 *
 * ### See also
 * - `raze::vx::clear_last`
 * - `raze::vx::find_first_set`
 * - `raze::vx::not_null`
*/
constexpr inline auto clear_first = options::functor<configurable_clear_first_t>;

__RAZE_VX_NAMESPACE_END
#endif
