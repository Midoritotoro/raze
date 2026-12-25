#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_PPCCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_PPCCOMMON_H_
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Cast.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <cstddef>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class V>
concept ppc_intrin_type = is_ppc_intrin_type<std::remove_cvref_t<V>>::value;

template <class V>
concept ppc_mask_type = ppc_intrin_type<V>;

template <arithmetic_type T>
using ppc_mask_vec_t = std::conditional_t<sizeof(T) == 1, traits::ppc_u8_t,
    std::conditional_t<sizeof(T) == 2, traits::ppc_u16_t,
    std::conditional_t<sizeof(T) == 4, traits::ppc_u32_t,
#if RAZE_HAS_VSX_SUPPORT
    std::conditional_t<sizeof(T) == 8, traits::ppc_u64_t, void>>>>;
#else
    void>>>;
#endif

template <class V> raze_always_inline traits::ppc_s8_t  ppc_s8(V v)  noexcept { return as<traits::ppc_s8_t>(v); }
template <class V> raze_always_inline traits::ppc_u8_t  ppc_u8(V v)  noexcept { return as<traits::ppc_u8_t>(v); }
template <class V> raze_always_inline traits::ppc_s16_t ppc_s16(V v) noexcept { return as<traits::ppc_s16_t>(v); }
template <class V> raze_always_inline traits::ppc_u16_t ppc_u16(V v) noexcept { return as<traits::ppc_u16_t>(v); }
template <class V> raze_always_inline traits::ppc_s32_t ppc_s32(V v) noexcept { return as<traits::ppc_s32_t>(v); }
template <class V> raze_always_inline traits::ppc_u32_t ppc_u32(V v) noexcept { return as<traits::ppc_u32_t>(v); }
template <class V> raze_always_inline traits::ppc_f32_t ppc_f32(V v) noexcept { return as<traits::ppc_f32_t>(v); }
#if RAZE_HAS_VSX_SUPPORT
template <class V> raze_always_inline traits::ppc_s64_t ppc_s64(V v) noexcept { return as<traits::ppc_s64_t>(v); }
template <class V> raze_always_inline traits::ppc_u64_t ppc_u64(V v) noexcept { return as<traits::ppc_u64_t>(v); }
template <class V> raze_always_inline traits::ppc_f64_t ppc_f64(V v) noexcept { return as<traits::ppc_f64_t>(v); }
#endif

raze_nodiscard raze_always_inline traits::ppc_u8_t ppc_zero_u8() noexcept {
    return vec_splat_u8(0);
}

raze_nodiscard raze_always_inline traits::ppc_u8_t ppc_allones_u8() noexcept {
    return (traits::ppc_u8_t)vec_splat_s8(-1);
}

raze_nodiscard raze_always_inline traits::ppc_u8_t ppc_iota_u8() noexcept {
    return traits::ppc_u8_t{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };
}

raze_nodiscard raze_always_inline traits::ppc_u16_t ppc_iota_u16() noexcept {
    return traits::ppc_u16_t{ 0,1,2,3,4,5,6,7 };
}

raze_nodiscard raze_always_inline traits::ppc_u32_t ppc_iota_u32() noexcept {
    return traits::ppc_u32_t{ 0,1,2,3 };
}

#if RAZE_HAS_VSX_SUPPORT
raze_nodiscard raze_always_inline traits::ppc_u64_t ppc_iota_u64() noexcept {
    return traits::ppc_u64_t{ 0,1 };
}
#endif

template <class M, class Res>
raze_always_inline Res ppc_mask_and(Res r, M mask) noexcept {
    return as<Res>(vec_and(ppc_u8(r), ppc_u8(mask)));
}

template <arch::ISA ISA, class A, class B>
raze_always_inline traits::ppc_u8_t ppc_orc(A a, B b) noexcept {
#if RAZE_HAS_VSX_SUPPORT
    if constexpr (has_vsx_p8<ISA>)
        return vec_orc(ppc_u8(a), ppc_u8(b));
    else
#endif
    {
        const auto ub = ppc_u8(b);
        return vec_or(ppc_u8(a), vec_nor(ub, ub));
    }
}

template <class V, class M>
raze_always_inline V ppc_select_raw(V x, V src, M mask) noexcept {
    return as<V>(vec_sel(ppc_u8(src), ppc_u8(x), ppc_u8(mask)));
}

template <class V, class M>
raze_always_inline V ppc_selectz_raw(V x, M mask) noexcept {
    return as<V>(vec_and(ppc_u8(x), ppc_u8(mask)));
}

template <arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline M ppc_clear_lane(M x, u32 pos) noexcept {
    if constexpr (sizeof(T) == 1) {
        const auto m = (traits::ppc_u8_t)vec_cmpeq(ppc_iota_u8(), vec_splats(static_cast<u8>(pos)));
        return as<M>(vec_andc(ppc_u8(x), m));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto m = (traits::ppc_u16_t)vec_cmpeq(ppc_iota_u16(), vec_splats(static_cast<u16>(pos)));
        return as<M>(vec_andc(ppc_u16(x), m));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto m = (traits::ppc_u32_t)vec_cmpeq(ppc_iota_u32(), vec_splats(static_cast<u32>(pos)));
        return as<M>(vec_andc(ppc_u32(x), m));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        if constexpr (has_vsx_p8<target_isa()>) {
            const auto m = (traits::ppc_u64_t)vec_cmpeq(ppc_iota_u64(), vec_splats(static_cast<unsigned long long>(pos)));
            return as<M>(vec_andc(ppc_u64(x), m));
        }
        else {
            const auto m = (traits::ppc_u32_t)vec_cmpeq(ppc_iota_u32(), vec_splats(static_cast<u32>(pos) * 2u));
            const auto m64 = (traits::ppc_u32_t)vec_or(m, vec_cmpeq(ppc_iota_u32(), vec_splats(static_cast<u32>(pos) * 2u + 1u)));
            return as<M>(vec_andc(ppc_u32(x), m64));
        }
#else
        return x;
#endif
    }
}

consteval u8 ppc_reverse_bits_8(u8 v) noexcept {
    u8 r = 0;
    for (int i = 0; i < 8; ++i)
        if ((v >> i) & 1u)
            r |= static_cast<u8>(1u << (7 - i));
    return r;
}

#if RAZE_HAS_VSX_SUPPORT
template <u8 Imm8, class V>
raze_nodiscard raze_always_inline V ppc_xxeval(V x, V y, V z) noexcept {
    constexpr int ibm_imm = static_cast<int>(ppc_reverse_bits_8(Imm8));
    return as<V>((traits::ppc_u64_t)__builtin_vsx_xxeval(ppc_u64(x), ppc_u64(y), ppc_u64(z), ibm_imm));
}

template <class M>
raze_nodiscard raze_always_inline u32 ppc_extractm_u8(M m) noexcept {
    auto v = ppc_u8(m);
#  if raze_byte_order != raze_little_endian
    v = vec_reve(v);
#  endif
#  if defined(raze_cpp_clang)
    return static_cast<u32>(__builtin_altivec_vextractbm(v));
#  else
    return static_cast<u32>(vec_extractm(v));
#  endif
}

template <class M>
raze_nodiscard raze_always_inline u32 ppc_extractm_u16(M m) noexcept {
    auto v = ppc_u16(m);
#  if raze_byte_order != raze_little_endian
    v = vec_reve(v);
#  endif
#  if defined(raze_cpp_clang)
    return static_cast<u32>(__builtin_altivec_vextracthm(v));
#  else
    return static_cast<u32>(vec_extractm(v));
#  endif
}

template <class M>
raze_nodiscard raze_always_inline u32 ppc_extractm_u32(M m) noexcept {
    auto v = ppc_u32(m);
#  if raze_byte_order != raze_little_endian
    v = vec_reve(v);
#  endif
#  if defined(raze_cpp_clang)
    return static_cast<u32>(__builtin_altivec_vextractwm(v));
#  else
    return static_cast<u32>(vec_extractm(v));
#  endif
}

template <class M>
raze_nodiscard raze_always_inline u32 ppc_extractm_u64(M m) noexcept {
    auto v = ppc_u64(m);
#  if raze_byte_order != raze_little_endian
    v = vec_reve(v);
#  endif
#  if defined(raze_cpp_clang)
    return static_cast<u32>(__builtin_altivec_vextractdm(v));
#  else
    return static_cast<u32>(vec_extractm(v));
#  endif
}

#  if defined(raze_cpp_clang)
#    define RAZE_PPC_TARGET_P9 __attribute__((target("altivec,vsx,power8-vector,power9-vector,isa-v30-instructions")))
#  else
#    define RAZE_PPC_TARGET_P9 __attribute__((target("cpu=power9")))
#  endif

raze_nodiscard RAZE_PPC_TARGET_P9
raze_always_inline traits::ppc_u8_t ppc_lxvl(const void* mem, std::size_t bytes) noexcept {
    const std::size_t clamped = (bytes > 16) ? 16 : bytes;
#  if defined(raze_cpp_clang)
    return (traits::ppc_u8_t)__builtin_vsx_lxvl(mem, clamped << 56);
#  else
    return (traits::ppc_u8_t)vec_xl_len(static_cast<unsigned char*>(const_cast<void*>(mem)), clamped);
#  endif
}

RAZE_PPC_TARGET_P9
raze_always_inline void ppc_stxvl(traits::ppc_u8_t v, void* mem, std::size_t bytes) noexcept {
    const std::size_t clamped = (bytes > 16) ? 16 : bytes;
#  if defined(raze_cpp_clang)
    __builtin_vsx_stxvl((traits::ppc_s32_t)v, mem, clamped << 56);
#  else
    vec_xst_len(v, static_cast<unsigned char*>(mem), clamped);
#  endif
}

#  undef RAZE_PPC_TARGET_P9

template <arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline u32 ppc_vbpermq_mask(M m) noexcept {
#  if raze_byte_order == raze_little_endian
    if constexpr (sizeof(T) == 1) {
        const traits::ppc_u8_t idx = { 120,112,104,96, 88,80,72,64, 56,48,40,32, 24,16,8,0 };
        const traits::ppc_u64_t r = (traits::ppc_u64_t)vec_vbpermq(ppc_u8(m), idx);
        return static_cast<u32>(r[1]);
    }
    else if constexpr (sizeof(T) == 2) {
        const traits::ppc_u8_t idx = { 112,96,80,64, 48,32,16,0, 128,128,128,128, 128,128,128,128 };
        const traits::ppc_u64_t r = (traits::ppc_u64_t)vec_vbpermq(ppc_u8(m), idx);
        return static_cast<u32>(r[1]);
    }
    else if constexpr (sizeof(T) == 4) {
        const traits::ppc_u8_t idx = { 96,64,32,0, 128,128,128,128, 128,128,128,128, 128,128,128,128 };
        const traits::ppc_u64_t r = (traits::ppc_u64_t)vec_vbpermq(ppc_u8(m), idx);
        return static_cast<u32>(r[1]);
    }
    else {
        const traits::ppc_u8_t idx = { 64,0, 128,128, 128,128,128,128, 128,128,128,128, 128,128,128,128 };
        const traits::ppc_u64_t r = (traits::ppc_u64_t)vec_vbpermq(ppc_u8(m), idx);
        return static_cast<u32>(r[1]);
    }
#  else
    if constexpr (sizeof(T) == 1) {
        const traits::ppc_u8_t idx = { 120,112,104,96, 88,80,72,64, 56,48,40,32, 24,16,8,0 };
        const traits::ppc_u64_t r = (traits::ppc_u64_t)vec_vbpermq(ppc_u8(m), idx);
        return static_cast<u32>(r[0]);
    }
    else if constexpr (sizeof(T) == 2) {
        const traits::ppc_u8_t idx = { 128,128,128,128, 128,128,128,128, 112,96,80,64, 48,32,16,0 };
        const traits::ppc_u64_t r = (traits::ppc_u64_t)vec_vbpermq(ppc_u8(m), idx);
        return static_cast<u32>(r[0]);
    }
    else if constexpr (sizeof(T) == 4) {
        const traits::ppc_u8_t idx = { 128,128,128,128, 128,128,128,128, 128,128,128,128, 96,64,32,0 };
        const traits::ppc_u64_t r = (traits::ppc_u64_t)vec_vbpermq(ppc_u8(m), idx);
        return static_cast<u32>(r[0]);
    }
    else {
        const traits::ppc_u8_t idx = { 128,128,128,128, 128,128,128,128, 128,128,128,128, 128,128,64,0 };
        const traits::ppc_u64_t r = (traits::ppc_u64_t)vec_vbpermq(ppc_u8(m), idx);
        return static_cast<u32>(r[0]);
    }
#  endif
}
#endif

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif
