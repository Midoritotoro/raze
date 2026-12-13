#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_NOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_NOT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/arm/neon/bitwise/BitNot.h>
#include <src/raze/vx/hw/arm/sve/bitwise/BitNot.h>
#include <src/raze/vx/hw/ppc/bitwise/BitNot.h>
#include <src/raze/vx/hw/riscv/bitwise/BitNot.h>
#include <src/raze/vx/hw/wasm/bitwise/BitNot.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/x86/bitwise/BitNot.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskNot.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_not_t: options::conditional_callable<configurable_not_t, Options> {
    RAZE_LAZY_UNARY_OP(bit_not_op)

    template <scalar_bitwise_type T>
    raze_nodiscard raze_always_inline constexpr T operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <scalar_bitwise_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return apply_scalar_bitwise_unary(x, [](auto a) raze_always_inline_lambda { return static_cast<decltype(a)>(~a); });
        });
    }

    template <vla_simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vla_pred_type P>
    raze_nodiscard raze_always_inline auto operator()(const P& x) const noexcept {
        return options::dispatch_call(*this, vla_to_raw_mask(x));
    }

    template <vla_simd_or_mask_type T>
    static raze_always_inline T deferred_call(auto opts, const T& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        constexpr auto isa = target_isa();
        if constexpr (vla_mask_type<T>) {
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                using CondT = std::remove_cvref_t<decltype(condition.mask())>;
                using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<T>>, vla_value_type_t<T>,
                    std::conditional_t<!std::is_void_v<vla_value_type_t<CondT>>, vla_value_type_t<CondT>, u8>>;
                if constexpr (Mask::has_alternative)
                    return mask_not_<isa, 0, Elem>(arch_tag<isa>, x, condition.mask(), vla_cast_mask_alt<T, Elem>(condition.alternative()));
                else
                    return mask_not_<isa, 0, Elem>(arch_tag<isa>, x, condition.mask());
            }
            else {
                using Elem = std::conditional_t<!std::is_void_v<vla_value_type_t<T>>, vla_value_type_t<T>, u8>;
                return mask_not_<isa, 0, Elem>(arch_tag<isa>, x);
            }
        }
        else {
            using Elem = vla_value_type_t<T>;
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    return bit_not_<isa, Elem>(arch_tag<isa>, x, condition.mask(), vla_cast_alt<T>(condition.alternative()));
                else
                    return bit_not_<isa, Elem>(arch_tag<isa>, x, condition.mask());
            }
            else {
                return bit_not_<isa, Elem>(arch_tag<isa>, x);
            }
        }
    }

    template <simd_or_mask_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <simd_or_mask_type T>
    static raze_always_inline auto deferred_call(auto opts, const T& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename T::value_type;
        using Abi = typename T::abi_type;

        T r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            if constexpr (simd_mask_type<T>) chunk = mask_not_<Abi::isa, Chunk::size, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
            else chunk = bit_not_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage<Args>(args)...);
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

/**
 * @ingroup raze_vx_bitwise
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise bitwise NOT of a SIMD vector or mask.
 *
 * Returns a value of type `T` where each lane is the bitwise NOT
 * of the corresponding lane in `x`.
 * This operation is overloaded for both standard SIMD vectors (`simd`) and masks (`simd_mask`).
 *
 * ### Declarations
 * ```cpp
 * template <simd_or_mask_type T>
 * T operator()(const T& x) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `T` — The target SIMD vector or mask type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input vector or mask.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
 *
 * ### Return value
 * A value of type `T` with `r[i] == ~x[i]` for every selected lane.
*/
constexpr inline auto bit_not = options::functor<configurable_not_t>;

__RAZE_VX_NAMESPACE_END
#endif
