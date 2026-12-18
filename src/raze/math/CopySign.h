#ifndef RAZE_GUARD_SRC_RAZE_MATH_COPYSIGN_H_
#define RAZE_GUARD_SRC_RAZE_MATH_COPYSIGN_H_
#include <src/raze/math/MathDispatch.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/CopySign.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/CopySign.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/CopySign.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/CopySign.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/CopySign.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/CopySign.h>
#endif

__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_copysign_t : options::conditional_callable<configurable_copysign_t, Options> {
    RAZE_LAZY_BINARY_OP(copysign_op)

    template <class A, class B>
        requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y) const noexcept {
        using V = vx::__first_vector_t<false, A, B>;
        return options::dispatch_call(*this, vx::__normalize_arg<V>(x), vx::__normalize_arg<V>(y));
    }

    template <std::floating_point T1, std::floating_point T2>
    raze_nodiscard raze_always_inline constexpr std::common_type_t<T1, T2>
        operator()(const T1& x, const T2& y) const noexcept
    {
        using T = std::common_type_t<T1, T2>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y));
    }

    template <std::floating_point T>
    raze_nodiscard static raze_always_inline constexpr T scalar_copysign(T x, T y) noexcept {
        if constexpr (sizeof(T) == 4 || sizeof(T) == 8) {
            using Bits = fp_bits<T>;
            using U = typename Bits::uint_type;
            return math::bit_cast<T>((math::bit_cast<U>(x) & Bits::abs_mask) | (math::bit_cast<U>(y) & Bits::sign_mask));
        }
        else {
            return std::copysign(x, y);
        }
    }

    template <std::floating_point T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];
            const auto mask = condition.mask();

            if constexpr (Mask::has_alternative)
                return mask ? scalar_copysign(x, y) : static_cast<T>(condition.alternative());
            else
                return mask ? scalar_copysign(x, y) : T(0);
        }
        else {
            return scalar_copysign(x, y);
        }
    }

    template <vx::vla_fp_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vx::copysign_<isa, Elem>(vx::arch_tag<isa>, x, y, condition.mask(), vx::vla_cast_alt<V>(condition.alternative()));
            else
                return vx::copysign_<isa, Elem>(vx::arch_tag<isa>, x, y, condition.mask());
        }
        else {
            return vx::copysign_<isa, Elem>(vx::arch_tag<isa>, x, y);
        }
    }

    template <vx::floating_point_simd V>
    static raze_always_inline V deferred_call(auto opts, const V& x, const V& y) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::copysign_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, y, condition.mask(), condition.alternative());
            else
                meta::for_each(chunk_op, r, y, condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, y);
        }

        return r;
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Composes floating-point values element-wise with the magnitude of `x` and the sign bit of `y`.
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B>
 *     requires (vx::__valid_elementwise_args<false, vx::floating_element, A, B>)
 * auto operator()(const A& x, const B& y) const noexcept;
 *
 * template <std::floating_point T1, std::floating_point T2>
 * constexpr std::common_type_t<T1, T2> operator()(const T1& x, const T2& y) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — Magnitude operand (floating-point scalar or SIMD vector).
 * - `y` — Sign operand (floating-point scalar or SIMD vector; broadcast when paired with a vector).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise value with magnitude `|x|` and the sign bit of `y`. Unselected lanes are zero-filled
 * (`[m]`, `[cond]`) or filled from `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Operates directly on the IEEE-754 sign bit, so signed zeros (`+0.0` / `-0.0`), infinities, and
 * `NaN` sign bits are copied faithfully.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{-1.5f, 2.5f, -3.5f, 4.5f};
 *     const V y{1.0f, -1.0f, -1.0f, 1.0f};
 *     const V alt{0.0f, 0.0f, 99.0f, 99.0f};
 *     const auto m = (x > 0.0f);
 *
 *     const V r1 = raze::math::copysign(x, y);
 *     const V r2 = raze::math::copysign[m, alt](x, -1.0f);
 *     for (int i = 0; i < 4; ++i) std::cout << r1[i] << ' ';
 *     std::cout << "| ";
 *     for (int i = 0; i < 4; ++i) std::cout << r2[i] << ' ';
 *     std::cout << "| " << raze::math::copysign(3.5f, -1.0f)
 *               << ' ' << raze::math::copysign[false, 7.0f](3.5f, -1.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * 1.5 -2.5 -3.5 4.5 | 0 -2.5 99 -4.5 | -3.5 7
 * ```
 *
 * ### See also
 * `raze::math::abs`, `raze::math::signbit`
*/
constexpr inline auto copysign = options::functor<configurable_copysign_t>;

__RAZE_MATH_NAMESPACE_END
#endif
