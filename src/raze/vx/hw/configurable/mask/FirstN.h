#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_FIRSTN_H_
#include <src/raze/options/As.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/mask/operations/FirstN.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/mask/operations/FirstN.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/mask/operations/FirstN.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/mask/operations/FirstN.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/mask/operations/FirstN.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/FirstN.h>
#endif

#include <src/raze/utility/UninitializedTag.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_first_n_t : options::conditional_callable<configurable_first_n_t, Options> {
    template <std::integral Int, class Target>
        requires ((vla_mask_type<Target> && !std::is_void_v<vla_value_type_t<Target>>) || vla_tag_type<Target>)
    raze_nodiscard raze_always_inline auto operator()(Int n, const options::as<Target>& type) const noexcept {
        return options::dispatch_call(*this, n, type);
    }

    template <std::integral Int, class Target>
        requires ((vla_mask_type<Target> && !std::is_void_v<vla_value_type_t<Target>>) || vla_tag_type<Target>)
    static raze_always_inline auto deferred_call(auto, Int n, const options::as<Target>&) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        static_assert(!options::complete_mask<Mask>, "Not supported. ");

        u64 clamped = 0;
        if constexpr (std::is_signed_v<Int>)
            clamped = (n <= 0) ? u64(0) : static_cast<u64>(n);
        else
            clamped = static_cast<u64>(n);

        constexpr auto isa = target_isa();
        if constexpr (vla_tag_type<Target>) {
            using Elem = tag_value_type_t<Target>;
            using RawM = vla_raw_mask_t<Elem>;
            return first_n_<isa, 0, RawM, Elem>(arch_tag<isa>, clamped);
        }
        else {
            using Elem = vla_value_type_t<Target>;
            return first_n_<isa, 0, Target, Elem>(arch_tag<isa>, clamped);
        }
    }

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
                chunk = first_n_<Abi::isa, Chunk::size, StorageType, Value>(arch_tag<Abi::isa>, clamped);
            }, x);
        }
        else {
            u64 remaining = clamped;

            auto chunk_op = [&remaining] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
                using StorageType = std::remove_cvref_t<decltype(ustorage(chunk))>;
                constexpr u64 chunk_size = static_cast<u64>(Chunk::size);

                if (remaining > 0) {
                    const u64 chunk_n = (remaining < chunk_size) ? remaining : chunk_size;
                    chunk = first_n_<Abi::isa, Chunk::size, StorageType, Value>(arch_tag<Abi::isa>, chunk_n);
                    remaining = (remaining > chunk_size) ? (remaining - chunk_size) : 0;
                }
                else {
                    chunk = first_n_<Abi::isa, Chunk::size, StorageType, Value>(arch_tag<Abi::isa>, u64(0));
                }
            };

            meta::for_each(chunk_op, x);
        }

        return x;
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Creates a mask with the first `n` lanes set to `true`.
 *
 * Generates a SIMD mask where lanes `[0, n)` are `true`, and lanes `[n, M::size())` are `false`.
 * If `n <= 0`, the mask is entirely `false`. If `n >= M::size()`, the mask is entirely `true`.
 *
 * ### Declarations
 * ```cpp
 * template <std::integral Int, simd_mask_type M>
 * M operator()(Int n, const options::as<M>& type) const noexcept;
 * ```
 * (Also accepts VLA mask or VLA tag types as `Target` in `options::as<Target>`.)
 *
 * ### Template parameters
 * - `Int` — An integral type specifying the lane count `n`.
 * - `M` — The target SIMD mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `n` — The number of leading lanes to set to `true`.
 * - `type` — A type tag (`raze::options::as<M>{}` or `raze::options::as(M{})`) specifying the return mask type.
 *
 * ### Mask semantics
 * **Not supported.** Applying conditional masks via `operator[]` triggers a `static_assert`.
 *
 * ### Return value
 * A mask of type `M` with `m[i] == (i < n)`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * void print_mask(const char* label, const auto& m) {
 *     std::cout << label << ": ";
 *     for (int i = 0; i < m.size(); ++i) std::cout << m[i] << (i + 1 < m.size() ? ' ' : '\n');
 * }
 *
 * int main() {
 *     using Mask = raze::vx::simd_mask<int, raze::vx::fixed_abi<4>>;
 *
 *     std::cout << std::boolalpha;
 *     print_mask("first_n(0)", raze::vx::first_n(0, raze::options::as<Mask>{}));
 *     print_mask("first_n(2)", raze::vx::first_n(2, raze::options::as<Mask>{}));
 *     print_mask("first_n(5)", raze::vx::first_n(5, raze::options::as<Mask>{}));
 * }
 * ```
 *
 * Possible output:
 * ```text
 * first_n(0): false false false false
 * first_n(2): true true false false
 * first_n(5): true true true true
 * ```
 *
 * ### See also
 * - `raze::vx::is_contiguous`
 * - `raze::vx::count_set`
*/
constexpr inline auto first_n = options::functor<configurable_first_n_t>;

__RAZE_VX_NAMESPACE_END
#endif
