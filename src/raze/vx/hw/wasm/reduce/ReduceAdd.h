#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_REDUCE_REDUCEADD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_REDUCE_REDUCEADD_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/x86/reduce/ReduceAddType.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(wasm_tag, V x) noexcept {
    using R = reduce_type<T>;
    if constexpr (std::is_same_v<T, f32>) {
        const v128_t d0 = wasm_f64x2_promote_low_f32x4(x);
        const v128_t d1 = wasm_f64x2_promote_low_f32x4(wasm_i32x4_shuffle(x, x, 2, 3, 2, 3));
        const v128_t dsum = wasm_f64x2_add(d0, d1);
        return static_cast<R>(wasm_f64x2_extract_lane(dsum, 0) + wasm_f64x2_extract_lane(dsum, 1));
    }
    else if constexpr (std::is_same_v<T, f64>) {
        return static_cast<R>(wasm_f64x2_extract_lane(x, 0) + wasm_f64x2_extract_lane(x, 1));
    }
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) {
        const v128_t s16 = wasm_i16x8_extadd_pairwise_i8x16(x);
        const v128_t s32 = wasm_i32x4_extadd_pairwise_i16x8(s16);
        const v128_t lo = wasm_i64x2_extend_low_i32x4(s32);
        const v128_t hi = wasm_i64x2_extend_high_i32x4(s32);
        const v128_t s64 = wasm_i64x2_add(lo, hi);
        return static_cast<R>(wasm_i64x2_extract_lane(s64, 0) + wasm_i64x2_extract_lane(s64, 1));
    }
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) {
        const v128_t s16 = wasm_u16x8_extadd_pairwise_u8x16(x);
        const v128_t s32 = wasm_u32x4_extadd_pairwise_u16x8(s16);
        const v128_t lo = wasm_u64x2_extend_low_u32x4(s32);
        const v128_t hi = wasm_u64x2_extend_high_u32x4(s32);
        const v128_t s64 = wasm_i64x2_add(lo, hi);
        return static_cast<R>(wasm_u64x2_extract_lane(s64, 0) + wasm_u64x2_extract_lane(s64, 1));
    }
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) {
        const v128_t s32 = wasm_i32x4_extadd_pairwise_i16x8(x);
        const v128_t lo = wasm_i64x2_extend_low_i32x4(s32);
        const v128_t hi = wasm_i64x2_extend_high_i32x4(s32);
        const v128_t s64 = wasm_i64x2_add(lo, hi);
        return static_cast<R>(wasm_i64x2_extract_lane(s64, 0) + wasm_i64x2_extract_lane(s64, 1));
    }
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) {
        const v128_t s32 = wasm_u32x4_extadd_pairwise_u16x8(x);
        const v128_t lo = wasm_u64x2_extend_low_u32x4(s32);
        const v128_t hi = wasm_u64x2_extend_high_u32x4(s32);
        const v128_t s64 = wasm_i64x2_add(lo, hi);
        return static_cast<R>(wasm_u64x2_extract_lane(s64, 0) + wasm_u64x2_extract_lane(s64, 1));
    }
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) {
        const v128_t lo = wasm_i64x2_extend_low_i32x4(x);
        const v128_t hi = wasm_i64x2_extend_high_i32x4(x);
        const v128_t s64 = wasm_i64x2_add(lo, hi);
        return static_cast<R>(wasm_i64x2_extract_lane(s64, 0) + wasm_i64x2_extract_lane(s64, 1));
    }
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) {
        const v128_t lo = wasm_u64x2_extend_low_u32x4(x);
        const v128_t hi = wasm_u64x2_extend_high_u32x4(x);
        const v128_t s64 = wasm_i64x2_add(lo, hi);
        return static_cast<R>(wasm_u64x2_extract_lane(s64, 0) + wasm_u64x2_extract_lane(s64, 1));
    }
    else if constexpr (std::is_signed_v<T>) {
        return static_cast<R>(wasm_i64x2_extract_lane(x, 0) + wasm_i64x2_extract_lane(x, 1));
    }
    else {
        return static_cast<R>(wasm_u64x2_extract_lane(x, 0) + wasm_u64x2_extract_lane(x, 1));
    }
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(wasm_tag, V x, M mask) noexcept {
    return reduce_add_<ISA, T>(wasm_tag{}, wasm_selectz_raw(x, mask));
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(wasm_tag, V x, M mask, V src) noexcept {
    return reduce_add_<ISA, T>(wasm_tag{}, wasm_select_raw(x, src, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
