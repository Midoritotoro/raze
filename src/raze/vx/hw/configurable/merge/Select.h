#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MERGE_SELECT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/merge/Select.h>
#endif // defined(raze_processor_x86)


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_select_t: options::conditional_callable<configurable_select_t, Options> {
    using expr_op = ::raze::vx::expr_ops::select_identity_op;  

    template <class M, class A, class B>
        requires (Options::size() == 0 && ::raze::vx::any_expr_node_v<M, A, B> &&
    !::raze::vx::simd_mask_type<M> && !::raze::vx::simd_type<A> && !::raze::vx::simd_type<B>)
        raze_nodiscard raze_always_inline constexpr auto operator()(
            const M& mask, const A& if_true, const B& if_false) const noexcept
    {
        return ::raze::vx::make_expr<::raze::vx::expr_ops::select_op>(mask, if_true, if_false);
    }

    template <class M, class A>
        requires (Options::size() == 0 && ::raze::vx::any_expr_node_v<M, A> &&
    !::raze::vx::simd_mask_type<M> && !::raze::vx::simd_type<A>)
        raze_nodiscard raze_always_inline constexpr auto operator()(
            const M& mask, const A& if_true) const noexcept
    {
        return ::raze::vx::make_expr<::raze::vx::expr_ops::selectz_op>(mask, if_true);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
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
            chunk = select_<Abi::isa, Value>(ustorage(chunk), ustorage(alt_chunk), ustorage(mask_chunk));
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
            chunk = select_<Abi::isa, Value>(ustorage(chunk), ustorage(mask_chunk));
        }, r, mask);
        return r;
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(const auto& opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = select_<Abi::isa, Value>(ustorage(chunk), ustorage<Args>(args)...);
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
};

/**
 * @ingroup raze_vx_merge
 * @memberof raze::vx
 * @hideinitializer
 * @brief Selects elements from a SIMD vector based on a mask.
 *
 * Returns a vector of type `V` where each lane is preserved from `x` if the mask is `true`,
 * and replaced with zero or an alternative source `src[i]` if `false`.
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V>
 * V operator()(const V& x) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The source vector.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics  
 *
 * ### Return value
 * A vector of type `V` containing the selected elements.
*/
constexpr inline auto select = options::functor<configurable_select_t>;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
