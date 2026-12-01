#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPACT_COMPRESSTABLES_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/Types.h>

__RAZE_VX_NAMESPACE_BEGIN

template <sizetype VerticalSize, sizetype HorizontalSize, sizetype Alignment>
struct compress_tables {
    alignas(Alignment) u8 size[VerticalSize];
    alignas(Alignment) u8 shuffle[VerticalSize][HorizontalSize];
};

template <sizetype VerticalSize, sizetype HorizontalSize, sizetype Alignment>
constexpr inline auto make_compress_tables(u32 multiplier, u32 element_group_stride) noexcept {
    auto result = compress_tables<VerticalSize, HorizontalSize, Alignment>();

    for (auto vertical_index = u32(0); vertical_index != VerticalSize; ++vertical_index) {
        auto active_group_count = u32(0);

        for (auto horizontal_index = u32(0); horizontal_index != HorizontalSize / element_group_stride; ++horizontal_index) {
            if ((vertical_index & (1 << horizontal_index)) == 0) {
                for (auto element_offset = u32(0); element_offset != element_group_stride; ++element_offset)
                    result.shuffle[vertical_index][active_group_count * element_group_stride + element_offset] =
                        static_cast<u8>(horizontal_index * element_group_stride + element_offset);

                ++active_group_count;
            }
        }

        result.size[vertical_index] = static_cast<u8>(active_group_count * multiplier);

        for (; active_group_count != HorizontalSize / element_group_stride; ++active_group_count)
            for (auto element_offset = u32(0); element_offset != element_group_stride; ++element_offset)
                result.shuffle[vertical_index][active_group_count * element_group_stride + element_offset] =
                    static_cast<u8>(active_group_count * element_group_stride + element_offset);
    }

    return result;
}

template <sizetype N> 
constexpr inline auto tables_sse = [] {
    static_assert(N == 1 || N == 2 || N == 4 || N == 8, "Unsupported element size for tables_sse");
    return compress_tables<1, 1, 16>();
}();

template <> constexpr inline auto tables_sse<1>  = make_compress_tables<256, 8, 16>(1, 1);
template <> constexpr inline auto tables_sse<2>  = make_compress_tables<256, 16, 16>(2, 2);
template <> constexpr inline auto tables_sse<4>  = make_compress_tables<16, 16, 16>(4, 4);
template <> constexpr inline auto tables_sse<8>  = make_compress_tables<4, 16, 16>(8, 8);

template <sizetype N>
constexpr inline auto tables_avx = [] {
    static_assert(N == 1 || N == 2 || N == 4 || N == 8, "Unsupported element size for tables_avx");
    return compress_tables<1, 1, 16>();
}();

template <> constexpr inline auto tables_avx<4> = make_compress_tables<256, 8, 16>(4, 1);
template <> constexpr inline auto tables_avx<8> = make_compress_tables<16, 8, 16>(8, 2);

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
