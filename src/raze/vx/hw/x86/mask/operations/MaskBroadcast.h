#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/construct/Broadcast.h>
#include <src/raze/vx/hw/x86/construct/Zero.h>
#include <src/raze/vx/hw/x86/mask/operations/FirstN.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, raw_mask_type M, arithmetic_type T>
raze_always_inline M mask_broadcast_(x86_tag, bool v) noexcept {
	if constexpr (intrin_type<M>) return v ? broadcast_<ISA, M>(x86_tag{}, -1) : zero_<ISA, M, T>(x86_tag{});
	else if constexpr (std::is_same_v<M, bool>) return v;
	else return first_n_<ISA, N, M, T>(x86_tag{}, N * i32(v));
}

template <arch::ISA ISA, raw_mask_type M>
raze_always_inline M mask_zero_(x86_tag) noexcept {
	if constexpr (intrin_type<M>) return zero_<ISA, M, i32>(x86_tag{});
	else return 0;
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
