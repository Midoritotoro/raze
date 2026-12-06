#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_CONVERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_CONVERT_H_
#include <raze/meta/Meta.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <src/raze/math/SaturatingCast.h>
#include <cstdint>
#include <utility>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, class From, class To, class V>
consteval auto deduce_convert_return_type_() {
    constexpr u32 max_w = max_isa_width_v<ISA>;
    constexpr u32 sve_w = has_sve<ISA>
        ? (arch::arm_sve_width_of(ISA) != 0 ? arch::arm_sve_width_of(ISA) : target_sve_bits())
        : 0;

    if constexpr (max_w == 0 || sizeof(V) < 16) {
        return To{};
    }
    else if constexpr (sizeof(From) == sizeof(To)) {
        return traits::deduce_simd_vector_type<To, sizeof(V) * 8, sve_w>{};
    }
    else {
        constexpr sizetype total_bytes = (sizeof(V) / sizeof(From)) * sizeof(To);
        constexpr u32 target_bits = static_cast<u32>(total_bytes * 8);

        if constexpr (total_bytes <= 16) {
            using V128 = traits::deduce_simd_vector_type<To, 128, sve_w>;
            if constexpr (intrin_type<V128>)
                return V128{};
            else
                return To{};
        }
        else if constexpr (target_bits <= max_w && intrin_type<traits::deduce_simd_vector_type<To, target_bits, sve_w>>) {
            return traits::deduce_simd_vector_type<To, target_bits, sve_w>{};
        }
        else if constexpr (total_bytes < (max_w / 8)) {
            using V128 = traits::deduce_simd_vector_type<To, 128, sve_w>;
            if constexpr (intrin_type<V128>) {
                constexpr sizetype num_chunks = total_bytes / 16;
                return meta::repeat_tuple_t<V128, num_chunks>{};
            }
            else {
                return To{};
            }
        }
        else {
            constexpr sizetype chunk_size = max_w / 8;
            constexpr sizetype num_chunks = total_bytes / chunk_size;
            using V_ = traits::deduce_simd_vector_type<To, chunk_size * 8, sve_w>;
            return meta::repeat_tuple_t<V_, num_chunks>{};
        }
    }
}

template <arch::ISA ISA, class From, class To, class V>
using deduce_convert_return_type = decltype(deduce_convert_return_type_<ISA, From, To, V>());

template <class To, bool Saturated, class From>
raze_nodiscard raze_always_inline To cpu_convert_elem(From x) noexcept {
    if constexpr (std::is_pointer_v<From> && std::is_integral_v<To>)
        return static_cast<To>(reinterpret_cast<std::uintptr_t>(x));
    else if constexpr (std::is_integral_v<From> && std::is_pointer_v<To>)
        return reinterpret_cast<To>(static_cast<std::uintptr_t>(x));
    else if constexpr (std::is_same_v<From, std::nullptr_t>)
        return To{};
    else if constexpr (std::is_same_v<To, std::nullptr_t>)
        return nullptr;
    else if constexpr (Saturated)
        return math::saturating_cast<To>(x);
    else
        return static_cast<To>(x);
}

template <arch::ISA ISA, bool Saturated, class From, class To, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline auto convert_(cpu_tag, V x) noexcept {
    using Ret = deduce_convert_return_type<ISA, From, To, V>;
    constexpr sizetype N = cpu_lanes_v<From, V>;

    const auto src = cpu_unpack<From>(x);
    std::array<To, N> dst{};
    for (sizetype i = 0; i < N; ++i)
        dst[i] = cpu_convert_elem<To, Saturated>(src[i]);

    if constexpr (meta::tuple_like<Ret>) {
        Ret out{};
        constexpr sizetype K = meta::size_v<Ret>;
        using Reg = std::remove_cvref_t<meta::element_t<0, Ret>>;
        constexpr sizetype per_reg = sizeof(Reg) / sizeof(To);

        meta::for_each_index([&] (auto idx, auto& slot) raze_always_inline_lambda {
            std::array<To, per_reg> part{};
            for (sizetype j = 0; j < per_reg; ++j)
                part[j] = dst[idx.value * per_reg + j];
            slot = cpu_pack<Reg>(part);
        }, out);

        return out;
    }
    else {
        return cpu_pack<Ret>(dst);
    }
}

__RAZE_VX_NAMESPACE_END
#endif
