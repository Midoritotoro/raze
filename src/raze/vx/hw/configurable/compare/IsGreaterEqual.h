#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_ISGREATEREQUAL_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/utility/UninitializedTag.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/compare/GreaterEqual.h>
#endif // defined(raze_processor_x86)


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_is_greater_equal_t: options::conditional_callable<configurable_is_greater_equal_t, Options> {
    RAZE_LAZY_BINARY_OP(ge_op)

    template <simd_type V>
    raze_nodiscard raze_always_inline simd_mask<typename V::value_type, abi_t<V>> 
        operator()(const V& x, const V& y) const noexcept 
    {
        return options::dispatch_call(*this, x, y);
    }

    template <simd_type V>
    raze_nodiscard raze_always_inline simd_mask<typename V::value_type, typename V::abi_type> 
        operator()(const V& x, typename V::value_type y) const noexcept
    {
        return options::dispatch_call(*this, x, V(y));
    }
        
    template <simd_type V>
    raze_nodiscard raze_always_inline simd_mask<typename V::value_type, typename V::abi_type>
        operator()(typename V::value_type x, const V& y) const noexcept
    {
        return options::dispatch_call(*this, V(x), y);
    }

    template <simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        simd_mask<Value, Abi> r(uninitialized);

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = greater_equal_<Abi::isa, Value>(ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            meta::for_each(chunk_op, r, x, y, condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, x, y);
        }

        return r;
    }
};

/**
 * @ingroup raze_vx_compare
 * @memberof raze::vx
 * @hideinitializer
 * @brief Computes the element-wise greater-or-equal comparison of two SIMD vectors.
 *
 * Returns a `simd_mask` where each lane is `true` if the corresponding lanes in `x` are greater than or equal to `y`,
 * and `false` otherwise.
 *
 * ### Declarations
 * ```cpp
 * // (1) Vector-Vector
 * template <simd_type V>
 * simd_mask<typename V::value_type, typename V::abi_type> operator()(const V& x, const V& y) const noexcept;
 *
 * // (2) Vector-Scalar
 * template <simd_type V>
 * simd_mask<typename V::value_type, typename V::abi_type> operator()(const V& x, typename V::value_type y) const noexcept;
 *
 * // (3) Scalar-Vector
 * template <simd_type V>
 * simd_mask<typename V::value_type, typename V::abi_type> operator()(typename V::value_type x, const V& y) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `V` — The target SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `x` — The left operand (vector or scalar).
 * - `y` — The right operand (vector or scalar).
 *
 * ### Mask semantics
 * Supports **only** the maskz form (`[m]`). If the mask `m[i]` is `false`, the corresponding lane
 * in the resulting `simd_mask` is `false`.
 *
 * **Merge semantics (`[m, src]`) are not supported** because the result type is a mask, not a vector.
 *
 * ### Return value
 * A `simd_mask` of type `simd_mask<typename V::value_type, typename V::abi_type>` where
 * `r[i] == (x[i] >= y[i])` for every selected lane.
*/
constexpr inline auto is_greater_equal = options::functor<configurable_is_greater_equal_t>;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
