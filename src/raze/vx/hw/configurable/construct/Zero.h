#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_CONSTRUCT_ZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_CONSTRUCT_ZERO_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Construct.h>
#include <src/raze/vx/hw/arm/neon/construct/Zero.h>
#include <src/raze/vx/hw/arm/sve/construct/Zero.h>
#include <src/raze/vx/hw/ppc/construct/Zero.h>
#include <src/raze/vx/hw/riscv/construct/Zero.h>
#include <src/raze/vx/hw/wasm/construct/Zero.h>
#include <src/raze/vx/hw/x86/construct/Zero.h>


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
 * @memberof raze::vx
 * @hideinitializer
 * @brief Produces a SIMD vector with every bit set to `0`.
 *
 * Returns a vector of type `V` where every lane is initialized to `0`.
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V>
 * constexpr inline *unspecified* zero;
 * ```
 *
 * ### Template Parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics :
 *
 * ### Return value
 * A vector of type `V` with `r[i] == 0` for every selected lane.
 *
 * ### Example
 * ```cpp
 * using V = raze::vx::simd<int>;
 *
 * auto z1 = raze::vx::zero<V>();           // [0, 0, ...]
 * auto z2 = raze::vx::zero<V>[m]();        // [0, 0, ...] (same as unmasked)
 * auto z3 = raze::vx::zero<V>[m, src]();   // [0 or src[i]]
 * ```
*/
template <class V>
    requires (simd_type<V> || vla_tag_type<V>)
constexpr inline auto zero = options::functor<configurable_zero_t<V>::template zero>;

__RAZE_VX_NAMESPACE_END
#endif
