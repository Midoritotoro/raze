#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_CONSTRUCT_BROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_CONSTRUCT_BROADCAST_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Construct.h>
#include <src/raze/vx/hw/arm/neon/construct/Broadcast.h>
#include <src/raze/vx/hw/arm/sve/construct/Broadcast.h>
#include <src/raze/vx/hw/ppc/construct/Broadcast.h>
#include <src/raze/vx/hw/riscv/construct/Broadcast.h>
#include <src/raze/vx/hw/wasm/construct/Broadcast.h>
#include <src/raze/vx/hw/x86/construct/Broadcast.h>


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
            using RawV = vla_raw_simd_t<Elem>;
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
 * @memberof raze::vx
 * @hideinitializer
 * @brief Broadcasts a scalar value to every lane of a SIMD vector.
 *
 * Returns a vector of type `V` where every element is set to the given scalar value `x`.
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V>
 * constexpr inline *unspecified* broadcast;
 * ```
 *
 * ### Template Parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The scalar value to broadcast into all selected lanes.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
 *
 * ### Return value
 * A vector of type `V` with `r[i] == x` for every selected lane.
 *
 * ### Example
 * ```cpp
 * using V = raze::vx::simd<int>;
 *
 * auto b1 = raze::vx::broadcast<V>(42);           // [42, 42, ...]
 * auto b2 = raze::vx::broadcast<V>[m](42);        // [42 or 0]
 * auto b3 = raze::vx::broadcast<V>[m, src](42);   // [42 or src[i]]
 * ```
*/
template <class V>
    requires (simd_type<V> || vla_tag_type<V>)
constexpr inline auto broadcast = options::functor<configurable_broadcast_t<V>::template broadcast>;

__RAZE_VX_NAMESPACE_END
#endif
