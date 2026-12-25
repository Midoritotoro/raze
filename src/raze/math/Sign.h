#ifndef RAZE_GUARD_SRC_RAZE_MATH_SIGN_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SIGN_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_sign_t : options::conditional_callable<configurable_sign_t, Options> {
    using expr_op = ::raze::meta::expr_ops::sign_op;

    template <::raze::meta::expr_node E>
    raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x);
    }

    template <vx::vla_ref_type R>
    raze_nodiscard raze_always_inline auto operator()(const R& x) const noexcept {
        if constexpr (vx::is_rvv_vla_active_v) {
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
            if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                const auto _raze_pg = vx::vla_extract_pg(x);
                if constexpr (requires { (*this)[_raze_pg](x._raw); })
                    return (*this)[_raze_pg](x._raw);
            }
        }
        return (*this)(x._raw);
    }

    template <vx::vla_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vx::vla_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vx::sign_<isa, Elem>(vx::arch_tag<isa>, x, cond.mask(), vx::vla_cast_alt<V>(cond.alternative()));
            return vx::sign_<isa, Elem>(vx::arch_tag<isa>, x, cond.mask());
        }
        return vx::sign_<isa, Elem>(vx::arch_tag<isa>, x);
    }

    template <vx::simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vx::scalar_arithmetic_type T>
    raze_nodiscard raze_always_inline constexpr T operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vx::scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x) noexcept {
        return vx::apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return vx::cpu_scalar_sign(x);
        });
    }

    template <vx::simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;
        V r = x;
        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::sign_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative) meta::for_each(chunk_op, r, cond.mask(), cond.alternative());
            else meta::for_each(chunk_op, r, cond.mask());
        }
        else meta::for_each(chunk_op, r);
        return r;
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise signum (`-1`, `0`, or `+1`) of an arithmetic scalar or SIMD vector (matching `boost::math::sign`).
 *
 * ### Declarations
 * ```cpp
 * template <vx::simd_type V>
 * V operator()(const V& x) const noexcept;
 *
 * template <vx::scalar_arithmetic_type T>
 * constexpr T operator()(const T& x) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — Arithmetic scalar (excluding `bool`) or SIMD vector.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * `T(-1)` for negative inputs, `T(0)` (preserving `±0.0` for floating-point) for zero, `T(1)` for
 * positive inputs, and `NaN` for floating-point `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-5.0f, 0.0f, 3.5f, -0.25f};
 *     std::cout << raze::math::sign(x) << " | " << raze::math::sign(-42) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [-1, 0, 1, -1] | -1
 * ```
 *
 * ### See also
 * `raze::math::abs`, `raze::math::copysign`, `raze::math::signbit`
*/
constexpr inline auto sign = options::functor<configurable_sign_t>;

__RAZE_MATH_NAMESPACE_END
#endif

