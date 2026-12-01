#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_BITWISE_TERNARYLOGIC_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/mask/operations/MaskTernarylogic.h>
#endif // defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_ternarylogic_t: options::conditional_callable<configurable_ternarylogic_t, Options> {
    template <class A, class B, class C, u8 Op>
        requires (::raze::vx::any_expr_node_v<A, B, C> &&
    !::raze::vx::simd_or_mask_type<A> &&
        !::raze::vx::simd_or_mask_type<B> &&
        !::raze::vx::simd_or_mask_type<C>)
        raze_nodiscard raze_always_inline constexpr auto operator()(
            const A& x, const B& y, const C& z, std::integral_constant<u8, Op>) const noexcept
    {
        return ::raze::vx::make_expr<::raze::vx::expr_ops::ternarylogic_op<Op>>(x, y, z);
    }

    template <simd_or_mask_type T, u8 Op>
    raze_nodiscard raze_always_inline T operator()(const T& x, 
        const T& y, const T& z, std::integral_constant<u8, Op> op) const noexcept
    {
        return options::dispatch_call(*this, x, y, z, op);
    }

    template <simd_or_mask_type T, u8 Op>
    static raze_always_inline auto deferred_call(auto opts, const T& x, 
        const T& y, const T& z, std::integral_constant<u8, Op> op) noexcept
    {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename T::value_type;
        using Abi = typename T::abi_type;

        T r = x;

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each([&] <class Chunk> (Chunk& chunk, auto ch2, auto ch3, auto cond, auto src) raze_always_inline_lambda {
                    if constexpr (simd_type<T>) chunk = vx::ternarylogic_<Abi::isa, Value>(ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond), ustorage(src));
                    else chunk = vx::mask_ternarylogic_<Abi::isa, Chunk::size, Value>(ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond), ustorage(src));
                }, r, y, z, condition.mask(), condition.alternative());
            else
                meta::for_each([&] <class Chunk> (Chunk& chunk, auto ch2, auto ch3, auto cond) raze_always_inline_lambda {
                    if constexpr (simd_type<T>) chunk = vx::ternarylogic_<Abi::isa, Value>(ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond));
                    else chunk = vx::mask_ternarylogic_<Abi::isa, Chunk::size, Value>(ustorage(chunk), ustorage(ch2),
                        ustorage(ch3), std::integral_constant<u8, Op>{}, ustorage(cond));
                }, r, y, z, condition.mask());
        }
        else {
            meta::for_each([&] <class Chunk> (Chunk& chunk, auto ch2, auto ch3) raze_always_inline_lambda {
                if constexpr (simd_type<T>) chunk = vx::ternarylogic_<Abi::isa, Value>(ustorage(chunk), ustorage(ch2), ustorage(ch3), std::integral_constant<u8, Op>{});
                else chunk = vx::mask_ternarylogic_<Abi::isa, Chunk::size, Value>(ustorage(chunk), ustorage(ch2), ustorage(ch3), std::integral_constant<u8, Op>{});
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
 * To avoid manually calculating the `Op` immediate, use @ref as_ternary_mask with a logical 
 * expression involving `raze::vx::A`, `raze::vx::B`, and `raze::vx::C`. 
*/
constexpr inline auto ternarylogic = options::functor<configurable_ternarylogic_t>;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
