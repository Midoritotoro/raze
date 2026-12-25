#ifndef RAZE_GUARD_SRC_RAZE_MATH_SINCOS_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SINCOS_H_
#include <src/raze/math/MathBackendIncludes.h>
#include <utility>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_sincos_t : options::conditional_callable<configurable_sincos_t, Options, fast_option> {
    template <vx::vla_fp_simd_type V>
    raze_always_inline void operator()(const V& x, V& out_s, V& out_c) const noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& cond = this->options()[options::condition_key];
            if constexpr (Mask::has_alternative) {
                const V alt = vx::vla_cast_alt<V>(cond.alternative());
                vx::sincos_out_<isa, Value, Options::contains(fast)>(vx::arch_tag<isa>, x, out_s, out_c, cond.mask(), alt, alt);
            }
            else vx::sincos_out_<isa, Value, Options::contains(fast)>(vx::arch_tag<isa>, x, out_s, out_c, cond.mask());
        }
        else vx::sincos_out_<isa, Value, Options::contains(fast)>(vx::arch_tag<isa>, x, out_s, out_c);
    }

    template <vx::vla_ref_type R, vx::vla_fp_simd_type V>
    raze_always_inline void operator()(const R& x, V& out_s, V& out_c) const noexcept {
        if constexpr (vx::is_rvv_vla_active_v) {
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
            if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                const auto _raze_pg = vx::vla_extract_pg(x);
                if constexpr (requires { (*this)[_raze_pg](x._raw, out_s, out_c); }) {
                    (*this)[_raze_pg](x._raw, out_s, out_c);
                    return;
                }
            }
        }
        (*this)(x._raw, out_s, out_c);
    }

    template <vx::floating_point_simd V>
    raze_nodiscard raze_always_inline std::pair<V, V> operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <std::floating_point T>
    raze_nodiscard raze_always_inline std::pair<T, T> operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <std::floating_point T>
    static raze_always_inline std::pair<T, T> deferred_call(auto opts, const T& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if (cond.mask()) return { std::sin(x), std::cos(x) };
            if constexpr (Mask::has_alternative) {
                const T a = static_cast<T>(cond.alternative());
                return { a, a };
            }
            return { T(0), T(0) };
        }
        return { std::sin(x), std::cos(x) };
    }

    template <vx::floating_point_simd V>
    static raze_always_inline std::pair<V, V> deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;
        V s(uninitialized), c(uninitialized);
        auto chunk_op = [&] <class Cs, class Cc, class Cx, class ... Args>
            (Cs& ds, Cc& dc, const Cx& cx, Args&& ... args) raze_always_inline_lambda
        {
            auto [rs, rc] = vx::sincos_<Abi::isa, Value, Options::contains(fast)>(vx::arch_tag<Abi::isa>, vx::ustorage(cx), vx::ustorage<Args>(args)...);
            ds = rs;
            dc = rc;
        };
        if constexpr (options::complete_mask<Mask>) {
            auto cond = opts[options::condition_key];
            if constexpr (Mask::has_alternative) {
                const auto alt = cond.alternative();
                meta::for_each(chunk_op, s, c, x, cond.mask(), alt, alt);
            }
            else meta::for_each(chunk_op, s, c, x, cond.mask());
        }
        else meta::for_each(chunk_op, s, c, x);
        return { s, c };
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Simultaneously computes the element-wise sine and cosine of a floating-point scalar, fixed-width SIMD vector, or VLA vector.
 *
 * ### Declarations
 * ```cpp
 * template <vx::floating_point_simd V>
 * std::pair<V, V> operator()(const V& x) const noexcept;
 *
 * template <std::floating_point T>
 * std::pair<T, T> operator()(const T& x) const noexcept;
 *
 * template <vx::vla_fp_simd_type V>
 * void operator()(const V& x, V& out_s, V& out_c) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — Input angle in radians (floating-point scalar, fixed-width SIMD vector, or VLA vector).
 * - `out_s`, `out_c` — Output references receiving `sin(x)` and `cos(x)` in the VLA (`dsimd`) overload
 *   (sizeless SVE/RVV vectors cannot be returned inside `std::pair`).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics. When masked, both outputs receive zero (`[m]`, `[cond]`) or `src` / `fallback`
 * (`[m, src]`, `[cond, fallback]`) in unselected lanes.
 *
 * ### Return value
 * For scalar and fixed-width SIMD inputs, returns `std::pair{sin(x), cos(x)}`.
 * For VLA (`dsimd`) inputs, returns `void` and writes results to `out_s` and `out_c`.
 *
 * ### Notes
 * Shares range reduction between sine and cosine in platform SIMD backends (`x86`, `NEON`, `SVE`,
 * `RVV`), avoiding redundant argument reduction. Preserves `sin(±0.0) == ±0.0`, `cos(±0.0) == 1.0`,
 * and returns `{NaN, NaN}` for `±Inf` and `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{0.0f, raze::math::half_pi_v<float>, raze::math::pi_v<float>, -raze::math::half_pi_v<float>};
 *     auto [s, c] = raze::math::sincos(x);
 *     std::cout << "sin: " << s << " | cos: " << c << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * sin: [0, 1, -8.74228e-08, -1] | cos: [1, -4.37114e-08, -1, -4.37114e-08]
 * ```
 *
 * ### See also
 * `raze::math::sin`, `raze::math::cos`, `raze::math::tan`, `raze::math::cot`
*/
constexpr inline auto sincos = options::functor<configurable_sincos_t>;

__RAZE_MATH_NAMESPACE_END
#endif
