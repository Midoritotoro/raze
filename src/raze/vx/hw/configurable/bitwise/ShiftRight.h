#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_SHIFTRIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_SHIFTRIGHT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/bitwise/RightShift.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/bitwise/RightShift.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/bitwise/RightShift.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/bitwise/RightShift.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/bitwise/RightShift.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/bitwise/RightShift.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_shr_t: options::conditional_callable<configurable_shr_t, Options> {
    using expr_op = ::raze::meta::expr_ops::shr_op;
    template <::raze::meta::expr_node E>
    raze_nodiscard raze_always_inline constexpr auto operator()(const E& x, u32 shift) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x, shift);
    }

    template <scalar_arithmetic_type T>
    raze_nodiscard raze_always_inline constexpr T operator()(const T& x, u32 shift) const noexcept {
        return options::dispatch_call(*this, x, shift);
    }

    template <scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, u32 shift) noexcept {
        return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return cpu_shr_elem(x, shift);
        });
    }

    template <class V>
        requires (simd_type<V> || vla_simd_type<V>)
    raze_nodiscard raze_always_inline V operator()(const V& x, u32 shift) const noexcept {
        return options::dispatch_call(*this, x, shift);
    }

    template <vla_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x, u32 shift) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return right_shift_<isa, Elem>(arch_tag<isa>, x, shift, condition.mask(), vla_cast_alt<V>(condition.alternative()));
            else
                return right_shift_<isa, Elem>(arch_tag<isa>, x, shift, condition.mask());
        }
        else {
            return right_shift_<isa, Elem>(arch_tag<isa>, x, shift);
        }
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, u32 shift) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Abi = typename V::abi_type;
        using Value = typename V::value_type;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = right_shift_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), shift, ustorage<Args>(args)...);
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
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise bitwise right shift of a SIMD vector or scalar.
 *
 * Shifts every lane right by `shift` bits: `r[i] = x[i] >> shift`.
 * Also supports variable-length (VLA) SIMD vectors, scalar arithmetic operands (excluding `bool`),
 * and lazy expression nodes.
 *
 * **Semantics:**
 * - Unsigned `value_type`: logical shift.
 * - Signed `value_type`: arithmetic shift (sign-extending).
 * - If `shift >= bit_width(value_type)`, the result is zero (unsigned) or
 *   sign-extended (`-1` or `0` for signed).
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector or VLA Vector
 * template <class V>
 *     requires (simd_type<V> || vla_simd_type<V>)
 * V operator()(const V& x, u32 shift) const noexcept;
 *
 * // (2) Scalar
 * template <scalar_arithmetic_type T>
 * constexpr T operator()(const T& x, u32 shift) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD (or VLA SIMD) type. Defines the lane count, element type, and ABI.
 * - `T` — Scalar arithmetic operand type (excluding `bool`).
 *
 * ### Parameters
 * - `x` — The input vector or scalar.
 * - `shift` — Per-lane shift amount (uniform across all lanes).
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics (`[m]`, `[m, src]` for vectors and VLA;
 * `[cond]`, `[cond, alt]` for scalars).
 *
 * ### Return value
 * A value of type `V` (or `T` for scalar calls) with `r[i] == (x[i] >> shift)` for every selected lane.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{16, -16, 32, -32};
 *     const V alt{99, 98, 97, 96};
 *     const auto mask = vx > 0;
 *
 *     const auto r1 = raze::vx::bit_shr(vx, 2);
 *     const auto r2 = raze::vx::bit_shr[mask](vx, 2);
 *     const auto r3 = raze::vx::bit_shr[mask, alt](vx, 2);
 *
 *     std::cout << "unmasked: ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r1[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "maskz   : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r2[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "merged  : ";
 *     for (int i = 0; i < V::size(); ++i) std::cout << r3[i] << (i + 1 < V::size() ? ' ' : '\n');
 *     std::cout << "scalar  : " << raze::vx::bit_shr[true, 0](-16, 2u)
 *               << ", " << raze::vx::bit_shr[false, 99](-16, 2u) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked: 4 -4 8 -8
 * maskz   : 4 0 8 0
 * merged  : 4 98 8 96
 * scalar  : -4, 99
 * ```
 *
 * ### See also
 * - @ref mask_semantics
 * - `raze::vx::bit_shl`
*/
constexpr inline auto bit_shr = options::functor<configurable_shr_t>;

__RAZE_VX_NAMESPACE_END
#endif
