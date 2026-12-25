#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ACCESS_INSERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ACCESS_INSERT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Access.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T>
raze_always_inline void insert_(ppc_tag, V& v, u8 i, T x) noexcept {
    if constexpr (sizeof(T) == 1) {
        const auto m = (traits::ppc_u8_t)vec_cmpeq(ppc_iota_u8(), vec_splats(static_cast<u8>(i & 15u)));
        v = as<V>(vec_sel(ppc_u8(v), vec_splats(math::bit_cast<u8>(x)), m));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto m = (traits::ppc_u16_t)vec_cmpeq(ppc_iota_u16(), vec_splats(static_cast<u16>(i & 7u)));
        v = as<V>(vec_sel(ppc_u16(v), vec_splats(math::bit_cast<u16>(x)), m));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto m = (traits::ppc_u32_t)vec_cmpeq(ppc_iota_u32(), vec_splats(static_cast<u32>(i & 3u)));
        v = as<V>(vec_sel(ppc_u32(v), vec_splats(math::bit_cast<u32>(x)), m));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        v = as<V>(vec_insert(static_cast<unsigned long long>(math::bit_cast<u64>(x)), ppc_u64(v), static_cast<int>(i & 1u)));
#else
        auto arr = cpu_unpack<T>(v);
        arr[i & 1u] = x;
        v = cpu_pack<V>(arr);
#endif
    }
}

template <arch::ISA ISA, ppc_intrin_type V, sizetype I, ppc_intrin_type Insert>
raze_always_inline void insert_vector_(ppc_tag, V& v, std::integral_constant<sizetype, I>, Insert ins) noexcept {
    static_assert(sizeof(V) == sizeof(Insert) && I == 0);
    v = as<V>(ins);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif
