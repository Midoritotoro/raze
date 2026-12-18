#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Merge.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/merge/Select.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/merge/Select.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/merge/Select.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/merge/Select.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/merge/Select.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/merge/Select.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_select_t: options::conditional_callable<configurable_select_t, Options> {
    using expr_op = ::raze::meta::expr_ops::select_identity_op;  

    template <class M, class A, class B>
        requires (Options::size() == 0 && ::raze::meta::any_expr_node_v<M, A, B> &&
    !::raze::vx::simd_mask_type<M> && !::raze::vx::simd_type<A> && !::raze::vx::simd_type<B> &&
    !::raze::vx::vla_mask_type<M> && !::raze::vx::vla_simd_type<A> && !::raze::vx::vla_simd_type<B>)
        raze_nodiscard raze_always_inline constexpr auto operator()(
            const M& mask, const A& if_true, const B& if_false) const noexcept
    {
        return ::raze::meta::make_expr<::raze::meta::expr_ops::select_op>(mask, if_true, if_false);
    }

    template <class M, class A>
        requires (Options::size() == 0 && ::raze::meta::any_expr_node_v<M, A> &&
    !::raze::vx::simd_mask_type<M> && !::raze::vx::simd_type<A> &&
    !::raze::vx::vla_mask_type<M> && !::raze::vx::vla_simd_type<A>)
        raze_nodiscard raze_always_inline constexpr auto operator()(
            const M& mask, const A& if_true) const noexcept
    {
        return ::raze::meta::make_expr<::raze::meta::expr_ops::selectz_op>(mask, if_true);
    }

    template <class V>
        requires(simd_type<V> || vla_simd_type<V>)
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vla_mask_or_pred_type M, vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const M& mask, const V& if_true, const V& if_false) const noexcept
        requires(Options::size() == 0)
    {
        return select_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, if_true, if_false, mask);
    }

    template <vla_mask_or_pred_type M, vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const M& mask, const V& if_true) const noexcept
        requires(Options::size() == 0)
    {
        return select_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, if_true, mask);
    }

    template <simd_mask_type M, simd_type V>
    raze_nodiscard raze_always_inline V operator()(const M& mask, const V& if_true, const V& if_false) const noexcept
        requires(Options::size() == 0 && std::same_as<M, typename V::mask_type>)
    {
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = if_true;
        meta::for_each([] <class Chunk, class AltChunk, class MaskChunk> (
            Chunk& chunk, const AltChunk& alt_chunk, const MaskChunk& mask_chunk) raze_always_inline_lambda
        {
            chunk = select_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(alt_chunk), ustorage(mask_chunk));
        }, r, if_false, mask);
        return r;
    }

    template <simd_mask_type M, simd_type V>
    raze_nodiscard raze_always_inline V operator()(const M& mask, const V& if_true) const noexcept
        requires(Options::size() == 0 && std::same_as<M, typename V::mask_type>)
    {
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = if_true;
        meta::for_each([] <class Chunk, class MaskChunk> (
            Chunk& chunk, const MaskChunk& mask_chunk) raze_always_inline_lambda
        {
            chunk = select_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(mask_chunk));
        }, r, mask);
        return r;
    }

    template <class V>
        requires(simd_type<V> || vla_simd_type<V>)
    static raze_always_inline auto deferred_call(const auto& opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        if constexpr (vla_simd_type<V>) {
            return vla_apply_mask<Options>(opts, x);
        }
        else {
            using Value = typename V::value_type;
            using Abi = typename V::abi_type;

            V r = x;

            auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
                chunk = select_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
            };

            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];

                if constexpr (Mask::has_alternative)
                    meta::for_each(chunk_op, r, condition.alternative(), condition.mask());
                else
                    meta::for_each(chunk_op, r, condition.mask());
            }

            return r;
        }
    }
};

/**
 * @ingroup raze_vx_merge
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Selects elements from SIMD vectors based on a mask.
 *
 * Returns a vector of type `V` where each lane `i` is taken from the true-source (`x` or `if_true`)
 * if the corresponding mask lane is `true`, and from `0` or an alternative vector (`src` / `if_false`)
 * if the mask lane is `false`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Conditional-callable form: select[m](x) or select[m, src](x)
 * template <class V>
 *     requires (simd_type<V> || vla_simd_type<V>)
 * V operator()(const V& x) const noexcept;
 *
 * // (2) Direct 3-argument merge form (requires unconfigured `select`)
 * template <simd_mask_type M, simd_type V>
 * V operator()(const M& mask, const V& if_true, const V& if_false) const noexcept;
 *
 * // (3) Direct 2-argument zero-mask form (requires unconfigured `select`)
 * template <simd_mask_type M, simd_type V>
 * V operator()(const M& mask, const V& if_true) const noexcept;
 * ```
 * (Overloads (2) and (3) also accept VLA mask/vector types and lazy expression nodes.)
 *
 * ### Template parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 * - `M` — The SIMD mask type matching `V::mask_type`.
 *
 * ### Parameters
 * - `x` — The source vector for overload (1).
 * - `mask` — The selection mask for overloads (2) and (3).
 * - `if_true` — Values selected where `mask[i]` is `true`.
 * - `if_false` — Values selected where `mask[i]` is `false`.
 *
 * ### Mask semantics
 * - Overload (1) supports the vector mask forms described in @ref mask_semantics (`[m]`, `[m][src]`, `[m, src]`).
 * - Overloads (2) and (3) take `mask` as the first function argument and require `Options::size() == 0`
 *   (cannot be combined with `operator[]`).
 *
 * ### Return value
 * A vector of type `V` containing `if_true[i]` (or `x[i]`) where the mask lane is `true`,
 * and `if_false[i]` (or `src[i]`, or `0` in zero-masked forms) where the mask lane is `false`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * void print_vec(const char* label, const auto& v) {
 *     std::cout << label << ": ";
 *     for (int i = 0; i < v.size(); ++i) std::cout << v[i] << (i + 1 < v.size() ? ' ' : '\n');
 * }
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V a{1, 2, 3, 4};
 *     const V b{10, 20, 30, 40};
 *     const auto m = (a > 2); // [false, false, true, true]
 *
 *     print_vec("direct 3-arg", raze::vx::select(m, a, b));
 *     print_vec("direct 2-arg", raze::vx::select(m, a));
 *     print_vec("maskz       ", raze::vx::select[m](a));
 *     print_vec("merged      ", raze::vx::select[m, b](a));
 * }
 * ```
 *
 * Possible output:
 * ```text
 * direct 3-arg: 10 20 3 4
 * direct 2-arg: 0 0 3 4
 * maskz       : 0 0 3 4
 * merged      : 10 20 3 4
 * ```
 *
 * ### See also
 * - `raze::vx::load`
 * - `raze::vx::store`
 * - @ref mask_semantics
*/
constexpr inline auto select = options::functor<configurable_select_t>;

__RAZE_VX_NAMESPACE_END
#endif
