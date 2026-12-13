#ifndef RAZE_GUARD_SRC_RAZE_MATH_FNMA_H_
#define RAZE_GUARD_SRC_RAZE_MATH_FNMA_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Storage.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Fnma.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Fnma.h>
#include <src/raze/vx/hw/ppc/arithmetic/Fnma.h>
#include <src/raze/vx/hw/riscv/arithmetic/Fnma.h>
#include <src/raze/vx/hw/wasm/arithmetic/Fnma.h>
#include <src/raze/vx/hw/x86/arithmetic/Fnma.h>


__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_fnma_t: options::conditional_callable<configurable_fnma_t, Options> {
    RAZE_LAZY_TERNARY_OP(fnma_op)

    template <class A, class B, class C>
        requires (vx::vla_simd_type<A> || vx::vla_simd_type<B> || vx::vla_simd_type<C>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y, const C& z) const noexcept {
        using V = std::conditional_t<vx::vla_simd_type<A>, std::remove_cvref_t<A>,
            std::conditional_t<vx::vla_simd_type<B>, std::remove_cvref_t<B>,
            std::remove_cvref_t<C>>>;
        using Elem = vx::vla_value_type_t<V>;

        auto norm = []<class Arg>(const Arg& a) raze_always_inline_lambda {
            if constexpr (vx::vla_simd_type<Arg>) return a;
            else return vx::broadcast_<vx::target_isa(), V>(vx::arch_tag<vx::target_isa()>, static_cast<Elem>(a));
        };

        return options::dispatch_call(*this, norm(x), norm(y), norm(z));
    }

    template <vx::vla_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x, const V& y, const V& z) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vx::fnma_<isa, Elem>(vx::arch_tag<isa>, x, y, z, condition.mask(), vx::vla_cast_alt<V>(condition.alternative()));
            else
                return vx::fnma_<isa, Elem>(vx::arch_tag<isa>, x, y, z, condition.mask());
        }
        else {
            return vx::fnma_<isa, Elem>(vx::arch_tag<isa>, x, y, z);
        }
    }

    template <class A, class B, class C>
        requires (vx::simd_type<A> || vx::simd_type<B> || vx::simd_type<C>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y, const C& z) const noexcept {
        using V = std::conditional_t<vx::simd_type<A>, std::remove_cvref_t<A>,
            std::conditional_t<vx::simd_type<B>, std::remove_cvref_t<B>,
            std::remove_cvref_t<C>>>;

        return options::dispatch_call(*this, V(x), V(y), V(z));
    }

    template <vx::scalar_arithmetic_type T1, vx::scalar_arithmetic_type T2, vx::scalar_arithmetic_type T3>
    raze_nodiscard raze_always_inline constexpr auto operator()(const T1& x, const T2& y, const T3& z) const noexcept {
        using T = std::common_type_t<T1, T2, T3>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y), static_cast<T>(z));
    }

    template <vx::scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y, const T& z) noexcept {
        return vx::apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return vx::cpu_scalar_ops<T>::fnma(x, y, z);
        });
    }

    template <vx::simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y, const V& z) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::fnma_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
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

constexpr inline auto fnma = options::functor<configurable_fnma_t>;

__RAZE_MATH_NAMESPACE_END
#endif
