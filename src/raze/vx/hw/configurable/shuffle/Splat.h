#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_ 1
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
#  include <src/raze/vx/hw/x86/shuffle/Splat.h>
#endif // defined(raze_processor_x86)


__RAZE_VX_NAMESPACE_BEGIN

template <sizetype Index>
struct configurable_splat_t {
    template <class Options>
    struct impl: options::conditional_callable<impl, Options> {
        using expr_op = ::raze::vx::expr_ops::splat_op<Index>;
        template <::raze::vx::expr_node E>
        raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {
            return ::raze::vx::make_expr<expr_op>(x);
        }

        template <simd_type V>
        raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <simd_type V>
        raze_nodiscard static raze_always_inline auto deferred_call([[maybe_unused]] auto opts, const V& x) noexcept {
            return splat_(x, make_splat_pattern<V, Index>{});
        }
    };
};

/**
 * @ingroup raze_vx_shuffle
 * @memberof raze::vx
 * @hideinitializer
 * @brief Broadcasts a single element from a SIMD vector to all lanes.
 *
 * Takes the element at the compile-time index `Index` from the input vector `x` and copies it
 * to every lane of the result.
 *
 * ### Declarations
 * ```cpp
 * template <sizetype Index>
 * constexpr inline *unspecified* splat;
 * ```
 *
 * ### Template Parameters
 * - `Index` — The compile-time index of the source element to broadcast.
 *
 * ### Parameters
 * - `x` — The input vector. The type `V` is deduced.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `V` with `r[i] == x[Index]` for every lane `i`.
*/
template <sizetype Index> 
constexpr inline auto splat = options::functor<configurable_splat_t<Index>::template impl>;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
