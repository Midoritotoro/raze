#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_ADVANCEBYTES_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_ADVANCEBYTES_H_
#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/compatibility/Nodiscard.h>
#include <src/raze/traits/IteratorCheck.h>
#include <src/raze/algorithm/RangesSize.h>
#include <src/raze/options/As.h>
#include <iterator>
#include <memory>
#include <functional>


__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class T, class Offset>
raze_always_inline void rewind_bytes(T*& target, Offset offset) noexcept {
    target = reinterpret_cast<T*>(const_cast<u8*>(reinterpret_cast<const volatile u8*>(target)) - offset);
}

template <class T, class Offset>
raze_always_inline void rewind_bytes(const T*& target, Offset offset) noexcept {
    target = reinterpret_cast<const T*>(const_cast<const u8*>(
        reinterpret_cast<const volatile unsigned char*>(target)) - offset);
}

template <class T, class Offset>
raze_always_inline void advance_bytes(T*& target, Offset offset) noexcept {
    target = reinterpret_cast<T*>(const_cast<unsigned char*>(
        reinterpret_cast<const volatile unsigned char*>(target)) + offset);
}

template <class T, class Offset>
raze_always_inline void advance_bytes(const T*& target, Offset offset) noexcept {
    target = reinterpret_cast<const T*>(const_cast<const unsigned char*>(
        reinterpret_cast<const volatile unsigned char*>(target)) + offset);
}

template <class T1, class T2, class Offset>
raze_always_inline void advance_bytes(T1*& target1, T2*& target2, Offset offset) noexcept {
    advance_bytes(target1, offset);
    advance_bytes(target2, offset);
}

template <class T1, class T2, class Offset>
raze_always_inline void advance_bytes(const T1*& target1, const T2*& target2, Offset offset) noexcept {
    advance_bytes(target1, offset);
    advance_bytes(target2, offset);
}

raze_always_inline sizetype byte_length(const volatile void* first, const volatile void* last) noexcept {
    return static_cast<sizetype>(const_cast<const unsigned char*>(reinterpret_cast<const volatile unsigned char*>(last)) - 
        const_cast<const unsigned char*>(reinterpret_cast<const volatile unsigned char*>(first)));
}

template <class InIt> 
constexpr inline bool is_nothrow_distance_v = std::random_access_iterator<InIt>
    || std::bool_constant<noexcept(std::declval<std::remove_reference_t<InIt>&>()++)>::value;

template <class InIt, class DiffType = std::iter_difference_t<InIt>>
raze_nodiscard raze_always_inline constexpr std::iter_difference_t<InIt> distance(
    InIt first, InIt last) noexcept(is_nothrow_distance_v<InIt>)
{
    if constexpr (std::random_access_iterator<InIt>) {
        return static_cast<DiffType>(last - first);
    }
    else {
        auto first_unwrapped = traits::uiter(first);
        const auto last_unwrapped = traits::uiter(last);

        auto distance = DiffType(0);

        for (; first_unwrapped != last_unwrapped; ++first_unwrapped)
            ++distance;

        return distance;
    }
}

template <class T, class Offset>
raze_always_inline T* bytes_pointer_offset(T* target, Offset offset) noexcept {
    return reinterpret_cast<T*>(const_cast<unsigned char*>(
        reinterpret_cast<const volatile unsigned char*>(target)) + offset);
}

template <class T>
raze_nodiscard raze_always_inline constexpr T* to_address(T* p) noexcept {
    static_assert(!std::is_function_v<T>);
    return p;
}

template <class Ptr>
raze_nodiscard raze_always_inline constexpr auto to_address(const Ptr& p) noexcept {
    if constexpr (requires { std::pointer_traits<Ptr>::to_address(p); })
        return std::pointer_traits<Ptr>::to_address(p);
    else if constexpr (requires { p.operator->(); })
        return __RAZE_ALGORITHM_NS::to_address(p.operator->());
    else
        return std::to_address(p);
}

template <class F, class... Args>
raze_always_inline constexpr decltype(auto) invoke(F&& f, Args&&... args)
    noexcept(std::is_nothrow_invocable_v<F, Args...>)
{
    if constexpr (!std::is_member_pointer_v<std::remove_cvref_t<F>> &&
                  requires { std::forward<F>(f)(std::forward<Args>(args)...); })
        return std::forward<F>(f)(std::forward<Args>(args)...);
    else
        return std::invoke(std::forward<F>(f), std::forward<Args>(args)...);
}

template <std::input_or_output_iterator It>
raze_nodiscard raze_always_inline constexpr It next_iter(It it) {
    ++it;
    return it;
}

template <std::input_or_output_iterator It, class DiffOrSent>
raze_nodiscard raze_always_inline constexpr It next_iter(It it, DiffOrSent n_or_sent) {
    if constexpr (std::same_as<It, std::remove_cvref_t<DiffOrSent>>) {
        return n_or_sent;
    }
    else if constexpr (std::integral<std::remove_cvref_t<DiffOrSent>>) {
        const auto diff = static_cast<std::iter_difference_t<It>>(n_or_sent);
        if constexpr (std::random_access_iterator<It>) {
            it += diff;
            return it;
        }
        else {
            return std::ranges::next(std::move(it), diff);
        }
    }
    else if constexpr (std::random_access_iterator<It> && std::sized_sentinel_for<std::remove_cvref_t<DiffOrSent>, It>) {
        it += (n_or_sent - it);
        return it;
    }
    else {
        return std::ranges::next(std::move(it), n_or_sent);
    }
}

template <class It>
raze_nodiscard raze_always_inline constexpr decltype(auto) iter_move(It&& it)
    noexcept(noexcept(std::ranges::iter_move(std::forward<It>(it))))
{
    using Clean = std::remove_cvref_t<It>;
    if constexpr (std::is_pointer_v<Clean>)
        return std::move(*it);
    else
        return std::ranges::iter_move(std::forward<It>(it));
}

template <constexpr_sized_range Range>
raze_always_inline constexpr std::integral_constant<sizetype, range_constexpr_size<Range>() * sizeof(std::ranges::range_value_t<Range>)>
bytes_distance(const options::as<Range>&) noexcept {
    return std::integral_constant<sizetype, range_constexpr_size<Range>() * sizeof(std::ranges::range_value_t<Range>)>{};
}

template <std::input_iterator It, std::sentinel_for<It> Sent>
consteval bool is_bytes_distance_noexcept() noexcept {
    if constexpr (std::sized_sentinel_for<Sent, It>)
        return noexcept(std::declval<const Sent&>() - std::declval<const It&>());
    else
        return noexcept(static_cast<void>(std::declval<It&>() != std::declval<const Sent&>())) &&
               noexcept(++std::declval<It&>());
}

template <std::input_iterator It, std::sentinel_for<It> Sent>
raze_always_inline constexpr auto bytes_distance(It it, Sent sent) noexcept(is_bytes_distance_noexcept<It, Sent>()) {
    if constexpr (std::sized_sentinel_for<Sent, It>) {
        return (sent - it) * sizeof(std::iter_value_t<It>);
    }
    else {
        std::iter_difference_t<It> dist = 0;
        for (; it != sent; ++it)
            ++dist;
        return dist * sizeof(std::iter_value_t<It>);
    }
}

template <std::ranges::range Range>
consteval bool is_range_bytes_distance_noexcept() noexcept {
    if constexpr (std::ranges::sized_range<Range>)
        return noexcept(std::ranges::size(std::declval<Range&&>()));
    else
        return noexcept(bytes_distance(std::ranges::begin(std::declval<Range&&>()), std::ranges::end(std::declval<Range&&>())));
}

template <std::ranges::range Range>
raze_always_inline constexpr auto bytes_distance(Range&& r) noexcept(is_range_bytes_distance_noexcept<Range>()) {
    if constexpr (std::ranges::sized_range<Range>) {
        return static_cast<std::ranges::range_difference_t<Range>>(std::ranges::size(r)) * sizeof(std::ranges::range_value_t<Range>);
    }
    else {
        return bytes_distance(std::ranges::begin(r), std::ranges::end(r));
    }
}

template <std::input_iterator It>
raze_always_inline constexpr auto bytes_distance(It first, It last) noexcept(noexcept(algorithm::distance(first, last))) {
    return algorithm::distance(first, last) * sizeof(std::iter_value_t<It>);
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
