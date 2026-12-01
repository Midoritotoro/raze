#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_)
#    define RAZE_P10_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_)
#    define RAZE_P20_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_)
#    define RAZE_P30_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_)
#    define RAZE_P40_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_)
#    define RAZE_P50_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_STORAGE_MASKSTORAGE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/vx/Abi.h>
#include <src/raze/vx/storage/ElementWise.h>
#include <src/raze/vx/storage/BestMaskChunk.h>
#include <src/raze/math/BitTest.h>
#include <src/raze/math/BitTestAndSet.h>
#include <src/raze/math/BitTestAndReset.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class T, class Abi>
class mask_storage : public simd_mask_tuple_type<T, Abi> {
    static constexpr std::size_t bytes = Abi::size * sizeof(T);
    static constexpr bool use_native = (bytes == 16 && has_sse2<Abi::isa>) ||
        (bytes == 32 && has_avx<Abi::isa>) || (bytes == 64 && has_avx512f<Abi::isa>);
public:
    using abi_type = Abi;
    using tuple_type = simd_mask_tuple_type<T, Abi>;

    mask_storage() noexcept = default;
    mask_storage(const mask_storage&) noexcept = default;
    mask_storage(mask_storage&&) noexcept = default;

    ~mask_storage() = default;

    mask_storage& operator=(const mask_storage&) noexcept = default;
    mask_storage& operator=(mask_storage&&) noexcept = default;

    raze_nodiscard static constexpr bool is_native() noexcept {
        return use_native;
    }
protected:
    raze_always_inline void insert(sizetype i, bool v) noexcept {
        using Signed = typename IntegerForSizeof<T>::Signed;

        visit_chunk_by_index(static_cast<tuple_type&>(*this), i, [&] <class Chunk> (Chunk& chunk, sizetype lane) raze_always_inline_lambda {
            auto& uchunk = ustorage(chunk);

            if constexpr (intrin_type<typename Chunk::unwrapped_type>)
                insert_<Abi::isa>(uchunk, lane, v ? Signed(-1) : Signed(0));
            else if constexpr (std::is_same_v<std::remove_cvref_t<typename Chunk::unwrapped_type>, bool>)
                chunk = v;
            else
                v ? math::bit_test_and_set(uchunk, lane) : math::bit_test_and_reset(uchunk, lane);
        });
    }

    raze_always_inline bool extract(sizetype i) const noexcept {
        using Signed = typename IntegerForSizeof<T>::Signed;
        bool r{};

        visit_chunk_by_index(static_cast<const tuple_type&>(*this), i, [&] <class Chunk> (const Chunk& chunk, sizetype lane) raze_always_inline_lambda {
            if constexpr (intrin_type<typename Chunk::unwrapped_type>)
                r = (extract_<Abi::isa, Signed>(ustorage(chunk), lane) == 0) ? false : true;
            else if constexpr (std::is_same_v<std::remove_cvref_t<typename Chunk::unwrapped_type>, bool>)
                r = ustorage(chunk);
            else
                r = math::bit_test(ustorage(chunk), lane);
        });

        return r;
    }
};

__RAZE_VX_NAMESPACE_END

template <class T, class Abi>
struct std::tuple_size<__RAZE_VX_NS::mask_storage<T, Abi>> :
    std::tuple_size<typename __RAZE_VX_NS::mask_storage<T, Abi>::tuple_type>
{};

template <std::size_t I, class T, class Abi>
    requires (I < std::tuple_size_v<typename __RAZE_VX_NS::mask_storage<T, Abi>::tuple_type>)
struct std::tuple_element<I, __RAZE_VX_NS::mask_storage<T, Abi>> :
    std::tuple_element<I, typename __RAZE_VX_NS::mask_storage<T, Abi>::tuple_type>
{};

#else
#  undef __RAZE_HDR_ENTER__
#endif
