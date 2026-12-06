#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_TOVECTOR_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_TOVECTOR_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ToVector.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline V to_vector_(armsve_tag, M mask) noexcept {
    return as<V>(mask);
}

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T, std::unsigned_integral M>
    requires ((sizeof(V) / sizeof(T)) <= 64)
raze_nodiscard raze_always_inline V to_vector_(armsve_tag, M mask) noexcept {
    const svbool_t pg = sve_ptrue<T>();
    svbool_t p{};
    if constexpr (sizeof(T) == 8) {
        const svuint64_t bit = svlsl_u64_x(pg, svdup_n_u64(1ull), svindex_u64(0, 1));
        p = svcmpne_n_u64(pg, svand_n_u64_x(pg, bit, static_cast<u64>(mask)), 0ull);
    }
    else if constexpr (sizeof(T) == 4) {
        if constexpr ((sizeof(V) / sizeof(T)) <= 32) {
            const svuint32_t bit = svlsl_u32_x(pg, svdup_n_u32(1u), svindex_u32(0, 1));
            p = svcmpne_n_u32(pg, svand_n_u32_x(pg, bit, static_cast<u32>(mask)), 0u);
        }
        else {
            const svuint32_t idx = svindex_u32(0, 1);
            const svbool_t pg_lo = svwhilelt_b32_u32(0u, 32u);
            const svuint32_t mwords = svsel_u32(pg_lo, svdup_n_u32(static_cast<u32>(mask)), svdup_n_u32(static_cast<u32>(static_cast<u64>(mask) >> 32)));
            const svuint32_t bit = svlsl_u32_x(pg, svdup_n_u32(1u), svand_n_u32_x(pg, idx, 31u));
            p = svcmpne_n_u32(pg, svand_u32_x(pg, bit, mwords), 0u);
        }
    }
    else if constexpr (sizeof(T) == 2) {
        const svuint16_t idx = svindex_u16(0, 1);
        const svuint16_t qidx = svlsr_n_u16_x(pg, idx, 4);
        const svuint16_t lidx = svand_n_u16_x(pg, idx, 15u);
        const svuint16_t shifted = svlsr_u16_x(pg, svreinterpret_u16_u64(svdup_n_u64(static_cast<u64>(mask))), svmul_n_u16_x(pg, qidx, 16u));
        const svuint16_t mvec = svlsr_u16_x(pg, shifted, lidx);
        p = svcmpne_n_u16(pg, svand_n_u16_x(pg, mvec, 1u), 0u);
    }
    else {
        const svuint8_t idx = svindex_u8(0, 1);
        const svuint8_t byte_idx = svlsr_n_u8_x(pg, idx, 3);
        const svuint8_t bit_idx = svand_n_u8_x(pg, idx, 7u);
        const svuint8_t mbytes = svtbl_u8(svreinterpret_u8_u64(svdup_n_u64(static_cast<u64>(mask))), byte_idx);
        const svuint8_t bit = svlsl_u8_x(pg, svdup_n_u8(1u), bit_idx);
        p = svcmpne_n_u8(pg, svand_u8_x(pg, mbytes, bit), 0u);
    }
    return sve_from_pred<V, T>(p);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_TOVECTOR_H_
