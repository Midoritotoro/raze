#ifndef RAZE_GUARD_SRC_RAZE_MATH_SINCOSPI_H_
#define RAZE_GUARD_SRC_RAZE_MATH_SINCOSPI_H_
#include <src/raze/math/MathBackendIncludes.h>
#include <src/raze/math/Options.h>
#include <utility>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_sincospi_t : options::conditional_callable<configurable_sincospi_t, Options, fast_option> {
    template <vx::vla_fp_simd_type V>
    raze_always_inline void operator()(const V& x, V& out_s, V& out_c) const noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& cond = this->options()[options::condition_key];
            if constexpr (Mask::has_alternative) {
                const V alt = vx::vla_cast_alt<V>(cond.alternative());
                vx::sincospi_out_<isa, Value, Options::contains(fast)>(vx::arch_tag<isa>, x, out_s, out_c, cond.mask(), alt, alt);
            }
            else vx::sincospi_out_<isa, Value, Options::contains(fast)>(vx::arch_tag<isa>, x, out_s, out_c, cond.mask());
        }
        else vx::sincospi_out_<isa, Value, Options::contains(fast)>(vx::arch_tag<isa>, x, out_s, out_c);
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
            if (cond.mask()) return { vx::cpu_scalar_sinpi(x), vx::cpu_scalar_cospi(x) };
            if constexpr (Mask::has_alternative) {
                const T a = static_cast<T>(cond.alternative());
                return { a, a };
            }
            return { T(0), T(0) };
        }
        return { vx::cpu_scalar_sinpi(x), vx::cpu_scalar_cospi(x) };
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
            auto [rs, rc] = vx::sincospi_<Abi::isa, Value, Options::contains(fast)>(vx::arch_tag<Abi::isa>, vx::ustorage(cx), vx::ustorage<Args>(args)...);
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
 * @brief Simultaneously computes `sin(π * x)` and `cos(π * x)` for scalars, fixed-width SIMD vectors, and VLA vectors.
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
 * ### Options
 * - `raze::math::fast` — Skips exact integer-limit, zero-sign, and non-finite checks.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### See also
 * `raze::math::sinpi`, `raze::math::cospi`, `raze::math::tanpi`, `raze::math::sincos`
*/
constexpr inline auto sincospi = options::functor<configurable_sincospi_t>;

__RAZE_MATH_NAMESPACE_END
#endif

