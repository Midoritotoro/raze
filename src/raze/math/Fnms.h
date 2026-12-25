#ifndef RAZE_GUARD_SRC_RAZE_MATH_FNMS_H_
#define RAZE_GUARD_SRC_RAZE_MATH_FNMS_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Storage.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Fnms.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Fnms.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Fnms.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Fnms.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Fnms.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Fnms.h>
#endif


__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_fnms_t: options::conditional_callable<configurable_fnms_t, Options> {
    RAZE_LAZY_TERNARY_OP(fnms_op)

    template <class A, class B, class C>
        requires ((vx::vla_simd_type<A> || vx::vla_simd_type<B> || vx::vla_simd_type<C>) &&
                  !vx::vla_ref_type<A> && !vx::vla_ref_type<B> && !vx::vla_ref_type<C>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y, const C& z) const noexcept {
        using V = std::conditional_t<vx::vla_simd_type<A>, std::remove_cvref_t<A>,
            std::conditional_t<vx::vla_simd_type<B>, std::remove_cvref_t<B>,
            std::remove_cvref_t<C>>>;
        using Elem = vx::vla_value_type_t<V>;

        auto norm = []<class Arg>(const Arg& a) raze_always_inline_lambda {
            if constexpr (vx::vla_simd_type<Arg>) return a;
            else return vx::broadcast_<vx::target_isa(), V>(vx::arch_tag<vx::target_isa()>, static_cast<Elem>(a));
        };

        return options::dispatch_call(*this, norm(x), norm(y), norm(z));
    }

    template <vx::vla_simd_type V>
    static raze_always_inline V deferred_call(auto opts, const V& x, const V& y, const V& z) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vx::vla_value_type_t<V>;
        constexpr auto isa = vx::target_isa();
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return vx::fnms_<isa, Elem>(vx::arch_tag<isa>, x, y, z, condition.mask(), vx::vla_cast_alt<V>(condition.alternative()));
            else
                return vx::fnms_<isa, Elem>(vx::arch_tag<isa>, x, y, z, condition.mask());
        }
        else {
            return vx::fnms_<isa, Elem>(vx::arch_tag<isa>, x, y, z);
        }
    }

    template <class A, class B, class C>
        requires (vx::__valid_elementwise_args<false, vx::any_element, A, B, C> &&
                  !vx::vla_simd_type<A> && !vx::vla_simd_type<B> && !vx::vla_simd_type<C> &&
                  !vx::vla_ref_type<A> && !vx::vla_ref_type<B> && !vx::vla_ref_type<C>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y, const C& z) const noexcept {
        using V = vx::__first_vector_t<false, A, B, C>;
        return options::dispatch_call(*this,
            vx::__normalize_arg<V>(x),
            vx::__normalize_arg<V>(y),
            vx::__normalize_arg<V>(z));
    }

    template <vx::scalar_arithmetic_type T1, vx::scalar_arithmetic_type T2, vx::scalar_arithmetic_type T3>
    raze_nodiscard raze_always_inline constexpr auto operator()(const T1& x, const T2& y, const T3& z) const noexcept {
        using T = std::common_type_t<T1, T2, T3>;
        return options::dispatch_call(*this, static_cast<T>(x), static_cast<T>(y), static_cast<T>(z));
    }

    template <vx::scalar_arithmetic_type T>
    static raze_always_inline constexpr T deferred_call(auto opts, const T& x, const T& y, const T& z) noexcept {
        return vx::apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
            return vx::cpu_scalar_ops<T>::fnms(x, y, z);
        });
    }

    template <vx::simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y, const V& z) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            chunk = vx::fnms_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
        };

        if constexpr (options::complete_mask<Mask>) {
            auto condition = opts[options::condition_key];

            if constexpr (Mask::has_alternative)
                meta::for_each(chunk_op, r, y, z, 
                    condition.mask(), condition.alternative());
            else
                meta::for_each(chunk_op, r, y, z,
                    condition.mask());
        }
        else {
            meta::for_each(chunk_op, r, y, z);
        }

        return r;
    }
};

/**
 * @ingroup raze_math
 * @razeheader{raze/math/Math.h}
 * @memberof raze::math
 * @hideinitializer
 * @brief Computes the element-wise fused negative multiply-subtract `-(x * y) - z`.
 *
 * ### Declarations
 * ```cpp
 * template <class A, class B, class C>
 *     requires (vx::simd_type<A> || vx::simd_type<B> || vx::simd_type<C>)
 * auto operator()(const A& x, const B& y, const C& z) const noexcept;
 *
 * template <vx::scalar_arithmetic_type T1, vx::scalar_arithmetic_type T2, vx::scalar_arithmetic_type T3>
 * constexpr auto operator()(const T1& x, const T2& y, const T3& z) const noexcept;
 * ```
 *
 * ### Parameters
 * - `x` — First multiplicand (SIMD vector or scalar arithmetic value).
 * - `y` — Second multiplicand (SIMD vector or scalar arithmetic value).
 * - `z` — Subtrahend (SIMD vector or scalar arithmetic value).
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `-(x * y) - z`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Supports both floating-point and integral arithmetic types (excluding `bool`), as well as mixed
 * vector/scalar combinations. Uses hardware fused negative multiply-subtract (`fnmsub`, single rounding)
 * on FMA-capable SIMD targets and `std::fma(-x, y, -z)` for runtime scalar floating-point values;
 * integral arithmetic wraps modulo `2^N`.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/math/Math.h>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
 *     const V x{2.0f, -3.0f, 4.0f, 0.5f};
 *     const V y{3.0f, 2.0f, 1.5f, 8.0f};
 *     const V z{1.0f, 1.0f, -2.0f, 1.0f};
 *     const V alt{99.0f, 99.0f, 99.0f, 99.0f};
 *     const auto m = (x > 1.0f);
 *
 *     const V r1 = raze::math::fnms(x, y, z);
 *     const V r2 = raze::math::fnms[m, alt](x, y, z);
 *     std::cout << r1 << " | " << r2 << " | " << raze::math::fnms(2.0f, 3.0f, 1.0f)
 *               << ' ' << raze::math::fnms[false, 99.0f](2.0f, 3.0f, 1.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [-7, 5, -4, -5] | [-7, 99, -4, 99] | -7 99
 * ```
 *
 * ### See also
 * `raze::math::fma`, `raze::math::fms`, `raze::math::fnma`
*/
constexpr inline auto fnms = options::functor<configurable_fnms_t>;

__RAZE_MATH_NAMESPACE_END
#endif
