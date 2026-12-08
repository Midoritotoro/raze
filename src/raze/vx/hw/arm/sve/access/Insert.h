#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ACCESS_INSERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ACCESS_INSERT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/access/Insert.h>
#include <src/raze/vx/hw/cpu/Access.h>
#include <cstring>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T>
raze_always_inline void insert_(armsve_tag, V& v, u8 i, T x) noexcept {
    if constexpr (sizeof(T) == 1) {
        const svbool_t pg = svcmpeq_n_u8(sve_ptrue<u8>(), svindex_u8(0, 1), i);
        v = sve_ret<V>(svsel_u8(pg, svdup_n_u8(static_cast<u8>(x)), sve_u8(v)));
    }
    else if constexpr (sizeof(T) == 2) {
        const svbool_t pg = svcmpeq_n_u16(sve_ptrue<u16>(), svindex_u16(0, 1), static_cast<u16>(i));
        v = sve_ret<V>(svsel_u16(pg, svdup_n_u16(math::bit_cast<u16>(x)), sve_u16(v)));
    }
    else if constexpr (sizeof(T) == 4) {
        const svbool_t pg = svcmpeq_n_u32(sve_ptrue<u32>(), svindex_u32(0, 1), static_cast<u32>(i));
        v = sve_ret<V>(svsel_u32(pg, svdup_n_u32(math::bit_cast<u32>(x)), sve_u32(v)));
    }
    else {
        const svbool_t pg = svcmpeq_n_u64(sve_ptrue<u64>(), svindex_u64(0, 1), static_cast<u64>(i));
        v = sve_ret<V>(svsel_u64(pg, svdup_n_u64(math::bit_cast<u64>(x)), sve_u64(v)));
    }
}

template <arch::ISA ISA, sve_intrin_type V, sizetype I, intrin_type Insert>
raze_always_inline void insert_vector_(armsve_tag, V& v, std::integral_constant<sizetype, I>, Insert ins) noexcept {
    if constexpr (sizeof(V) == sizeof(Insert)) {
        v = as<V>(ins);
    }
    else if constexpr (!RAZE_SVE_FIXED_VLEN) {
        insert_vector_<ISA>(armneon_tag{}, v, std::integral_constant<sizetype, I>{}, ins);
    }
    else {
        constexpr u32 offset_bytes = static_cast<u32>(I * sizeof(Insert));
        alignas(64) u8 buf[sizeof(V)];
        svst1_u8(sve_ptrue<u8>(), buf, sve_u8(v));
        std::memcpy(buf + offset_bytes, &ins, sizeof(Insert));
        v = sve_ret<V>(svld1_u8(sve_ptrue<u8>(), buf));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
