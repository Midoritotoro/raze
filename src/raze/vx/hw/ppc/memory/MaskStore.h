#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MEMORY_MASKSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MEMORY_MASKSTORE_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/memory/Load.h>
#include <src/raze/vx/hw/ppc/memory/Store.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/ppc/access/Extract.h>
#include <src/raze/vx/hw/ppc/mask/operations/AllOf.h>
#include <src/raze/vx/hw/ppc/mask/operations/ToBitmask.h>
#include <bit>
#include <memory>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, bool Safe, ppc_intrin_type V, ppc_mask_type M>
raze_always_inline void mask_storeu_(ppc_tag, void* mem, M mask, V x) noexcept {
    if constexpr (!Safe) {
        const V cur = loadu_<ISA, V>(ppc_tag{}, mem);
        storeu_(ppc_tag{}, mem, ppc_select_raw(x, cur, mask));
    }
    else {
        constexpr u32 N = static_cast<u32>(16 / sizeof(T));
        if (all_of_<ISA, N, T>(ppc_tag{}, mask)) {
            storeu_(ppc_tag{}, mem, x);
            return;
        }
        auto bits = ppc_to_bitmask_impl<ISA, T>(mask);
        if (!bits)
            return;

#if RAZE_HAS_VSX_SUPPORT
        if constexpr (has_vsx_p9<ISA>) {
            const u64 ubits = static_cast<u64>(bits);
            if ((ubits & (ubits + 1ull)) == 0) {
                const u32 len = static_cast<u32>(std::countr_one(ubits));
                ppc_stxvl(ppc_u8(x), mem, static_cast<std::size_t>(len) * sizeof(T));
                return;
            }
        }
#endif

        auto* ptr = static_cast<T*>(mem);
        while (bits) {
            const u8 idx = static_cast<u8>(math::ctz_n_bits<ISA, N, true>(bits));
            ptr[idx] = extract_<ISA, T>(ppc_tag{}, x, idx);
            bits &= static_cast<decltype(bits)>(bits - 1);
        }
    }
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, ppc_intrin_type V, ppc_mask_type M>
raze_always_inline void mask_storea_(ppc_tag, void* mem, M mask, V x) noexcept {
    if constexpr (!Safe) {
        const V cur = loada_<ISA, V>(ppc_tag{}, mem);
        storea_(ppc_tag{}, mem, ppc_select_raw(x, cur, mask));
    }
    else {
        mask_storeu_<ISA, T, Safe>(ppc_tag{}, std::assume_aligned<16>(mem), mask, x);
    }
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, ppc_intrin_type V, ppc_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_(ppc_tag, void* mem, M mask, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        mask_storea_<ISA, T, Safe>(ppc_tag{}, mem, mask, x);
    else
        mask_storeu_<ISA, T, Safe>(ppc_tag{}, mem, mask, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

