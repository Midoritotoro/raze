#ifndef RAZE_GUARD_SRC_RAZE_VX_STORAGE_VECTORSTORAGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_STORAGE_VECTORSTORAGE_H_
#include <raze/vx/Abi.h>
#include <src/raze/vx/storage/ElementWise.h>
#include <src/raze/vx/storage/BestChunk.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class T, class Abi>
class vector_storage : public simd_vector_tuple_type<T, Abi> {
    static constexpr bool use_native = []() consteval {
        using Tuple = simd_vector_tuple_type<T, Abi>;
        if constexpr (meta::size_v<Tuple> == 1)
            return intrin_type<typename meta::element_t<0, Tuple>::unwrapped_type>;
        else
            return false;
    }();
public:
    using abi_type = Abi;
    using tuple_type = simd_vector_tuple_type<T, Abi>;

    raze_always_inline vector_storage() noexcept = default;
    raze_always_inline vector_storage(const vector_storage&) noexcept = default;
    raze_always_inline vector_storage(vector_storage&&) noexcept = default;

    raze_always_inline ~vector_storage() = default;

    raze_always_inline vector_storage& operator=(const vector_storage&) noexcept = default;
    raze_always_inline vector_storage& operator=(vector_storage&&) noexcept = default;

    raze_nodiscard static constexpr bool is_native() noexcept {
        return use_native;
    }
protected:
    raze_always_inline void insert(sizetype i, T v) noexcept {
        raze_debug_assert(i < Abi::size);

        visit_chunk_by_index(static_cast<tuple_type&>(*this), i, [&] (auto& chunk, sizetype lane) raze_always_inline_lambda {
            insert_<Abi::isa>(arch_tag<Abi::isa>, ustorage(chunk), lane, v);
        });
    }

    raze_nodiscard raze_always_inline T extract(sizetype i) const noexcept {
        raze_debug_assert(i < Abi::size);
        T r{};

        visit_chunk_by_index(static_cast<const tuple_type&>(*this), i, [&] (const auto& chunk, sizetype lane) raze_always_inline_lambda {
            r = extract_<Abi::isa, T>(arch_tag<Abi::isa>, ustorage(chunk), lane);
        });

        return r;
    }

    template <sizetype I>
    raze_nodiscard raze_always_inline T extract(std::integral_constant<sizetype, I> i) const noexcept {
        static_assert(i < Abi::size);
        T r{};

        visit_chunk_by_index(static_cast<const tuple_type&>(*this), i, [&] (const auto& chunk, auto current) raze_always_inline_lambda {
            r = extract_<Abi::isa, T>(arch_tag<Abi::isa>, ustorage(chunk), current);
        });

        return r;
    }
};

__RAZE_VX_NAMESPACE_END

template <class T, class Abi>
struct std::tuple_size<__RAZE_VX_NS::vector_storage<T, Abi>> :
    std::tuple_size<typename __RAZE_VX_NS::vector_storage<T, Abi>::tuple_type>
{};

template <std::size_t I, class T, class Abi>
    requires (I < std::tuple_size_v<typename __RAZE_VX_NS::vector_storage<T, Abi>::tuple_type>)
struct std::tuple_element<I, __RAZE_VX_NS::vector_storage<T, Abi>> :
    std::tuple_element<I, typename __RAZE_VX_NS::vector_storage<T, Abi>::tuple_type>
{};
#endif
