#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/vla/VlaOps.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/arm/neon/bitwise/Ternarylogic.h>
#include <src/raze/vx/hw/arm/sve/bitwise/Ternarylogic.h>
#include <src/raze/vx/hw/ppc/bitwise/Ternarylogic.h>
#include <src/raze/vx/hw/riscv/bitwise/Ternarylogic.h>
#include <src/raze/vx/hw/wasm/bitwise/Ternarylogic.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskTernarylogic.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskTernarylogic.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskTernarylogic.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskTernarylogic.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskTernarylogic.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/x86/bitwise/Ternarylogic.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskTernarylogic.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_ternarylogic_t: options::conditional_callable<configurable_ternarylogic_t, Options> {
    template <class A, class B, class C, u8 Op>
        requires (::raze::meta::any_expr_node_v<A, B, C> &&
            !::raze::vx::simd_or_mask_type<A> &&
            !::raze::vx::simd_or_mask_type<B> &&
            !::raze::vx::simd_or_mask_type<C> &&
            !::raze::vx::vla_simd_or_mask_type<A> &&
            !::raze::vx::vla_simd_or_mask_type<B> &&
            !::raze::vx::vla_simd_or_mask_type<C>)
        raze_nodiscard raze_always_inline constexpr auto operator()(
            const A& x, const B& y, const C& z, std::integral_constant<u8, Op>) const noexcept
    {
        return ::raze::meta::make_expr<::raze::meta::expr_ops::ternarylogic_op<Op>>(x, y, z);
    }

    template <vla_simd_or_mask_type T, u8 Op>
    raze_nodiscard raze_always_inline T operator()(
        const T& x, const T& y, const T& z, std::integral_constant<u8, Op> op) const noexcept
    {
        return options::dispatch_call(*this, x, y, z, op);
    }

    template <vla_simd_or_mask_type T, u8 Op>
    static raze_always_inline T deferred_call(
        auto opts, const T& x, const T& y, const T& z, std::integral_constant<u8, Op> op) noexcept
    {
        using Mask = options::fetch_t<options::condition_key, Options>;

        auto eval = [&]() raze_always_inline_lambda -> T {
            if constexpr (vla_mask_type<T>) {
                return ternarylogic_emulated_(
                    x, y, z, op,
                    [](const T& a, const T& b) raze_always_inline_lambda { return vla_mask_or_impl(a, b); },
                    [](const T& a, const T& b) raze_always_inline_lambda { return vla_mask_xor_impl(a, b); },
                    [](const T& a, const T& b) raze_always_inline_lambda { return vla_mask_and_impl(a, b); },
                    [](const T& a, const T& b) raze_always_inline_lambda { return vla_mask_andnot_impl(a, b); },
                    [](const T& a) raze_always_inline_lambda { return vla_mask_not_impl(a); },
                    []() raze_always_inline_lambda { return vla_mask_broadcast<T>(false); });
            }
            else {
                using Elem = vla_value_type_t<T>;
                return ternarylogic_emulated_(
                    x, y, z, op,
                    [](const T& a, const T& b) raze_always_inline_lambda { return vla_bin_vv<vla_bin_kind::bit_or>(a, b); },
                    [](const T& a, const T& b) raze_always_inline_lambda { return vla_bin_vv<vla_bin_kind::bit_xor>(a, b); },
                    [](const T& a, const T& b) raze_always_inline_lambda { return vla_bin_vv<vla_bin_kind::bit_and>(a, b); },
                    [](const T& a, const T& b) raze_always_inline_lambda { return vla_bin_vv<vla_bin_kind::bit_andnot>(a, b); },
                    [](const T& a) raze_always_inline_lambda { return vla_bit_not_v(a); },
                    []() raze_always_inline_lambda { return vla_broadcast<Elem>(Elem(0)); });
            }
        };

        const T r = eval();

        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (vla_mask_type<T>) {
                const auto m = vla_to_raw_mask(condition.mask());
                if constexpr (Mask::has_alternative)
                    return vla_mask_or_impl(vla_mask_and_impl(m, r), vla_mask_andnot_impl(m, condition.alternative()));
                else
                    return vla_mask_and_impl(m, r);
            }
            else {
                using Elem = vla_value_type_t<T>;
                if constexpr (Mask::has_alternative)
                    return vla_select_impl(condition.mask(), r, vla_reinterpret<Elem>(condition.alternative()));
                else
                    return vla_selectz_impl(condition.mask(), r);
            }
        }

        return r;
    }

    template <simd_or_mask_type T, u8 Op>
    raze_nodiscard raze_always_inline T operator()(const T& x, 
        const T& y, const T& z, std::integral_constant<u8, Op> op) const noexcept
    {
        return options::dispatch_call(*this, x, y, z, op);
    }

    template <simd_or_mask_type T, u8 Op>
    static raze_always_inline auto deferred_call(auto opts, const T& x, 
        const T& y, const T& z, std::integral_constant<u8, Op>) noexcept
    {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename T::value_type;
        using Abi = typename T::abi_type;

        T r = x;

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each([&] <class Chunk> (Chunk& chunk, auto ch2, auto ch3, auto cond, auto src) raze_always_inline_lambda {
                    if constexpr (simd_type<T>) chunk = vx::ternarylogic_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond), ustorage(src));
                    else chunk = vx::mask_ternarylogic_<Abi::isa, Chunk::size, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond), ustorage(src));
                }, r, y, z, condition.mask(), condition.alternative());
            else
                meta::for_each([&] <class Chunk> (Chunk& chunk, auto ch2, auto ch3, auto cond) raze_always_inline_lambda {
                    if constexpr (simd_type<T>) chunk = vx::ternarylogic_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond));
                    else chunk = vx::mask_ternarylogic_<Abi::isa, Chunk::size, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond));
                }, r, y, z, condition.mask());
        }
        else {
            meta::for_each([&] <class Chunk> (Chunk& chunk, auto ch2, auto ch3) raze_always_inline_lambda {
                if constexpr (simd_type<T>) chunk = vx::ternarylogic_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2), ustorage(ch3), std::integral_constant<u8, Op>{});
                else chunk = vx::mask_ternarylogic_<Abi::isa, Chunk::size, Value>(arch_tag<Abi::isa>, ustorage(chunk), ustorage(ch2), ustorage(ch3), std::integral_constant<u8, Op>{});
            }, r, y, z);
        }

        return r;
    }
};

/**
 * @ingroup raze_vx_bitwise
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes an arbitrary bitwise ternary logic operation.
 *
 * Evaluates a bitwise boolean function of three inputs (`x`, `y`, `z`) based on an 8-bit 
 * truth table `Op`. It is overloaded for both standard SIMD vectors (`simd`) and 
 * masks (`simd_mask`).
 *
 * ### Declarations
 * ```cpp
 * template <simd_or_mask_type T, u8 Op>
 * T operator()(const T& x, const T& y, const T& z, 
 *              std::integral_constant<u8, Op> op) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `T` — The target SIMD vector or mask type. Defines the lane count, element type, and ABI.
 * - `Op` — An 8-bit compile-time immediate representing the truth table.
 *
 * ### Parameters
 * - `x` — The first input vector or mask.
 * - `y` — The second input vector or mask.
 * - `z` — The third input vector or mask.
 * - `op` — A compile-time `std::integral_constant` carrying the truth table `Op`.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
 *
 * ### Return value
 * A value of type `T` resulting from the bitwise ternary logic evaluation for every selected lane.
 *
 * ### Notes
 * To avoid manually calculating the `Op` immediate, use `raze::vx::as_ternary_mask` with a logical 
 * expression involving `raze::vx::A`, `raze::vx::B`, and `raze::vx::C`. 
*/
constexpr inline auto ternarylogic = options::functor<configurable_ternarylogic_t>;

__RAZE_VX_NAMESPACE_END
#endif
