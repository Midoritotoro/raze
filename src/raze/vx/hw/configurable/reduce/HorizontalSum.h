#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALSUM_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALSUM_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Reduce.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/reduce/ReduceAdd.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/reduce/ReduceAdd.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/reduce/ReduceAdd.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/reduce/ReduceAdd.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/reduce/ReduceAdd.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/reduce/ReduceAdd.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_hsum_t: options::conditional_callable<configurable_hsum_t, Options> {
    template <vla_simd_type V>
    raze_nodiscard raze_always_inline reduce_type<vla_value_type_t<V>> operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vla_simd_type V>
    static raze_always_inline reduce_type<vla_value_type_t<V>> deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return reduce_add_<isa, Elem>(arch_tag<isa>, x, condition.mask(), vla_cast_alt<V>(condition.alternative()));
            else
                return reduce_add_<isa, Elem>(arch_tag<isa>, x, condition.mask());
        }
        else {
            return reduce_add_<isa, Elem>(arch_tag<isa>, x);
        }
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline reduce_type<typename V::value_type> operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        reduce_type<typename V::value_type> r = 0;
        
        auto chunk_op = [&] <class ... Args> (Args&& ... args) raze_always_inline_lambda {
            r += reduce_add_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, x, condition.mask(), condition.alternative());
            else
                meta::for_each(chunk_op, x, condition.mask());
        }
        else {
            meta::for_each(chunk_op, x);
        }

        return r;
    }
};

/**
 * @ingroup raze_vx_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the horizontal sum of a SIMD vector.
 *
 * Returns the sum of all lanes of the input vector `x`.
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V>
 * reduce_type<typename V::value_type> operator()(const V& x) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The source SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The input vector to reduce.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics :
 * - **Maskz (`[m]`)**: Unselected lanes are evaluated as `0` during the reduction.
 * - **Merge (`[m, src]`)**: Unselected lanes are evaluated as `src[i]` during the reduction.
 *
 * ### Return value
 * The sum of type `reduce_type<typename V::value_type>` (`i64`, `u64`, or `f64`) across all (selected) lanes.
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
 *     const V src{1, 2, 3, 4};
 *     const auto m = x > 20;
 *
 *     std::cout << "unmasked : " << raze::vx::horizontal_sum(x) << '\n';
 *     std::cout << "maskz    : " << raze::vx::hsum[m](x) << '\n';
 *     std::cout << "merged   : " << raze::vx::horizontal_sum[m, src](x) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked : 100
 * maskz    : 70
 * merged   : 73
 * ```
 *
 * ### See also
 * - `raze::vx::hsum`
 * - `raze::vx::horizontal_min`
 * - `raze::vx::horizontal_max`
 * - `raze::vx::fold`
*/
constexpr inline auto horizontal_sum = options::functor<configurable_hsum_t>;

/**
 * @ingroup raze_vx_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Alias for `raze::vx::horizontal_sum`.
*/
constexpr inline auto hsum = horizontal_sum;

__RAZE_VX_NAMESPACE_END
#endif
