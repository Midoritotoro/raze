#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_FINDNEXTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_FINDNEXTSET_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/math/CountTrailingZeros.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, raw_mask_type M>
raze_always_inline i32 find_next_set_(x86_tag, M x, u32 shift) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
        return shift == 0 ? !x : 1;
    }
    else {
        if (shift >= N) return static_cast<i32>(N);
        auto mask = to_mask_<ISA, T>(x86_tag{}, x);
        using Mask = decltype(mask);

        Mask mask_after = shift == 0 ? mask : Mask(mask & Mask(Mask(~0) << shift));
        return math::ctz_n_bits<ISA, N, Unsafe>(mask_after);
    }
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
