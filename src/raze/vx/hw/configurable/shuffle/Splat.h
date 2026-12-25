#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SPLAT_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/shuffle/Splat.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/shuffle/Splat.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/shuffle/Splat.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/shuffle/Splat.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/shuffle/Splat.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/shuffle/Splat.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <sizetype Index>
struct configurable_splat_t {
    template <class Options>
    struct impl: options::conditional_callable<impl, Options> {
        using expr_op = ::raze::meta::expr_ops::splat_op<Index>;
        template <::raze::meta::expr_node E>
        raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {
            return ::raze::meta::make_expr<expr_op>(x);
        }

        template <vla_simd_type V>
        raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <vla_simd_type V>
        raze_nodiscard static raze_always_inline V deferred_call([[maybe_unused]] auto opts, const V& x) noexcept {
            static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
            return splat_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x, std::integral_constant<sizetype, Index>{});
        }

        template <simd_type V>
        raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
            return options::dispatch_call(*this, x);
        }

        template <simd_type V>
        raze_nodiscard static raze_always_inline auto deferred_call([[maybe_unused]] auto opts, const V& x) noexcept {
            static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
            return splat_(arch_tag<abi_t<V>::isa>, x, make_splat_pattern<V, Index>{});
        }
    };
};

/**
 * @ingroup raze_vx_shuffle
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Broadcasts a single element from a SIMD vector to all lanes.
 *
 * Takes the element at the compile-time index `Index` from the input vector `x` and copies it
 * to every lane of the result.
 *
 * ### Declarations
 * ```cpp
 * template <sizetype Index>
 * constexpr inline *unspecified* splat;
 * ```
 *
 * ### Template parameters
 * - `Index` — The compile-time index of the source element to broadcast (`Index < V::size()`).
 *
 * ### Parameters
 * - `x` — The input vector. The type `V` is deduced.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `V` with `r[i] == x[Index]` for every lane `i`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V x{10, 20, 30, 40};
 *     const auto r = raze::vx::splat<2>(x);
 *
 *     std::cout << "splat<2>: " << r << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * splat<2>: [30, 30, 30, 30]
 * ```
 *
 * ### See also
 * - `raze::vx::broadcast`
 * - `raze::vx::shuffle`
*/
template <sizetype Index> 
constexpr inline auto splat = options::functor<configurable_splat_t<Index>::template impl>;

__RAZE_VX_NAMESPACE_END
#endif
