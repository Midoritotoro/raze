#ifndef RAZE_GUARD_SRC_RAZE_MATH_LDEXP_H_
#define RAZE_GUARD_SRC_RAZE_MATH_LDEXP_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_ldexp_t : options::conditional_callable<configurable_ldexp_t, Options> {
    using expr_op = ::raze::meta::expr_ops::ldexp_op;

    template <class A, class B>
        requires (::raze::meta::any_expr_node_v<A, B> &&
                  !vx::floating_point_simd<A> && !vx::vla_fp_simd_type<A>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& n) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x, n);
    }

    template <class A, class B>
        requires ((vx::vla_ref_type<A> || vx::vla_ref_type<B>) && !::raze::meta::any_expr_node_v<A, B>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& n) const noexcept {
        if constexpr (vx::is_rvv_vla_active_v) {
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
            if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                const auto _raze_pg = vx::vla_extract_pg(x);
                if constexpr (requires { (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(n)); })
                    return (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(n));
            }
        }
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
                return vx::ldexp_<isa, Value>(vx::arch_tag<isa>, x, n, cond.mask(), vx::vla_cast_alt<V>(cond.alternative()));
            return vx::ldexp_<isa, Value>(vx::arch_tag<isa>, x, n, cond.mask());
        }
        return vx::ldexp_<isa, Value>(vx::arch_tag<isa>, x, n);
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
    raze_nodiscard raze_always_inline T operator()(const T& x, const I& n) const noexcept {
        return options::dispatch_call(*this, x, static_cast<int>(n));
    }

    template <std::floating_point T>
    static raze_always_inline T deferred_call(auto opts, const T& x, const int& n) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if (cond.mask()) return std::ldexp(x, n);
            if constexpr (Mask::has_alternative) return static_cast<T>(cond.alternative());
            return T(0);
        }
        return std::ldexp(x, n);
    }

    template <vx::floating_point_simd V, vx::simd_type IV>
    static raze_always_inline V deferred_call(auto opts, const V& x, const IV& n) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;
        V r = x;
        auto chunk_op = [&] <class Chunk, class IChunk, class ... Args> (Chunk& chunk, const IChunk& ic, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::ldexp_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage(ic), vx::ustorage<Args>(args)...);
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
 * @brief Scales floating-point values by powers of two: `x * 2^n` (`std::ldexp` / `std::scalbn`).
 *
 * ### Declarations
 * ```cpp
 * template <vx::floating_point_simd V, class N>
 * V operator()(const V& x, const N& n) const noexcept;
 *
 * template <std::floating_point T, std::integral I>
 * T operator()(const T& x, const I& n) const noexcept;
 * ```
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Notes
 * Uses single-instruction `vscalefps`/`vscalefpd` on AVX-512F/VL and `svscale` on ARM SVE.
 * On SSE2–AVX2 uses a 3-way normal-range power split so subnormal-to-max shifts remain exact.
 *
 * ### See also
 * `raze::math::scalbn`, `raze::math::frexp`, `raze::math::logb`, `raze::math::ilogb`
*/
constexpr inline auto ldexp = options::functor<configurable_ldexp_t>;
constexpr inline auto scalbn = ldexp;

__RAZE_MATH_NAMESPACE_END
#endif

