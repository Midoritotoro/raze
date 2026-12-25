#ifndef RAZE_GUARD_SRC_RAZE_MATH_HYPOT_H_
#define RAZE_GUARD_SRC_RAZE_MATH_HYPOT_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_hypot_t : options::conditional_callable<configurable_hypot_t, Options> {
    using expr_op = ::raze::meta::expr_ops::hypot_op;

    template <class A, class B>
        requires (::raze::meta::any_expr_node_v<A, B> &&
                  !vx::floating_point_simd<A> && !vx::floating_point_simd<B> &&
                  !vx::vla_fp_simd_type<A> && !vx::vla_fp_simd_type<B>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x, y);
    }

    template <class A, class B, class C>
        requires (::raze::meta::any_expr_node_v<A, B, C> &&
                  !vx::floating_point_simd<A> && !vx::floating_point_simd<B> && !vx::floating_point_simd<C> &&
                  !vx::vla_fp_simd_type<A> && !vx::vla_fp_simd_type<B> && !vx::vla_fp_simd_type<C>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y, const C& z) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x, y, z);
    }

    template <class A, class B>
        requires ((vx::vla_ref_type<A> || vx::vla_ref_type<B>) && !::raze::meta::any_expr_node_v<A, B>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y) const noexcept {
        if constexpr (vx::is_rvv_vla_active_v) {
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
            if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                const auto _raze_pg = vx::vla_extract_pg(x, y);
                if constexpr (requires { (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(y)); })
                    return (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(y));
            }
        }
        return (*this)(vx::vla_unwrap(x), vx::vla_unwrap(y));
    }

    template <class A, class B, class C>
        requires ((vx::vla_ref_type<A> || vx::vla_ref_type<B> || vx::vla_ref_type<C>) && !::raze::meta::any_expr_node_v<A, B, C>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y, const C& z) const noexcept {
        if constexpr (vx::is_rvv_vla_active_v) {
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
            if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                const auto _raze_pg = vx::vla_extract_pg(x, y, z);
                if constexpr (requires { (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(y), vx::vla_unwrap(z)); })
                    return (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(y), vx::vla_unwrap(z));
            }
        }
        return (*this)(vx::vla_unwrap(x), vx::vla_unwrap(y), vx::vla_unwrap(z));
    }

    template <class A, class B>
        requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y) const noexcept {
        using V = vx::__first_vector_t<false, A, B>;
        return options::dispatch_call(*this, vx::__normalize_arg<V>(x), vx::__normalize_arg<V>(y));
    }

    template <class A, class B, class C>
        requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B, C>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y, const C& z) const noexcept {
        using V = vx::__first_vector_t<false, A, B, C>;
        return options::dispatch_call(*this, vx::__normalize_arg<V>(x), vx::__normalize_arg<V>(y), vx::__normalize_arg<V>(z));
    }

    template <std::floating_point T1, std::floating_point T2>
    raze_nodiscard raze_always_inline std::common_type_t<T1, T2> operator()(const T1& x, const T2& y) const noexcept {
        using T = std::common_type_t<T1, T2>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
    }

    template <std::floating_point T1, std::floating_point T2, std::floating_point T3>
    raze_nodiscard raze_always_inline std::common_type_t<T1, T2, T3> operator()(const T1& x, const T2& y, const T3& z) const noexcept {
        using T = std::common_type_t<T1, T2, T3>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y), static_cast<T>(z));
    }

    template <std::floating_point T>
    static raze_always_inline T deferred_call(auto opts, const T& x, const T& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if (cond.mask()) return std::hypot(x, y);
            if constexpr (Mask::has_alternative) return static_cast<T>(cond.alternative());
            return T(0);
        }
        return std::hypot(x, y);
    }

    template <std::floating_point T>
    static raze_always_inline T deferred_call(auto opts, const T& x, const T& y, const T& z) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if (cond.mask()) return std::hypot(x, y, z);
            if constexpr (Mask::has_alternative) return static_cast<T>(cond.alternative());
            return T(0);
        }
        return std::hypot(x, y, z);
    }

    template <vx::vla_fp_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vx::hypot_<isa, Value>(vx::arch_tag<isa>, x, y, cond.mask(), vx::vla_cast_alt<V>(cond.alternative()));
            return vx::hypot_<isa, Value>(vx::arch_tag<isa>, x, y, cond.mask());
        }
        return vx::hypot_<isa, Value>(vx::arch_tag<isa>, x, y);
    }

    template <vx::vla_fp_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x, const V& y, const V& z) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vx::hypot_<isa, Value>(vx::arch_tag<isa>, x, y, z, cond.mask(), vx::vla_cast_alt<V>(cond.alternative()));
            return vx::hypot_<isa, Value>(vx::arch_tag<isa>, x, y, z, cond.mask());
        }
        return vx::hypot_<isa, Value>(vx::arch_tag<isa>, x, y, z);
    }

    template <vx::floating_point_simd V>
    static raze_always_inline V deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;
        V r = x;
        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::hypot_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative) meta::for_each(chunk_op, r, y, cond.mask(), cond.alternative());
            else meta::for_each(chunk_op, r, y, cond.mask());
        }
        else meta::for_each(chunk_op, r, y);
        return r;
    }

    template <vx::floating_point_simd V>
    static raze_always_inline V deferred_call(auto opts, const V& x, const V& y, const V& z) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;
        V r = x;
        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::hypot_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative) meta::for_each(chunk_op, r, y, z, cond.mask(), cond.alternative());
            else meta::for_each(chunk_op, r, y, z, cond.mask());
        }
        else meta::for_each(chunk_op, r, y, z);
        return r;
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise Euclidean distance `sqrt(x^2 + y^2)` or `sqrt(x^2 + y^2 + z^2)` without spurious overflow or underflow.
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B>
 *     requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
 * auto operator()(const A& x, const B& y) const noexcept;
 *
 * template <class A, class B, class C>
 *     requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B, C>)
 * auto operator()(const A& x, const B& y, const C& z) const noexcept;
 *
 * template <std::floating_point T1, std::floating_point T2>
 * std::common_type_t<T1, T2> operator()(const T1& x, const T2& y) const noexcept;
 *
 * template <std::floating_point T1, std::floating_point T2, std::floating_point T3>
 * std::common_type_t<T1, T2, T3> operator()(const T1& x, const T2& y, const T3& z) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x`, `y` — Floating-point scalars or SIMD vectors (scalars are broadcast when paired with a vector).
 * - `z` — Optional third floating-point operand (C++17 3-argument form).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise Euclidean norm. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Scales operands by the maximum lane exponent prior to squaring, avoiding intermediate overflow
 * (e.g., `1e38f`, `1e300`) and underflow (e.g., `1e-38f`, `1e-300`). Follows IEEE-754 rules:
 * `hypot(±Inf, NaN) == +Inf`, `hypot(0, 0) == +0.0`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{3.0f, 5.0f, 8.0f, 1e38f};
 *     const V y{4.0f, 12.0f, 15.0f, 1e38f};
 *
 *     std::cout << raze::math::hypot(x, y) << " | "
 *               << raze::math::hypot(2.0f, 3.0f, 6.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [5, 13, 17, 1.41421e+38] | 7
 * ```
 *
 * ### See also
 * `raze::math::sqrt`, `raze::math::abs`
*/
constexpr inline auto hypot = options::functor<configurable_hypot_t>;

__RAZE_MATH_NAMESPACE_END
#endif
