#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_
#include <src/raze/options/As.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/FirstN.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/FirstN.h>
#include <src/raze/vx/hw/ppc/mask/operations/FirstN.h>
#include <src/raze/vx/hw/x86/mask/operations/FirstN.h>

#include <src/raze/utility/UninitializedTag.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_first_n_t : options::conditional_callable<configurable_first_n_t, Options> {
    template <std::integral Int, simd_mask_type M>
    raze_nodiscard raze_always_inline M operator()(Int n, const options::as<M>& type) const noexcept {
        return options::dispatch_call(*this, n, type);
    }

    template <std::integral Int, simd_mask_type M>
    static raze_always_inline auto deferred_call(auto, Int n, const options::as<M>&) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        static_assert(!options::complete_mask<Mask>, "Not supported. ");

        using Value = typename M::value_type;
        using Abi = typename M::abi_type;

        u64 clamped = 0;
        if constexpr (std::is_signed_v<Int>) {
            clamped = (n <= 0) ? u64(0) : static_cast<u64>(n);
        }
        else {
            clamped = static_cast<u64>(n);
        }

        M x(uninitialized);

        if constexpr (meta::size_v<M> == 1) {
            meta::for_each([clamped] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
                using StorageType = std::remove_cvref_t<decltype(ustorage(chunk))>;
                if constexpr (requires { first_n_<Abi::isa, Chunk::size, StorageType, Value>(arch_tag<Abi::isa>, clamped); }) {
                    chunk = first_n_<Abi::isa, Chunk::size, StorageType, Value>(arch_tag<Abi::isa>, clamped);
                }
                else {
                    const u32 c = (clamped > Chunk::size) ? Chunk::size : static_cast<u32>(clamped);
                    chunk = first_n_<Abi::isa, Chunk::size, StorageType, Value>(arch_tag<Abi::isa>, c);
                }
            }, x);
        }
        else {
            u64 remaining = clamped;

            auto chunk_op = [&remaining] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
                using StorageType = std::remove_cvref_t<decltype(ustorage(chunk))>;
                constexpr u64 chunk_size = static_cast<u64>(Chunk::size);

                if (remaining > 0) {
                    const u32 chunk_n = (remaining < chunk_size) ? static_cast<u32>(remaining) : static_cast<u32>(chunk_size);
                    chunk = first_n_<Abi::isa, Chunk::size, StorageType, Value>(arch_tag<Abi::isa>, chunk_n);
                    remaining = (remaining > chunk_size) ? (remaining - chunk_size) : 0;
                }
                else {
                    chunk = first_n_<Abi::isa, Chunk::size, StorageType, Value>(arch_tag<Abi::isa>, u32(0));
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
#endif
