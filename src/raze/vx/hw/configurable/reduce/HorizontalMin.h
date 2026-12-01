#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_REDUCE_HORIZONTALMIN_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/reduce/HorizontalMin.h>
#endif // defined(raze_processor_x86)


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_hmin_t: options::conditional_callable<configurable_hmin_t, Options> {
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
                    return horizontal_min_<Abi::isa, Value>(ustorage(meta::front(x)),
                        ustorage(meta::front(condition.mask())),
                        ustorage(meta::front(condition.alternative())));
                else
                    return horizontal_min_<Abi::isa, Value>(ustorage(meta::front(x)),
                        ustorage(meta::front(condition.mask())));
            }
            else {
                return horizontal_min_<Abi::isa, Value>(ustorage(meta::front(x)));
            }
        }
        else {
            Value r = 0;

            auto chunk_op = [&] <class ... Args> (Args&& ... args) raze_always_inline_lambda {
                r = std::min(horizontal_min_<Abi::isa, Value>(ustorage<Args>(args)...), r);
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
 * ### Template Parameters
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
*/
constexpr inline auto horizontal_min = options::functor<configurable_hmin_t>;

/**
 * @ingroup raze_vx_reduce
 * @memberof raze::vx
 * @hideinitializer
 * @brief Alias for @ref horizontal_min.
*/
constexpr inline auto hmin = horizontal_min;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
