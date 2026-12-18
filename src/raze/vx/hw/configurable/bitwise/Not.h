#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_NOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_NOT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/bitwise/BitNot.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/MaskNot.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/bitwise/BitNot.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/MaskNot.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/bitwise/BitNot.h>
#  include <src/raze/vx/hw/ppc/mask/operations/MaskNot.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/bitwise/BitNot.h>
#  include <src/raze/vx/hw/riscv/mask/operations/MaskNot.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/bitwise/BitNot.h>
#  include <src/raze/vx/hw/wasm/mask/operations/MaskNot.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/bitwise/BitNot.h>
#  include <src/raze/vx/hw/x86/mask/operations/MaskNot.h>
#endif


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
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise bitwise NOT of a SIMD vector, mask, or scalar.
 *
 * Returns a value of type `T` where each lane is the bitwise NOT of the corresponding lane in `x`.
 * Overloaded for fixed-size SIMD vectors (`simd`), SIMD masks (`simd_mask`), variable-length (VLA)
 * vectors and predicates, scalar bitwise operands (including `bool`, returning `!x`), and lazy expression nodes.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector or Mask
 * template <simd_or_mask_type T>
 * T operator()(const T& x) const noexcept;
 *
 * // (2) VLA Vector, Mask, or Predicate
 * template <vla_simd_or_mask_type T>
 * T operator()(const T& x) const noexcept;
 * template <vla_pred_type P>
 * auto operator()(const P& x) const noexcept;
 *
 * // (3) Scalar
 * template <scalar_bitwise_type T>
 * constexpr T operator()(const T& x) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `T` — The target SIMD vector, mask, VLA, or scalar bitwise type.
 * - `P` — Variable-length predicate type.
 *
 * ### Parameters
 * - `x` — The input vector, mask, or scalar.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors, masks, and VLA;
 * `[cond]`, `[cond, alt]` for scalars).
 *
 * ### Return value
 * A value of type `T` with `r[i] == ~x[i]` (or `!x` for `bool`) for every selected lane.
 *
 * ### Example
 * ```cpp
 * #include <cstdint>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<std::uint32_t, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{0u, 0x0Fu, 0xFFFFFF00u, 0xFFFFFFFFu};
 *     const V alt{1u, 2u, 3u, 4u};
 *     const auto mask = vx > 0xFFu;
 *
 *     const auto r1 = raze::vx::bit_not(vx);
 *     const auto r2 = raze::vx::bit_not[mask](vx);
 *     const auto r3 = raze::vx::bit_not[mask, alt](vx);
 *
 *     std::cout << std::hex;
 *     std::cout << "unmasked: ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r1[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "maskz   : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r2[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "merged  : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r3[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "scalar  : " << raze::vx::bit_not[true, 0u](0xFFFFFF00u)
 *               << ", " << raze::vx::bit_not[false, 0x77u](0xFFFFFF00u) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: ffffffff fffffff0 ff 0
 * maskz   : 0 0 ff 0
 * merged  : 1 2 ff 0
 * scalar  : ff, 77
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::bit_andnot`
 * - `raze::vx::bit_notand`
*/
constexpr inline auto bit_not = options::functor<configurable_not_t>;

__RAZE_VX_NAMESPACE_END
#endif
