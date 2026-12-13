#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SLIDELEFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SLIDELEFT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/neon/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/ppc/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/riscv/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/wasm/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/x86/shuffle/SlideLeft.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_slide_left_t : options::conditional_callable<configurable_slide_left_t, Options> {
    template <::raze::meta::expr_node E, sizetype Elements>
    raze_nodiscard raze_always_inline constexpr auto operator()(
        const E& x, std::integral_constant<sizetype, Elements> i) const noexcept
    {
        return ::raze::meta::make_expr<::raze::meta::expr_ops::slide_left_op>(x, i);
    }

    template <::raze::meta::expr_node E>
    raze_nodiscard raze_always_inline constexpr auto operator()(const E& x, i32 i) const noexcept {
        return ::raze::meta::make_expr<::raze::meta::expr_ops::slide_left_op>(x, i);
    }

    template <vla_simd_type V, sizetype Elements>
    raze_nodiscard raze_always_inline V operator()(const V& x, std::integral_constant<sizetype, Elements> i) const noexcept {
        return options::dispatch_call(*this, x, i);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, i32 i) const noexcept {
        return options::dispatch_call(*this, x, i);
    }

    template <vla_simd_type V, sizetype Elements>
    static raze_always_inline V deferred_call(auto, const V& x,
        std::integral_constant<sizetype, Elements> i) noexcept
    {
        return slide_left_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x, i);
    }

    template <vla_simd_type V>
    static raze_always_inline V deferred_call(auto, const V& x, i32 i) noexcept {
        return slide_left_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x, i);
    }

    template <simd_type V, sizetype Elements>
    raze_nodiscard raze_always_inline V operator()(const V& x, std::integral_constant<sizetype, Elements> i) const noexcept {
        return options::dispatch_call(*this, x, i);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, i32 i) const noexcept {
        return options::dispatch_call(*this, x, i);
    }

    template <simd_type V, sizetype Elements>
    static raze_always_inline auto deferred_call(auto, const V& x,
        std::integral_constant<sizetype, Elements> i) noexcept 
    {
        return slide_left_(arch_tag<abi_t<V>::isa>, x, make_slide_left_pattern<V, i>{});
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto, const V& x, i32 i) noexcept {
        return slide_left_(arch_tag<abi_t<V>::isa>, x, i);
    }
};

/**
 * @ingroup raze_vx_shuffle
 * @memberof raze::vx
 * @hideinitializer
 * @brief Shifts the elements of a SIMD vector to the left, filling the rightmost lanes with zeros.
 *
 * Shifts the elements of `x` to the left by `i` positions. The leftmost elements are discarded,
 * and the rightmost `i` lanes are filled with `0`.
 * The shift amount can be passed either as a runtime integer or a compile-time `std::integral_constant`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Compile-time shift
 * template <simd_type V, sizetype Elements>
 * V operator()(const V& x, std::integral_constant<sizetype, Elements> i) const noexcept;
 *
 * // (2) Runtime shift
 * template <simd_type V>
 * V operator()(const V& x, i32 i) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 * - `Elements` — The compile-time shift amount.
 *
 * ### Parameters
 * - `x` — The input vector to shift.
 * - `i` — The number of positions to shift left.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `V` with `r[j] == x[j + i]` if `j + i < V::size()`, and `0` otherwise.
*/
constexpr inline auto slide_left = options::functor<configurable_slide_left_t>;

__RAZE_VX_NAMESPACE_END
#endif
