#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_REVERSE_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/shuffle/Reverse.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/shuffle/Reverse.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/shuffle/Reverse.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/shuffle/Reverse.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/shuffle/Reverse.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/shuffle/Reverse.h>
#endif
#include <utility>


__RAZE_VX_NAMESPACE_BEGIN

template <class V>
concept homogeneous_simd_chunks =
    simd_type<V> &&
    (meta::size_v<typename V::tuple_type> > 1) &&
    !V::has_scalar_chunks &&
    [] <sizetype... Is> (std::index_sequence<Is...>) consteval {
        return ((meta::element_t<Is, typename V::tuple_type>::size ==
                 meta::element_t<0, typename V::tuple_type>::size) && ...);
    }(std::make_index_sequence<meta::size_v<typename V::tuple_type>>{});

template <class Options>
struct configurable_reverse_t: options::conditional_callable<configurable_reverse_t, Options> {
    RAZE_LAZY_UNARY_OP(reverse_op)

    template <vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vla_simd_type V>
    raze_nodiscard static raze_always_inline V deferred_call([[maybe_unused]] auto opts, const V& x) noexcept {
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
        return reverse_<target_isa(), vla_value_type_t<V>>(arch_tag<target_isa()>, x);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <simd_type V>
    raze_nodiscard static raze_always_inline auto deferred_call([[maybe_unused]] auto opts, const V& x) noexcept {
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
        if constexpr (homogeneous_simd_chunks<V>) {
            using Tuple = typename V::tuple_type;
            constexpr sizetype K = meta::size_v<Tuple>;
            constexpr sizetype ChunkSize = meta::element_t<0, Tuple>::size;
            using ChunkV = simd<typename V::value_type, runtime_abi<abi_t<V>::isa, ChunkSize>>;

            V r(uninitialized);
            [&] <sizetype... Is> (std::index_sequence<Is...>) raze_always_inline_lambda {
                (([&]() raze_always_inline_lambda {
                    ChunkV c(uninitialized);
                    ustorage(meta::get<0>(c)) = ustorage(meta::get<K - 1 - Is>(x));
                    const auto rev = reverse_(arch_tag<abi_t<V>::isa>, c, make_reversed_pattern<ChunkV>{});
                    ustorage(meta::get<Is>(r)) = ustorage(meta::get<0>(rev));
                }()), ...);
            }(std::make_index_sequence<K>{});
            return r;
        }
        else {
            return reverse_(arch_tag<abi_t<V>::isa>, x, make_reversed_pattern<V>{});
        }
    }
};

/**
 * @ingroup raze_vx_shuffle
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Reverses the order of elements in a SIMD vector.
 *
 * Returns a vector of type `V` where the lanes are ordered in reverse (i.e., lane `0` receives
 * the value of lane `V::size() - 1`, lane `1` receives `V::size() - 2`, and so on).
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V>
 * V operator()(const V& x) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input vector to reverse.
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `V` with the elements in reverse order.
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
 *     const auto r = raze::vx::reverse(x);
 *
 *     std::cout << "reverse: " << r << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * reverse: [40, 30, 20, 10]
 * ```
 *
 * ### See also
 * - `raze::vx::shuffle`
 * - `raze::vx::swap_adjacent`
 * - `raze::vx::rotate_left`
 * - `raze::vx::rotate_right`
*/
constexpr inline auto reverse = options::functor<configurable_reverse_t>;

__RAZE_VX_NAMESPACE_END
#endif
