#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MEMORY_LOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MEMORY_LOAD_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstring>
#include <memory>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, ppc_intrin_type V>
raze_nodiscard raze_always_inline V loada_(ppc_tag, const void* mem) noexcept {
    const auto* ptr = std::assume_aligned<16>(static_cast<const unsigned char*>(mem));
    if constexpr (has_vsx<ISA>)
        return as<V>(vec_xl(0, ptr));
    else
        return as<V>(vec_ld(0, ptr));
}

template <arch::ISA ISA, ppc_intrin_type V>
raze_nodiscard raze_always_inline V loadu_(ppc_tag, const void* mem) noexcept {
    if constexpr (has_vsx<ISA>) {
        return as<V>(vec_xl(0, static_cast<const unsigned char*>(mem)));
    }
    else {
        traits::ppc_u8_t tmp;
        std::memcpy(&tmp, mem, 16);
        return as<V>(tmp);
    }
}

template <arch::ISA ISA, ppc_intrin_type V, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(ppc_tag, const void* mem, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        return loada_<ISA, V>(ppc_tag{}, mem);
    else
        return loadu_<ISA, V>(ppc_tag{}, mem);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

