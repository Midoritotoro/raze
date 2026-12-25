#ifndef RAZE_GUARD_SRC_RAZE_MATH_MIDPOINT_H_
#define RAZE_GUARD_SRC_RAZE_MATH_MIDPOINT_H_
#include <src/raze/math/MathBackendIncludes.h>
#include <numeric>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_midpoint_t : options::conditional_callable<configurable_midpoint_t, Options> {
    using expr_op = ::raze::meta::expr_ops::midpoint_op;

    template <class A, class B>
        requires (::raze::meta::any_expr_node_v<A, B> &&
                  !vx::simd_type<A> && !vx::simd_type<B> &&
                  !vx::vla_simd_type<A> && !vx::vla_simd_type<B>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& a, const B& b) const noexcept {
        return ::raze::meta::make_expr<expr_op>(a, b);
    }

    template <class A, class B>
        requires ((vx::vla_ref_type<A> || vx::vla_ref_type<B>) && !::raze::meta::any_expr_node_v<A, B>)
    raze_nodiscard raze_always_inline auto operator()(const A& a, const B& b) const noexcept {
        if constexpr (vx::is_rvv_vla_active_v) {
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
            if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                const auto _raze_pg = vx::vla_extract_pg(a, b);
                if constexpr (requires { (*this)[_raze_pg](vx::vla_unwrap(a), vx::vla_unwrap(b)); })
                    return (*this)[_raze_pg](vx::vla_unwrap(a), vx::vla_unwrap(b));
            }
        }
        return (*this)(vx::vla_unwrap(a), vx::vla_unwrap(b));
    }

    template <class A, class B>
        requires (vx::__valid_elementwise_args<false, vx::any_element, A, B>)
    raze_nodiscard raze_always_inline auto operator()(const A& a, const B& b) const noexcept {
        using V = vx::__first_vector_t<false, A, B>;
        return options::dispatch_call(*this, vx::__normalize_arg<V>(a), vx::__normalize_arg<V>(b));
    }

    template <vx::scalar_arithmetic_type T1, vx::scalar_arithmetic_type T2>
    raze_nodiscard raze_always_inline constexpr std::common_type_t<T1, T2>
        operator()(const T1& a, const T2& b) const noexcept
    {
        using T = std::common_type_t<T1, T2>;
        return options::dispatch_call(*this, static_cast<T>(a), static_cast<T>(b));
    }

    template <vx::scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& a, const T& b) noexcept {
        return vx::apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return std::midpoint(a, b);
        });
    }

    template <vx::vla_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& a, const V& b) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vx::midpoint_<isa, Elem>(vx::arch_tag<isa>, a, b, cond.mask(), vx::vla_cast_alt<V>(cond.alternative()));
            return vx::midpoint_<isa, Elem>(vx::arch_tag<isa>, a, b, cond.mask());
        }
        return vx::midpoint_<isa, Elem>(vx::arch_tag<isa>, a, b);
    }

    template <vx::simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& a, const V& b) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;
        V r = a;
        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::midpoint_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative) meta::for_each(chunk_op, r, b, cond.mask(), cond.alternative());
            else meta::for_each(chunk_op, r, b, cond.mask());
        }
        else meta::for_each(chunk_op, r, b);
        return r;
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise overflow-safe midpoint between `a` and `b` (matching C++20 `std::midpoint`).
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B>
 *     requires (vx::__valid_elementwise_args<false, vx::any_element, A, B>)
 * auto operator()(const A& a, const B& b) const noexcept;
 *
 * template <vx::scalar_arithmetic_type T1, vx::scalar_arithmetic_type T2>
 * constexpr std::common_type_t<T1, T2> operator()(const T1& a, const T2& b) const noexcept;
 * ```
 *
 * ### Parameters
 * - `a`, `b` — Integral (excluding `bool`) or floating-point scalars / SIMD vectors.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Overflow-safe midpoint `(a + b) / 2`, rounding odd integer midpoints toward `a` (matching
 * `std::midpoint`). Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from `src` /
 * `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * - **Integral SIMD**: uses branchless `(a & b) + ((a ^ b) >> 1) + ((a > b) ? ((a ^ b) & 1) : 0)`
 *   so `INT_MIN`/`INT_MAX` and `UINT_MAX` never overflow.
 * - **Floating-point SIMD**: halves operands individually near `max()/2` and avoids double rounding
 *   near `min()*2`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <limits>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using Vi = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *     const int hi = std::numeric_limits<int>::max();
 *     const Vi a{1, 2, hi, -5};
 *     const Vi b{2, 1, hi - 2, 5};
 *     std::cout << raze::math::midpoint(a, b) << " | "
 *               << raze::math::midpoint(1.0f, 3.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [1, 2, 2147483646, 0] | 2
 * ```
 *
 * ### See also
 * `raze::math::lerp`
*/
constexpr inline auto midpoint = options::functor<configurable_midpoint_t>;

__RAZE_MATH_NAMESPACE_END
#endif

