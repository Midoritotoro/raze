#if !defined(RAZE_PASS_SRC_RAZE_OPTIONS_IGNORENONE_H_)
#  define RAZE_PASS_SRC_RAZE_OPTIONS_IGNORENONE_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_OPTIONS_IGNORENONE_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_OPTIONS_IGNORENONE_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_OPTIONS_IGNORENONE_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_OPTIONS_IGNORENONE_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_OPTIONS_IGNORENONE_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_OPTIONS_IGNORENONE_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_OPTIONS_IGNORENONE_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_IGNORENONE_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_IGNORENONE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Aggregator.h>
#include <src/raze/options/As.h>
#include <src/raze/options/Concepts.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

struct ignore_none_ {
    static constexpr bool has_alternative = false;
    
    ignore_none_() noexcept = default;
    ignore_none_(const ignore_none_&) noexcept = default;
    ignore_none_(ignore_none_&&) noexcept = default;
    ~ignore_none_() noexcept = default;

    ignore_none_& operator=(const ignore_none_&) noexcept = default;
    ignore_none_& operator=(ignore_none_&&) noexcept = default;

    raze_always_inline constexpr bool friend operator==(ignore_none_ const&, ignore_none_ const&) noexcept = default;
};

constexpr inline ignore_none_ ignore_none = {};

template <class Mask>
concept complete_mask = !std::same_as<std::remove_cvref_t<Mask>, unknown_key> && !std::same_as<std::remove_cvref_t<Mask>, ignore_none_>;

__RAZE_OPTIONS_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
