#ifndef RAZE_GUARD_SRC_RAZE_VX_STORAGE_BESTCHUNK_H_
#define RAZE_GUARD_SRC_RAZE_VX_STORAGE_BESTCHUNK_H_
#include <src/raze/vx/storage/ElementWise.h>
#include <src/raze/vx/hw/cpu/Access.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/access/Insert.h>
#    include <src/raze/vx/hw/arm/neon/access/Extract.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/access/Insert.h>
#    include <src/raze/vx/hw/arm/sve/access/Extract.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/access/Insert.h>
#  include <src/raze/vx/hw/ppc/access/Extract.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/access/Insert.h>
#  include <src/raze/vx/hw/riscv/access/Extract.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/access/Insert.h>
#  include <src/raze/vx/hw/wasm/access/Extract.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/access/Insert.h>
#  include <src/raze/vx/hw/x86/access/Extract.h>
#endif
#include <src/raze/vx/Concepts.h>
#include <raze/vx/Abi.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class T, class Abi, u64 Elements, class V>
struct vector_wrapper {
    using unwrapped_type = V;
    using abi_type = Abi;
    using value_type = T;
    using as_simd = simd<T, resize_abi_t<Abi, Elements>>;

    static constexpr auto size = Elements;

    template <intrin_type V2> requires (sizeof(V) == sizeof(V2))
        raze_always_inline vector_wrapper(V2 v) noexcept : _data(as<V>(v))
    {}

    raze_always_inline vector_wrapper() noexcept = default;

    template <sizetype I, intrin_type V2>
    raze_always_inline void insert(V2 v2) noexcept {
        insert_vector_<Abi::isa>(arch_tag<Abi::isa>, _data, std::integral_constant<sizetype, I>{}, v2);
    }

    template <sizetype I, intrin_type V2>
    raze_always_inline V2 extract() const noexcept {
        return extract_vector_<V2, Abi::isa>(arch_tag<Abi::isa>, _data, std::integral_constant<sizetype, I>{});
    }

    raze_nodiscard raze_always_inline unwrapped_type data() const noexcept {
        return _data;
    }

    raze_nodiscard raze_always_inline unwrapped_type& data() noexcept {
        return _data;
    }
private:
    unwrapped_type _data;
};

template <class T, class Abi>
struct scalar_wrapper {
    using unwrapped_type = T;
    using abi_type = Abi;
    using value_type = T;
    using as_simd = simd<T, resize_abi_t<Abi, 1>>;

    static constexpr auto size = 1;

    raze_always_inline scalar_wrapper(T v) noexcept : _data(v) {}
    raze_always_inline scalar_wrapper() noexcept = default;

    raze_nodiscard raze_always_inline unwrapped_type data() const noexcept {
        return _data;
    }

    raze_nodiscard raze_always_inline unwrapped_type& data() noexcept {
        return _data;
    }
private:
    unwrapped_type _data;
};

template <class T, class Abi, i32 Remaining>
struct best_chunk {
    static constexpr auto total_bytes = Remaining * sizeof(T);
    static constexpr auto max_isa_width = max_isa_width_v<Abi::isa>;

    static consteval u32 select_width() noexcept {
        constexpr u32 total_bits = static_cast<u32>(total_bytes * 8);
#if defined(raze_processor_x86)
        constexpr u32 data_w =
            (total_bits >= 512) ? 512 :
            (total_bits >= 256) ? 256 :
            (total_bits >= 128) ? 128 : 0;
        return (data_w < max_isa_width) ? data_w : max_isa_width;
#elif defined(raze_processor_arm_64)
        if constexpr (has_sve<Abi::isa> && arch::arm_sve_bits > 0) {
            if constexpr (total_bits >= arch::arm_sve_bits)
                return arch::arm_sve_bits;
        }
        if constexpr (has_neon<Abi::isa>) {
            if constexpr (total_bits >= 128)
                return 128;
        }
        return 0;
#elif defined(raze_processor_power)
        if constexpr (has_vmx<Abi::isa>) {
            if constexpr (total_bits >= 128)
                return 128;
        }
        return 0;
#elif defined(raze_processor_riscv)
        if constexpr (has_rvv<Abi::isa> && arch::riscv_rvv_bits > 0) {
            if constexpr (total_bits >= arch::riscv_rvv_bits)
                return arch::riscv_rvv_bits;
        }
        return 0;
#elif defined(raze_processor_wasm)
        if constexpr (has_wasm_simd128<Abi::isa>) {
            if constexpr (total_bits >= 128)
                return 128;
        }
        return 0;
#else
        return 0;
#endif
    }

    static constexpr u32 width = select_width();
    static constexpr auto length = width / raze_sizeof_in_bits(T);

    using intrin = traits::deduce_simd_vector_type<T, width>;
    using type = std::conditional_t<width != 0 && intrin_type<intrin>,
        vector_wrapper<T, Abi, length, intrin>, scalar_wrapper<T, Abi>>;
};

template <class T, class Abi, i32 Remaining, class ... Acc>
struct build_tuple {
    using chunk_type = typename best_chunk<T, Abi, Remaining>::type;

    static constexpr auto chunk_elems = sizeof(chunk_type) / sizeof(T);
    static constexpr auto next = (Remaining > chunk_elems) ? (Remaining - chunk_elems) : 0;

    using type = typename build_tuple<T, Abi, next, Acc..., chunk_type>::type;
};

template <class T, class Abi, class ... Acc>
struct build_tuple<T, Abi, 0, Acc...> {
    using type = meta::tuple<Acc...>;
};

template <class T, class Abi>
using simd_vector_tuple_type = typename build_tuple<T, Abi, Abi::size>::type;

__RAZE_VX_NAMESPACE_END
#endif
