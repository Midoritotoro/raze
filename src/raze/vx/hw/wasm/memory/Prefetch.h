#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MEMORY_PREFETCH_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MEMORY_PREFETCH_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <i32 Hint>
raze_always_inline void prefetch_(wasm_tag, const void* addr) noexcept {
    (void)addr;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
