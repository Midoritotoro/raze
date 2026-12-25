#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SLIDERIGHTMERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SLIDERIGHTMERGE_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/shuffle/SlideRightMerge.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/shuffle/SlideRightMerge.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/shuffle/SlideRightMerge.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/shuffle/SlideRightMerge.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/shuffle/SlideRightMerge.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/shuffle/SlideRightMerge.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_slide_right_merge_t : options::conditional_callable<configurable_slide_right_merge_t, Options> {
    template <class A, class B, sizetype Elements>
        requires (::raze::meta::any_expr_node_v<A, B> && !::raze::vx::simd_type<A> && !::raze::vx::simd_type<B> &&
            !::raze::vx::vla_simd_type<A> && !::raze::vx::vla_simd_type<B>)
    raze_nodiscard raze_always_inline constexpr auto operator()(
        const A& x, const B& y, std::integral_constant<sizetype, Elements> i) const noexcept
    {
        return ::raze::meta::make_expr<::raze::meta::expr_ops::slide_right_merge_op>(x, y, i);
    }

    template <class A, class B>
        requires (::raze::meta::any_expr_node_v<A, B> && !::raze::vx::simd_type<A> && !::raze::vx::simd_type<B> &&
            !::raze::vx::vla_simd_type<A> && !::raze::vx::vla_simd_type<B>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y, i32 i) const noexcept {
        return ::raze::meta::make_expr<::raze::meta::expr_ops::slide_right_merge_op>(x, y, i);
    }

    template <vla_simd_type V, sizetype Elements>
    raze_nodiscard raze_always_inline V operator()(const V& x,
        const V& y, std::integral_constant<sizetype, Elements> i) const noexcept
    {
        return options::dispatch_call(*this, x, y, i);
    }

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y, i32 i) const noexcept {
        return options::dispatch_call(*this, x, y, i);
    }

    template <vla_simd_type V, sizetype Elements>
    static raze_always_inline V deferred_call(auto, const V& x,
        const V& y, std::integral_constant<sizetype, Elements> i) noexcept
    {
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
        return slide_right_merge_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x, y, i);
    }

    template <vla_simd_type V>
    static raze_always_inline V deferred_call(auto, const V& x, const V& y, i32 i) noexcept {
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
        return slide_right_merge_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x, y, i);
    }

    template <simd_type V, sizetype Elements>
    raze_nodiscard raze_always_inline V operator()(const V& x,
        const V& y, std::integral_constant<sizetype, Elements> i) const noexcept
    {
        return options::dispatch_call(*this, x, y, i);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y, i32 i) const noexcept {
        return options::dispatch_call(*this, x, y, i);
    }

    template <simd_type V, sizetype Elements>
    static raze_always_inline auto deferred_call(auto, const V& x,
        const V& y, std::integral_constant<sizetype, Elements> i) noexcept 
    {
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
        return slide_right_merge_(arch_tag<abi_t<V>::isa>, x, y, i);
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto, const V& x, const V& y, i32 i) noexcept {
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
        return slide_right_merge_(arch_tag<abi_t<V>::isa>, x, y, i);
    }
};

/**
 * @ingroup raze_vx_shuffle
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Shifts the elements of a SIMD vector to the right, filling the leftmost lanes with elements from another vector.
 *
 * Shifts the elements of `x` to the right by `i` positions. The rightmost elements are discarded,
 * and the leftmost `i` lanes are filled with the last `i` elements of `y`.
 * The shift amount can be passed either as a runtime integer or a compile-time `std::integral_constant`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Compile-time shift
 * template <simd_type V, sizetype Elements>
 * V operator()(const V& x, const V& y, std::integral_constant<sizetype, Elements> i) const noexcept;
 *
 * // (2) Runtime shift
 * template <simd_type V>
 * V operator()(const V& x, const V& y, i32 i) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 * - `Elements` — The compile-time shift amount.
 *
 * ### Parameters
 * - `x` — The primary input vector (provides the right/upper elements).
 * - `y` — The secondary input vector (provides the fill elements for the left).
 * - `i` — The number of positions to shift right.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `V` with `r[j] == x[j - i]` if `j >= i`, and `r[j] == y[V::size() - i + j]` otherwise.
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
 *     const V x{10, 20, 30, 40};
 *     const V y{50, 60, 70, 80};
 *
 *     std::cout << "compile-time 1: " << raze::vx::slide_right_merge(x, y, std::integral_constant<raze::sizetype, 1>{}) << '\n';
 *     std::cout << "runtime 2     : " << raze::vx::slide_right_merge(x, y, 2) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * compile-time 1: [80, 10, 20, 30]
 * runtime 2     : [70, 80, 10, 20]
 * ```
 *
 * ### See also
 * - `raze::vx::slide_right`
 * - `raze::vx::slide_left_merge`
 * - `raze::vx::rotate_right`
*/
constexpr inline auto slide_right_merge = options::functor<configurable_slide_right_merge_t>;

__RAZE_VX_NAMESPACE_END
#endif
