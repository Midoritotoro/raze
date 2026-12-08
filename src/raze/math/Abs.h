#ifndef RAZE_GUARD_SRC_RAZE_MATH_ABS_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ABS_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Storage.h>
#include <src/raze/vx/hw/vla/VlaOps.h>
#include <cmath>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Abs.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Abs.h>
#include <src/raze/vx/hw/ppc/arithmetic/Abs.h>
#include <src/raze/vx/hw/riscv/arithmetic/Abs.h>
#include <src/raze/vx/hw/wasm/arithmetic/Abs.h>
#include <src/raze/vx/hw/x86/arithmetic/Abs.h>


__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_abs_t: options::conditional_callable<configurable_abs_t, Options> {
    RAZE_LAZY_UNARY_OP(abs_op)

    template <vx::arithmetic_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vx::vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vx::vla_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x) noexcept {
        return vx::vla_apply_abs<Options>(opts, x);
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
            chunk = vx::abs_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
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
#endif
