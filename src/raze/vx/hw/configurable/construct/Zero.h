#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_CONSTRUCT_ZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_CONSTRUCT_ZERO_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Construct.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/construct/Zero.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/construct/Zero.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/construct/Zero.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/construct/Zero.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/construct/Zero.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/construct/Zero.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class V>
    requires (simd_type<V> || vla_tag_type<V>)
struct configurable_zero_t {
    template <class Options>
    struct zero: options::conditional_callable<zero, Options> {
        raze_nodiscard raze_always_inline auto operator()() const noexcept {
            return options::dispatch_call(*this);
        }

        static raze_always_inline auto deferred_call(auto opts) noexcept
            requires (vla_tag_type<V>)
        {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Elem = tag_value_type_t<V>;
            using RawV = vla_raw_simd_t<Elem>;
            constexpr auto isa = target_isa();

            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    return zero_<isa, RawV, Elem>(arch_tag<isa>, condition.mask(), vla_cast_alt<RawV>(condition.alternative()));
                else
                    return zero_<isa, RawV, Elem>(arch_tag<isa>, condition.mask());
            }
            else {
                return zero_<isa, RawV, Elem>(arch_tag<isa>);
            }
        }

        static raze_always_inline auto deferred_call(auto opts) noexcept
            requires (simd_type<V>)
        {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Value = typename V::value_type;
            using Abi = typename V::abi_type;

            V r;

            auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
                chunk = zero_<Abi::isa, typename Chunk::unwrapped_type, Value>(arch_tag<Abi::isa>, ustorage<Args>(args)...);
            };

            if constexpr (options::complete_mask<Mask>) {
                auto condition = opts[options::condition_key];

                if constexpr (Mask::has_alternative)
                    meta::for_each(chunk_op, r, condition.mask(), condition.alternative());
                else
                    meta::for_each(chunk_op, r, condition.mask());
            }
            else {
                meta::for_each(chunk_op, r);
            }

            return r;
        }
    };
};

/**
 * @ingroup raze_vx_construct
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Produces a SIMD vector with every bit set to `0`.
 *
 * Returns a vector of type `V` where every lane is initialized to `0`.
 *
 * ### Declarations
 * ```cpp
 * template <class V>
 *     requires (simd_type<V> || vla_tag_type<V>)
 * constexpr inline *unspecified* zero;
 *
 * // Call operator
 * V operator()() const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD type (or VLA tag type). Defines the lane count, element type, and ABI.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics.
 * - `[m]` — Sets selected lanes to `0` and zero-fills unselected lanes (identical to unmasked `zero<V>()`).
 * - `[m, src]` / `[m][src]` — Sets selected lanes to `0` and preserves `src[i]` where `m[i]` is `false`.
 *
 * ### Return value
 * A vector of type `V` with `r[i] == 0` for every selected lane.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * void print_vec(const char* label, const auto& v) {
 *     std::cout << label << ": ";
 *     for (int i = 0; i < v.size(); ++i) std::cout << v[i] << (i + 1 < v.size() ? ' ' : '\n');
 * }
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V src{10, 20, 30, 40};
 *     const auto m = (src > 20); // [false, false, true, true]
 *
 *     print_vec("zero  ", raze::vx::zero<V>());
 *     print_vec("maskz ", raze::vx::zero<V>[m]());
 *     print_vec("merged", raze::vx::zero<V>[m, src]());
 * }
 * ```
 *
 * Possible output:
 * ```text
 * zero  : 0 0 0 0
 * maskz : 0 0 0 0
 * merged: 10 20 0 0
 * ```
 *
 * ### See also
 * - `raze::vx::all_bits`
 * - `raze::vx::broadcast`
 * - @ref mask_semantics
*/
template <class V>
    requires (simd_type<V> || vla_tag_type<V>)
constexpr inline auto zero = options::functor<configurable_zero_t<V>::template zero>;

__RAZE_VX_NAMESPACE_END
#endif
