#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_COPYSIGN_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/CopySign.h>
#endif // defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_copysign_t : options::conditional_callable<configurable_copysign_t, Options> {
    RAZE_LAZY_BINARY_OP(copysign_op)
            
    template <floating_point_simd V>
    raze_nodiscard raze_always_inline V operator()(const V& x, const V& y) const noexcept {
        return options::dispatch_call(*this, x, y);
    }

    template <floating_point_simd V>
    raze_nodiscard raze_always_inline V operator()(const V& x, typename V::value_type y) const noexcept {
        return options::dispatch_call(*this, x, V(y));
    }

    template <floating_point_simd V>
    raze_nodiscard raze_always_inline V operator()(typename V::value_type x, const V& y) const noexcept {
        return options::dispatch_call(*this, V(x), y);
    }

    template <floating_point_simd V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = copysign_<Abi::isa, Value>(ustorage(chunk), ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, y, condition.mask(), condition.alternative());
            else
                meta::for_each(chunk_op, r, y, condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, y);
        }

        return r;
    }
};

/**
 * @ingroup raze_vx_arith
 * @memberof raze::vx
 * @hideinitializer
 * @brief Composes floating-point values element-wise with the magnitude of `x` and the sign bit of `y`.
 *
 * ### Declarations
 * ```cpp
 * template <floating_point_simd V>
 * V operator()(const V& x, const V& y) const noexcept;
 * ```
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics
*/
constexpr inline auto copysign = options::functor<configurable_copysign_t>;

__RAZE_VX_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
