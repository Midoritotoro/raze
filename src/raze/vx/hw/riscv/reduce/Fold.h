#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_REDUCE_FOLD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_REDUCE_FOLD_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/riscv/access/Extract.h>
#include <bit>
#include <utility>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, class Reduce>
raze_nodiscard raze_always_inline T mirror_fold_(riscv_tag, V x, Reduce reduce) noexcept {
    constexpr std::size_t bytes = rvv_bytes_vl();
    auto step = [&] <std::size_t Half> () raze_always_inline_lambda {
        if constexpr (Half >= sizeof(T) && bytes >= (Half * 2)) {
            x = reduce(x, rvv_ret<V>(__riscv_vslidedown_vx_u8m1(rvv_u8(x), Half, bytes)));
        }
    };
    step.template operator()<1024>();
    step.template operator()<512>();
    step.template operator()<256>();
    step.template operator()<128>();
    step.template operator()<64>();
    step.template operator()<32>();
    step.template operator()<16>();
    step.template operator()<8>();
    step.template operator()<4>();
    step.template operator()<2>();
    step.template operator()<1>();
    return extract_<ISA, T>(riscv_tag{}, x, std::integral_constant<sizetype, 0>{});
}

template <class V>
    requires (rvv_native_simd<V>)
raze_nodiscard raze_always_inline std::pair<V, V> rvv_uzp_pair_(V v) noexcept {
    using T = typename V::value_type;
    const auto s = ustorage(meta::get<0>(v));
    using Intrin = std::remove_cvref_t<decltype(s)>;
    constexpr std::size_t vl = rvv_vl<T>();
    auto wrap = [](Intrin raw) raze_always_inline_lambda -> V {
        V out(uninitialized);
        ustorage(meta::get<0>(out)) = raw;
        return out;
    };

    if constexpr (sizeof(T) == 1) {
        const vuint8m1_t idx_even = __riscv_vsll_vx_u8m1(__riscv_vid_v_u8m1(vl), 1, vl);
        const vuint8m1_t idx_odd  = __riscv_vor_vx_u8m1(idx_even, 1u, vl);
        const vuint8m1_t u = rvv_u8(s);
        return { wrap(rvv_ret<Intrin>(__riscv_vrgather_vv_u8m1(u, idx_even, vl))),
                 wrap(rvv_ret<Intrin>(__riscv_vrgather_vv_u8m1(u, idx_odd, vl))) };
    }
    else if constexpr (sizeof(T) == 2) {
        const vuint16m1_t idx_even = __riscv_vsll_vx_u16m1(__riscv_vid_v_u16m1(vl), 1, vl);
        const vuint16m1_t idx_odd  = __riscv_vor_vx_u16m1(idx_even, 1u, vl);
        const vuint16m1_t u = rvv_u16(s);
        return { wrap(rvv_ret<Intrin>(__riscv_vrgather_vv_u16m1(u, idx_even, vl))),
                 wrap(rvv_ret<Intrin>(__riscv_vrgather_vv_u16m1(u, idx_odd, vl))) };
    }
    else if constexpr (sizeof(T) == 4) {
        const vuint32m1_t idx_even = __riscv_vsll_vx_u32m1(__riscv_vid_v_u32m1(vl), 1, vl);
        const vuint32m1_t idx_odd  = __riscv_vor_vx_u32m1(idx_even, 1u, vl);
        const vuint32m1_t u = rvv_u32(s);
        return { wrap(rvv_ret<Intrin>(__riscv_vrgather_vv_u32m1(u, idx_even, vl))),
                 wrap(rvv_ret<Intrin>(__riscv_vrgather_vv_u32m1(u, idx_odd, vl))) };
    }
    else {
        const vuint64m1_t idx_even = __riscv_vsll_vx_u64m1(__riscv_vid_v_u64m1(vl), 1, vl);
        const vuint64m1_t idx_odd  = __riscv_vor_vx_u64m1(idx_even, 1ull, vl);
        const vuint64m1_t u = rvv_u64(s);
        return { wrap(rvv_ret<Intrin>(__riscv_vrgather_vv_u64m1(u, idx_even, vl))),
                 wrap(rvv_ret<Intrin>(__riscv_vrgather_vv_u64m1(u, idx_odd, vl))) };
    }
}

template <class V, class F>
    requires (rvv_native_simd<V> && (V::size() >= 2) && ((V::size() & (V::size() - 1)) == 0))
raze_nodiscard raze_always_inline auto fold_(riscv_tag, V x, F f) noexcept {
    constexpr sizetype depth = std::bit_width(sizetype(V::size())) - 1;
    [&]<sizetype... Is>(std::integer_sequence<sizetype, Is...>) raze_always_inline_lambda {
        (([&](auto) raze_always_inline_lambda {
            auto [even, odd] = rvv_uzp_pair_(x);
            x = f(even, odd);
        }(std::integral_constant<sizetype, Is>{})), ...);
    }(std::make_index_sequence<depth>{});
    return x;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
