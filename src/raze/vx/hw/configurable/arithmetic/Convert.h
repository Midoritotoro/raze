#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CONVERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_ARITHMETIC_CONVERT_H_
#include <src/raze/meta/tuple/algorithm/Cat.h>
#include <src/raze/meta/tuple/storage/Apply.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/utility/UninitializedTag.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/Storage.h>
#include <utility>
#include <type_traits>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/configurable/arithmetic/SaturatedOption.h>
#include <src/raze/vx/hw/configurable/merge/Select.h>
#include <src/raze/vx/hw/cpu/Convert.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/arithmetic/Convert.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/ToMask.h>
#    include <src/raze/vx/hw/arm/neon/mask/operations/ToVector.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/arithmetic/Convert.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/ToMask.h>
#    include <src/raze/vx/hw/arm/sve/mask/operations/ToVector.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/arithmetic/Convert.h>
#  include <src/raze/vx/hw/ppc/mask/operations/ToMask.h>
#  include <src/raze/vx/hw/ppc/mask/operations/ToVector.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/arithmetic/Convert.h>
#  include <src/raze/vx/hw/riscv/mask/operations/ToMask.h>
#  include <src/raze/vx/hw/riscv/mask/operations/ToVector.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/arithmetic/Convert.h>
#  include <src/raze/vx/hw/wasm/mask/operations/ToMask.h>
#  include <src/raze/vx/hw/wasm/mask/operations/ToVector.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/arithmetic/Convert.h>
#  include <src/raze/vx/hw/x86/mask/operations/ToMask.h>
#  include <src/raze/vx/hw/x86/mask/operations/ToVector.h>
#endif

__RAZE_VX_NAMESPACE_BEGIN

struct ignore_unsupported_mode {};

/**
 * @ingroup raze_vx_arith
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Option for `convert` enabling pass-through behavior for non-arithmetic `trivially_copyable` types.
 *
 * When `[raze::vx::ignore_unsupported]` is specified and destination type `T` is not arithmetic,
 * `convert<T>` acts as an identity operation and returns the input vector `x` unchanged.
 * @see convert
*/
inline constexpr auto ignore_unsupported = options::flag(ignore_unsupported_mode{});
struct ignore_unsupported_option : options::exact_option<ignore_unsupported> {};

template <class R>
struct reg_count {
    static constexpr sizetype value = 1;
};

template <meta::tuple_like R>
struct reg_count<R> {
    static constexpr sizetype value = meta::size_v<R>;
};

template <class R>
inline constexpr sizetype reg_count_v = reg_count<std::remove_cvref_t<R>>::value;

template <sizetype Idx, class V>
raze_always_inline auto get_src_chunk(const V& x) noexcept {
    return ustorage(meta::get<Idx>(x));
}

template <sizetype Idx, class V, class To>
consteval sizetype get_chunk_dst_offset() {
    if constexpr (Idx == 0) return 0;
    else {
        using Value = typename V::value_type;
        using Abi   = typename V::abi_type;

        return [] <sizetype... Is> (std::index_sequence<Is...>) {
            return (reg_count_v<deduce_convert_return_type<Abi::isa, Value, To,
                decltype(get_src_chunk<Is>(std::declval<const V&>()))>> +...);
        }(std::make_index_sequence<Idx>{});
    }
}

template <class V, class To>
consteval sizetype get_total_dst_regs() {
    return get_chunk_dst_offset<meta::size_v<V>, V, To>();
}

template <sizetype Idx, class V, class Result>
consteval bool chunk_size_matches() {
    using Value = typename V::value_type;
    using To = typename Result::value_type;
    using Abi = typename V::abi_type;

    constexpr sizetype offset = get_chunk_dst_offset<Idx, V, To>();
    using InChunk = decltype(get_src_chunk<Idx>(std::declval<const V&>()));
    using OutRegs = deduce_convert_return_type<Abi::isa, Value, To, InChunk>;

    auto slot_size = [] <sizetype K> () constexpr {
        return sizeof(std::remove_cvref_t<decltype(ustorage(meta::get<K>(std::declval<Result&>())))>);
    };

    if constexpr (meta::tuple_like<OutRegs>) {
        return [=] <sizetype ... Ks> (std::index_sequence<Ks...>) {
            return ((sizeof(meta::element_t<Ks, OutRegs>) ==
                slot_size.template operator()<offset + Ks>()) && ...);
        }(std::make_index_sequence<meta::size_v<OutRegs>>{});
    }
    else {
        return sizeof(OutRegs) == slot_size.template operator()<offset>();
    }
}

template <class V, class Result>
consteval bool check_all_chunk_sizes_match() {
    using To = typename Result::value_type;

    if constexpr (meta::size_v<Result> != get_total_dst_regs<V, To>()) return false;
    else return [] <sizetype... Is> (std::index_sequence<Is...>) {
        return (chunk_size_matches<Is, V, Result>() && ...);
    }(std::make_index_sequence<meta::size_v<V>>{});
}

template <bool Saturated, sizetype I, class V, class T, class Dst>
raze_always_inline void convert_chunk_into(Dst& dst, const V& x) noexcept {
    using Value = typename V::value_type;
    using Abi = typename V::abi_type;
    assign_regs<get_chunk_dst_offset<I, V, T>()>(dst, convert_<Abi::isa, Saturated, Value, T>(arch_tag<Abi::isa>, get_src_chunk<I>(x)));
}

template <traits::trivially_copyable T>
struct configurable_convert_t {
    template <class Options>
    struct convert : options::conditional_callable<convert, Options, saturated_option, ignore_unsupported_option> {
        template <simd_type V>
        raze_nodiscard raze_always_inline auto operator()(const V& x) const noexcept {
            if constexpr (Options::contains(ignore_unsupported) && !arithmetic_type<T>) return x;
            else return options::dispatch_call(*this, x);
        }

        template <class M>
            requires (simd_mask_type<M> || vla_mask_or_pred_type<M>)
        raze_nodiscard raze_always_inline auto operator()(const M& x) const noexcept {
            if constexpr (Options::contains(ignore_unsupported) && !arithmetic_type<T>) return x;
            else if constexpr (vla_mask_or_pred_type<M>) return options::dispatch_call(*this, x);
            else return options::dispatch_call(*this, x);
        }

        template <arithmetic_type From>
        raze_nodiscard raze_always_inline constexpr auto operator()(const From& x) const noexcept {
            if constexpr (Options::contains(ignore_unsupported) && !arithmetic_type<T>) return x;
            else return options::dispatch_call(*this, x);
        }

        template <arithmetic_type From>
        static raze_always_inline constexpr T deferred_call(const auto& opts, const From& x) noexcept {
            return apply_scalar_options<Options, T>(opts, [&]() raze_always_inline_lambda {
                if constexpr (Options::contains(saturated)) return math::saturating_cast<T>(x);
                else return static_cast<T>(x);
            });
        }

        template <vla_simd_type V>
        raze_nodiscard raze_always_inline auto operator()(const V& x) const noexcept {
            if constexpr (Options::contains(ignore_unsupported) && !arithmetic_type<T>) return x;
            else return options::dispatch_call(*this, x);
        }

        template <vla_simd_type V>
        static raze_always_inline auto deferred_call(const auto& opts, const V& x) noexcept {
            using From = vla_value_type_t<V>;
            constexpr auto isa = target_isa();
            const auto r = convert_<isa, Options::contains(saturated), From, T>(arch_tag<isa>, x);
            return vla_apply_mask<Options>(opts, r);
        }

        template <vla_mask_or_pred_type M>
        static raze_always_inline auto deferred_call(const auto&, const M& x) noexcept {
            return x;
        }

        using expr_op = ::raze::meta::expr_ops::convert_op<
            T, Options::contains(saturated), Options::contains(ignore_unsupported)>;

        template <::raze::meta::expr_node E>
        raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {
            return ::raze::meta::make_expr<expr_op>(x);
        }

        template <simd_type V>
        static raze_always_inline auto deferred_call(const auto& opts, const V& x) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            using Abi = typename V::abi_type;
            using ResultSimd = simd<T, Abi>;

            ResultSimd res(uninitialized);

            constexpr sizetype num_src_chunks = meta::size_v<V>;
            constexpr auto can_fast_convert = check_all_chunk_sizes_match<V, ResultSimd>();
            constexpr auto is_saturated = Options::contains(saturated);

            if constexpr (can_fast_convert) {
                [&] <sizetype... Is> (std::index_sequence<Is...>) raze_always_inline_lambda {
                    (convert_chunk_into<is_saturated, Is, V, T>(res, x), ...);
                }(std::make_index_sequence<num_src_chunks>{});
            }
            else {
                for (sizetype i = 0; i < Abi::size; ++i) {
                    if constexpr (is_saturated) res[i] = math::saturating_cast<T>(x[i]);
                    else res[i] = static_cast<T>(x[i]);
                }
            }

            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];
                const auto raw_m = condition.mask();
                using RawM = std::remove_cvref_t<decltype(raw_m)>;
                if constexpr (simd_mask_type<RawM>) {
                    using TargetMask = simd_mask<T, Abi>;
                    TargetMask tm = [&]() raze_always_inline_lambda -> TargetMask {
                        if constexpr (std::same_as<RawM, TargetMask>) return raw_m;
                        else return convert<options::options<>>::deferred_call(opts, raw_m);
                    }();
                    if constexpr (Mask::has_alternative) {
                        const auto alt = condition.alternative();
                        using AltT = std::remove_cvref_t<decltype(alt)>;
                        ResultSimd alt_v = [&]() raze_always_inline_lambda -> ResultSimd {
                            if constexpr (std::same_as<AltT, ResultSimd>) return alt;
                            else return ResultSimd(static_cast<T>(alt));
                        }();
                        return select(tm, res, alt_v);
                    }
                    else {
                        return select(tm, res);
                    }
                }
                else {
                    if constexpr (Mask::has_alternative) {
                        const auto alt = condition.alternative();
                        using AltT = std::remove_cvref_t<decltype(alt)>;
                        ResultSimd alt_v = [&]() raze_always_inline_lambda -> ResultSimd {
                            if constexpr (std::same_as<AltT, ResultSimd>) return alt;
                            else return ResultSimd(static_cast<T>(alt));
                        }();
                        return raw_m ? res : alt_v;
                    }
                    else {
                        return raw_m ? res : ResultSimd(T(0));
                    }
                }
            }

            return res;
        }

        template <simd_mask_type M>
        static raze_always_inline auto deferred_call(const auto&, const M& x) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            static_assert(!options::complete_mask<Mask>, "Not supported. ");
            using From = typename M::value_type;
            using Abi = typename M::abi_type;
            using ResultMask = simd_mask<T, Abi>;

            if constexpr (std::same_as<From, T>) {
                return x;
            }
            else if constexpr (sizeof(From) == sizeof(T)) {
                ResultMask res(uninitialized);
                meta::for_each([] <class DstChunk, class SrcChunk> (DstChunk& dst, const SrcChunk& src) raze_always_inline_lambda {
                    dst = src.data();
                }, res, x);
                return res;
            }
            else if constexpr (meta::size_v<M> == 1 && meta::size_v<ResultMask> == 1 && Abi::size <= 64) {
                ResultMask res(uninitialized);
                const auto src_raw = ustorage(meta::front(x));
                using SrcRaw = std::remove_cvref_t<decltype(src_raw)>;
                using DstRaw = std::remove_cvref_t<decltype(ustorage(meta::front(res)))>;

                if constexpr (std::is_integral_v<SrcRaw> && std::is_integral_v<DstRaw>) {
                    meta::front(res) = static_cast<DstRaw>(src_raw);
                }
                else if constexpr (std::is_integral_v<DstRaw>) {
                    meta::front(res) = static_cast<DstRaw>(to_mask_<Abi::isa, From>(arch_tag<Abi::isa>, src_raw));
                }
                else if constexpr (intrin_type<DstRaw>) {
                    meta::front(res) = to_vector_<Abi::isa, DstRaw, T>(arch_tag<Abi::isa>, to_mask_<Abi::isa, From>(arch_tag<Abi::isa>, src_raw));
                }
                else {
                    for (i32 i = 0; i < static_cast<i32>(Abi::size); ++i)
                        res.__insert(i, x.__extract(i));
                }

                return res;
            }
            else {
                ResultMask res(uninitialized);
                for (i32 i = 0; i < static_cast<i32>(Abi::size); ++i)
                    res.__insert(i, x.__extract(i));
                return res;
            }
        }
    };
};

/**
 * @ingroup raze_vx_arith
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Converts every lane of a SIMD vector, mask, or scalar to a different type, with optional saturation and pass-through.
 *
 * Returns a SIMD vector of type `simd<T, typename V::abi_type>` (or `simd_mask<T, typename M::abi_type>` for masks)
 * where each lane is converted from the source element type to the destination type `T`.
 * Also supports variable-length (VLA) SIMD vectors and masks, scalar arithmetic operands, and lazy expression nodes.
 *
 * By default, standard C++ `static_cast` semantics are used (truncation). If the
 * `raze::vx::saturated` option is attached, conversions are clamped to the destination
 * type's limits.
 *
 * If the `raze::vx::ignore_unsupported` option is attached and `T` is **not** arithmetic,
 * the function acts as an identity operation and returns the input `x` unchanged.
 * If `[raze::vx::ignore_unsupported]` is provided and `T` *is* arithmetic, the normal
 * (or saturated) conversion is still performed. This allows generic algorithms
 * to use a unified code path for both arithmetic types and raw `trivially_copyable` types.
 *
 * ### Saturation semantics
 * When `[raze::vx::saturated]` is used (and `T` is arithmetic), the conversion follows these rules:
 * - **Float to Integer**: `NaN` becomes `0`. Values out of bounds are clamped to `min`/`max`.
 * - **Float to Float (narrowing)**: `NaN` remains `NaN`. Out-of-bounds values are clamped.
 * - **Integer to Integer (narrowing)**: Out-of-bounds values are clamped to `min`/`max`.
 * - **Signed to Unsigned**: Negative values become `0`. Values exceeding `max` are clamped.
 * - **Unsigned to Signed**: Values exceeding `max` are clamped.
 *
 * ### Declarations
 * ```cpp
 * // (1) Fixed-size SIMD vector
 * template <traits::trivially_copyable T, simd_type V>
 * auto convert(const V& x) noexcept;
 *
 * // (2) SIMD mask / VLA mask
 * template <traits::trivially_copyable T, class M>
 *     requires (simd_mask_type<M> || vla_mask_or_pred_type<M>)
 * auto convert(const M& x) noexcept;
 *
 * // (3) VLA SIMD vector
 * template <traits::trivially_copyable T, vla_simd_type V>
 * auto convert(const V& x) noexcept;
 *
 * // (4) Scalar
 * template <traits::trivially_copyable T, arithmetic_type From>
 * constexpr auto convert(const From& x) noexcept;
 * ```
 *
 * ### Template parameters
 * - `T` — The destination type (e.g., `std::uint8_t`, `float`, or a `trivially_copyable` struct when `[raze::vx::ignore_unsupported]` is used).
 * - `V`, `M`, `From` — Deduced source vector, mask, or scalar arithmetic type.
 *
 * ### Parameters
 * - `x` — The source SIMD vector, mask, or scalar value.
 *
 * ### Options
 * - `raze::vx::saturated` — Clamps out-of-range values to `T`'s representable range (and converts `NaN` to `0` for integral targets).
 * - `raze::vx::ignore_unsupported` — Passes `x` through unchanged when `T` is not an arithmetic type.
 *
 * ### Mask semantics
 * - Fixed-size `simd` and `simd_mask` overloads do **not** apply `[m]` / `[m, src]` mask modifiers.
 * - Scalar and VLA vector overloads support @ref mask_semantics (`[cond]` / `[cond, alt]` on scalars, `[m]` / `[m, src]` on VLA vectors).
 *
 * ### Return value
 * - For arithmetic `T`: a converted vector (`simd<T, typename V::abi_type>`), mask (`simd_mask<T, typename M::abi_type>`), VLA vector, or scalar `T`.
 * - For non-arithmetic `T` with `[raze::vx::ignore_unsupported]`: the original input `x` unchanged.
 *
 * ### Example
 * ```cpp
 * #include <cstdint>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{-5, 42, 255, 300};
 *
 *     const auto vf = raze::vx::convert<float>(vx);
 *     const auto vu = raze::vx::convert<std::uint8_t>[raze::vx::saturated](vx);
 *
 *     std::cout << "float    : " << vf << '\n';
 *     std::cout << "saturated: " << vu << '\n';
 *     std::cout << "scalar   : " << raze::vx::convert<int>[true, -1](3.75)
 *               << ", " << raze::vx::convert<int>[false, -1](3.75) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * float    : [-5, 42, 255, 300]
 * saturated: [0, 42, 255, 255]
 * scalar   : 3, -1
 * ```
 *
 * ### See also
 * - @ref raze_vx_options
 * - @ref mask_semantics
 * - `raze::vx::saturated`
 * - `raze::vx::ignore_unsupported`
 * - `raze::vx::supports_fast_conversion`
*/
template <traits::trivially_copyable T>
constexpr inline auto convert = options::functor<configurable_convert_t<T>::template convert>;

/**
 * @ingroup raze_vx_concepts
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Heuristic hint: will `convert<To>` on this SIMD type emit native SIMD?
 *
 * Detects whether converting every lane of a SIMD value of type `V` to element
 * type `To` is **likely** to be lowered to native SIMD instructions by the
 * current compiler and ABI, or will degrade into per-lane scalar code.
 *
 * ### What it actually checks
 *
 * The check is deliberately conservative and platform-aware:
 *
 * - **MSVC**: returns `true` only when `V` is guaranteed to occupy at least ones
 *   full hardware register (`sizeof(V) >= 16`) **and** the destination type is
 *   at least register-wide (`V::size() * sizeof(To) >= 16`). This is the
 *   minimum bar for MSVC to avoid `simd` being represented as a *tuple of
 *   scalars*, which forces the codegen into per-lane loops with mask-blends
 *   and register spills — the worst-case pathological output.
 * - **GCC / Clang / ICPX**: returns `true` unconditionally. These compilers
 *   have mature SIMD backends and a general-purpose vectorizer, so native
 *   SIMD lowering is the overwhelmingly common case — even when the check
 *   cannot prove it in advance.
 *
 * ### Caveats
 *
 * - **"Fast" is subjective.** This concept does **not** measure performance.
 *   It is a *codegen heuristic*, not a benchmark. A return value of `true`
 *   only means "the compiler is likely to emit SIMD instructions", not
 *   "this code path will be faster than scalar". 
 * - **`true` ≠ SIMD.** Even on GCC/Clang/ICPX, some conversions on exotic
 *   types or unusual register widths may still fall back to scalar
 *   per-element loops. The concept is a *hint to gate a manual fast-path*,
 *   not a guarantee that the fast-path is engaged.
 * - **`false` ≠ correctness issue.** Returning `false` never means the
 *   conversion is wrong. It means "the compiler is known to take a
 *   slow path", and the caller should let the algorithm use its own
 *   scalar fallback instead of forcing a half-vectorized middle ground.
 *
 * ### Why bother
 *
 * On MSVC, gating a SIMD fast-path with this concept avoids the worst
 * codegen (nested per-lane loops and spills
 * inside the inner vector loop). On GCC/Clang/ICPX, the concept is almost
 * always `true`, so it costs nothing in practice and keeps the code
 * portable across compilers.
 *
 * ### Example
 * ```cpp
 * // Or, in user code, decide whether to engage vectorization:
 * if constexpr (vx::supports_fast_conversion<simd<float, fixed_abi<4>>, char>) {
 *     // On GCC/Clang/ICPX:      true  → SIMD path
 *     // On MSVC (simd<char,8>): false → scalar fallback avoids spills
 * }
 * ```
*/
template <class V, class To>
concept supports_fast_conversion = simd_type<V> && arithmetic_type<To> &&
    (!compatibility::is_msvc_only || (((V::size() * sizeof(typename V::value_type)) >= 16) && ((V::size() * sizeof(To)) >= 16)));

__RAZE_VX_NAMESPACE_END
#endif
