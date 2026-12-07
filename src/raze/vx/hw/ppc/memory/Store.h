#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MEMORY_STORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MEMORY_STORE_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstring>
#include <memory>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <ppc_intrin_type V>
raze_always_inline void storea_(ppc_tag, void* mem, V x) noexcept {
    auto* ptr = std::assume_aligned<16>(static_cast<unsigned char*>(mem));
#if RAZE_HAS_VSX_SUPPORT
    vec_xst(ppc_u8(x), 0, ptr);
#else
    vec_st(ppc_u8(x), 0, ptr);
#endif
}

template <ppc_intrin_type V>
raze_always_inline void storeu_(ppc_tag, void* mem, V x) noexcept {
#if RAZE_HAS_VSX_SUPPORT
    vec_xst(ppc_u8(x), 0, static_cast<unsigned char*>(mem));
#else
    const traits::ppc_u8_t u = ppc_u8(x);
    std::memcpy(mem, &u, 16);
#endif
}

template <ppc_intrin_type V, class Policy = unaligned_policy>
raze_always_inline void store_(ppc_tag, void* mem, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        storea_(ppc_tag{}, mem, x);
    else
        storeu_(ppc_tag{}, mem, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

