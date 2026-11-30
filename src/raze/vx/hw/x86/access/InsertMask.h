#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ACCESS_INSERTMASK_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/Types.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class V, class T>
struct insert_mask {
    T array[(sizeof(V) / sizeof(T)) << 1];
    i32 offset = 0;
};

template <class V, class T>
constexpr raze_always_inline auto make_insert_mask() noexcept {
    constexpr auto length = (sizeof(V) / sizeof(T)) << 1;
    auto mask = insert_mask<V, T>();

    for (sizetype i = 0; i < length; ++i)
        mask.array[i] = 0;

    mask.offset = length >> 1;
    mask.array[mask.offset] = -1;

    return mask;
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
