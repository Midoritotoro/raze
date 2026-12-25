#ifndef RAZE_GUARD_SRC_RAZE_MATH_CLAMP_H_
#define RAZE_GUARD_SRC_RAZE_MATH_CLAMP_H_
#include <raze/vx/Simd.h>
#include <src/raze/math/MinMax.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/configurable/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/configurable/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/configurable/compare/IsLess.h>
#include <src/raze/vx/hw/configurable/merge/Select.h>

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_clamp_t : options::conditional_callable<configurable_clamp_t, Options> {
    RAZE_LAZY_TERNARY_OP(clamp_op)

    template <class A, class B, class C>
        requires (vx::__valid_elementwise_args<false, vx::any_element, A, B, C>)
    raze_nodiscard raze_always_inline auto operator()(const A& v, const B& low, const C& high) const noexcept {
        using V = vx::__first_vector_t<false, A, B, C>;
        return options::dispatch_call(*this,
            vx::__normalize_arg<V>(v),
            vx::__normalize_arg<V>(low),
            vx::__normalize_arg<V>(high));
    }

    template <vx::scalar_arithmetic_type T1, vx::scalar_arithmetic_type T2, vx::scalar_arithmetic_type T3>
    raze_nodiscard raze_always_inline constexpr std::common_type_t<T1, T2, T3>
        operator()(const T1& v, const T2& low, const T3& high) const noexcept
    {
        return options::dispatch_call(*this, v, low, high);
    }

    template <vx::scalar_arithmetic_type T1, vx::scalar_arithmetic_type T2, vx::scalar_arithmetic_type T3>
    static raze_always_inline constexpr std::common_type_t<T1, T2, T3>
        deferred_call(auto opts, const T1& v, const T2& low, const T3& high) noexcept
    {
        using T = std::common_type_t<T1, T2, T3>;
        using Mask = options::fetch_t<options::condition_key, Options>;

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            const auto mask = condition.mask();

            if constexpr (Mask::has_alternative)
                return mask ? static_cast<T>(math::min(math::max(v, low), high)) : static_cast<T>(condition.alternative());
            else
                return mask ? static_cast<T>(math::min(math::max(v, low), high)) : T(0);
        }
        else {
            return static_cast<T>(math::min(math::max(v, low), high));
        }
    }

    template <class V>
        requires (vx::simd_type<V> || vx::vla_simd_type<V>)
    static raze_always_inline V deferred_call(auto opts, const V& v, const V& low, const V& high) noexcept {
        using Elem = typename vx::__elem_value_type<V>::type;
        if constexpr (std::floating_point<Elem>) {
            const auto clamped = vx::select(vx::is_less(v, low), low, vx::select(vx::is_less(high, v), high, v));
            return vx::select[opts](clamped);
        }
        else {
            return vx::vmin[opts](vx::vmax(v, low), high);
        }
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Clamps a scalar or every lane of a SIMD vector to `[low, high]`.
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B, class C>
 *     requires (vx::__valid_elementwise_args<false, vx::any_element, A, B, C>)
 * auto operator()(const A& v, const B& low, const C& high) const noexcept;
 *
 * template <vx::scalar_arithmetic_type T1, vx::scalar_arithmetic_type T2, vx::scalar_arithmetic_type T3>
 * constexpr std::common_type_t<T1, T2, T3> operator()(const T1& v, const T2& low, const T3& high) const noexcept;
 * ```
 *
 * ### Parameters
 * - `v` — Input values to clamp (SIMD vector or scalar arithmetic value).
 * - `low` — Lower bound (SIMD vector or scalar; broadcast when paired with a vector).
 * - `high` — Upper bound (SIMD vector or scalar; broadcast when paired with a vector).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `min(max(v, low), high)`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or
 * filled from `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Supports both integral and floating-point arithmetic types (excluding `bool`), as well as mixed
 * vector/scalar arguments. Assumes `low <= high` in each active lane.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *     const V v{-5, 4, 15, 8};
 *     const V alt{99, 99, 99, 99};
 *     const auto m = (v >= 0);
 *
 *     const V r1 = raze::math::clamp(v, 0, 10);
 *     const V r2 = raze::math::clamp[m, alt](v, 0, 10);
 *     std::cout << r1 << " | " << r2 << " | " << raze::math::clamp(15, 0, 10)
 *               << ' ' << raze::math::clamp[false, -1](15, 0, 10) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [0, 4, 10, 8] | [99, 4, 10, 8] | 10 -1
 * ```
 *
 * ### See also
 * `raze::math::min`, `raze::math::max`, `raze::vx::vertical_min`, `raze::vx::vertical_max`
*/
constexpr inline auto clamp = options::functor<configurable_clamp_t>;

__RAZE_MATH_NAMESPACE_END
#endif
