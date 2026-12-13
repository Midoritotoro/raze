#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_STORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_STORE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstdint>
#include <memory>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <rvv_any_vec_type V>
raze_always_inline void storeu_(riscv_tag, void* mem, V x, std::size_t byte_vl) noexcept {
    __riscv_vse8_v_u8m1(static_cast<std::uint8_t*>(mem), rvv_u8(x), byte_vl);
}

template <rvv_any_vec_type V>
raze_always_inline void storeu_(riscv_tag, void* mem, V x) noexcept {
    if constexpr (rvv_sizeless_type<V>) {
        using Elem = vla_value_type_t<V>;
        const std::size_t vl = rvv_vlmax<Elem>();
        if constexpr (sizeof(Elem) == 1)      __riscv_vse8_v_u8m1(static_cast<std::uint8_t*>(mem), rvv_u8(x), vl);
        else if constexpr (sizeof(Elem) == 2) __riscv_vse16_v_u16m1(static_cast<std::uint16_t*>(mem), rvv_u16(x), vl);
        else if constexpr (sizeof(Elem) == 4) __riscv_vse32_v_u32m1(static_cast<std::uint32_t*>(mem), rvv_u32(x), vl);
        else                                   __riscv_vse64_v_u64m1(static_cast<std::uint64_t*>(mem), rvv_u64(x), vl);
    }
    else {
        storeu_(riscv_tag{}, mem, x, rvv_bytes_vl_for<V>());
    }
}

template <rvv_any_vec_type V>
raze_always_inline void storea_(riscv_tag, void* mem, V x, std::size_t byte_vl) noexcept {
    __riscv_vse8_v_u8m1(std::assume_aligned<16>(static_cast<std::uint8_t*>(mem)), rvv_u8(x), byte_vl);
}

template <rvv_any_vec_type V>
raze_always_inline void storea_(riscv_tag, void* mem, V x) noexcept {
    storeu_(riscv_tag{}, std::assume_aligned<16>(mem), x);
}

template <rvv_any_vec_type V, class Policy = unaligned_policy>
raze_always_inline void store_(riscv_tag, void* mem, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>) storea_(riscv_tag{}, mem, x);
    else storeu_(riscv_tag{}, mem, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
