#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_COMPACT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_COMPACT_H_
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, bool Unsafe, intrin_or_arithmetic_type V, raw_mask_type M, class Policy = unaligned_policy>
raze_always_inline void* compress_store_(cpu_tag, void* ptr, V x, M mask, Policy = Policy{}) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const auto arr = cpu_unpack<T>(x);
    const u64 bits = cpu_unpack_mask<T, N>(mask);

    T* dst = static_cast<T*>(ptr);
    T* start = dst;
    for (sizetype i = 0; i < N; ++i) {
        if (!((bits >> i) & 1ull))
            *dst++ = arr[i];
    }

    return algorithm::bytes_pointer_offset(ptr, static_cast<sizetype>(dst - start) * sizeof(T));
}

__RAZE_VX_NAMESPACE_END
#endif
