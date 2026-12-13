#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SWAPADJACENT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SWAPADJACENT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/neon/shuffle/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/Shuffle.h>
#include <src/raze/vx/hw/ppc/shuffle/Shuffle.h>
#include <src/raze/vx/hw/riscv/shuffle/Shuffle.h>
#include <src/raze/vx/hw/wasm/shuffle/Shuffle.h>
#include <src/raze/vx/hw/x86/shuffle/Shuffle.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_swap_adjacent_t : options::conditional_callable<configurable_swap_adjacent_t, Options> {
    template <::raze::meta::expr_node E, sizetype GroupSize>
    raze_nodiscard raze_always_inline constexpr auto operator()(
        const E& x, std::integral_constant<sizetype, GroupSize> i) const noexcept
    {
        return ::raze::meta::make_expr<::raze::meta::expr_ops::swap_adjacent_op>(x, i);
    }

    template <vla_simd_type V, sizetype GroupSize>
    raze_nodiscard raze_always_inline V operator()(const V& x, std::integral_constant<sizetype, GroupSize> i) const noexcept {
        return options::dispatch_call(*this, x, i);
    }

    template <vla_simd_type V, sizetype GroupSize>
    static raze_always_inline V deferred_call([[maybe_unused]] const auto& opts,
        const V& x, std::integral_constant<sizetype, GroupSize>) noexcept
    {
        return swap_adjacent_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x, GroupSize);
    }

    template <simd_type V, sizetype GroupSize>
    raze_nodiscard raze_always_inline V operator()(const V& x, std::integral_constant<sizetype, GroupSize> i) const noexcept {
        return options::dispatch_call(*this, x, i);
    }

    template <simd_type V, sizetype GroupSize>
    static raze_always_inline auto deferred_call([[maybe_unused]] const auto& opts,
        const V& x, std::integral_constant<sizetype, GroupSize>) noexcept
    {
        return shuffle_(arch_tag<abi_t<V>::isa>, x, make_swap_adjacent_pattern<V, GroupSize>{});
    }
};

/**
 * @ingroup raze_vx_shuffle
 * @memberof raze::vx
 * @hideinitializer
 * @brief Swaps adjacent blocks of elements within a SIMD vector.
 *
 * Partitions the input vector `x` into contiguous blocks of size `2 * GroupSize` and swaps
 * the two halves within each block. If the vector size is not a multiple of `2 * GroupSize`,
 * the last block is truncated, but the swap logic is applied as if the pattern wraps around.
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V, sizetype GroupSize>
 * V operator()(const V& x, std::integral_constant<sizetype, GroupSize> i) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 * - `GroupSize` — The size of each sub-block to swap. Must be greater than `0`.
 *
 * ### Parameters
 * - `x` — The input vector.
 * - `i` — A compile-time tag providing the `GroupSize`.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `V` with adjacent blocks of size `GroupSize` swapped.
*/
constexpr inline auto swap_adjacent = options::functor<configurable_swap_adjacent_t>;

__RAZE_VX_NAMESPACE_END
#endif
