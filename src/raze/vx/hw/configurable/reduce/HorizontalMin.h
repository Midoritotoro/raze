#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Reduce.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/reduce/HorizontalMin.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/reduce/HorizontalMin.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/reduce/HorizontalMin.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/reduce/HorizontalMin.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/reduce/HorizontalMin.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/reduce/HorizontalMin.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_hmin_t: options::conditional_callable<configurable_hmin_t, Options> {
    template <vla_simd_type V>
    raze_nodiscard raze_always_inline vla_value_type_t<V> operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vla_simd_type V>
    static raze_always_inline vla_value_type_t<V> deferred_call(const auto& opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return horizontal_min_<isa, Elem>(arch_tag<isa>, x, condition.mask(), vla_cast_alt<V>(condition.alternative()));
            else
                return horizontal_min_<isa, Elem>(arch_tag<isa>, x, condition.mask());
        }
        else {
            return horizontal_min_<isa, Elem>(arch_tag<isa>, x);
        }
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline typename V::value_type operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(const auto& opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        if constexpr (meta::size_v<V> == 1) {
            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                if constexpr (Mask::has_alternative)
                    return horizontal_min_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(meta::front(x)),
                        ustorage(meta::front(condition.mask())),
                        ustorage(meta::front(condition.alternative())));
                else
                    return horizontal_min_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(meta::front(x)),
                        ustorage(meta::front(condition.mask())));
            }
            else {
                return horizontal_min_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(meta::front(x)));
            }
        }
        else {
            Value r = 0;

            auto chunk_op = [&] <class ... Args> (Args&& ... args) raze_always_inline_lambda {
                r = std::min(horizontal_min_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage<Args>(args)...), r);
            };

            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];

                if constexpr (Mask::has_alternative) {
                    const auto& alternative = condition.alternative();
                    r = condition.mask()[std::integral_constant<sizetype, 0>{}] ? x[std::integral_constant<sizetype, 0>{}] : alternative[std::integral_constant<sizetype, 0>{}];
                    meta::for_each(chunk_op, x, condition.mask(), alternative);
                }
                else {
                    r = condition.mask()[std::integral_constant<sizetype, 0>{}] ? x[std::integral_constant<sizetype, 0>{}] : 0;
                    meta::for_each(chunk_op, x, condition.mask());
                }
            }
            else {
                r = x[std::integral_constant<sizetype, 0>{}];
                meta::for_each(chunk_op, x);
            }

            return r;
        }
    }
};

/**
 * @ingroup raze_vx_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the horizontal minimum of a SIMD vector.
 *
 * Returns the minimum value among all lanes of the input vector `x`.
 *
 * ### Declarations
 * ```cpp
 * template <simd_type V>
 * typename V::value_type operator()(const V& x) const noexcept;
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
 * The minimum element of type `V::value_type` across all (selected) lanes.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V x{5, 2, 9, 4};
 *     const V src{10, 10, 1, 10};
 *     const auto m = x <= 5;
 *
 *     std::cout << "unmasked : " << raze::vx::horizontal_min(x) << '\n';
 *     std::cout << "maskz    : " << raze::vx::hmin[m](x) << '\n';
 *     std::cout << "merged   : " << raze::vx::horizontal_min[m, src](x) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * unmasked : 2
 * maskz    : 0
 * merged   : 1
 * ```
 *
 * ### See also
 * - `raze::vx::hmin`
 * - `raze::vx::horizontal_max`
 * - `raze::vx::horizontal_sum`
 * - `raze::vx::fold`
*/
constexpr inline auto horizontal_min = options::functor<configurable_hmin_t>;

/**
 * @ingroup raze_vx_reduce
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Alias for `raze::vx::horizontal_min`.
*/
constexpr inline auto hmin = horizontal_min;

__RAZE_VX_NAMESPACE_END
#endif
