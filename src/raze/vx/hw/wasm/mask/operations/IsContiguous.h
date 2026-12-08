#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_ISCONTIGUOUS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_ISCONTIGUOUS_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/wasm/mask/operations/ToBitmask.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline bool is_contiguous_(wasm_tag, M mask, i32 n, i32 k) noexcept {
    if (k <= n)
        return true;
    const u64 bits = wasm_to_bitmask_impl<ISA, T>(mask);
    const u32 len = static_cast<u32>(k - n);
    const u64 window = (len >= 64) ? ~u64(0) : ((u64(1) << len) - 1ull);
    return ((bits >> static_cast<u32>(n)) & window) == window;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
