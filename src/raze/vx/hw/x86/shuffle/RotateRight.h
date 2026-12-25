#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHUFFLE_ROTATERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHUFFLE_ROTATERIGHT_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/x86/shuffle/GenericShuffle.h>

__RAZE_VX_NAMESPACE_BEGIN

template <sizetype VectorBytes, sizetype ElementBytes, class IdxType>
consteval auto make_rotate_right_shuffle_table_() noexcept {
    constexpr sizetype num_elements = VectorBytes / ElementBytes;
    constexpr sizetype idx_bytes = sizeof(IdxType);
    constexpr sizetype num_indices = VectorBytes / idx_bytes;

    constexpr sizetype chunks_per_element = ElementBytes / idx_bytes;
    constexpr sizetype num_shifts = num_elements;

    std::array<std::array<IdxType, num_indices>, num_shifts> table{};

    for (sizetype shift = 0; shift < num_shifts; ++shift) {
        sizetype actual_shift = shift % num_elements;

        for (sizetype idx = 0; idx < num_indices; ++idx) {
            sizetype dst_elem = idx / chunks_per_element;
            sizetype chunk_offset = idx % chunks_per_element;
            sizetype src_elem = (dst_elem + num_elements - actual_shift) % num_elements;
            sizetype src_chunk = src_elem * chunks_per_element + chunk_offset;

            table[shift][idx] = static_cast<IdxType>(src_chunk);
        }
    }
    return table;
}

template <arch::ISA ISA, arithmetic_type T, intrin_type V>
raze_always_inline auto make_rotate_right_idx_(V, i32 sh) noexcept {
    constexpr auto vector_bytes = sizeof(V);
    constexpr auto element_bytes = sizeof(T);
    using IdxType = typename IntegerForSizeof<T>::Unsigned;
    const u32 idx = static_cast<u32>(sh) & static_cast<u32>((vector_bytes / element_bytes) - 1);

    alignas(sizeof(V)) static constexpr auto table_u8 = make_rotate_right_shuffle_table_<vector_bytes, element_bytes, u8>();
    alignas(sizeof(V)) static constexpr auto table = make_rotate_right_shuffle_table_<vector_bytes, element_bytes, IdxType>();

    if constexpr (sizeof(V) == 16)  return rotate_indices<V, u8> { load_<ISA, V>(x86_tag{}, table_u8[idx].data(), aligned_policy{}) };
    else if constexpr (vector_bytes == 32) {
        if constexpr (has_avx2<ISA> && !(has_avx512bw<ISA> && has_avx512vl<ISA>)) {
            if constexpr (sizeof(IdxType) >= 4) {
                alignas(sizeof(V)) static constexpr auto table_u32 = make_rotate_right_shuffle_table_<vector_bytes, element_bytes, u32>();
                return rotate_indices<V, u32>{ load_<ISA, V>(x86_tag{}, table_u32[idx].data(), aligned_policy{}) };
            }
            else return rotate_indices<V, u8>{ load_<ISA, V>(x86_tag{}, table_u8[idx].data(), aligned_policy{}) };
        }
        else return rotate_indices<V, IdxType>{ load_<ISA, V>(x86_tag{}, table[idx].data(), aligned_policy{}) };
    }
    else if constexpr (vector_bytes == 64) return rotate_indices<V, IdxType>{ load_<ISA, V>(x86_tag{}, table[idx].data(), aligned_policy{}) };
}

template <simd_type V, class Int>
raze_always_inline V rotate_right_fallback_(const V& x, Int sh) noexcept {
    alignas(alignof(V)) typename V::value_type arr[V::size() * 2];

    vx::store[vx::aligned](arr, x);
    vx::store(arr + V::size(), x);

    constexpr i32 n = static_cast<i32>(V::size());
    const i32 idx = ((n & (n - 1)) == 0) ? (static_cast<i32>(sh) & (n - 1)) : (((static_cast<i32>(sh) % n) + n) % n);
    return vx::load<V>(arr + (n - idx));
}

template <class Pattern>
raze_always_inline pattern_vector_t<Pattern> rotate_right_(x86_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using Ret = decltype(generic_shuffle_(x86_tag{}, x, p));
    if constexpr (is_fallback<Ret> || !native<pattern_vector_t<Pattern>>) return rotate_right_fallback_(x, get_rotate_right_shift(p));
    else return generic_shuffle_(x86_tag{}, x, p);
}

template <simd_type V>
raze_always_inline V rotate_right_(x86_tag, const V& x, i32 sh) noexcept {
    using Abi = abi_t<V>;
    using Value = typename V::value_type;

    if constexpr (native<V>) {
        using Intrin = decltype(ustorage(meta::get<0>(x)));
        using RetRotate = decltype(make_rotate_right_idx_<Abi::isa, Value>(Intrin{}, sh));
        using IdxType = typename RetRotate::index_type;

        using Ret = decltype(generic_shuffle_native_<Abi::isa, IdxType>(Intrin{}, std::declval<RetRotate>().data()));

        if constexpr (is_fallback<Ret>) return rotate_right_fallback_(x, sh);
        else {
            auto r = x;
            auto& storage = meta::get<0>(r);

            const auto rotate_indices = make_rotate_right_idx_<Abi::isa,
                Value>(ustorage(meta::get<0>(r)), sh);

            using IndexType = typename decltype(rotate_indices)::index_type;
            storage = generic_shuffle_native_<Abi::isa, IndexType>(ustorage(storage), rotate_indices.data());

            return r;
        }
    }
    else {
        return rotate_right_fallback_(x, sh);
    }
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
