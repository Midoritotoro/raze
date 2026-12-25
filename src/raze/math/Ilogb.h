#ifndef RAZE_GUARD_SRC_RAZE_MATH_ILOGB_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ILOGB_H_
#include <src/raze/math/MathBackendIncludes.h>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_ilogb_t : options::conditional_callable<configurable_ilogb_t, Options> {
    using expr_op = ::raze::meta::expr_ops::ilogb_op;

    template <::raze::meta::expr_node E>
    raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x);
    }

    template <vx::vla_ref_type R>
    raze_nodiscard raze_always_inline auto operator()(const R& x) const noexcept {
        return (*this)(x._raw);
    }

    template <vx::vla_fp_simd_type V>
    raze_nodiscard raze_always_inline auto operator()(const V& x) const noexcept {
        using Value = vx::vla_value_type_t<V>;
        using IntV = vx::vla_raw_simd_t<vx::math_int_t<Value>>;
        constexpr auto isa = vx::target_isa();
        return vx::ilogb_<isa, Value, V, IntV>(vx::arch_tag<isa>, x);
    }

    template <vx::floating_point_simd V>
    raze_nodiscard raze_always_inline auto operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <std::floating_point T>
    raze_nodiscard raze_always_inline int operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <std::floating_point T>
    static raze_always_inline int deferred_call(auto, const T& x) noexcept {
        return std::ilogb(x);
    }

    template <vx::floating_point_simd V>
    static raze_always_inline auto deferred_call(auto, const V& x) noexcept {
        using Value = typename V::value_type;
        using IntT = vx::math_int_t<Value>;
        using Abi = typename V::abi_type;
        using IntV = vx::simd<IntT, Abi>;
        IntV r(uninitialized);
        auto chunk_op = [&] <class Ce, class Cx> (Ce& de, const Cx& cx) raze_always_inline_lambda {
            using RawI = std::remove_cvref_t<decltype(vx::ustorage(de))>;
            de = vx::ilogb_<Abi::isa, Value, std::remove_cvref_t<decltype(vx::ustorage(cx))>, RawI>(
                vx::arch_tag<Abi::isa>, vx::ustorage(cx));
        };
        meta::for_each(chunk_op, r, x);
        return r;
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Extracts the unbiased base-2 exponent of each floating-point element as a signed integer vector (`i32` for `f32`, `i64` for `f64`).
 *
 * ### Declarations
 * ```cpp
 * template <vx::floating_point_simd V>
 * vx::simd<IntT, Abi> operator()(const V& x) const noexcept;
 *
 * template <std::floating_point T>
 * int operator()(const T& x) const noexcept;
 * ```
 *
 * ### Notes
 * Matches `std::ilogb` special values: `FP_ILOGB0` for `±0.0`, `FP_ILOGBNAN` for `NaN`, and `INT_MAX` for `±Inf`.
 *
 * ### See also
 * `raze::math::logb`, `raze::math::frexp`, `raze::math::ldexp`
*/
constexpr inline auto ilogb = options::functor<configurable_ilogb_t>;

__RAZE_MATH_NAMESPACE_END
#endif

