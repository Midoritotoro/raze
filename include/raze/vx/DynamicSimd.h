#ifndef RAZE_GUARD_INCLUDE_RAZE_VX_DYNAMICSIMD_H_
#define RAZE_GUARD_INCLUDE_RAZE_VX_DYNAMICSIMD_H_
#include <raze/vx/Simd.h>
#include <raze/vx/Mask.h>
#include <src/raze/vx/VlaTypes.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class T, arch::ISA ISA = target_isa()>
using dabi = runtime_abi<ISA, (default_width<ISA> / 8) / sizeof(T)>;

template <class T, arch::ISA ISA = target_isa()>
using dsimd = std::conditional_t<
    is_vla_isa_v<ISA>() && !std::is_void_v<vla_raw_simd_t<T>>,
    vla_raw_simd_t<T>,
    simd<T, dabi<T, ISA>>>;

template <class T, arch::ISA ISA = target_isa()>
using dmask = std::conditional_t<
    is_vla_isa_v<ISA>() && !std::is_void_v<vla_raw_mask_t<T>>,
    vla_raw_mask_t<T>,
    simd_mask<T, dabi<T, ISA>>>;

template <class T, arch::ISA ISA = target_isa()>
using dsimd_mask = dmask<T, ISA>;

template <class T, sizetype MaxBytes, arch::ISA ISA = target_isa()>
using capped_dsimd = simd<T, runtime_abi<ISA,
    ((default_width<ISA> / 8 < MaxBytes) ? (default_width<ISA> / 8) : MaxBytes) / sizeof(T)>>;

template <class T, sizetype MaxBytes, arch::ISA ISA = target_isa()>
using capped_dmask = simd_mask<T, runtime_abi<ISA,
    ((default_width<ISA> / 8 < MaxBytes) ? (default_width<ISA> / 8) : MaxBytes) / sizeof(T)>>;

template <class T>
struct __vla_elem_type {
    using type = vla_value_type_t<T>;
};

template <class T> requires requires { typename T::value_type; }
struct __vla_elem_type<T> {
    using type = typename T::value_type;
};

template <class VTag>
raze_nodiscard raze_always_inline constexpr sizetype size() noexcept {
    using Clean = std::remove_cvref_t<VTag>;
    if constexpr (simd_type<Clean> || simd_mask_type<Clean>) {
        return Clean::size();
    }
    else if constexpr (vla_tag_type<Clean> || vla_simd_type<Clean> || vla_mask_type<Clean> || vla_pred_type<Clean>) {
        using Elem = typename __vla_elem_type<Clean>::type;
        static_assert(!std::is_void_v<Elem>, "vx::size<Tag>() requires an element-typed VLA type");
#if __RAZE_SVE_VLA_ACTIVE
        return static_cast<sizetype>(svcntb() / sizeof(Elem));
#elif __RAZE_RVV_VLA_ACTIVE
        if constexpr (vla_mask_type<Clean>) {
            if constexpr (std::is_same_v<Clean, vbool1_t>)       return static_cast<sizetype>(__riscv_vsetvlmax_e8m8());
            else if constexpr (std::is_same_v<Clean, vbool2_t>)  return static_cast<sizetype>(__riscv_vsetvlmax_e8m4());
            else if constexpr (std::is_same_v<Clean, vbool4_t>)  return static_cast<sizetype>(__riscv_vsetvlmax_e8m2());
            else if constexpr (std::is_same_v<Clean, vbool8_t>)  return static_cast<sizetype>(__riscv_vsetvlmax_e8m1());
            else if constexpr (std::is_same_v<Clean, vbool16_t>) return static_cast<sizetype>(__riscv_vsetvlmax_e16m1());
            else if constexpr (std::is_same_v<Clean, vbool32_t>) return static_cast<sizetype>(__riscv_vsetvlmax_e32m1());
            else                                                 return static_cast<sizetype>(__riscv_vsetvlmax_e64m1());
        }
        else {
            return static_cast<sizetype>(vla_ptrue_cnt<Elem, vla_lmul_v<Clean>>());
        }
#else
        return 0;
#endif
    }
    else {
        return 0;
    }
}

template <class V>
raze_nodiscard raze_always_inline constexpr sizetype size(const V& v) noexcept {
    using Clean = std::remove_cvref_t<V>;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (vla_pred_type<Clean>) {
        using Elem = typename Clean::value_type;
        if constexpr (sizeof(Elem) == 1)      return static_cast<sizetype>(svcntp_b8(svptrue_b8(), v.raw));
        else if constexpr (sizeof(Elem) == 2) return static_cast<sizetype>(svcntp_b16(svptrue_b16(), v.raw));
        else if constexpr (sizeof(Elem) == 4) return static_cast<sizetype>(svcntp_b32(svptrue_b32(), v.raw));
        else                                  return static_cast<sizetype>(svcntp_b64(svptrue_b64(), v.raw));
    }
#elif __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_pred_type<Clean>) {
        return v.vl;
    }
#endif
    (void)v;
    return __RAZE_VX_NS::size<Clean>();
}

template <class VTag>
raze_always_inline constexpr sizetype resize(sizetype remaining) noexcept {
    using Clean = std::remove_cvref_t<VTag>;
#if __RAZE_RVV_VLA_ACTIVE
    if constexpr (vla_tag_type<Clean> || vla_simd_type<Clean> || vla_mask_type<Clean> || vla_pred_type<Clean>) {
        using Elem = typename __vla_elem_type<Clean>::type;
        static_assert(!std::is_void_v<Elem>, "vx::resize<Tag>() requires an element-typed VLA type");
#  if defined(raze_cpp_gnu) && !defined(raze_cpp_clang) && (__GNUC__ <= 14)
        const sizetype vlmax = __RAZE_VX_NS::size<Clean>();
        return remaining < vlmax ? remaining : vlmax;
#  else
        constexpr sizetype Lmul = vla_lmul_v<Clean>;
#define RAZE_DS_VSETVL_CASE(L) \
        if constexpr (Lmul == L) { \
            if constexpr (sizeof(Elem) == 1)      return static_cast<sizetype>(__riscv_vsetvl_e8m##L(remaining)); \
            else if constexpr (sizeof(Elem) == 2) return static_cast<sizetype>(__riscv_vsetvl_e16m##L(remaining)); \
            else if constexpr (sizeof(Elem) == 4) return static_cast<sizetype>(__riscv_vsetvl_e32m##L(remaining)); \
            else                                  return static_cast<sizetype>(__riscv_vsetvl_e64m##L(remaining)); \
        }
        RAZE_DS_VSETVL_CASE(1)
        else RAZE_DS_VSETVL_CASE(2)
        else RAZE_DS_VSETVL_CASE(4)
        else RAZE_DS_VSETVL_CASE(8)
#undef RAZE_DS_VSETVL_CASE
#  endif
    }
    else {
        (void)remaining;
        return __RAZE_VX_NS::size<Clean>();
    }
#else
    (void)remaining;
    return __RAZE_VX_NS::size<Clean>();
#endif
}

template <class NewElem, class Tag>
struct rebind_tag {
    using type = simd<NewElem, resize_abi_t<typename Tag::abi_type, Tag::size()>>;
};

template <class NewElem, class T, arch::ISA ISA, sizetype Lmul>
struct rebind_tag<NewElem, vla_tag<T, ISA, Lmul>> {
    using type = vla_tag<NewElem, ISA, Lmul>;
};

template <class NewElem, class Tag>
using rebind_tag_t = typename rebind_tag<NewElem, std::remove_cvref_t<Tag>>::type;

template <class V>
raze_always_inline constexpr sizetype resize(const V&, sizetype remaining) noexcept {
    return __RAZE_VX_NS::resize<V>(remaining);
}

template <vla_tag_type Tag>
raze_nodiscard raze_always_inline auto vla_first_n(sizetype remaining) noexcept {
    using Elem = typename Tag::value_type;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (sizeof(Elem) == 1)      return svwhilelt_b8_u64(0ull, static_cast<u64>(remaining));
    else if constexpr (sizeof(Elem) == 2) return svwhilelt_b16_u64(0ull, static_cast<u64>(remaining));
    else if constexpr (sizeof(Elem) == 4) return svwhilelt_b32_u64(0ull, static_cast<u64>(remaining));
    else                                  return svwhilelt_b64_u64(0ull, static_cast<u64>(remaining));
#elif __RAZE_RVV_VLA_ACTIVE
    return vla_pred<Elem, Tag::lmul>{ __RAZE_VX_NS::resize<Tag>(remaining) };
#else
    (void)remaining;
    return vla_pred<Elem, Tag::lmul>{ 0 };
#endif
}

template <vla_tag_type Tag>
raze_nodiscard raze_always_inline auto vla_whilelt(sizetype i, sizetype n) noexcept {
    using Elem = typename Tag::value_type;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (sizeof(Elem) == 1)      return svwhilelt_b8_u64(static_cast<u64>(i), static_cast<u64>(n));
    else if constexpr (sizeof(Elem) == 2) return svwhilelt_b16_u64(static_cast<u64>(i), static_cast<u64>(n));
    else if constexpr (sizeof(Elem) == 4) return svwhilelt_b32_u64(static_cast<u64>(i), static_cast<u64>(n));
    else                                  return svwhilelt_b64_u64(static_cast<u64>(i), static_cast<u64>(n));
#elif __RAZE_RVV_VLA_ACTIVE
    return vla_first_n<Tag>(n - i);
#else
    (void)i; (void)n;
    return vla_pred<Elem, Tag::lmul>{ 0 };
#endif
}

template <vla_tag_type Tag>
raze_nodiscard raze_always_inline auto vla_all_true() noexcept {
    using Elem = typename Tag::value_type;
#if __RAZE_SVE_VLA_ACTIVE
    if constexpr (sizeof(Elem) == 1)      return svptrue_b8();
    else if constexpr (sizeof(Elem) == 2) return svptrue_b16();
    else if constexpr (sizeof(Elem) == 4) return svptrue_b32();
    else                                  return svptrue_b64();
#elif __RAZE_RVV_VLA_ACTIVE
    return vla_pred<Elem, Tag::lmul>{ __RAZE_VX_NS::size<Tag>() };
#else
    return vla_pred<Elem, Tag::lmul>{ 0 };
#endif
}

__RAZE_VX_NAMESPACE_END
#endif
