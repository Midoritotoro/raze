#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_WASMCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_WASMCOMMON_H_
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Cast.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <cstring>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class V>
concept wasm_intrin_type = is_wasm_intrin_type<std::remove_cvref_t<V>>::value;

template <class V>
concept wasm_mask_type = wasm_intrin_type<V>;

template <arithmetic_type T>
using wasm_mask_vec_t = traits::wasm_v128_t;

raze_nodiscard raze_always_inline v128_t wasm_zero() noexcept {
    return wasm_i64x2_const(0, 0);
}

raze_nodiscard raze_always_inline v128_t wasm_allones() noexcept {
    return wasm_i32x4_const(-1, -1, -1, -1);
}

raze_nodiscard raze_always_inline v128_t wasm_iota_u8() noexcept {
    return wasm_u8x16_const(0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
}

raze_nodiscard raze_always_inline v128_t wasm_iota_u16() noexcept {
    return wasm_u16x8_const(0, 1, 2, 3, 4, 5, 6, 7);
}

raze_nodiscard raze_always_inline v128_t wasm_iota_u32() noexcept {
    return wasm_u32x4_const(0, 1, 2, 3);
}

raze_nodiscard raze_always_inline v128_t wasm_iota_u64() noexcept {
    return wasm_u64x2_const(0, 1);
}

template <class V, class M>
raze_nodiscard raze_always_inline V wasm_select_raw(V x, V src, M mask) noexcept {
    return wasm_v128_bitselect(x, src, mask);
}

template <class V, class M>
raze_nodiscard raze_always_inline V wasm_selectz_raw(V x, M mask) noexcept {
    return wasm_v128_and(x, mask);
}

template <class A, class B>
raze_nodiscard raze_always_inline v128_t wasm_orc(A a, B b) noexcept {
    return wasm_v128_or(a, wasm_v128_not(b));
}

template <arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline u32 wasm_bitmask(M m) noexcept {
    if constexpr (sizeof(T) == 1)      return static_cast<u32>(wasm_i8x16_bitmask(m));
    else if constexpr (sizeof(T) == 2) return static_cast<u32>(wasm_i16x8_bitmask(m));
    else if constexpr (sizeof(T) == 4) return static_cast<u32>(wasm_i32x4_bitmask(m));
    else                               return static_cast<u32>(wasm_i64x2_bitmask(m));
}

template <arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline M wasm_clear_lane(M x, u32 pos) noexcept {
    if constexpr (sizeof(T) == 1) {
        const v128_t m = wasm_i8x16_eq(wasm_iota_u8(), wasm_u8x16_splat(static_cast<u8>(pos)));
        return wasm_v128_andnot(x, m);
    }
    else if constexpr (sizeof(T) == 2) {
        const v128_t m = wasm_i16x8_eq(wasm_iota_u16(), wasm_u16x8_splat(static_cast<u16>(pos)));
        return wasm_v128_andnot(x, m);
    }
    else if constexpr (sizeof(T) == 4) {
        const v128_t m = wasm_i32x4_eq(wasm_iota_u32(), wasm_u32x4_splat(static_cast<u32>(pos)));
        return wasm_v128_andnot(x, m);
    }
    else {
        const v128_t m = wasm_i64x2_eq(wasm_iota_u64(), wasm_u64x2_splat(static_cast<u64>(pos)));
        return wasm_v128_andnot(x, m);
    }
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline T wasm_extract_runtime(v128_t v, u8 i) noexcept {
    if constexpr (sizeof(T) == 1) {
        alignas(16) T buf[16];
        wasm_v128_store(buf, v);
        return buf[i & 15u];
    }
    else if constexpr (sizeof(T) == 2) {
        alignas(16) T buf[8];
        wasm_v128_store(buf, v);
        return buf[i & 7u];
    }
    else if constexpr (sizeof(T) == 4) {
        switch (i & 3u) {
            case 0: return math::bit_cast<T>(wasm_u32x4_extract_lane(v, 0));
            case 1: return math::bit_cast<T>(wasm_u32x4_extract_lane(v, 1));
            case 2: return math::bit_cast<T>(wasm_u32x4_extract_lane(v, 2));
            default: return math::bit_cast<T>(wasm_u32x4_extract_lane(v, 3));
        }
    }
    else {
        return (i & 1u)
            ? math::bit_cast<T>(wasm_u64x2_extract_lane(v, 1))
            : math::bit_cast<T>(wasm_u64x2_extract_lane(v, 0));
    }
}

template <arithmetic_type T>
raze_always_inline void wasm_insert_runtime(v128_t& v, u8 i, T val) noexcept {
    if constexpr (sizeof(T) == 1) {
        const v128_t m = wasm_i8x16_eq(wasm_iota_u8(), wasm_u8x16_splat(static_cast<u8>(i & 15u)));
        v = wasm_v128_bitselect(wasm_u8x16_splat(math::bit_cast<u8>(val)), v, m);
    }
    else if constexpr (sizeof(T) == 2) {
        const v128_t m = wasm_i16x8_eq(wasm_iota_u16(), wasm_u16x8_splat(static_cast<u16>(i & 7u)));
        v = wasm_v128_bitselect(wasm_u16x8_splat(math::bit_cast<u16>(val)), v, m);
    }
    else if constexpr (sizeof(T) == 4) {
        const u32 raw = math::bit_cast<u32>(val);
        switch (i & 3u) {
            case 0: v = wasm_u32x4_replace_lane(v, 0, raw); break;
            case 1: v = wasm_u32x4_replace_lane(v, 1, raw); break;
            case 2: v = wasm_u32x4_replace_lane(v, 2, raw); break;
            default: v = wasm_u32x4_replace_lane(v, 3, raw); break;
        }
    }
    else {
        const u64 raw = math::bit_cast<u64>(val);
        if (i & 1u) v = wasm_u64x2_replace_lane(v, 1, raw);
        else        v = wasm_u64x2_replace_lane(v, 0, raw);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
