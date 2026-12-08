#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_AND_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_AND_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/vla/VlaOps.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/arm/neon/bitwise/BitAnd.h>
#include <src/raze/vx/hw/arm/sve/bitwise/BitAnd.h>
#include <src/raze/vx/hw/ppc/bitwise/BitAnd.h>
#include <src/raze/vx/hw/riscv/bitwise/BitAnd.h>
#include <src/raze/vx/hw/wasm/bitwise/BitAnd.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/x86/bitwise/BitAnd.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAnd.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_and_t: options::conditional_callable<configurable_and_t, Options> {
    RAZE_LAZY_BINARY_OP(bit_and_op)

    template <vla_simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, const T& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, vla_value_type_t<T> y) const noexcept {
        if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, Options>>)
            return vla_bin_vs<vla_bin_kind::bit_and>(x, y);
        else
            return options::dispatch_call(*this, x, vla_broadcast<vla_value_type_t<T>>(y));
    }

    template <vla_simd_type T>
    raze_nodiscard raze_always_inline T operator()(vla_value_type_t<T> x, const T& y) const noexcept {
        if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, Options>>)
            return vla_bin_sv<vla_bin_kind::bit_and>(x, y);
        else
            return options::dispatch_call(*this, vla_broadcast<vla_value_type_t<T>>(x), y);
    }

    template <vla_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, bool y) const noexcept {
        return options::dispatch_call(*this, x, vla_mask_broadcast<T>(y));
    }

    template <vla_mask_type T>
    raze_nodiscard raze_always_inline T operator()(bool x, const T& y) const noexcept {
        return options::dispatch_call(*this, vla_mask_broadcast<T>(x), y);
    }

    template <vla_mask_or_pred_type A, vla_mask_or_pred_type B>
        requires (vla_pred_type<A> || vla_pred_type<B>) && (!vla_mask_type<A> || !vla_mask_type<B>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y) const noexcept {
        return options::dispatch_call(*this, vla_to_raw_mask(x), vla_to_raw_mask(y));
    }

    template <vla_pred_type P>
    raze_nodiscard raze_always_inline auto operator()(const P& x, bool y) const noexcept {
        const auto m = vla_to_raw_mask(x);
        return options::dispatch_call(*this, m, vla_mask_broadcast<decltype(m)>(y));
    }

    template <vla_pred_type P>
    raze_nodiscard raze_always_inline auto operator()(bool x, const P& y) const noexcept {
        const auto m = vla_to_raw_mask(y);
        return options::dispatch_call(*this, vla_mask_broadcast<decltype(m)>(x), m);
    }

    template <vla_simd_or_mask_type T>
    static raze_always_inline T deferred_call(auto opts, const T& x, const T& y) noexcept {
        if constexpr (vla_mask_type<T>) return vla_apply_mask_bin<vla_bin_kind::bit_and, Options>(opts, x, y);
        else                            return vla_apply_bin<vla_bin_kind::bit_and, Options>(opts, x, y);
    }

    template <simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, const T& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, typename T::value_type y) const noexcept {
        return options::dispatch_call(*this, x, T(y));
    }
        
    template <simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(typename T::value_type x, const T& y) const noexcept {
        return options::dispatch_call(*this, T(x), y);
    }

    template <simd_or_mask_type T>
    static raze_always_inline auto deferred_call(auto opts, const T& x, const T& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename T::value_type;
        using Abi = typename T::abi_type;

        T r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            if constexpr (simd_mask_type<T>) chunk = mask_and_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
            else chunk = bit_and_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, y, condition.mask(), condition.alternative());
            else
                meta::for_each(chunk_op, r, y, condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, y);
        }

        return r;
    }
};

/**
 * @ingroup raze_vx_bitwise
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise bitwise AND of two SIMD vectors or masks.
 *
 * Returns a value of type `T` where each lane is the bitwise AND of the corresponding lanes in `x` and `y`.
 * This operation is overloaded for both standard SIMD vectors (`simd`) and masks (`simd_mask`).
 *
 * ### Declarations
 * ```cpp
 * // (1) Type-Type
 * template <simd_or_mask_type T>
 * T operator()(const T& x, const T& y) const noexcept;
 *
 * // (2) Type-Scalar
 * template <simd_or_mask_type T>
 * T operator()(const T& x, typename T::value_type y) const noexcept;
 *
 * // (3) Scalar-Type
 * template <simd_or_mask_type T>
 * T operator()(typename T::value_type x, const T& y) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `T` — The target SIMD vector or mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The left operand (vector/mask or scalar).
 * - `y` — The right operand (vector/mask or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
 *
 * ### Return value
 * A value of type `T` with `r[i] == x[i] & y[i]` for every selected lane.
*/
constexpr inline auto bit_and = options::functor<configurable_and_t>;

__RAZE_VX_NAMESPACE_END
#endif
