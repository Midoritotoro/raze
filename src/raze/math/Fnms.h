#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_MATH_FNMS_H_)
#    define RAZE_P10_SRC_RAZE_MATH_FNMS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_MATH_FNMS_H_)
#    define RAZE_P20_SRC_RAZE_MATH_FNMS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_MATH_FNMS_H_)
#    define RAZE_P30_SRC_RAZE_MATH_FNMS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_MATH_FNMS_H_)
#    define RAZE_P40_SRC_RAZE_MATH_FNMS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_MATH_FNMS_H_)
#    define RAZE_P50_SRC_RAZE_MATH_FNMS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_MATH_FNMS_H_)
#  define RAZE_GUARD_SRC_RAZE_MATH_FNMS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Storage.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Fnms.h>
#endif // defined(raze_processor_x86)


__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_fnms_t: options::conditional_callable<configurable_fnms_t, Options> {
    RAZE_LAZY_TERNARY_OP(fnms_op)

    template <class A, class B, class C>
        requires (vx::simd_type<A> || vx::simd_type<B> || vx::simd_type<C>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y, const C& z) const noexcept {
        using V = std::conditional_t<vx::simd_type<A>, std::remove_cvref_t<A>,
            std::conditional_t<vx::simd_type<B>, std::remove_cvref_t<B>,
            std::remove_cvref_t<C>>>;

        return options::dispatch_call(*this, V(x), V(y), V(z));
    }

    template <vx::arithmetic_type T1, vx::arithmetic_type T2, vx::arithmetic_type T3>
    raze_nodiscard raze_always_inline auto operator()(const T1& x, const T2& y, const T3& z) const noexcept {
        using T = std::common_type_t<T1, T2, T3>;
        return options::dispatch_call(*this, T(x), T(y), T(z));
    }

    template <vx::arithmetic_type T>
    static raze_always_inline auto deferred_call(auto opts, const T& x, const T& y, const T& z) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                return vx::fnms_<arch::ISA::SSE2, T>(x, y, z, condition.mask(), condition.alternative());
            else
                return vx::fnms_<arch::ISA::SSE2, T>(x, y, z, condition.mask());
        }
        else return vx::fnms_<arch::ISA::SSE2, T>(x, y, z);
    }

    template <vx::simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y, const V& z) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::fnms_<Abi::isa, Value>(vx::ustorage(chunk), vx::ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, y, z, 
                    condition.mask(), condition.alternative());
            else
                meta::for_each(chunk_op, r, y, z,
                    condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, y, z);
        }

        return r;
    }
};

constexpr inline auto fnms = options::functor<configurable_fnms_t>;

__RAZE_MATH_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
