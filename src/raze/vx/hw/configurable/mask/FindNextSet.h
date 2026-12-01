#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FINDNEXTSET_H_ 1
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
#  include <src/raze/vx/hw/x86/mask/operations/FindNextSet.h>
#  include <src/raze/vx/hw/x86/mask/operations/NoneOf.h>
#endif // defined(raze_processor_x86)

#include <src/raze/algorithm/TailMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_find_next_set_t : options::conditional_callable<configurable_find_next_set_t, Options, not_null_option> {
    template <simd_mask_type M>
    raze_nodiscard raze_always_inline i32 operator()(const M& x, i32 from) const noexcept {
        return options::dispatch_call(*this, x, from);
    }

    raze_nodiscard raze_always_inline auto operator()(algorithm::tail_mask_type auto const& x, i32 from) const noexcept {
        return (*this)(x(), from);
    }

    template <simd_mask_type M>
    static raze_always_inline auto deferred_call([[maybe_unused]] const auto& opts, const M& x, i32 from) noexcept {
        using Value = typename M::value_type;
        using Abi = typename M::abi_type;

        constexpr auto is_unsafe = Options::contains(not_null) && meta::size_v<M> == 1;
        i32 shift = from < 0 ? 0u : u32(from + 1);

        if constexpr (meta::size_v<M> == 1) {
            const auto& chunk = meta::front(x);
            if (shift >= i32(M::size()))
                return i32(M::size());
            return find_next_set_<Abi::isa, M::size(), Value, is_unsafe>(ustorage(chunk), shift);
        }
        else {
            i32 index = 0;

            auto chunk_op = [&] <class Chunk> (const Chunk& chunk) raze_always_inline_lambda {
                if (shift >= i32(Chunk::size)) {
                    index += Chunk::size;
                    shift -= Chunk::size;
                    return true;
                }

                auto r = find_next_set_<Abi::isa, Chunk::size, Value, is_unsafe>(ustorage(chunk), shift);
                index += r;

                if (r != Chunk::size) return false;

                shift = 0;
                return true;
            };

            static_cast<void>(meta::all_of(chunk_op, x));
            return index;
        }
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @memberof raze::vx
 * @hideinitializer
 * @brief Finds the index of the first set lane strictly after a given position.
 *
 * Scans the input mask `x` starting from `from + 1` upwards and returns the index of the first lane
 * that is `true`. If `from < 0`, the search starts from lane `0`. If no `true` lane is found,
 * returns `M::size()`. Also accepts `algorithm::tail_mask_type` by delegating to its underlying mask.
 *
 * ### Declarations
 * ```cpp
 * template <simd_mask_type M>
 * i32 operator()(const M& x, i32 from) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `M` — The source SIMD mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input mask to inspect.
 * - `from` — The position *after* which to start the search.
 *
 * ### Options
 * - `raze::vx::not_null` — Assumes there is a set lane after `from`.
 *   This skips the internal checks and uses a faster, unsafe implementation.
 *   If no such lane exists, behavior is undefined.
 *
 * ### Mask semantics
 * **Not supported.** 
 *
 * ### Return value
 * The 0-based index of the first `true` lane after `from`, or `M::size()` if no such lane exists.
*/
constexpr inline auto find_next_set = options::functor<configurable_find_next_set_t>;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
