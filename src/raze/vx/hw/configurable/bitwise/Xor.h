#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_XOR_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_XOR_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/arm/neon/bitwise/BitXor.h>
#include <src/raze/vx/hw/arm/sve/bitwise/BitXor.h>
#include <src/raze/vx/hw/ppc/bitwise/BitXor.h>
#include <src/raze/vx/hw/riscv/bitwise/BitXor.h>
#include <src/raze/vx/hw/wasm/bitwise/BitXor.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/x86/bitwise/BitXor.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskXor.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_xor_t: options::conditional_callable<configurable_xor_t, Options> {
    RAZE_LAZY_BINARY_OP(bit_xor_op)

    template <scalar_bitwise_type A, scalar_bitwise_type B>
        requires (compatible_scalar_bitwise<A, B>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
        using T = std::conditional_t<std::same_as<A, bool>, bool, std::common_type_t<A, B>>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
    }

    template <scalar_bitwise_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return apply_scalar_bitwise_bin(x, y, [](auto a, auto b) raze_always_inline_lambda { return a ^ b; });
        });
    }

    template <vla_simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, const T& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, vla_value_type_t<T> y) const noexcept {
        if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, Options>>)
            return bit_xor_<target_isa(), vla_value_type_t<T>>(arch_tag<target_isa()>, x, y);
        else
            return options::dispatch_call(*this, x, broadcast_<target_isa(), T>(arch_tag<target_isa()>, y));
    }

    template <vla_simd_type T>
    raze_nodiscard raze_always_inline T operator()(vla_value_type_t<T> x, const T& y) const noexcept {
        if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, Options>>)
            return bit_xor_<target_isa(), vla_value_type_t<T>>(arch_tag<target_isa()>, x, y);
        else
            return options::dispatch_call(*this, broadcast_<target_isa(), T>(arch_tag<target_isa()>, x), y);
    }

    template <vla_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x, bool y) const noexcept {
        using Elem = std::conditional_t<std::is_void_v<vla_value_type_t<T>>, u8, vla_value_type_t<T>>;
        return options::dispatch_call(*this, x, mask_broadcast_<target_isa(), 0, T, Elem>(arch_tag<target_isa()>, y));
    }

    template <vla_mask_type T>
    raze_nodiscard raze_always_inline T operator()(bool x, const T& y) const noexcept {
        using Elem = std::conditional_t<std::is_void_v<vla_value_type_t<T>>, u8, vla_value_type_t<T>>;
        return options::dispatch_call(*this, mask_broadcast_<target_isa(), 0, T, Elem>(arch_tag<target_isa()>, x), y);
    }

    template <vla_mask_or_pred_type A, vla_mask_or_pred_type B>
        requires (vla_pred_type<A> || vla_pred_type<B>) && (!vla_mask_type<A> || !vla_mask_type<B>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y) const noexcept {
        return options::dispatch_call(*this, vla_to_raw_mask(x), vla_to_raw_mask(y));
    }

    template <vla_pred_type P>
    raze_nodiscard raze_always_inline auto operator()(const P& x, bool y) const noexcept {
        const auto m = vla_to_raw_mask(x);
        return options::dispatch_call(*this, m, mask_broadcast_<target_isa(), 0, decltype(m), typename P::value_type>(arch_tag<target_isa()>, y));
    }

    template <vla_pred_type P>
    raze_nodiscard raze_always_inline auto operator()(bool x, const P& y) const noexcept {
        const auto m = vla_to_raw_mask(y);
        return options::dispatch_call(*this, mask_broadcast_<target_isa(), 0, decltype(m), typename P::value_type>(arch_tag<target_isa()>, x), m);
    }

    template <vla_simd_or_mask_type T>
    static raze_always_inline T deferred_call(auto opts, const T& x, const T& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();
        if constexpr (vla_mask_type<T>) {
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                using CondT = std::remove_cvref_t<decltype(condition.mask())>;
                using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<T>>, vla_value_type_t<T>,
                    std::conditional_t<!std::is_void_v<vla_value_type_t<CondT>>, vla_value_type_t<CondT>, u8>>;
                if constexpr (Mask::has_alternative)
                    return mask_xor_<isa, Elem>(arch_tag<isa>, x, y, condition.mask(), vla_cast_mask_alt<T, Elem>(condition.alternative()));
                else
                    return mask_xor_<isa, Elem>(arch_tag<isa>, x, y, condition.mask());
            }
            else {
                using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<T>>, vla_value_type_t<T>, u8>;
                return mask_xor_<isa, Elem>(arch_tag<isa>, x, y);
            }
        }
        else {
            using Elem = vla_value_type_t<T>;
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    return bit_xor_<isa, Elem>(arch_tag<isa>, x, y, condition.mask(), vla_cast_alt<T>(condition.alternative()));
                else
                    return bit_xor_<isa, Elem>(arch_tag<isa>, x, y, condition.mask());
            }
            else {
                return bit_xor_<isa, Elem>(arch_tag<isa>, x, y);
            }
        }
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
            if constexpr (simd_mask_type<T>) chunk = mask_xor_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
            else chunk = bit_xor_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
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
 * @brief Computes the element-wise bitwise XOR of two SIMD vectors or masks.
 *
 * Returns a value of type `T` where each lane is the bitwise XOR of the corresponding lanes in `x` and `y`.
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
 * A value of type `T` with `r[i] == x[i] ^ y[i]` for every selected lane.
*/
constexpr inline auto bit_xor = options::functor<configurable_xor_t>;

__RAZE_VX_NAMESPACE_END
#endif
