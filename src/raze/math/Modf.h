#ifndef RAZE_GUARD_SRC_RAZE_MATH_MODF_H_
#define RAZE_GUARD_SRC_RAZE_MATH_MODF_H_
#include <src/raze/math/MathBackendIncludes.h>
#include <utility>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_modf_t : options::conditional_callable<configurable_modf_t, Options> {
    template <vx::vla_fp_simd_type V>
    raze_always_inline void operator()(const V& x, V& out_frac, V& out_int) const noexcept {
        using Value = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        vx::modf_out_<isa, Value>(vx::arch_tag<isa>, x, out_frac, out_int);
    }

    template <vx::vla_ref_type R, vx::vla_fp_simd_type V>
    raze_always_inline void operator()(const R& x, V& out_frac, V& out_int) const noexcept {
        (*this)(x._raw, out_frac, out_int);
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
    static raze_always_inline std::pair<T, T> deferred_call(auto, const T& x) noexcept {
        T ip{};
        const T fr = std::modf(x, &ip);
        return { fr, ip };
    }

    template <vx::floating_point_simd V>
    static raze_always_inline std::pair<V, V> deferred_call(auto, const V& x) noexcept {
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;
        V fr(uninitialized), ip(uninitialized);
        auto chunk_op = [&] <class Cf, class Ci, class Cx> (Cf& df, Ci& di, const Cx& cx) raze_always_inline_lambda {
            vx::modf_out_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(cx), df, di);
        };
        meta::for_each(chunk_op, fr, ip, x);
        return { fr, ip };
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Splits floating-point elements into signed fractional and integral parts `{frac, intpart}` (`std::modf`).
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
 * void operator()(const V& x, V& out_frac, V& out_int) const noexcept;
 * ```
 *
 * ### Notes
 * Both parts carry the sign of `x` (including `modf(±Inf) == {±0.0, ±Inf}`).
 *
 * ### See also
 * `raze::math::fract`, `raze::math::trunc`, `raze::math::frexp`
*/
constexpr inline auto modf = options::functor<configurable_modf_t>;

__RAZE_MATH_NAMESPACE_END
#endif

