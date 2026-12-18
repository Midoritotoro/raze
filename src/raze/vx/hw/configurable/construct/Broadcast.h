#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_CONSTRUCT_BROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_CONSTRUCT_BROADCAST_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Construct.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/construct/Broadcast.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/construct/Broadcast.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/construct/Broadcast.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/construct/Broadcast.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/construct/Broadcast.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/construct/Broadcast.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class V>
    requires (simd_type<V> || vla_tag_type<V>)
struct configurable_broadcast_t {
    template <class Options>
    struct broadcast : options::conditional_callable<broadcast, Options> {
        template <arithmetic_type T>
        raze_nodiscard raze_always_inline auto operator()(T x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <arithmetic_type T>
            requires (vla_tag_type<V>)
        static raze_always_inline auto deferred_call(auto opts, T x) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Elem = tag_value_type_t<V>;
            using RawV = vla_raw_simd_t<Elem, vla_lmul_v<V>>;
            constexpr auto isa = target_isa();

            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    return broadcast_<isa, RawV>(arch_tag<isa>, static_cast<Elem>(x), condition.mask(), vla_cast_alt<RawV>(condition.alternative()));
                else
                    return broadcast_<isa, RawV>(arch_tag<isa>, static_cast<Elem>(x), condition.mask());
            }
            else {
                return broadcast_<isa, RawV>(arch_tag<isa>, static_cast<Elem>(x));
            }
        }

        template <arithmetic_type T>
            requires (simd_type<V>)
        static raze_always_inline auto deferred_call(auto opts, T x) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Abi = typename V::abi_type;

            V r;

            auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
                chunk = broadcast_<Abi::isa, typename Chunk::unwrapped_type>(arch_tag<Abi::isa>, static_cast<typename V::value_type>(x), ustorage<Args>(args)...);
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
 * @brief Broadcasts a scalar value to every lane of a SIMD vector.
 *
 * Returns a vector of type `V` where every element is set to the given scalar value `x`
 * (converted to the element type of `V`).
 *
 * ### Declarations
 * ```cpp
 * template <class V>
 *     requires (simd_type<V> || vla_tag_type<V>)
 * constexpr inline *unspecified* broadcast;
 *
 * // Call operator
 * template <arithmetic_type T>
 * auto operator()(T x) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD type (or VLA tag type). Defines the lane count, element type, and ABI.
 * - `T` — Scalar arithmetic type convertible to `V::value_type`.
 *
 * ### Parameters
 * - `x` — The scalar value to broadcast into all selected lanes.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics.
 *
 * ### Return value
 * A vector of type `V` with `r[i] == static_cast<typename V::value_type>(x)` for every selected lane.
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
 *     print_vec("unmasked", raze::vx::broadcast<V>(42));
 *     print_vec("maskz   ", raze::vx::broadcast<V>[m](42));
 *     print_vec("merged  ", raze::vx::broadcast<V>[m, src](42));
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: 42 42 42 42
 * maskz   : 0 0 42 42
 * merged  : 10 20 42 42
 * ```
 *
 * ### See also
 * - `raze::vx::zero`
 * - `raze::vx::all_bits`
 * - @ref mask_semantics
*/
template <class V>
    requires (simd_type<V> || vla_tag_type<V>)
constexpr inline auto broadcast = options::functor<configurable_broadcast_t<V>::template broadcast>;

__RAZE_VX_NAMESPACE_END
#endif
