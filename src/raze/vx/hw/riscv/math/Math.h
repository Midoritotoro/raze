#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MATH_MATH_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MATH_MATH_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Math.h>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <utility>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, class Fn>
raze_nodiscard raze_always_inline V rvv_math_unary_impl(V x, std::size_t vl, Fn fn) noexcept {
    constexpr std::size_t max_stack = 256u / sizeof(T);
    auto run = [&](T* buf) raze_always_inline_lambda {
        if constexpr (sizeof(T) == 4) __riscv_vse32_v_f32m1(buf, rvv_f32(x), vl);
        else __riscv_vse64_v_f64m1(buf, rvv_f64(x), vl);
        for (std::size_t i = 0; i < vl; ++i) buf[i] = static_cast<T>(fn(buf[i]));
        if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vle32_v_f32m1(buf, vl));
        else return rvv_ret<V>(__riscv_vle64_v_f64m1(buf, vl));
    };
    if (vl <= max_stack) { alignas(64) T buf[max_stack]{}; return run(buf); }
    T* heap = static_cast<T*>(std::malloc(vl * sizeof(T)));
    if (!heap) return x;
    const V r = run(heap);
    std::free(heap);
    return r;
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, class Fn>
raze_nodiscard raze_always_inline V rvv_math_binary_impl(V x, V y, std::size_t vl, Fn fn) noexcept {
    constexpr std::size_t max_stack = 256u / sizeof(T);
    auto run = [&](T* bx, T* by) raze_always_inline_lambda {
        if constexpr (sizeof(T) == 4) { __riscv_vse32_v_f32m1(bx, rvv_f32(x), vl); __riscv_vse32_v_f32m1(by, rvv_f32(y), vl); }
        else { __riscv_vse64_v_f64m1(bx, rvv_f64(x), vl); __riscv_vse64_v_f64m1(by, rvv_f64(y), vl); }
        for (std::size_t i = 0; i < vl; ++i) bx[i] = static_cast<T>(fn(bx[i], by[i]));
        if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vle32_v_f32m1(bx, vl));
        else return rvv_ret<V>(__riscv_vle64_v_f64m1(bx, vl));
    };
    if (vl <= max_stack) { alignas(64) T bx[max_stack]{}, by[max_stack]{}; return run(bx, by); }
    T* bx = static_cast<T*>(std::malloc(vl * sizeof(T)));
    T* by = static_cast<T*>(std::malloc(vl * sizeof(T)));
    if (!bx || !by) { std::free(bx); std::free(by); return x; }
    const V r = run(bx, by);
    std::free(bx); std::free(by);
    return r;
}

template <std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V rvv_merge_tail_src(V res, V src, std::size_t active_vl, std::size_t full_vl) noexcept {
    if constexpr (sizeof(T) == 4) {
        const auto m = __riscv_vmsltu_vx_u32m1_b32(__riscv_vid_v_u32m1(full_vl), static_cast<u32>(active_vl), full_vl);
        return rvv_ret<V>(__riscv_vmerge_vvm_f32m1(rvv_f32(src), rvv_f32(res), m, full_vl));
    }
    else {
        const auto m = __riscv_vmsltu_vx_u64m1_b64(__riscv_vid_v_u64m1(full_vl), static_cast<u64>(active_vl), full_vl);
        return rvv_ret<V>(__riscv_vmerge_vvm_f64m1(rvv_f64(src), rvv_f64(res), m, full_vl));
    }
}

#define RAZE_RVV_MATH_UNARY(NAME, EXPR)                                                                       \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>                                           \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, std::size_t vl) noexcept {                           \
    return rvv_math_unary_impl<ISA, T>(x, vl, [](T a) raze_always_inline_lambda { return EXPR; });            \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>                                           \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x) noexcept {                                           \
    return NAME<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());                                                  \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, M mask, std::size_t vl) noexcept {                   \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));   \
    else return rvv_selectz_raw<T>(NAME<ISA, T>(riscv_tag{}, x, vl), mask, vl);                               \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, M mask) noexcept {                                   \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));   \
    else return NAME<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());                                       \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, M mask, V src, std::size_t vl) noexcept {            \
    if constexpr (vla_pred_type<M>) {                                                                         \
        const std::size_t avl = static_cast<std::size_t>(mask.vl);                                            \
        return rvv_merge_tail_src<T>(NAME<ISA, T>(riscv_tag{}, x, avl), src, avl, vl);                        \
    }                                                                                                         \
    else return rvv_select_raw<T>(NAME<ISA, T>(riscv_tag{}, x, vl), src, mask, vl);                           \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, M mask, V src) noexcept {                            \
    return NAME<ISA, T>(riscv_tag{}, x, mask, src, rvv_vl_for<V, T>());                                       \
}

#define RAZE_RVV_MATH_BINARY(NAME, EXPR)                                                                      \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>                                           \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, std::size_t vl) noexcept {                      \
    return rvv_math_binary_impl<ISA, T>(x, y, vl, [](T a, T b) raze_always_inline_lambda { return EXPR; });   \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>                                           \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y) noexcept {                                      \
    return NAME<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());                                               \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, M mask, std::size_t vl) noexcept {              \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));\
    else return rvv_selectz_raw<T>(NAME<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);                            \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, M mask) noexcept {                              \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));\
    else return NAME<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());                                    \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, M mask, V src, std::size_t vl) noexcept {       \
    if constexpr (vla_pred_type<M>) {                                                                         \
        const std::size_t avl = static_cast<std::size_t>(mask.vl);                                            \
        return rvv_merge_tail_src<T>(NAME<ISA, T>(riscv_tag{}, x, y, avl), src, avl, vl);                     \
    }                                                                                                         \
    else return rvv_select_raw<T>(NAME<ISA, T>(riscv_tag{}, x, y, vl), src, mask, vl);                        \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, M mask, V src) noexcept {                       \
    return NAME<ISA, T>(riscv_tag{}, x, y, mask, src, rvv_vl_for<V, T>());                                    \
}

RAZE_RVV_MATH_UNARY(sin_, std::sin(a))
RAZE_RVV_MATH_UNARY(cos_, std::cos(a))
RAZE_RVV_MATH_UNARY(tan_, std::tan(a))
RAZE_RVV_MATH_UNARY(cot_, cpu_scalar_cot(a))
RAZE_RVV_MATH_UNARY(asin_, std::asin(a))
RAZE_RVV_MATH_UNARY(acos_, std::acos(a))
RAZE_RVV_MATH_UNARY(atan_, std::atan(a))
RAZE_RVV_MATH_UNARY(exp_, std::exp(a))
RAZE_RVV_MATH_UNARY(exp2_, std::exp2(a))
RAZE_RVV_MATH_UNARY(expm1_, std::expm1(a))
RAZE_RVV_MATH_UNARY(log_, std::log(a))
RAZE_RVV_MATH_UNARY(log2_, std::log2(a))
RAZE_RVV_MATH_UNARY(log10_, std::log10(a))
RAZE_RVV_MATH_UNARY(log1p_, std::log1p(a))
RAZE_RVV_MATH_UNARY(sinh_, std::sinh(a))
RAZE_RVV_MATH_UNARY(cosh_, std::cosh(a))
RAZE_RVV_MATH_UNARY(tanh_, std::tanh(a))
RAZE_RVV_MATH_UNARY(cbrt_, std::cbrt(a))
RAZE_RVV_MATH_UNARY(exp10_, cpu_scalar_exp10(a))
RAZE_RVV_MATH_UNARY(asinh_, std::asinh(a))
RAZE_RVV_MATH_UNARY(acosh_, std::acosh(a))
RAZE_RVV_MATH_UNARY(atanh_, std::atanh(a))
RAZE_RVV_MATH_UNARY(erf_, std::erf(a))
RAZE_RVV_MATH_UNARY(erfc_, std::erfc(a))
RAZE_RVV_MATH_UNARY(lgamma_, std::lgamma(a))
RAZE_RVV_MATH_UNARY(tgamma_, std::tgamma(a))
RAZE_RVV_MATH_UNARY(sinc_pi_, cpu_scalar_sinc_pi(a))

RAZE_RVV_MATH_BINARY(atan2_, std::atan2(a, b))
RAZE_RVV_MATH_BINARY(pow_, std::pow(a, b))
RAZE_RVV_MATH_BINARY(hypot_, std::hypot(a, b))
RAZE_RVV_MATH_BINARY(fmod_, std::fmod(a, b))
RAZE_RVV_MATH_BINARY(remainder_, std::remainder(a, b))
RAZE_RVV_MATH_BINARY(fdim_, std::fdim(a, b))

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, class Fn>
raze_nodiscard raze_always_inline V rvv_math_ternary_impl(V x, V y, V z, std::size_t vl, Fn fn) noexcept {
    constexpr std::size_t max_stack = 256u / sizeof(T);
    auto run = [&](T* bx, T* by, T* bz) raze_always_inline_lambda {
        if constexpr (sizeof(T) == 4) { __riscv_vse32_v_f32m1(bx, rvv_f32(x), vl); __riscv_vse32_v_f32m1(by, rvv_f32(y), vl); __riscv_vse32_v_f32m1(bz, rvv_f32(z), vl); }
        else { __riscv_vse64_v_f64m1(bx, rvv_f64(x), vl); __riscv_vse64_v_f64m1(by, rvv_f64(y), vl); __riscv_vse64_v_f64m1(bz, rvv_f64(z), vl); }
        for (std::size_t i = 0; i < vl; ++i) bx[i] = static_cast<T>(fn(bx[i], by[i], bz[i]));
        if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vle32_v_f32m1(bx, vl));
        else return rvv_ret<V>(__riscv_vle64_v_f64m1(bx, vl));
    };
    if (vl <= max_stack) { alignas(64) T bx[max_stack]{}, by[max_stack]{}, bz[max_stack]{}; return run(bx, by, bz); }
    T* bx = static_cast<T*>(std::malloc(vl * sizeof(T)));
    T* by = static_cast<T*>(std::malloc(vl * sizeof(T)));
    T* bz = static_cast<T*>(std::malloc(vl * sizeof(T)));
    if (!bx || !by || !bz) { std::free(bx); std::free(by); std::free(bz); return x; }
    const V r = run(bx, by, bz);
    std::free(bx); std::free(by); std::free(bz);
    return r;
}

#define RAZE_RVV_MATH_TERNARY(NAME, EXPR)                                                                     \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>                                           \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, V z, std::size_t vl) noexcept {                 \
    return rvv_math_ternary_impl<ISA, T>(x, y, z, vl, [](T a, T b, T c) raze_always_inline_lambda { return EXPR; }); \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>                                           \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, V z) noexcept {                                 \
    return NAME<ISA, T>(riscv_tag{}, x, y, z, rvv_vl_for<V, T>());                                            \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, V z, M mask) noexcept {                         \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x, y, z, static_cast<std::size_t>(mask.vl)); \
    else { const auto vl = rvv_vl_for<V, T>(); return rvv_selectz_raw<T>(NAME<ISA, T>(riscv_tag{}, x, y, z, vl), mask, vl); } \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, V z, M mask, V src) noexcept {                  \
    const auto vl = rvv_vl_for<V, T>();                                                                       \
    if constexpr (vla_pred_type<M>) { const std::size_t avl = static_cast<std::size_t>(mask.vl); return rvv_merge_tail_src<T>(NAME<ISA, T>(riscv_tag{}, x, y, z, avl), src, avl, vl); } \
    else return rvv_select_raw<T>(NAME<ISA, T>(riscv_tag{}, x, y, z, vl), src, mask, vl);                     \
}

RAZE_RVV_MATH_TERNARY(hypot_, std::hypot(a, b, c))
RAZE_RVV_MATH_TERNARY(lerp_, std::lerp(a, b, c))

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V midpoint_(riscv_tag, V a, V b) noexcept { return midpoint_<ISA, T>(cpu_tag{}, a, b); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(riscv_tag, V a, V b, M mask) noexcept {
    if constexpr (vla_pred_type<M>) return midpoint_<ISA, T>(riscv_tag{}, a, b);
    else return rvv_selectz_raw<T>(midpoint_<ISA, T>(riscv_tag{}, a, b), mask, rvv_vl_for<V, T>());
}
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(riscv_tag, V a, V b, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>) return midpoint_<ISA, T>(riscv_tag{}, a, b);
    else return rvv_select_raw<T>(midpoint_<ISA, T>(riscv_tag{}, a, b), src, mask, rvv_vl_for<V, T>());
}
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V sign_(riscv_tag, V x) noexcept { return sign_<ISA, T>(cpu_tag{}, x); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sign_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>) return sign_<ISA, T>(riscv_tag{}, x);
    else return rvv_selectz_raw<T>(sign_<ISA, T>(riscv_tag{}, x), mask, rvv_vl_for<V, T>());
}
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sign_(riscv_tag, V x, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>) return sign_<ISA, T>(riscv_tag{}, x);
    else return rvv_select_raw<T>(sign_<ISA, T>(riscv_tag{}, x), src, mask, rvv_vl_for<V, T>());
}
#undef RAZE_RVV_MATH_TERNARY

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_always_inline void sincos_out_(riscv_tag, V x, V& out_s, V& out_c, std::size_t vl) noexcept {
    out_s = sin_<ISA, T>(riscv_tag{}, x, vl);
    out_c = cos_<ISA, T>(riscv_tag{}, x, vl);
}
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_always_inline void sincos_out_(riscv_tag, V x, V& out_s, V& out_c) noexcept {
    sincos_out_<ISA, T>(riscv_tag{}, x, out_s, out_c, rvv_vl_for<V, T>());
}
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_always_inline void sincos_out_(riscv_tag, V x, V& out_s, V& out_c, M mask) noexcept {
    if constexpr (vla_pred_type<M>) {
        sincos_out_<ISA, T>(riscv_tag{}, x, out_s, out_c, static_cast<std::size_t>(mask.vl));
    }
    else {
        const auto vl = rvv_vl_for<V, T>();
        sincos_out_<ISA, T>(riscv_tag{}, x, out_s, out_c, vl);
        out_s = rvv_selectz_raw<T>(out_s, mask, vl);
        out_c = rvv_selectz_raw<T>(out_c, mask, vl);
    }
}
template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_always_inline void sincos_out_(riscv_tag, V x, V& out_s, V& out_c, M mask, V ss, V sc) noexcept {
    const auto vl = rvv_vl_for<V, T>();
    if constexpr (vla_pred_type<M>) {
        const std::size_t avl = static_cast<std::size_t>(mask.vl);
        sincos_out_<ISA, T>(riscv_tag{}, x, out_s, out_c, avl);
        out_s = rvv_merge_tail_src<T>(out_s, ss, avl, vl);
        out_c = rvv_merge_tail_src<T>(out_c, sc, avl, vl);
    }
    else {
        sincos_out_<ISA, T>(riscv_tag{}, x, out_s, out_c, vl);
        out_s = rvv_select_raw<T>(out_s, ss, mask, vl);
        out_c = rvv_select_raw<T>(out_c, sc, mask, vl);
    }
}
template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(riscv_tag, V x, std::size_t vl) noexcept {
    return { sin_<ISA, T>(riscv_tag{}, x, vl), cos_<ISA, T>(riscv_tag{}, x, vl) };
}
template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(riscv_tag, V x) noexcept {
    return sincos_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}
template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>) return sincos_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else {
        const auto vl = rvv_vl_for<V, T>();
        auto [s, c] = sincos_<ISA, T>(riscv_tag{}, x, vl);
        return { rvv_selectz_raw<T>(s, mask, vl), rvv_selectz_raw<T>(c, mask, vl) };
    }
}
template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(riscv_tag, V x, M mask, V ss, V sc) noexcept {
    const auto vl = rvv_vl_for<V, T>();
    if constexpr (vla_pred_type<M>) {
        const std::size_t avl = static_cast<std::size_t>(mask.vl);
        auto [s, c] = sincos_<ISA, T>(riscv_tag{}, x, avl);
        return { rvv_merge_tail_src<T>(s, ss, avl, vl), rvv_merge_tail_src<T>(c, sc, avl, vl) };
    }
    else {
        auto [s, c] = sincos_<ISA, T>(riscv_tag{}, x, vl);
        return { rvv_select_raw<T>(s, ss, mask, vl), rvv_select_raw<T>(c, sc, mask, vl) };
    }
}

#undef RAZE_RVV_MATH_UNARY
#undef RAZE_RVV_MATH_BINARY

__RAZE_VX_NAMESPACE_END
#endif
#endif
