#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_COUNTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_COUNTSET_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/wasm/mask/operations/ToBitmask.h>
#include <bit>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline sizetype count_set_(wasm_tag, M x) noexcept {
    if constexpr (N == 0) {
        return 0;
    }
    else {
        const u64 bits = static_cast<u64>(wasm_to_bitmask_impl<ISA, T>(x)) & cpu_n_bit_mask<N>();
        return static_cast<sizetype>(std::popcount(bits));
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, wasm_mask_type M, wasm_mask_type ControlMask>
raze_nodiscard raze_always_inline sizetype count_set_(wasm_tag, M x, ControlMask mask) noexcept {
    return count_set_<ISA, N, T>(wasm_tag{}, mask_and_<ISA, T>(wasm_tag{}, x, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
