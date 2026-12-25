#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_ISCONTIGUOUS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_ISCONTIGUOUS_H_
#include <src/raze/meta/tuple/algorithm/AllOf.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/utility/Assert.h>
#include <src/raze/vx/Concepts.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/mask/operations/IsContiguous.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/mask/operations/IsContiguous.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/mask/operations/IsContiguous.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/mask/operations/IsContiguous.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/mask/operations/IsContiguous.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/IsContiguous.h>
#endif

#include <src/raze/algorithm/TailMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_is_contiguous_t: options::conditional_callable<configurable_is_contiguous_t, Options> {
    template <vla_mask_or_pred_type M>
    raze_nodiscard raze_always_inline bool operator()(const M& x, i32 n, i32 k) const noexcept {
        if constexpr (!std::is_void_v<vla_value_type_t<M>>) {
            raze_debug_assert(n >= 0 && n <= k && k <= static_cast<i32>(vla_ptrue_cnt<vla_value_type_t<M>, vla_lmul_v<M>>()));
        }
        else {
            raze_debug_assert(n >= 0 && n <= k);
        }
        return options::dispatch_call(*this, x, n, k);
    }

    template <vla_mask_or_pred_type M>
    static raze_always_inline bool deferred_call([[maybe_unused]] auto opts, const M& x, i32 n, i32 k) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");
            const auto& condition = opts[options::condition_key];
            using CondT = std::remove_cvref_t<decltype(condition.mask())>;
            using Elem = std::conditional_t<
                !std::is_void_v<vla_value_type_t<M>>, vla_value_type_t<M>, vla_value_type_t<CondT>>;
            static_assert(!std::is_void_v<Elem>, "is_contiguous on VLA svbool_t requires a typed predicate mask");
            raze_debug_assert(k <= static_cast<i32>(vla_ptrue_cnt<Elem, vla_lmul_v<M>>()));
            return is_contiguous_<isa, 0, Elem>(arch_tag<isa>, x, n, k);
        }
        else {
            using Elem = vla_value_type_t<M>;
            static_assert(!std::is_void_v<Elem>, "unmasked is_contiguous on VLA svbool_t requires typed predicate");
            return is_contiguous_<isa, 0, Elem>(arch_tag<isa>, x, n, k);
        }
    }

    template <simd_mask_type M>
    raze_nodiscard raze_always_inline bool operator()(const M& x, i32 n, i32 k) const noexcept {
        raze_debug_assert(n >= 0 && n <= k && k <= static_cast<i32>(M::size()));
        return options::dispatch_call(*this, x, n, k);
    }

    raze_nodiscard raze_always_inline auto operator()(algorithm::tail_mask_type auto const& x, i32 n, i32 k) const noexcept {
        return (*this)(x(), n, k);
    }

    template <simd_mask_type M>
    static raze_always_inline auto deferred_call([[maybe_unused]] auto opts, const M& x, i32 n, i32 k) noexcept {
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>,
             "is_contiguous does not support conditional masks via []. ");

        using Value = typename M::value_type;
        using Abi = typename M::abi_type;

        if constexpr (M::is_native() || M::size() == 1) {
            return meta::any_of([&] <class Chunk> (const Chunk& chunk) raze_always_inline_lambda {
                return is_contiguous_<Abi::isa, Chunk::size, Value>(arch_tag<Abi::isa>, ustorage(chunk), n, k);
            }, x);
        }
        else if constexpr (meta::size_v<M> == 2) {
            const auto& ch1 = meta::get<0>(x);
            const auto& ch2 = meta::get<1>(x);

            using Ch1 = std::remove_cvref_t<decltype(ch1)>;
            using Ch2 = std::remove_cvref_t<decltype(ch2)>;

            if (k <= static_cast<i32>(Ch1::size))
                return is_contiguous_<Abi::isa, Ch1::size, Value>(arch_tag<Abi::isa>, ustorage(ch1), n, k);
            if (n >= static_cast<i32>(Ch1::size))
                return is_contiguous_<Abi::isa, Ch2::size, Value>(arch_tag<Abi::isa>, ustorage(ch2), n - static_cast<i32>(Ch1::size), k - static_cast<i32>(Ch1::size));
            return is_contiguous_<Abi::isa, Ch1::size, Value>(arch_tag<Abi::isa>, ustorage(ch1), n, static_cast<i32>(Ch1::size)) &&
                is_contiguous_<Abi::isa, Ch2::size, Value>(arch_tag<Abi::isa>, ustorage(ch2), 0, k - static_cast<i32>(Ch1::size));
        }
        else {
            return meta::all_of([&] <class Chunk> (const Chunk& ch) raze_always_inline_lambda {
                constexpr auto size = Chunk::size;

                if (n >= size) {
                    n -= size;
                    k -= size;
                    return true;
                }

                if (k <= 0) return true;

                const auto end = k < size ? k : size;
                const auto r = is_contiguous_<Abi::isa, size, Value>(arch_tag<Abi::isa>, ustorage(ch), n, end);

                n = 0;
                k -= size;

                return r;
            }, x);
        }
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Checks if a range of lanes in a SIMD mask is entirely contiguous and `true`.
 *
 * Returns `true` if all lanes in the half-open range `[n, k)` are `true`.
 * Also accepts `algorithm::tail_mask_type` by delegating to its underlying mask.
 *
 * ### Declarations
 * ```cpp
 * // (1) Standard mask
 * template <simd_mask_type M>
 * bool operator()(const M& x, i32 n, i32 k) const noexcept;
 *
 * // (2) Tail mask
 * auto operator()(algorithm::tail_mask_type auto const& x, i32 n, i32 k) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `M` — The source SIMD mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input mask to inspect.
 * - `n` — The start index of the range (inclusive).
 * - `k` — The end index of the range (exclusive).
 *
 * ### Constraints
 * In debug builds, asserts that `0 <= n && n <= k && k <= M::size()`.
 *
 * ### Mask semantics
 * **Not supported.** Applying conditional masks via `operator[]` triggers a `static_assert`.
 *
 * ### Return value
 * `true` if all lanes in `[n, k)` are `true`, `false` otherwise.
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using Mask = raze::vx::simd_mask<int, raze::vx::fixed_abi<4>>;
 *
 *     const std::array<bool, 4> bits{false, true, true, false};
 *     const Mask m(bits.data());
 *
 *     std::cout << std::boolalpha
 *               << "[1, 3): " << raze::vx::is_contiguous(m, 1, 3) << '\n'
 *               << "[1, 4): " << raze::vx::is_contiguous(m, 1, 4) << '\n'
 *               << "[2, 2): " << raze::vx::is_contiguous(m, 2, 2) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * [1, 3): true
 * [1, 4): false
 * [2, 2): true
 * ```
 *
 * ### See also
 * - `raze::vx::first_n`
 * - `raze::vx::all_of`
*/
constexpr inline auto is_contiguous = options::functor<configurable_is_contiguous_t>;

__RAZE_VX_NAMESPACE_END
#endif
