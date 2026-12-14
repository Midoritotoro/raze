#ifndef RAZE_GUARD_SRC_RAZE_MATH_TAN_H_
#define RAZE_GUARD_SRC_RAZE_MATH_TAN_H_
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/merge/Select.h>
#include <src/raze/math/MathDispatch.h>
#include <src/raze/math/MathConstants.h>
#include <src/raze/math/SinTables.h>
#include <cmath>


__RAZE_MATH_NAMESPACE_BEGIN

template <std::floating_point T>
raze_always_inline T tan_impl(T x) noexcept {
    return std::tan(x);
}

template <vx::floating_point_simd V>
raze_always_inline V tan_impl(const V& x) noexcept {
    V r;

    for (auto i = 0; i < x.size(); ++i)
        r[i] = tan_impl(x[i]);

    return r;
}

template <class Options>
struct configurable_tan_t: options::conditional_callable<configurable_tan_t, Options> {
    RAZE_LAZY_UNARY_OP(tan_op)

    template <vx::vla_fp_simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vx::vla_fp_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x) noexcept {
        return vla_trig_apply<Options>(opts, x, [](auto v) raze_always_inline_lambda { return tan_impl(v); });
    }

    template <vx::floating_point_simd_or_scalar_type T>
    raze_nodiscard raze_always_inline T operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <std::floating_point T>
    static raze_always_inline auto deferred_call(auto opts, const T& x) noexcept {
        return vx::apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return tan_impl(x);
        });
    }

    template <vx::floating_point_simd V>
    static raze_always_inline auto deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            const auto mask = condition.mask();

            if constexpr (Mask::has_alternative)
                return vx::select[mask][condition.alternative()](tan_impl(x));
            else return vx::select[mask](tan_impl(x));
        }
        else return tan_impl(x);
    }
};

/**
 * @ingroup raze_math
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise tangent of a floating-point scalar or SIMD vector (in radians).
 *
 * ### Declarations
 * ```cpp
 * template <vx::floating_point_simd_or_scalar_type T>
 * T operator()(const T& x) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — Angle in radians (floating-point scalar or SIMD vector).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `std::tan(x)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Follows `std::tan` IEEE-754 special-value behavior: `tan(±0.0) == ±0.0`, and `±Inf` or `NaN`
 * yield `NaN`.
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <iomanip>
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const std::array<float, 4> in{0.0f, 0.5f, 1.0f, -1.0f};
 *     const std::array<float, 4> fb{9.0f, 9.0f, 9.0f, 9.0f};
 *     const V x = raze::vx::load<V>(in.data());
 *     const V alt = raze::vx::load<V>(fb.data());
 *     const auto m = (x >= 0.0f);
 *
 *     const V r1 = raze::math::tan(x);
 *     const V r2 = raze::math::tan[m, alt](x);
 *     std::cout << std::fixed << std::setprecision(4);
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::tan(0.0f)
 *               << ' ' << raze::math::tan[false, 2.0f](1.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * 0.0000 0.5463 1.5574 -1.5574 | 0.0000 0.5463 1.5574 9.0000 | 0.0000 2.0000
 * ```
 *
 * ### See also
 * `raze::math::sin`, `raze::math::cos`
*/
constexpr inline auto tan = options::functor<configurable_tan_t>;

__RAZE_MATH_NAMESPACE_END
#endif
