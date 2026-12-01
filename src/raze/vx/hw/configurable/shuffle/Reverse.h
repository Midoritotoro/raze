#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_ 1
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
#  include <src/raze/vx/hw/x86/shuffle/Reverse.h>
#endif // defined(raze_processor_x86)


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_reverse_t: options::conditional_callable<configurable_reverse_t, Options> {
    RAZE_LAZY_UNARY_OP(reverse_op)

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <simd_type V>
    raze_nodiscard static raze_always_inline auto deferred_call([[maybe_unused]] auto opts, const V& x) noexcept {
        return reverse_(x, make_reversed_pattern<V>{});
    }
};

/**
 * @ingroup raze_vx_shuffle
 * @memberof raze::vx
 * @hideinitializer
 * @brief Reverses the order of elements in a SIMD vector.
 *
 * Returns a vector of type `V` where the lanes are ordered in reverse (i.e., lane `0` receives
 * the value of lane `V::size() - 1`, lane `1` receives `V::size() - 2`, and so on).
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
 * - `x` — The input vector to reverse.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `V` with the elements in reverse order.
*/
constexpr inline auto reverse = options::functor<configurable_reverse_t>;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
