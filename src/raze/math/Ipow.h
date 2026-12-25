#ifndef RAZE_GUARD_SRC_RAZE_MATH_IPOW_H_
#define RAZE_GUARD_SRC_RAZE_MATH_IPOW_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_ipow_t : options::conditional_callable<configurable_ipow_t, Options> {
    using expr_op = ::raze::meta::expr_ops::ipow_op;

    template <class A, class B>
        requires (::raze::meta::any_expr_node_v<A, B> &&
                  !vx::floating_point_simd<A> && !vx::vla_fp_simd_type<A>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& n) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x, n);
    }

    template <class A, class B>
        requires ((vx::vla_ref_type<A> || vx::vla_ref_type<B>) && !::raze::meta::any_expr_node_v<A, B>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& n) const noexcept {
        return (*this)(vx::vla_unwrap(x), vx::vla_unwrap(n));
    }

    template <vx::vla_fp_simd_type V, class N>
        requires (vx::vla_simd_type<N> || std::integral<std::remove_cvref_t<N>>)
    raze_nodiscard raze_always_inline V operator()(const V& x, const N& n) const noexcept {
        using Value = vx::vla_value_type_t<V>;
        using IntT = vx::math_int_t<Value>;
        using IntV = vx::vla_raw_simd_t<IntT>;
        if constexpr (vx::vla_simd_type<N>) return options::dispatch_call(*this, x, n);
        else return options::dispatch_call(*this, x, vx::broadcast_<vx::target_isa(), IntV>(vx::arch_tag<vx::target_isa()>, static_cast<IntT>(n)));
    }

    template <vx::vla_fp_simd_type V, vx::vla_simd_type IV>
    static raze_always_inline V deferred_call(auto opts, const V& x, const IV& n) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vx::ipow_<isa, Value>(vx::arch_tag<isa>, x, n, cond.mask(), vx::vla_cast_alt<V>(cond.alternative()));
            return vx::ipow_<isa, Value>(vx::arch_tag<isa>, x, n, cond.mask());
        }
        return vx::ipow_<isa, Value>(vx::arch_tag<isa>, x, n);
    }

    template <vx::floating_point_simd V, class N>
        requires ((vx::simd_type<N> && std::integral<typename N::value_type>) || std::integral<std::remove_cvref_t<N>>)
    raze_nodiscard raze_always_inline V operator()(const V& x, const N& n) const noexcept {
        using Value = typename V::value_type;
        using IntT = vx::math_int_t<Value>;
        using IntV = vx::simd<IntT, typename V::abi_type>;
        if constexpr (vx::simd_type<N>) {
            if constexpr (std::same_as<typename N::value_type, IntT>) return options::dispatch_call(*this, x, n);
            else return options::dispatch_call(*this, x, vx::convert<IntT>(n));
        }
        else return options::dispatch_call(*this, x, IntV(static_cast<IntT>(n)));
    }

    template <std::floating_point T, std::integral I>
    raze_nodiscard raze_always_inline constexpr T operator()(const T& x, const I& n) const noexcept {
        return options::dispatch_call(*this, x, n);
    }

    template <std::floating_point T, std::integral I>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const I& n) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if (cond.mask()) return vx::cpu_scalar_ipow(x, n);
            if constexpr (Mask::has_alternative) return static_cast<T>(cond.alternative());
            return T(0);
        }
        return vx::cpu_scalar_ipow(x, n);
    }

    template <vx::floating_point_simd V, vx::simd_type IV>
    static raze_always_inline V deferred_call(auto opts, const V& x, const IV& n) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;
        V r = x;
        auto chunk_op = [&] <class Chunk, class IChunk, class ... Args> (Chunk& chunk, const IChunk& ic, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::ipow_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage(ic), vx::ustorage<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative) meta::for_each(chunk_op, r, n, cond.mask(), cond.alternative());
            else meta::for_each(chunk_op, r, n, cond.mask());
        }
        else meta::for_each(chunk_op, r, n);
        return r;
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Raises floating-point elements to a runtime integer power `x^n` using binary exponentiation.
 *
 * ### See also
 * `raze::math::pow_n`, `raze::math::pow`
*/
constexpr inline auto ipow = options::functor<configurable_ipow_t>;

template <long long N>
struct pow_n_kernel {
    template <class Options> using expr_op_t = ::raze::meta::expr_ops::pow_n_op<N>;

    template <class T>
    raze_nodiscard static raze_always_inline constexpr T eval_pos(const T& x, unsigned long long e) noexcept {
        T base = x;
        T acc = T(1);
        while (e != 0) {
            if (e & 1ull) acc = acc * base;
            e >>= 1ull;
            if (e != 0) base = base * base;
        }
        return acc;
    }

    template <class Options, std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr T apply_scalar(T x) noexcept {
        if constexpr (N == 0) return T(1);
        else if constexpr (N > 0) return eval_pos(x, static_cast<unsigned long long>(N));
        else return T(1) / eval_pos(x, 0ull - static_cast<unsigned long long>(N));
    }

    template <arch::ISA ISA, std::floating_point Value, class Options, class ... Args>
    raze_nodiscard static raze_always_inline auto apply_vec(Args&& ... args) noexcept {
        if constexpr (sizeof...(Args) == 1) {
            auto call_one = [](auto x) raze_always_inline_lambda {
                if constexpr (N == 0) return vx::broadcast_<ISA, decltype(x)>(vx::arch_tag<ISA>, Value(1));
                else {
                    using V = decltype(x);
                    const unsigned long long e = N > 0 ? static_cast<unsigned long long>(N) : (0ull - static_cast<unsigned long long>(N));
                    V base = x;
                    V acc = vx::broadcast_<ISA, V>(vx::arch_tag<ISA>, Value(1));
                    bool init = false;
                    unsigned long long k = e;
                    while (k != 0) {
                        if (k & 1ull) {
                            acc = init ? vx::mul_<ISA, Value>(vx::arch_tag<ISA>, acc, base) : base;
                            init = true;
                        }
                        k >>= 1ull;
                        if (k != 0) base = vx::mul_<ISA, Value>(vx::arch_tag<ISA>, base, base);
                    }
                    if constexpr (N < 0) return vx::div_<ISA, Value>(vx::arch_tag<ISA>, vx::broadcast_<ISA, V>(vx::arch_tag<ISA>, Value(1)), acc);
                    else return acc;
                }
            };
            return call_one(std::forward<Args>(args)...);
        }
        else if constexpr (sizeof...(Args) == 2) {
            auto apply2 = [](auto x, auto m) raze_always_inline_lambda {
                const auto r = apply_vec<ISA, Value, Options>(x);
                return vx::select_<ISA, Value>(vx::arch_tag<ISA>, r, m);
            };
            return apply2(std::forward<Args>(args)...);
        }
        else {
            auto apply3 = [](auto x, auto m, auto src) raze_always_inline_lambda {
                const auto r = apply_vec<ISA, Value, Options>(x);
                return vx::select_<ISA, Value>(vx::arch_tag<ISA>, r, src, m);
            };
            return apply3(std::forward<Args>(args)...);
        }
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Raises floating-point scalars, SIMD vectors, or expression nodes to a compile-time integer power `N`.
 *
 * Unrolls binary exponentiation at compile time (`pow_n<3>(x)` -> `x * x * x`, `pow_n<-2>(x)` -> `1 / (x * x)`,
 * `pow_n<0>(x)` -> `1`).
 *
 * ### See also
 * `raze::math::ipow`, `raze::math::pow`
*/
template <long long N>
constexpr inline auto pow_n = options::functor<unary_fp_value_factory<pow_n_kernel<N>>::template callable>;

__RAZE_MATH_NAMESPACE_END
#endif

