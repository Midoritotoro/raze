#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ACCESS_INSERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ACCESS_INSERT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Access.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T>
raze_always_inline void insert_(wasm_tag, V& v, u8 i, T x) noexcept {
    wasm_insert_runtime<T>(v, i, x);
}

template <arch::ISA ISA, wasm_intrin_type V, sizetype I, wasm_intrin_type Insert>
raze_always_inline void insert_vector_(wasm_tag, V& v, std::integral_constant<sizetype, I>, Insert ins) noexcept {
    static_assert(sizeof(V) == sizeof(Insert) && I == 0);
    v = ins;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
