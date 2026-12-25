#ifndef RAZE_GUARD_SRC_RAZE_MATH_FMS_H_
#define RAZE_GUARD_SRC_RAZE_MATH_FMS_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Storage.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/arithmetic/SaturatedOption.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Fms.h>
#    include <src/raze/vx/hw/arm/neon/arithmetic/Saturated.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Fms.h>
#    include <src/raze/vx/hw/arm/sve/arithmetic/Saturated.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Fms.h>
#  include <src/raze/vx/hw/ppc/arithmetic/Saturated.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Fms.h>
#  include <src/raze/vx/hw/riscv/arithmetic/Saturated.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Fms.h>
#  include <src/raze/vx/hw/wasm/arithmetic/Saturated.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Fms.h>
#  include <src/raze/vx/hw/x86/arithmetic/Saturated.h>
#endif


__RAZE_MATH_NAMESPACE_BEGIN

template <class Options>
struct configurable_fms_t : options::conditional_callable<configurable_fms_t, Options, vx::saturated_option> {
    using expr_op = std::conditional_t<Options::contains(vx::saturated), ::raze::meta::expr_ops::fms_sat_op, ::raze::meta::expr_ops::fms_op>;
    template <class A, class B, class C>
        requires (::raze::meta::any_expr_node_v<A, B, C> &&
                  !vx::simd_or_mask_type<A> && !vx::simd_or_mask_type<B> && !vx::simd_or_mask_type<C> &&
                  !vx::vla_simd_or_mask_type<A> && !vx::vla_simd_or_mask_type<B> && !vx::vla_simd_or_mask_type<C>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& y, const C& z) const noexcept {
        return ::raze::meta::make_expr<expr_op>(x, y, z);
    }

    template <class A, class B, class C>
        requires ((vx::vla_ref_type<A> || vx::vla_ref_type<B> || vx::vla_ref_type<C>) && !::raze::meta::any_expr_node_v<A, B, C>)
    raze_nodiscard raze_always_inline auto operator()(const A& x, const B& y, const C& z) const noexcept {
        if constexpr (vx::is_rvv_vla_active_v) {
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;
            if constexpr (!options::complete_mask<options::fetch_t<options::condition_key, _raze_opts_t>>) {
                const auto _raze_pg = vx::vla_extract_pg(x, y, z);
                if constexpr (requires { (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(y), vx::vla_unwrap(z)); })
                    return (*this)[_raze_pg](vx::vla_unwrap(x), vx::vla_unwrap(y), vx::vla_unwrap(z));
            }
        }
        return (*this)(vx::vla_unwrap(x), vx::vla_unwrap(y), vx::vla_unwrap(z));
    }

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
        auto call = [&]<class ... Args>(Args&& ... args) raze_always_inline_lambda {
            if constexpr (Options::contains(vx::saturated)) return vx::fms_sat_<isa, Elem>(vx::arch_tag<isa>, std::forward<Args>(args)...);
            else return vx::fms_<isa, Elem>(vx::arch_tag<isa>, std::forward<Args>(args)...);
        };
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative)
                return call(x, y, z, condition.mask(), vx::vla_cast_alt<V>(condition.alternative()));
            else
                return call(x, y, z, condition.mask());
        }
        else return call(x, y, z);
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
            if constexpr (Options::contains(vx::saturated)) return vx::cpu_scalar_ops<T>::fms_sat(x, y, z);
            else return vx::cpu_scalar_ops<T>::fms(x, y, z);
        });
    }

    template <vx::simd_type V>
    static raze_always_inline auto deferred_call(auto opts, const V& x, const V& y, const V& z) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        V r = x;

        auto chunk_op = [&] <class Chunk, class ... Args> (Chunk& chunk, Args&& ... args) raze_always_inline_lambda {
            if constexpr (Options::contains(vx::saturated)) chunk = vx::fms_sat_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
            else chunk = vx::fms_<Abi::isa, Value>(vx::arch_tag<Abi::isa>, vx::ustorage(chunk), vx::ustorage<Args>(args)...);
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
 * @brief Computes the element-wise fused multiply-subtract `(x * y) - z`.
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
 * ### Options
 * - `raze::math::saturated` — Computes `(x * y) - z` with exact intermediate width and a single
 *   saturation to `[min, max]` for integral types (128-bit exact intermediate on 64-bit integers).
 *   Floating-point inputs retain standard IEEE-754 fused multiply-subtract semantics.
 *
 * ### Mask semantics
 * Supports vector masks (`[m]`, `[m, src]`) and scalar boolean conditions (`[cond]`, `[cond, fallback]`).
 * See @ref mask_semantics.
 *
 * ### Return value
 * Element-wise `(x * y) - z`. Unselected lanes are zero-filled (`[m]`, `[cond]`) or filled from
 * `src` / `fallback` (`[m, src]`, `[cond, fallback]`).
 *
 * ### Notes
 * Supports both floating-point and integral arithmetic types (excluding `bool`), as well as mixed
 * vector/scalar combinations. Uses hardware fused multiply-subtract (`fmsub`, single rounding) on
 * FMA-capable SIMD targets and `std::fma(x, y, -z)` for runtime scalar floating-point values;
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
 *     const V z{1.0f, 10.0f, -2.0f, 1.0f};
 *     const V alt{-1.0f, -1.0f, -1.0f, -1.0f};
 *     const auto m = (x > 1.0f);
 *
 *     const V r1 = raze::math::fms(x, y, z);
 *     const V r2 = raze::math::fms[m, alt](x, y, z);
 *     std::cout << r1 << " | " << r2 << " | " << raze::math::fms(2.0f, 3.0f, 1.0f)
 *               << ' ' << raze::math::fms[false, 99.0f](2.0f, 3.0f, 1.0f) << '\n';
 * }
 * ```
 * Possible output:
 * ```text
 * [5, -16, 8, 3] | [5, -1, 8, -1] | 5 99
 * ```
 *
 * ### See also
 * `raze::math::fma`, `raze::math::fnma`, `raze::math::fnms`
*/
constexpr inline auto fms = options::functor<configurable_fms_t>;

__RAZE_MATH_NAMESPACE_END
#endif
