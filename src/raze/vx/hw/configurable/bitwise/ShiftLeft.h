#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_SHIFTLEFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_SHIFTLEFT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/vla/VlaOps.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/arm/neon/bitwise/LeftShift.h>
#include <src/raze/vx/hw/arm/sve/bitwise/LeftShift.h>
#include <src/raze/vx/hw/ppc/bitwise/LeftShift.h>
#include <src/raze/vx/hw/riscv/bitwise/LeftShift.h>
#include <src/raze/vx/hw/wasm/bitwise/LeftShift.h>
#include <src/raze/vx/hw/x86/bitwise/LeftShift.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_shl_t: options::conditional_callable<configurable_shl_t, Options> {
    using expr_op = ::raze::meta::expr_ops::shl_op;
    template <::raze::meta::expr_node E>
    raze_nodiscard raze_always_inline constexpr auto operator()(const E& x, u32 shift) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x, shift);
    }

    template <class V>
        requires (simd_type<V> || vla_simd_type<V>)
    raze_nodiscard raze_always_inline V operator()(const V& x, u32 shift) const noexcept {
        return options::dispatch_call(*this, x, shift);
    }

    template <vla_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x, u32 shift) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        const V r = vla_shl_u(x, shift);
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vla_select_impl(condition.mask(), r, vla_reinterpret<vla_value_type_t<V>>(condition.alternative()));
            else
                return vla_selectz_impl(condition.mask(), r);
        }
        return r;
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, u32 shift) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Abi = typename V::abi_type;
        using Value = typename V::value_type;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = left_shift_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), shift, ustorage<Args>(args)...);
        };

        V r = x;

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

/**
 * @ingroup raze_vx_bitwise
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise bitwise left shift of a SIMD vector.
 *
 * Shifts every lane left by `shift` bits: `out[i] = x[i] << shift`.
 *
 * **Semantics:**
 * - Logical shift for all element types.
 * - If `shift >= bit_width(value_type)`, every lane becomes zero.
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V>
 * V operator()(const V& x, u32 shift) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input vector.
 * - `shift` — Per-lane shift amount (uniform across all lanes).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
 *
 * ### Return value
 * A vector of type `V` with `r[i] == x[i] << shift` for every selected lane.
*/
constexpr inline auto bit_shl = options::functor<configurable_shl_t>;

__RAZE_VX_NAMESPACE_END
#endif
