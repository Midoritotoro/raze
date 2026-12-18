#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_CONSTRUCT_BROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_CONSTRUCT_BROADCAST_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Construct.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(riscv_tag, T val, std::size_t vl) noexcept {
    constexpr sizetype Lmul = rvv_lmul_v<V>;
#define RAZE_RVV_BCAST_CASE(L) \
    if constexpr (Lmul == L) { \
        if constexpr (std::is_same_v<T, f32>)      return rvv_ret<V>(__riscv_vfmv_v_f_f32m##L(val, vl)); \
        else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfmv_v_f_f64m##L(val, vl)); \
        else if constexpr (sizeof(T) == 1)         return rvv_ret<V>(__riscv_vmv_v_x_u8m##L(static_cast<std::uint8_t>(val), vl)); \
        else if constexpr (sizeof(T) == 2)         return rvv_ret<V>(__riscv_vmv_v_x_u16m##L(static_cast<std::uint16_t>(math::bit_cast<u16>(val)), vl)); \
        else if constexpr (sizeof(T) == 4)         return rvv_ret<V>(__riscv_vmv_v_x_u32m##L(static_cast<std::uint32_t>(math::bit_cast<u32>(val)), vl)); \
        else                                       return rvv_ret<V>(__riscv_vmv_v_x_u64m##L(static_cast<std::uint64_t>(math::bit_cast<u64>(val)), vl)); \
    }
    RAZE_RVV_BCAST_CASE(1)
    else RAZE_RVV_BCAST_CASE(2)
    else RAZE_RVV_BCAST_CASE(4)
    else RAZE_RVV_BCAST_CASE(8)
#undef RAZE_RVV_BCAST_CASE
}

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(riscv_tag, T val) noexcept {
    return broadcast_<ISA, V>(riscv_tag{}, val, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, rvv_any_vec_type V, rvv_any_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(riscv_tag, T val, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_selectz_raw<T>(broadcast_<ISA, V>(riscv_tag{}, val, static_cast<std::size_t>(mask.vl)), mask, vl);
    else
        return rvv_selectz_raw<T>(broadcast_<ISA, V>(riscv_tag{}, val, vl), mask, vl);
}

template <arch::ISA ISA, rvv_any_vec_type V, rvv_any_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(riscv_tag, T val, M mask) noexcept {
    return broadcast_<ISA, V>(riscv_tag{}, val, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, rvv_any_vec_type V, rvv_any_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(riscv_tag, T val, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);
        constexpr sizetype Lmul = rvv_lmul_v<V>;
#define RAZE_RVV_BCAST_TU_CASE(L) \
        if constexpr (Lmul == L) { \
            if constexpr (std::is_same_v<T, f32>)      return rvv_ret<V>(__riscv_vfmv_v_f_f32m##L##_tu(rvv_f32(src), val, mvl)); \
            else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfmv_v_f_f64m##L##_tu(rvv_f64(src), val, mvl)); \
            else if constexpr (sizeof(T) == 1)         return rvv_ret<V>(__riscv_vmv_v_x_u8m##L##_tu(rvv_u8(src), static_cast<std::uint8_t>(val), mvl)); \
            else if constexpr (sizeof(T) == 2)         return rvv_ret<V>(__riscv_vmv_v_x_u16m##L##_tu(rvv_u16(src), static_cast<std::uint16_t>(math::bit_cast<u16>(val)), mvl)); \
            else if constexpr (sizeof(T) == 4)         return rvv_ret<V>(__riscv_vmv_v_x_u32m##L##_tu(rvv_u32(src), static_cast<std::uint32_t>(math::bit_cast<u32>(val)), mvl)); \
            else                                       return rvv_ret<V>(__riscv_vmv_v_x_u64m##L##_tu(rvv_u64(src), static_cast<std::uint64_t>(math::bit_cast<u64>(val)), mvl)); \
        }
        RAZE_RVV_BCAST_TU_CASE(1)
        else RAZE_RVV_BCAST_TU_CASE(2)
        else RAZE_RVV_BCAST_TU_CASE(4)
        else RAZE_RVV_BCAST_TU_CASE(8)
#undef RAZE_RVV_BCAST_TU_CASE
    }
    else {
        return rvv_select_raw<T>(broadcast_<ISA, V>(riscv_tag{}, val, vl), src, mask, vl);
    }
}

template <arch::ISA ISA, rvv_any_vec_type V, rvv_any_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(riscv_tag, T val, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return broadcast_<ISA, V>(riscv_tag{}, val, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return broadcast_<ISA, V>(riscv_tag{}, val, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
