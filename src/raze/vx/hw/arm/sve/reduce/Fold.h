#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_REDUCE_FOLD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_REDUCE_FOLD_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/reduce/Fold.h>
#include <src/raze/vx/hw/arm/sve/access/Extract.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, class Reduce>
raze_nodiscard raze_always_inline T mirror_fold_(armsve_tag, V x, Reduce reduce) noexcept {
    if constexpr (!RAZE_SVE_FIXED_VLEN) {
        return mirror_fold_<ISA, T>(armneon_tag{}, x, reduce);
    }
    else {
    constexpr sizetype vec_bytes = sizeof(V);
    auto step = [&] <sizetype Bytes> () raze_always_inline_lambda {
        if constexpr (Bytes >= sizeof(T)) {
            if constexpr (Bytes < 256) {
                x = reduce(x, sve_ret<V>(svext_u8(sve_u8(x), sve_u8(x), static_cast<u64>(Bytes))));
            }
            else {
                const svbool_t pg = sve_ptrue<T>();
                const auto idx = svadd_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(Bytes / 2));
                (void)idx;
            }
        }
    };
    if constexpr (vec_bytes == 256) {
        const auto zero_u8 = svdup_n_u8(0);
        const svuint8_t lo = sve_u8(x);
        const svuint8_t hi = svext_u8(lo, zero_u8, 128);
        x = reduce(x, sve_ret<V>(hi));
    }
    if constexpr (vec_bytes >= 128) step.template operator()<64>();
    if constexpr (vec_bytes >= 64)  step.template operator()<32>();
    if constexpr (vec_bytes >= 32)  step.template operator()<16>();
    step.template operator()<8>();
    step.template operator()<4>();
    step.template operator()<2>();
    step.template operator()<1>();
    return extract_<ISA, T>(armsve_tag{}, x, std::integral_constant<sizetype, 0>{});
    }
}

template <class V>
    requires (sve_native_simd<V>)
raze_nodiscard raze_always_inline std::pair<V, V> sve_uzp_pair_(V v) noexcept {
    using T = typename V::value_type;
    const auto s = ustorage(meta::get<0>(v));
    using Intrin = std::remove_cvref_t<decltype(s)>;
    auto wrap = [](Intrin raw) raze_always_inline_lambda -> V {
        V out(uninitialized);
        ustorage(meta::get<0>(out)) = raw;
        return out;
    };
    if constexpr (std::is_same_v<T, f32>) {
        const auto fs = sve_f32(s);
        return { wrap(sve_ret<Intrin>(svuzp1_f32(fs, fs))), wrap(sve_ret<Intrin>(svuzp2_f32(fs, fs))) };
    }
    else if constexpr (std::is_same_v<T, f64>) {
        const auto ds = sve_f64(s);
        return { wrap(sve_ret<Intrin>(svuzp1_f64(ds, ds))), wrap(sve_ret<Intrin>(svuzp2_f64(ds, ds))) };
    }
    else if constexpr (sizeof(T) == 1) {
        const auto bs = sve_u8(s);
        return { wrap(sve_ret<Intrin>(svuzp1_u8(bs, bs))), wrap(sve_ret<Intrin>(svuzp2_u8(bs, bs))) };
    }
    else if constexpr (sizeof(T) == 2) {
        const auto hs = sve_u16(s);
        return { wrap(sve_ret<Intrin>(svuzp1_u16(hs, hs))), wrap(sve_ret<Intrin>(svuzp2_u16(hs, hs))) };
    }
    else if constexpr (sizeof(T) == 4) {
        const auto ws = sve_u32(s);
        return { wrap(sve_ret<Intrin>(svuzp1_u32(ws, ws))), wrap(sve_ret<Intrin>(svuzp2_u32(ws, ws))) };
    }
    else {
        const auto qs = sve_u64(s);
        return { wrap(sve_ret<Intrin>(svuzp1_u64(qs, qs))), wrap(sve_ret<Intrin>(svuzp2_u64(qs, qs))) };
    }
}

template <class V, class F>
    requires (sve_native_simd<V> && (V::size() >= 2) && ((V::size() & (V::size() - 1)) == 0))
raze_nodiscard raze_always_inline auto fold_(armsve_tag, V x, F f) noexcept {
    if constexpr (!RAZE_SVE_FIXED_VLEN) {
        return fold_(armneon_tag{}, x, f);
    }
    else {
    constexpr sizetype depth = std::bit_width(sizetype(V::size())) - 1;
    [&]<sizetype... Is>(std::integer_sequence<sizetype, Is...>) raze_always_inline_lambda {
        (([&](auto) raze_always_inline_lambda {
            auto [even, odd] = sve_uzp_pair_(x);
            x = f(even, odd);
        }(std::integral_constant<sizetype, Is>{})), ...);
    }(std::make_index_sequence<depth>{});
    return x;
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
