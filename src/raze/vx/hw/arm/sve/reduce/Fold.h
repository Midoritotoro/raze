#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_REDUCE_FOLD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_REDUCE_FOLD_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/reduce/Fold.h>
#include <src/raze/vx/hw/arm/sve/access/Extract.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, class Reduce>
raze_nodiscard raze_always_inline T mirror_fold_(armsve_tag, V x, Reduce reduce) noexcept {
    constexpr sizetype vec_bytes = sizeof(V);
    auto step = [&] <sizetype Bytes> () raze_always_inline_lambda {
        if constexpr (Bytes >= sizeof(T)) {
            if constexpr (Bytes < 256) {
                x = reduce(x, sve_ret<V>(svext_u8(sve_u8(x), sve_u8(x), static_cast<u64>(Bytes))));
            }
            else {
                const svbool_t pg = sve_ptrue<T>();
                const auto idx = svadd_n_u8_x(pg, svindex_u8(0, 1), static_cast<u8>(Bytes / 2));
                (void)idx;
            }
        }
    };
    if constexpr (vec_bytes == 256) {
        const auto zero_u8 = svdup_n_u8(0);
        const svuint8_t lo = sve_u8(x);
        const svuint8_t hi = svext_u8(lo, zero_u8, 128);
        x = reduce(x, sve_ret<V>(hi));
    }
    if constexpr (vec_bytes >= 128) step.template operator()<64>();
    if constexpr (vec_bytes >= 64)  step.template operator()<32>();
    if constexpr (vec_bytes >= 32)  step.template operator()<16>();
    step.template operator()<8>();
    step.template operator()<4>();
    step.template operator()<2>();
    step.template operator()<1>();
    return extract_<ISA, T>(armsve_tag{}, x, std::integral_constant<sizetype, 0>{});
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_REDUCE_FOLD_H_
