#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_MATH_ABS_H_)
#    define RAZE_P10_SRC_RAZE_MATH_ABS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_MATH_ABS_H_)
#    define RAZE_P20_SRC_RAZE_MATH_ABS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_MATH_ABS_H_)
#    define RAZE_P30_SRC_RAZE_MATH_ABS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_MATH_ABS_H_)
#    define RAZE_P40_SRC_RAZE_MATH_ABS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_MATH_ABS_H_)
#    define RAZE_P50_SRC_RAZE_MATH_ABS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_MATH_ABS_H_)
#  define RAZE_GUARD_SRC_RAZE_MATH_ABS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Storage.h>
#include <cmath>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Abs.h>
#endif // defined(raze_processor_x86)


__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_abs_t: options::conditional_callable<configurable_abs_t, Options> {
    RAZE_LAZY_UNARY_OP(abs_op)

    template <vx::arithmetic_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vx::simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vx::arithmetic_type T>
    static raze_always_inline T scalar_abs(const T& x) noexcept {
        if constexpr (std::is_unsigned_v<T>)
            return x;
        else if constexpr (std::floating_point<T>)
            return std::fabs(x);
        else {
            using U = std::make_unsigned_t<T>;
            return x < 0 ? static_cast<T>(U(0) - static_cast<U>(x)) : x;
        }
    }

    template <vx::arithmetic_type T>
    static raze_always_inline auto deferred_call(auto opts, const T& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            const auto mask = condition.mask();

            if constexpr (Mask::has_alternative) return mask ? scalar_abs(x) : condition.alternative();
            else return mask ? scalar_abs(x) : T(0);
        }
        else return scalar_abs(x);
    }

    template <vx::simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::abs_<Abi::isa, Value>(vx::ustorage(chunk), vx::ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            const auto mask = condition.mask();

            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, mask, condition.alternative());
            else
                meta::for_each(chunk_op, r, mask);
        }
        else {
            meta::for_each(chunk_op, r);
        }

        return r;
    }
};

constexpr inline auto abs = options::functor<configurable_abs_t>;

__RAZE_MATH_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
