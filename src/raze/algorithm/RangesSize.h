#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_ALGORITHM_RANGESSIZE_H_)
#    define RAZE_P10_SRC_RAZE_ALGORITHM_RANGESSIZE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_ALGORITHM_RANGESSIZE_H_)
#    define RAZE_P20_SRC_RAZE_ALGORITHM_RANGESSIZE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_ALGORITHM_RANGESSIZE_H_)
#    define RAZE_P30_SRC_RAZE_ALGORITHM_RANGESSIZE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_ALGORITHM_RANGESSIZE_H_)
#    define RAZE_P40_SRC_RAZE_ALGORITHM_RANGESSIZE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_ALGORITHM_RANGESSIZE_H_)
#    define RAZE_P50_SRC_RAZE_ALGORITHM_RANGESSIZE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_RANGESSIZE_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_RANGESSIZE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/Types.h>
#include <src/raze/compatibility/Compatibility.h>
#include <array>
#include <ranges>
#include <span>


__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class>
constexpr inline auto is_std_array_v = false;

template <class T, sizetype N>
constexpr inline auto is_std_array_v<std::array<T, N>> = true;

template <class>
constexpr inline auto is_std_span_v = false;

template <class T, sizetype N>
inline constexpr bool is_std_span_v<std::span<T, N>> = true;

template <auto> 
struct require_constant;

template <class Range>
constexpr auto range_constexpr_size() noexcept {
    using Raw = std::remove_cvref_t<Range>;

    if constexpr (std::is_bounded_array_v<Raw>) return std::extent_v<Raw>;
    else if constexpr (is_std_array_v<Raw>) return std::tuple_size_v<Raw>;
    else if constexpr (is_std_span_v<Raw>) return Raw::extent;
    else if constexpr (std::ranges::sized_range<Raw> && requires { typename require_constant<Raw::size()>; }) return Raw::size();
    else return std::dynamic_extent;
}

template <class Range>
concept constexpr_sized_range = std::ranges::range<std::remove_cvref_t<Range>> && range_constexpr_size<Range>() != std::dynamic_extent;

template <class F, class ... Args>
using function_return_type = decltype(std::invoke(std::declval<F>(), std::declval<Args>()...));

template <std::input_or_output_iterator It, std::sentinel_for<It> Sent>
constexpr raze_always_inline std::iter_difference_t<It> iter_distance(It first, Sent last) {
    if constexpr (std::sized_sentinel_for<Sent, It>) {
        return last - first;
    }
    else {
        std::iter_difference_t<It> n = 0;
        for (; first != last; ++first)
            ++n;
        return n;
    }
}

__RAZE_ALGORITHM_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
