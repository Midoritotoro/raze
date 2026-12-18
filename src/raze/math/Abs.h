#ifndef RAZE_GUARD_SRC_RAZE_MATH_ABS_H_
#define RAZE_GUARD_SRC_RAZE_MATH_ABS_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Storage.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <cmath>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Abs.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Abs.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Abs.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Abs.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Abs.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Abs.h>
#endif


__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_abs_t: options::conditional_callable<configurable_abs_t, Options> {
    RAZE_LAZY_UNARY_OP(abs_op)

    template <vx::scalar_arithmetic_type T>
    raze_nodiscard raze_always_inline constexpr T operator()(const T& x) const noexcept {
        return options::dispatch_call(*this, x);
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
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vx::abs_<isa, Elem>(vx::arch_tag<isa>, x, condition.mask(), vx::vla_cast_alt<V>(condition.alternative()));
            else
                return vx::abs_<isa, Elem>(vx::arch_tag<isa>, x, condition.mask());
        }
        else {
            return vx::abs_<isa, Elem>(vx::arch_tag<isa>, x);
        }
    }

    template <vx::simd_type V>
    raze_nodiscard raze_always_inline V operator()(const V& x) const noexcept {
        return options::dispatch_call(*this, x);
    }

    template <vx::scalar_arithmetic_type T>
    static raze_always_inline constexpr T scalar_abs(const T& x) noexcept {
        return vx::cpu_scalar_ops<T>::abs(x);
    }

    template <vx::scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x) noexcept {
        return vx::apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return vx::cpu_scalar_ops<T>::abs(x);
        });
    }

    template <vx::simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::abs_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            const auto mask = condition.mask();

            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, mask, condition.alternative());
            else
                meta::for_each(chunk_op, r, mask);
        }
        else {
            meta::for_each(chunk_op, r);
        }

        return r;
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise absolute value of an arithmetic scalar or SIMD vector.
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
 * The element-wise absolute value `|x|`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or
 * filled from `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Clears the IEEE-754 sign bit for floating-point types (including `-0.0`, `-Inf`, and `-NaN`).
 * Unsigned integers are returned unchanged; for signed integers, the minimum representable
 * value (such as `INT_MIN`) wraps to itself via unsigned negation without undefined behavior.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-3.5f, 2.0f, -0.5f, 4.0f};
 *     const V alt{10.0f, 10.0f, 10.0f, 10.0f};
 *     const auto m = (x < 0.0f);
 *
 *     const V r1 = raze::math::abs(x);
 *     const V r2 = raze::math::abs[m, alt](x);
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::abs(-7)
 *               << ' ' << raze::math::abs[false, 99](-7) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * 3.5 2 0.5 4 | 3.5 10 0.5 10 | 7 99
 * ```
 *
 * ### See also
 * `raze::math::copysign`, `raze::math::signbit`
*/
constexpr inline auto abs = options::functor<configurable_abs_t>;

__RAZE_MATH_NAMESPACE_END
#endif
