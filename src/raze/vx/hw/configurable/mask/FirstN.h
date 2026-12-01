#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/As.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/FirstN.h>
#endif // defined(raze_processor_x86)

#include <src/raze/utility/UninitializedTag.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_first_n_t : options::conditional_callable<configurable_first_n_t, Options> {
    template <simd_mask_type M>
    raze_nodiscard raze_always_inline M operator()(i32 n, const options::as<M>& type) const noexcept {
        return options::dispatch_call(*this, n, type);
    }

    template <simd_mask_type M>
    static raze_always_inline auto deferred_call(auto, i32 n, const options::as<M>&) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        static_assert(!options::complete_mask<Mask>, "Not supported. ");

        using Value = typename M::value_type;
        using Abi = typename M::abi_type;

        M x(uninitialized);

        if constexpr (meta::size_v<M> == 1) {
            const auto clamped = n <= 0 ? u32(0) : static_cast<u32>(n);
            meta::for_each([clamped] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
                using StorageType = std::remove_cvref_t<decltype(ustorage(chunk))>;
                chunk = first_n_<Abi::isa, Chunk::size, StorageType, Value>(clamped);
            }, x);
        }
        else {
            i32 remaining = n;

            auto chunk_op = [&remaining] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
                using StorageType = std::remove_cvref_t<decltype(ustorage(chunk))>;
                constexpr i32 chunk_size = static_cast<i32>(Chunk::size);

                if (remaining > 0) {
                    i32 chunk_n = (remaining < chunk_size) ? remaining : chunk_size;
                    chunk = first_n_<Abi::isa, Chunk::size, StorageType, Value>(chunk_n);
                    remaining -= chunk_size;
                }
                else {
                    chunk = first_n_<Abi::isa, Chunk::size, StorageType, Value>(0);
                }
            };

            meta::for_each(chunk_op, x);
        }

        return x;
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @memberof raze::vx
 * @hideinitializer
 * @brief Creates a mask with the first `n` lanes set to `true`.
 *
 * Generates a SIMD mask where lanes `[0, n)` are `true`, and lanes `[n, M::size())` are `false`.
 * If `n <= 0`, the mask is entirely `false`. If `n >= M::size()`, the mask is entirely `true`.
 *
 * ### Declarations
 * ```cpp
 * template <simd_mask_type M>
 * M operator()(i32 n, const options::as<M>& type) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `M` — The target SIMD mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `n` — The number of leading lanes to set to `true`.
 * - `type` — A type tag (`raze::options::as<M>{}`) specifying the return mask type.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A mask of type `M` with `m[i] == (i < n)`.
*/
constexpr inline auto first_n = options::functor<configurable_first_n_t>;

__RAZE_VX_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
