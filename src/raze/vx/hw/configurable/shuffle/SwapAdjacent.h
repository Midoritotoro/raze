#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SWAPADJACENT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SWAPADJACENT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/shuffle/Shuffle.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/shuffle/Shuffle.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/shuffle/Shuffle.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/shuffle/Shuffle.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/shuffle/Shuffle.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/shuffle/Shuffle.h>
#endif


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
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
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
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
        return shuffle_(arch_tag<abi_t<V>::isa>, x, make_swap_adjacent_pattern<V, GroupSize>{});
    }
};

/**
 * @ingroup raze_vx_shuffle
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Swaps adjacent blocks of elements within a SIMD vector.
 *
 * Partitions the input vector `x` into contiguous blocks of size `2 * GroupSize` and swaps
 * the two halves within each block. If the vector size is not a multiple of `2 * GroupSize`,
 * the source index wraps around modulo `V::size()`.
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V, sizetype GroupSize>
 * V operator()(const V& x, std::integral_constant<sizetype, GroupSize> i) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 * - `GroupSize` — The size of each sub-block to swap. Must be greater than `0`.
 *
 * ### Parameters
 * - `x` — The input vector.
 * - `i` — A compile-time tag providing the `GroupSize`.
 *
 * ### Constraints
 * - `GroupSize > 0`
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `V` with adjacent blocks of size `GroupSize` swapped.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <type_traits>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V x{1, 2, 3, 4};
 *
 *     std::cout << "group 1: " << raze::vx::swap_adjacent(x, std::integral_constant<raze::sizetype, 1>{}) << '\n';
 *     std::cout << "group 2: " << raze::vx::swap_adjacent(x, std::integral_constant<raze::sizetype, 2>{}) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * group 1: [2, 1, 4, 3]
 * group 2: [3, 4, 1, 2]
 * ```
 *
 * ### See also
 * - `raze::vx::shuffle`
 * - `raze::vx::reverse`
*/
constexpr inline auto swap_adjacent = options::functor<configurable_swap_adjacent_t>;

__RAZE_VX_NAMESPACE_END
#endif
