#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_CAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_CAST_H_
#include <raze/math/BitCast.h>
#include <src/raze/vx/hw/SimdIntegralTypesCheck.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/compatibility/Nodiscard.h>

__RAZE_VX_NAMESPACE_BEGIN

#if !defined(raze_processor_x86)
template <intrin_type ToVector, intrin_type FromVector>
    requires (sizeof(std::remove_cvref_t<ToVector>) == sizeof(std::remove_cvref_t<FromVector>))
raze_nodiscard raze_always_inline ToVector as(FromVector from) noexcept {
    using From = std::remove_cvref_t<FromVector>;
    using To = std::remove_cvref_t<ToVector>;

    if constexpr (std::is_same_v<From, To>) return from;
    else return math::bit_cast<To>(from);
}
#endif // !defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_END
#endif
