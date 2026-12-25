#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_
#include <src/raze/meta/tuple/algorithm/AllOf.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/mask/Options.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/mask/operations/FindNextSet.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/NoneOf.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/mask/operations/MaskAnd.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/FindNextSet.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/NoneOf.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/mask/operations/FindNextSet.h>
#  include <src/raze/vx/hw/ppc/mask/operations/NoneOf.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/mask/operations/MaskAnd.h>
#  include <src/raze/vx/hw/riscv/mask/operations/FindNextSet.h>
#  include <src/raze/vx/hw/riscv/mask/operations/NoneOf.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/mask/operations/FindNextSet.h>
#  include <src/raze/vx/hw/wasm/mask/operations/NoneOf.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/FindNextSet.h>
#  include <src/raze/vx/hw/x86/mask/operations/NoneOf.h>
#endif

#include <src/raze/algorithm/TailMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_find_next_set_t : options::conditional_callable<configurable_find_next_set_t, Options, not_null_option> {
    template <vla_mask_or_pred_type M>
    raze_nodiscard raze_always_inline i32 operator()(const M& x, i32 from) const noexcept {
        return options::dispatch_call(*this, x, from);
    }

    template <vla_mask_or_pred_type M>
    static raze_always_inline i32 deferred_call([[maybe_unused]] const auto& opts, const M& x, i32 from) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();
        constexpr bool is_unsafe = Options::contains(not_null);
        const u32 shift = from < 0 ? 0u : (static_cast<u32>(from) + 1u);
        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");
            const auto& condition = opts[options::condition_key];
            using CondT = std::remove_cvref_t<decltype(condition.mask())>;
            using Elem = std::conditional_t<
                !std::is_void_v<vla_value_type_t<M>>, vla_value_type_t<M>, vla_value_type_t<CondT>>;
            static_assert(!std::is_void_v<Elem>, "find_next_set on VLA svbool_t requires a typed predicate mask");
            const sizetype vl = vla_ptrue_cnt<Elem, vla_lmul_v<M>>();
            if (static_cast<sizetype>(shift) >= vl) return static_cast<i32>(vl);
            return find_next_set_<isa, 0, Elem, is_unsafe>(arch_tag<isa>, mask_and_<isa, Elem>(arch_tag<isa>, x, condition.mask()), shift);
        }
        else {
            using Elem = vla_value_type_t<M>;
            static_assert(!std::is_void_v<Elem>, "unmasked find_next_set on VLA svbool_t requires typed predicate");
            const sizetype vl = vla_ptrue_cnt<Elem, vla_lmul_v<M>>();
            if (static_cast<sizetype>(shift) >= vl) return static_cast<i32>(vl);
            return find_next_set_<isa, 0, Elem, is_unsafe>(arch_tag<isa>, x, shift);
        }
    }

    template <simd_mask_type M>
    raze_nodiscard raze_always_inline i32 operator()(const M& x, i32 from) const noexcept {
        return options::dispatch_call(*this, x, from);
    }

    raze_nodiscard raze_always_inline auto operator()(algorithm::tail_mask_type auto const& x, i32 from) const noexcept {
        return (*this)(x(), from);
    }

    template <simd_mask_type M>
    static raze_always_inline auto deferred_call([[maybe_unused]] const auto& opts, const M& x, i32 from) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        static_assert(!options::complete_mask<Mask>, "Not supported. ");

        using Value = typename M::value_type;
        using Abi = typename M::abi_type;

        constexpr auto is_unsafe = Options::contains(not_null) && meta::size_v<M> == 1;
        u32 shift = from < 0 ? 0u : (static_cast<u32>(from) + 1u);

        if constexpr (meta::size_v<M> == 1) {
            const auto& chunk = meta::front(x);
            if (shift >= static_cast<u32>(M::size()))
                return i32(M::size());
            return find_next_set_<Abi::isa, M::size(), Value, is_unsafe>(arch_tag<Abi::isa>, ustorage(chunk), shift);
        }
        else {
            i32 index = 0;

            auto chunk_op = [&] <class Chunk> (const Chunk& chunk) raze_always_inline_lambda {
                if (shift >= static_cast<u32>(Chunk::size)) {
                    index += Chunk::size;
                    shift -= static_cast<u32>(Chunk::size);
                    return true;
                }

                auto r = find_next_set_<Abi::isa, Chunk::size, Value, is_unsafe>(arch_tag<Abi::isa>, ustorage(chunk), shift);
                index += r;

                if (r != Chunk::size) return false;

                shift = 0;
                return true;
            };

            static_cast<void>(meta::all_of(chunk_op, x));
            return index;
        }
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Finds the index of the first set lane strictly after a given position.
 *
 * Scans the input mask `x` starting from `from + 1` upwards and returns the index of the first lane
 * that is `true`. If `from < 0`, the search starts from lane `0`. If no `true` lane is found,
 * returns `M::size()`. Also accepts `algorithm::tail_mask_type` by delegating to its underlying mask.
 *
 * ### Declarations
 * ```cpp
 * // (1) Standard mask
 * template <simd_mask_type M>
 * i32 operator()(const M& x, i32 from) const noexcept;
 *
 * // (2) Tail mask
 * auto operator()(algorithm::tail_mask_type auto const& x, i32 from) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `M` — The source SIMD mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input mask to inspect.
 * - `from` — The position *after* which to start the search.
 *
 * ### Options
 * - `raze::vx::not_null` — Assumes there is a set lane after `from`.
 *   This skips the internal checks and uses a faster, unsafe implementation.
 *   If no such lane exists, behavior is undefined.
 *
 * ### Mask semantics
 * **Not supported** for `simd_mask`.
 *
 * ### Return value
 * The 0-based index of the first `true` lane after `from`, or `M::size()` if no such lane exists.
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
 *     const std::array<bool, 4> bits{true, false, true, false};
 *     const Mask m(bits.data());
 *
 *     std::cout << "after -1          : " << raze::vx::find_next_set(m, -1) << '\n'
 *               << "after 0           : " << raze::vx::find_next_set(m, 0) << '\n'
 *               << "after 0 (not_null): " << raze::vx::find_next_set[raze::vx::not_null](m, 0) << '\n'
 *               << "after 2           : " << raze::vx::find_next_set(m, 2) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * after -1          : 0
 * after 0           : 2
 * after 0 (not_null): 2
 * after 2           : 4
 * ```
 *
 * ### See also
 * - `raze::vx::find_first_set`
 * - `raze::vx::find_last_set`
 * - `raze::vx::not_null`
*/
constexpr inline auto find_next_set = options::functor<configurable_find_next_set_t>;

__RAZE_VX_NAMESPACE_END
#endif
