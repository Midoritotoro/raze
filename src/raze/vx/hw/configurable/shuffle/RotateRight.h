#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_ROTATERIGHT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/shuffle/RotateRight.h>
#endif // defined(raze_processor_x86)


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_rotate_right_t : options::conditional_callable<configurable_rotate_right_t, Options> {
    template <::raze::vx::expr_node E, sizetype Elements>
    raze_nodiscard raze_always_inline constexpr auto operator()(
        const E& x, std::integral_constant<sizetype, Elements> i) const noexcept
    {
        return ::raze::vx::make_expr<::raze::vx::expr_ops::rotate_right_op>(x, i);
    }

    template <::raze::vx::expr_node E>
    raze_nodiscard raze_always_inline constexpr auto operator()(const E& x, i32 i) const noexcept {
        return ::raze::vx::make_expr<::raze::vx::expr_ops::rotate_right_op>(x, i);
    }

    template <simd_type V, sizetype Elements>
    raze_always_inline V operator()(const V& x, std::integral_constant<sizetype, Elements> i) const noexcept {
        return options::dispatch_call(*this, x, i);
    }

    template <simd_type V>
    raze_always_inline V operator()(const V& x, i32 i) const noexcept {
        return options::dispatch_call(*this, x, i);
    }

    template <simd_type V, sizetype Elements>
    static raze_always_inline auto deferred_call(auto opts, const V& x,
        std::integral_constant<sizetype, Elements> i) noexcept 
    {
        return rotate_right_(x, make_rotate_right_pattern<V, i>{});
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, i32 i) noexcept {
        return rotate_right_(x, i);
    }
};

/**
 * @ingroup raze_vx_shuffle
 * @memberof raze::vx
 * @hideinitializer
 * @brief Rotates the elements of a SIMD vector to the right.
 *
 * Shifts the elements of `x` to the right by `i` positions in a circular manner.
 * Elements shifted out on the right are wrapped around to the left.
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
 * - `Elements` — The compile-time rotation amount.
 *
 * ### Parameters
 * - `x` — The input vector to rotate.
 * - `i` — The number of positions to rotate right.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `V` with `r[j] == x[(j - i + V::size()) % V::size()]`.
*/
constexpr inline auto rotate_right = options::functor<configurable_rotate_right_t>;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
