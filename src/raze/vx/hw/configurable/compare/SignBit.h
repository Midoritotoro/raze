#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_COMPARE_SIGNBIT_H_ 1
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
#  include <src/raze/vx/hw/x86/compare/SignBit.h>
#endif // defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_signbit_t : options::conditional_callable<configurable_signbit_t, Options> {
    RAZE_LAZY_UNARY_OP(signbit_op)

    template <floating_point_simd V>
    raze_nodiscard raze_always_inline simd_mask<typename V::value_type, abi_t<V>>
        operator()(const V& x) const noexcept
    {
        return options::dispatch_call(*this, x);
    }

    template <floating_point_simd V>
    static raze_always_inline auto deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        simd_mask<Value, Abi> r(uninitialized);

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = signbit_<Abi::isa, Value>(ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            meta::for_each(chunk_op, r, x, condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, x);
        }

        return r;
    }
};

/**
 * @ingroup raze_vx_compare
 * @memberof raze::vx
 * @hideinitializer
 * @brief Extracts element-wise the IEEE-754 sign bit of each lane of a floating-point SIMD vector.
 *
 * Returns `true` for negative lanes (including `-0.0`, `-inf`, and negative `NaN`), and `false` otherwise.
 *
 * ### Declarations
 * ```cpp
 * template <floating_point_simd V>
 * simd_mask<typename V::value_type, typename V::abi_type> operator()(const V& x) const noexcept;
 * ```
 *
 * ### Mask semantics
 * Supports **only** the maskz form (`[m]`).
*/
constexpr inline auto signbit = options::functor<configurable_signbit_t>;

__RAZE_VX_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
