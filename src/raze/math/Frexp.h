#ifndef RAZE_GUARD_SRC_RAZE_MATH_FREXP_H_
#define RAZE_GUARD_SRC_RAZE_MATH_FREXP_H_
#include <src/raze/math/MathBackendIncludes.h>
#include <utility>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_frexp_t : options::conditional_callable<configurable_frexp_t, Options> {
    template <vx::vla_fp_simd_type V, vx::vla_simd_type IV>
    raze_always_inline void operator()(const V& x, V& out_m, IV& out_e) const noexcept {
        using Value = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        vx::frexp_out_<isa, Value>(vx::arch_tag<isa>, x, out_m, out_e);
    }

    template <vx::vla_ref_type R, vx::vla_fp_simd_type V, vx::vla_simd_type IV>
    raze_always_inline void operator()(const R& x, V& out_m, IV& out_e) const noexcept {
        (*this)(x._raw, out_m, out_e);
    }

    template <vx::floating_point_simd V>
    raze_nodiscard raze_always_inline auto operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <std::floating_point T>
    raze_nodiscard raze_always_inline std::pair<T, int> operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <std::floating_point T>
    static raze_always_inline std::pair<T, int> deferred_call(auto, const T& x) noexcept {
        int e = 0;
        const T m = std::frexp(x, &e);
        return { m, e };
    }

    template <vx::floating_point_simd V>
    static raze_always_inline auto deferred_call(auto, const V& x) noexcept {
        using Value = typename V::value_type;
        using IntT = vx::math_int_t<Value>;
        using Abi = typename V::abi_type;
        using IntV = vx::simd<IntT, Abi>;
        V m(uninitialized);
        IntV e(uninitialized);
        auto chunk_op = [&] <class Cm, class Ce, class Cx> (Cm& dm, Ce& de, const Cx& cx) raze_always_inline_lambda {
            using RawI = std::remove_cvref_t<decltype(vx::ustorage(de))>;
            vx::frexp_out_<Abi::isa, Value, std::remove_cvref_t<decltype(vx::ustorage(cx))>, RawI>(
                vx::arch_tag<Abi::isa>, vx::ustorage(cx), dm, de);
        };
        meta::for_each(chunk_op, m, e, x);
        return std::pair<V, IntV>{ m, e };
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Decomposes floating-point elements into normalized mantissa `m` (`|m| ∈ [0.5, 1)`) and integer exponent `e` such that `x == m * 2^e`.
 *
 * ### Declarations
 * ```cpp
 * template <vx::floating_point_simd V>
 * std::pair<V, vx::simd<IntT, Abi>> operator()(const V& x) const noexcept;
 *
 * template <std::floating_point T>
 * std::pair<T, int> operator()(const T& x) const noexcept;
 *
 * template <vx::vla_fp_simd_type V, vx::vla_simd_type IV>
 * void operator()(const V& x, V& out_m, IV& out_e) const noexcept;
 * ```
 *
 * ### Notes
 * For `x == ±0.0`, `±Inf`, or `NaN`, returns `{x, 0}`. `IntT` is `i32` for `f32` and `i64` for `f64`.
 *
 * ### See also
 * `raze::math::ldexp`, `raze::math::logb`, `raze::math::ilogb`, `raze::math::modf`
*/
constexpr inline auto frexp = options::functor<configurable_frexp_t>;

__RAZE_MATH_NAMESPACE_END
#endif

