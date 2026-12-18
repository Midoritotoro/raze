#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_XOR_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_XOR_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/bitwise/BitXor.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/MaskXor.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/bitwise/BitXor.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/MaskXor.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/bitwise/BitXor.h>
#  include <src/raze/vx/hw/ppc/mask/operations/MaskXor.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/bitwise/BitXor.h>
#  include <src/raze/vx/hw/riscv/mask/operations/MaskXor.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/bitwise/BitXor.h>
#  include <src/raze/vx/hw/wasm/mask/operations/MaskXor.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/bitwise/BitXor.h>
#  include <src/raze/vx/hw/x86/mask/operations/MaskXor.h>
#endif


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
        return options::dispatch_call(*this, x, y);
    }

    template <vla_simd_type T>
    raze_nodiscard raze_always_inline T operator()(vla_value_type_t<T> x, const T& y) const noexcept {
        return options::dispatch_call(*this, x, y);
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

    template <class A, class B>
        requires ((vla_simd_or_mask_type<A> || vla_simd_or_mask_type<B>) &&
                  !(simd_or_mask_type<A> || simd_or_mask_type<B>))
    static raze_always_inline auto deferred_call(auto opts, const A& x, const B& y) noexcept {
        using T = std::conditional_t<vla_simd_or_mask_type<A>, A, B>;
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
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise bitwise XOR of two SIMD vectors, masks, or scalars.
 *
 * Returns a value of type `T` where each lane is the bitwise XOR of the corresponding lanes in `x` and `y`.
 * Overloaded for fixed-size SIMD vectors (`simd`), SIMD masks (`simd_mask`), variable-length (VLA)
 * vectors and predicates, compatible scalar bitwise operands (including `bool`), and lazy expression nodes.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector/Mask-Vector/Mask
 * template <simd_or_mask_type T>
 * T operator()(const T& x, const T& y) const noexcept;
 *
 * // (2) Vector/Mask-Scalar
 * template <simd_or_mask_type T>
 * T operator()(const T& x, typename T::value_type y) const noexcept;
 *
 * // (3) Scalar-Vector/Mask
 * template <simd_or_mask_type T>
 * T operator()(typename T::value_type x, const T& y) const noexcept;
 *
 * // (4) VLA Vector/Mask-Vector/Mask (and scalar / bool broadcast overloads)
 * template <vla_simd_or_mask_type T>
 * T operator()(const T& x, const T& y) const noexcept;
 *
 * // (5) Scalar-Scalar
 * template <scalar_bitwise_type A, scalar_bitwise_type B>
 *     requires (compatible_scalar_bitwise<A, B>)
 * constexpr auto operator()(const A& x, const B& y) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `T` — The target SIMD vector, mask, or VLA type. Defines the lane count, element type, and ABI.
 * - `A`, `B` — Compatible scalar bitwise operand types (`bool`+`bool`, integral+integral, or matching floating-point types).
 *
 * ### Parameters
 * - `x` — The left operand (vector, mask, or scalar).
 * - `y` — The right operand (vector, mask, or scalar).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors, masks, and VLA;
 * `[cond]`, `[cond, alt]` for scalars).
 *
 * ### Return value
 * A value of type `T` (or common scalar type) with `r[i] == (x[i] ^ y[i])` for every selected lane.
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
 *     const V vx{0xFFu, 0x0Fu, 0xAAu, 0x55u};
 *     const V vy{0x0Fu, 0x0Fu, 0xFFu, 0x0Fu};
 *     const V alt{0x11u, 0x22u, 0x33u, 0x44u};
 *     const auto mask = vx > 0x60u;
 *
 *     const auto r1 = raze::vx::bit_xor(vx, vy);
 *     const auto r2 = raze::vx::bit_xor[mask](vx, vy);
 *     const auto r3 = raze::vx::bit_xor[mask, alt](vx, vy);
 *
 *     std::cout << std::hex;
 *     std::cout << "unmasked: ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r1[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "maskz   : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r2[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "merged  : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r3[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "scalar  : " << raze::vx::bit_xor[true, 0u](0x5Au, 0x3Cu)
 *               << ", " << raze::vx::bit_xor[false, 0x77u](0x5Au, 0x3Cu) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: f0 0 55 5a
 * maskz   : f0 0 55 0
 * merged  : f0 22 55 44
 * scalar  : 66, 77
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::bit_and`
 * - `raze::vx::bit_or`
*/
constexpr inline auto bit_xor = options::functor<configurable_xor_t>;

__RAZE_VX_NAMESPACE_END
#endif
