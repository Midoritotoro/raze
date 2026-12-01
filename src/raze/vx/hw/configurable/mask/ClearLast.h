#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_CLEARLAST_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/mask/Options.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/AnyOf.h>
#  include <src/raze/vx/hw/x86/mask/operations/ClearLast.h>
#endif // defined(raze_processor_x86)

#include <src/raze/algorithm/TailMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_clear_last_t : options::conditional_callable<configurable_clear_last_t, Options, not_null_option> {
    template <simd_mask_type M>
    raze_nodiscard raze_always_inline M operator()(const M& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    raze_nodiscard raze_always_inline auto operator()(algorithm::tail_mask_type auto const& x) const noexcept {
        return (*this)(x());
    }

    template <simd_mask_type M>
    static raze_always_inline auto deferred_call([[maybe_unused]] auto opts, const M& x) noexcept {
        using Value = typename M::value_type;
        using Abi = typename M::abi_type;

        constexpr auto is_unsafe = Options::contains(not_null) && meta::size_v<M> == 1;

        M r = x;
        static_cast<void>(meta::any_of_reversed([&] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
            if constexpr (is_unsafe) {
                chunk = clear_last_<Abi::isa, Value, Chunk::size, is_unsafe>(ustorage(chunk));
                return true;
            }
            else {
                if (any_of_<Abi::isa, Value>(ustorage(chunk))) {
                    chunk = clear_last_<Abi::isa, Value, Chunk::size, is_unsafe>(ustorage(chunk));
                    return true;
                }
                else return false;
            }
        }, r));

        return r;
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @memberof raze::vx
 * @hideinitializer
 * @brief Clears the last set lane (highest index) in a SIMD mask.
 *
 * Scans the input mask `x` from the highest lane downwards, finds the first lane that is `true`, and
 * sets it to `false`. All lower-indexed lanes remain unchanged. If no lane is `true`,
 * the mask is returned unmodified. Also accepts `algorithm::tail_mask_type` by delegating
 * to its underlying mask.
 *
 * ### Declarations
 * ```cpp
 * // (1) Standard mask
 * template <simd_mask_type M>
 * M operator()(const M& x) const noexcept;
 *
 * // (2) Tail mask
 * auto operator()(algorithm::tail_mask_type auto const& x) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `M` — The source SIMD mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input mask to modify.
 *
 * ### Options
 * - `raze::vx::not_null` — Assumes the input mask contains at least one `true` lane.
 *   This skips the internal emptiness check and uses a faster, unsafe implementation.
 *   If applied to an empty mask, behavior is undefined.
 *
 * ### Mask semantics
 * **Not supported.** 
 *
 * ### Return value
 * A mask of type `M` with the last `true` lane set to `false`.
*/
constexpr inline auto clear_last = options::functor<configurable_clear_last_t>;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
