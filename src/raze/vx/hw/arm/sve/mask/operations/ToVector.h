#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_TOVECTOR_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_TOVECTOR_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ToVector.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline V to_vector_(armsve_tag, M mask) noexcept {
    return as<V>(mask);
}

template <arch::ISA ISA, sve_intrin_type V, arithmetic_type T, std::unsigned_integral M>
raze_nodiscard raze_always_inline V to_vector_(armsve_tag, M mask) noexcept
    requires ((sizeof(V) / sizeof(T)) <= 64)
{
    const svbool_t pg = sve_ptrue<T>();
    svbool_t p{};

    if constexpr (sizeof(T) == 8) {
        const auto bit = svlsl_u64_x(pg, svdup_n_u64(1ull), svindex_u64(0, 1));
        p = svcmpne_n_u64(pg, svand_n_u64_x(pg, bit, static_cast<u64>(mask)), 0ull);
    }
    else if constexpr (sizeof(T) == 4) {
        if constexpr ((sizeof(V) / sizeof(T)) <= 32) {
            p = svcmpne_n_u32(pg, svand_n_u32_x(pg, svlsl_u32_x(pg, svdup_n_u32(1u), svindex_u32(0, 1)), static_cast<u32>(mask)), 0u);
        }
        else {
            const auto mwords = svsel_u32(svwhilelt_b32_u32(0u, 32u), svdup_n_u32(static_cast<u32>(mask)), 
                svdup_n_u32(static_cast<u32>(static_cast<u64>(mask) >> 32)));
            const auto bit = svlsl_u32_x(pg, svdup_n_u32(1u), svand_n_u32_x(pg, svindex_u32(0, 1), 31u));
            p = svcmpne_n_u32(pg, svand_u32_x(pg, bit, mwords), 0u);
        }
    }
    else if constexpr (sizeof(T) == 2) {
        const auto idx = svindex_u16(0, 1);
        const auto qidx = svlsr_n_u16_x(pg, idx, 4);
        const auto shifted = svlsr_u16_x(pg, svreinterpret_u16_u64(svdup_n_u64(static_cast<u64>(mask))), svmul_n_u16_x(pg, qidx, 16u));
        const auto mvec = svlsr_u16_x(pg, shifted, svand_n_u16_x(pg, idx, 15u));
        p = svcmpne_n_u16(pg, svand_n_u16_x(pg, mvec, 1u), 0u);
    }
    else {
        const auto idx = svindex_u8(0, 1);
        const auto mbytes = svtbl_u8(svreinterpret_u8_u64(svdup_n_u64(static_cast<u64>(mask))), svlsr_n_u8_x(pg, idx, 3));
        const auto bit = svlsl_u8_x(pg, svdup_n_u8(1u), svand_n_u8_x(pg, idx, 7u));
        p = svcmpne_n_u8(pg, svand_u8_x(pg, mbytes, bit), 0u);
    }

    return sve_from_pred<V, T>(p);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
