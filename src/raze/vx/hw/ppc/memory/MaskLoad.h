#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MEMORY_MASKLOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MEMORY_MASKLOAD_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/memory/Load.h>
#include <src/raze/vx/hw/ppc/memory/MaskzLoad.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/ppc/access/Insert.h>
#include <src/raze/vx/hw/ppc/mask/operations/AllOf.h>
#include <src/raze/vx/hw/ppc/mask/operations/ToBitmask.h>
#include <bit>
#include <memory>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, bool Safe, ppc_mask_type M>
raze_nodiscard raze_always_inline V mask_loadu_(ppc_tag, const void* mem, M mask, V src) noexcept {
    if constexpr (!Safe) {
        return ppc_select_raw(loadu_<ISA, V>(ppc_tag{}, mem), src, mask);
    }
    else {
        constexpr u32 N = static_cast<u32>(16 / sizeof(T));
        if (all_of_<ISA, N, T>(ppc_tag{}, mask))
            return loadu_<ISA, V>(ppc_tag{}, mem);

        auto bits = ppc_to_bitmask_impl<ISA, T>(mask);
        if (!bits)
            return src;

#if RAZE_HAS_VSX_SUPPORT
        if constexpr (has_vsx_p9<ISA>) {
            const u64 ubits = static_cast<u64>(bits);
            if ((ubits & (ubits + 1ull)) == 0) {
                const u32 len = static_cast<u32>(std::countr_one(ubits));
                return ppc_select_raw(as<V>(ppc_lxvl(mem, static_cast<std::size_t>(len) * sizeof(T))), src, mask);
            }
        }
#endif

        V r = src;
        const auto* ptr = static_cast<const T*>(mem);
        while (bits) {
            const u8 idx = static_cast<u8>(math::ctz_n_bits<ISA, N, true>(bits));
            insert_<ISA>(ppc_tag{}, r, idx, ptr[idx]);
            bits &= static_cast<decltype(bits)>(bits - 1);
        }
        return r;
    }
}

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, bool Safe, ppc_mask_type M>
raze_nodiscard raze_always_inline V mask_loada_(ppc_tag, const void* mem, M mask, V src) noexcept {
    if constexpr (!Safe)
        return ppc_select_raw(loada_<ISA, V>(ppc_tag{}, mem), src, mask);
    else
        return mask_loadu_<ISA, V, T, Safe>(ppc_tag{}, std::assume_aligned<16>(mem), mask, src);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

