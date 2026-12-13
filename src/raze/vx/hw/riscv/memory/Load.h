#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_LOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_LOAD_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstdint>
#include <memory>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V loadu_(riscv_tag, const void* mem, std::size_t byte_vl) noexcept {
    return rvv_ret<V>(__riscv_vle8_v_u8m1(static_cast<const std::uint8_t*>(mem), byte_vl));
}

template <arch::ISA ISA, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V loadu_(riscv_tag, const void* mem) noexcept {
    if constexpr (rvv_sizeless_type<V>) {
        using Elem = vla_value_type_t<V>;
        const std::size_t vl = rvv_vlmax<Elem>();
        if constexpr (sizeof(Elem) == 1)      return rvv_ret<V>(__riscv_vle8_v_u8m1(static_cast<const std::uint8_t*>(mem), vl));
        else if constexpr (sizeof(Elem) == 2) return rvv_ret<V>(__riscv_vle16_v_u16m1(static_cast<const std::uint16_t*>(mem), vl));
        else if constexpr (sizeof(Elem) == 4) return rvv_ret<V>(__riscv_vle32_v_u32m1(static_cast<const std::uint32_t*>(mem), vl));
        else                                   return rvv_ret<V>(__riscv_vle64_v_u64m1(static_cast<const std::uint64_t*>(mem), vl));
    }
    else {
        return loadu_<ISA, V>(riscv_tag{}, mem, rvv_bytes_vl_for<V>());
    }
}

template <arch::ISA ISA, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V loada_(riscv_tag, const void* mem, std::size_t byte_vl) noexcept {
    return rvv_ret<V>(__riscv_vle8_v_u8m1(std::assume_aligned<16>(static_cast<const std::uint8_t*>(mem)), byte_vl));
}

template <arch::ISA ISA, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V loada_(riscv_tag, const void* mem) noexcept {
    return loadu_<ISA, V>(riscv_tag{}, std::assume_aligned<16>(mem));
}

template <arch::ISA ISA, rvv_any_vec_type V, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(riscv_tag, const void* mem, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>) return loada_<ISA, V>(riscv_tag{}, mem);
    else return loadu_<ISA, V>(riscv_tag{}, mem);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
