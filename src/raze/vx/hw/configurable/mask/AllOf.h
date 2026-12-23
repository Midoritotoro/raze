#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_ALLOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MASK_ALLOF_H_
#include <src/raze/meta/tuple/algorithm/AllOf.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/mask/operations/AllOf.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/mask/operations/AllOf.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/mask/operations/AllOf.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/mask/operations/AllOf.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/mask/operations/AllOf.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/AllOf.h>
#endif

#include <src/raze/algorithm/TailMask.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_all_of_t: options::conditional_callable<configurable_all_of_t, Options> {
    template <vla_mask_or_pred_type V>
    raze_nodiscard raze_always_inline bool operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vla_mask_or_pred_type V>
    static raze_always_inline bool deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");
            const auto& condition = opts[options::condition_key];
            using CondT = std::remove_cvref_t<decltype(condition.mask())>;
            using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<V>>, vla_value_type_t<V>,
                std::conditional_t<!std::is_void_v<vla_value_type_t<CondT>>, vla_value_type_t<CondT>, u8>>;
            return all_of_<isa, 0, Elem>(arch_tag<isa>, x, condition.mask());
        }
        else {
            using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<V>>, vla_value_type_t<V>, u8>;
            return all_of_<isa, 0, Elem>(arch_tag<isa>, x);
        }
    }

    template <simd_mask_type V>
    raze_nodiscard raze_always_inline bool operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    raze_nodiscard raze_always_inline auto operator()(algorithm::tail_mask_type auto const& x) const noexcept {
        return (*this)(x());
    }

    template <simd_mask_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        auto chunk_op = [&] <class Chunk, class ... Args> (const Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            return all_of_<Abi::isa, Chunk::size, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            static_assert(!Mask::has_alternative, "Not supported. ");

            auto condition = opts[options::condition_key];
            return meta::all_of(chunk_op, x, condition.mask());
        }
        else {
            return meta::all_of(chunk_op, x);
        }
    }
};

/**
 * @ingroup raze_vx_mask_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Checks if all active lanes of a SIMD mask are `true`.
 *
 * Returns `true` if every active lane in the input mask `x` evaluates to `true`.
 * If no lanes are active, the result is `true`.
 * Also accepts `algorithm::tail_mask_type` by delegating to its underlying mask.
 *
 * ### Declarations
 * ```cpp
 * // (1) Standard mask
 * template <simd_mask_type V>
 * bool operator()(const V& x) const noexcept;
 *
 * // (2) Tail mask
 * auto operator()(algorithm::tail_mask_type auto const& x) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The source SIMD mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input mask to inspect.
 *
 * ### Mask semantics
 * Supports **only** the maskz form (`[m]`). If a control mask is provided, only lanes where `m[i]` is `true`
 * are checked against `x`.
 *
 * **Merge semantics (`[m, src]` / `[m][src]`) are not supported** (triggers a `static_assert`).
 *
 * ### Return value
 * `true` if all active lanes are `true`, `false` otherwise.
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
 *     const std::array<bool, 4> b1{true, true, true, true};
 *     const std::array<bool, 4> b2{true, false, true, false};
 *     const Mask m1(b1.data());
 *     const Mask m2(b2.data());
 *     const Mask ctrl(b2.data());
 *
 *     std::cout << std::boolalpha
 *               << "all_of(m1)      : " << raze::vx::all_of(m1) << '\n'
 *               << "all_of(m2)      : " << raze::vx::all_of(m2) << '\n'
 *               << "all_of[ctrl](m2): " << raze::vx::all_of[ctrl](m2) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * all_of(m1)      : true
 * all_of(m2)      : false
 * all_of[ctrl](m2): true
 * ```
 *
 * ### See also
 * - `raze::vx::any_of`
 * - `raze::vx::none_of`
 * - `raze::vx::count_set`
 * - @ref mask_semantics
*/
constexpr inline auto all_of = options::functor<configurable_all_of_t>;

__RAZE_VX_NAMESPACE_END
#endif
