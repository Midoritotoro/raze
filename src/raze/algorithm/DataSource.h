#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_ALGORITHM_DATASOURCE_H_)
#    define RAZE_P10_SRC_RAZE_ALGORITHM_DATASOURCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_ALGORITHM_DATASOURCE_H_)
#    define RAZE_P20_SRC_RAZE_ALGORITHM_DATASOURCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_ALGORITHM_DATASOURCE_H_)
#    define RAZE_P30_SRC_RAZE_ALGORITHM_DATASOURCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_ALGORITHM_DATASOURCE_H_)
#    define RAZE_P40_SRC_RAZE_ALGORITHM_DATASOURCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_ALGORITHM_DATASOURCE_H_)
#    define RAZE_P50_SRC_RAZE_ALGORITHM_DATASOURCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_DATASOURCE_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_DATASOURCE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/algorithm/RangesSize.h>
#include <src/raze/algorithm/AdvanceBytes.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class T>
struct range_storage {
    T& value;
};

template <class T>
struct range_storage<T&> {
    T& value;
};

template <class Range>
struct range_data_source {
    using iterator_type = std::ranges::iterator_t<Range>;
    using sentinel_type = std::ranges::sentinel_t<Range>;

    using unchecked_iterator_type = decltype(traits::ubegin(std::declval<Range&>()));
    using unchecked_sentinel_type = decltype(traits::uend(std::declval<Range&>()));

    raze_always_inline constexpr explicit range_data_source(Range&& r) :
        _storage{ r }
    {}

    raze_nodiscard raze_always_inline constexpr bool empty() const {
        return ubegin() == uend();
    }

    raze_nodiscard raze_always_inline constexpr auto size() const {
        if constexpr (std::ranges::input_range<Range>) return bytes_distance(_storage.value);
        else return sizetype(0);
    }

    raze_nodiscard static raze_always_inline constexpr auto static_size()
        requires(constexpr_sized_range<Range>)
    {
        return bytes_distance(options::as<std::remove_cvref_t<Range>>());
    }

    raze_nodiscard raze_always_inline constexpr iterator_type begin() const {
        return std::ranges::begin(_storage.value);
    }

    raze_nodiscard raze_always_inline constexpr sentinel_type end() const {
        return std::ranges::end(_storage.value);
    }

    raze_nodiscard raze_always_inline constexpr unchecked_iterator_type ubegin() const {
        return traits::ubegin(_storage.value);
    }

    raze_nodiscard raze_always_inline constexpr unchecked_sentinel_type uend() const {
        return traits::uend(_storage.value);
    }

    raze_nodiscard static raze_always_inline constexpr unchecked_iterator_type
        unwrap(iterator_type it)
    {
        return traits::r_uiter<Range>(std::move(it));
    }

    raze_nodiscard static raze_always_inline constexpr unchecked_iterator_type
        unwrap(std::iter_value_t<unchecked_iterator_type>* ptr)
        requires (std::is_pointer_v<unchecked_iterator_type> &&
                  !std::same_as<iterator_type, std::iter_value_t<unchecked_iterator_type>*>)
    {
        return ptr;
    }

    raze_nodiscard static raze_always_inline constexpr unchecked_iterator_type
        unwrap(const std::iter_value_t<unchecked_iterator_type>* ptr)
        requires (std::is_pointer_v<unchecked_iterator_type> &&
                  !std::same_as<iterator_type, const std::iter_value_t<unchecked_iterator_type>*> &&
                  !std::same_as<std::iter_value_t<unchecked_iterator_type>*, const std::iter_value_t<unchecked_iterator_type>*>)
    {
        return const_cast<unchecked_iterator_type>(ptr);
    }

    raze_nodiscard raze_always_inline constexpr iterator_type
        wrap(unchecked_iterator_type uit) const
    {
        if constexpr (std::same_as<iterator_type, unchecked_iterator_type>) {
            return uit;
        }
        else {
            iterator_type it = std::ranges::begin(_storage.value);
            traits::seek_iter(it, std::move(uit));
            return it;
        }
    }

    static raze_always_inline constexpr void from_ptr(unchecked_iterator_type& uit,
        std::iter_value_t<unchecked_iterator_type>* ptr)
            requires std::contiguous_iterator<unchecked_iterator_type>
    {
        traits::seek_iter(uit, ptr);
    }

    static raze_always_inline constexpr void from_ptr(unchecked_iterator_type& uit,
        const std::iter_value_t<unchecked_iterator_type>* ptr)
            requires std::contiguous_iterator<unchecked_iterator_type>
    {
        traits::seek_iter(uit, ptr);
    }

    static raze_always_inline constexpr void from_ptr(iterator_type& uit,
        std::iter_value_t<iterator_type>* ptr)
            requires(!std::same_as<iterator_type, unchecked_iterator_type> &&
                     std::contiguous_iterator<iterator_type>)
    {
        traits::seek_iter(uit, ptr);
    }

    static raze_always_inline constexpr void from_ptr(iterator_type& uit,
        const std::iter_value_t<iterator_type>* ptr)
            requires(!std::same_as<iterator_type, unchecked_iterator_type> &&
                     std::contiguous_iterator<iterator_type>)
    {
        traits::seek_iter(uit, ptr);
    }

    static raze_always_inline auto to_raw_range(
        unchecked_iterator_type it, unchecked_sentinel_type sent)
            requires(std::contiguous_iterator<unchecked_iterator_type> &&
                (std::contiguous_iterator<unchecked_sentinel_type> ||
                 std::sized_sentinel_for<unchecked_sentinel_type, unchecked_iterator_type>))
    {
        if constexpr (std::same_as<unchecked_iterator_type, unchecked_sentinel_type>)
            return std::pair{ std::to_address(it), std::to_address(sent) };
        else
            return std::pair{ std::to_address(it), std::to_address(it) + (sent - it) };
    }

    range_storage<Range> _storage;
};

template <class It, class Sent>
struct iter_data_source {
    using iterator_type = It;
    using sentinel_type = Sent;

    using unchecked_iterator_type = decltype(traits::uiter_s<Sent>(std::declval<It>()));
    using unchecked_sentinel_type = decltype(traits::usent<It>(std::declval<Sent>()));

    raze_always_inline constexpr iter_data_source(It it, Sent sent) :
        _it(std::move(it)), _sent(std::move(sent))
    {}

    raze_nodiscard raze_always_inline constexpr bool empty() const {
        return _it == _sent;
    }

    raze_nodiscard raze_always_inline constexpr auto size() const {
        if constexpr (std::input_iterator<unchecked_iterator_type> &&
                      (std::sized_sentinel_for<unchecked_sentinel_type, unchecked_iterator_type> ||
                       std::forward_iterator<unchecked_iterator_type>))
            return bytes_distance(ubegin(), uend());
        else
            return sizetype(0);
    }

    raze_nodiscard raze_always_inline constexpr iterator_type begin() {
        if constexpr (std::copy_constructible<iterator_type>) return _it;
        else return std::move(_it);
    }

    raze_nodiscard raze_always_inline constexpr iterator_type begin() const
        requires(std::copy_constructible<iterator_type>)
    {
        return _it;
    }

    raze_nodiscard raze_always_inline constexpr sentinel_type end() const {
        return _sent;
    }

    raze_nodiscard raze_always_inline constexpr unchecked_iterator_type ubegin() {
        if constexpr (std::copy_constructible<iterator_type>) return traits::uiter_s<Sent>(_it);
        else return traits::uiter_s<Sent>(std::move(_it));
    }

    raze_nodiscard raze_always_inline constexpr unchecked_iterator_type ubegin() const
        requires(std::copy_constructible<iterator_type>)
    {
        return traits::uiter_s<Sent>(_it);
    }

    raze_nodiscard raze_always_inline constexpr unchecked_sentinel_type uend() const {
        return traits::usent<It>(_sent);
    }

    template <class Iterator>
    raze_nodiscard static raze_always_inline constexpr unchecked_iterator_type
        unwrap(Iterator iter)
    {
        using Iter = std::remove_cvref_t<Iterator>;

        if constexpr (std::same_as<Iter, iterator_type>)
            return traits::uiter_s<Sent>(std::move(iter));
        else if constexpr (std::is_pointer_v<unchecked_iterator_type> &&
            (std::same_as<Iter, std::iter_value_t<unchecked_iterator_type>*> ||
             std::same_as<Iter, const std::iter_value_t<unchecked_iterator_type>*>) &&
            !std::same_as<iterator_type, std::iter_value_t<unchecked_iterator_type>*>)
        {
            return const_cast<unchecked_iterator_type>(iter);
        }
        else {
            return std::move(iter);
        }
    }

    raze_nodiscard raze_always_inline constexpr iterator_type
        wrap(unchecked_iterator_type uit) const
    {
        if constexpr (std::same_as<iterator_type, unchecked_iterator_type>) {
            return uit;
        }
        else {
            iterator_type it = _it;
            traits::seek_iter(it, std::move(uit));
            return it;
        }
    }

    static raze_always_inline constexpr void from_ptr(unchecked_iterator_type& uit,
        std::iter_value_t<unchecked_iterator_type>* ptr)
            requires(!std::same_as<unchecked_iterator_type, iterator_type> &&
                     std::contiguous_iterator<unchecked_iterator_type>)
    {
        traits::seek_iter(uit, ptr);
    }

    static raze_always_inline constexpr void from_ptr(unchecked_iterator_type& uit,
        const std::iter_value_t<unchecked_iterator_type>* ptr)
            requires(!std::same_as<unchecked_iterator_type, iterator_type> &&
                     std::contiguous_iterator<unchecked_iterator_type>)
    {
        traits::seek_iter(uit, ptr);
    }

    static raze_always_inline constexpr void from_ptr(iterator_type& it,
        std::iter_value_t<iterator_type>* ptr)
            requires std::contiguous_iterator<iterator_type>
    {
        traits::seek_iter(it, ptr);
    }

    static raze_always_inline constexpr void from_ptr(iterator_type& it,
        const std::iter_value_t<iterator_type>* ptr)
            requires std::contiguous_iterator<iterator_type>
    {
        traits::seek_iter(it, ptr);
    }

    static raze_always_inline auto to_raw_range(
        unchecked_iterator_type it, unchecked_sentinel_type sent)
            requires(std::contiguous_iterator<unchecked_iterator_type> &&
                (std::contiguous_iterator<unchecked_sentinel_type> ||
                 std::sized_sentinel_for<unchecked_sentinel_type, unchecked_iterator_type>))
    {
        if constexpr (std::same_as<unchecked_iterator_type, unchecked_sentinel_type>)
            return std::pair{ std::to_address(it), std::to_address(sent) };
        else
            return std::pair{ std::to_address(it), std::to_address(it) + (sent - it) };
    }

    iterator_type _it;
    sentinel_type _sent;
};

template <class It>
    requires(!std::contiguous_iterator<traits::unwrapped_iterator_type<It>>)
struct iter_data_source<std::counted_iterator<It>, std::default_sentinel_t> {
    using iterator_type = std::counted_iterator<It>;
    using sentinel_type = std::default_sentinel_t;

    using base_iterator_type = It;
    using unchecked_base_iterator_type = traits::unwrapped_iterator_type<It>;
    using unchecked_iterator_type = std::counted_iterator<unchecked_base_iterator_type>;
    using unchecked_sentinel_type = std::default_sentinel_t;

    raze_always_inline constexpr iter_data_source(iterator_type it, sentinel_type) :
        _it(std::move(it))
    {}

    raze_nodiscard raze_always_inline constexpr bool empty() const {
        return _it.count() == 0;
    }

    raze_nodiscard raze_always_inline constexpr auto size() const {
        if constexpr (std::indirectly_readable<unchecked_base_iterator_type>)
            return static_cast<sizetype>(_it.count())
                * sizeof(std::iter_value_t<unchecked_base_iterator_type>);
        else
            return static_cast<sizetype>(_it.count());
    }

    raze_nodiscard raze_always_inline constexpr iterator_type begin() {
        if constexpr (std::copy_constructible<iterator_type>) return _it;
        else return std::move(_it);
    }

    raze_nodiscard raze_always_inline constexpr iterator_type begin() const
        requires(std::copy_constructible<iterator_type>)
    {
        return _it;
    }

    raze_nodiscard raze_always_inline constexpr sentinel_type end() const {
        return {};
    }

    raze_nodiscard raze_always_inline constexpr unchecked_iterator_type ubegin() {
        if constexpr (std::copy_constructible<iterator_type>) {
            return { traits::uiter(_it.base()), _it.count() };
        }
        else {
            const auto n = _it.count();
            return { traits::uiter(std::move(_it).base()), n };
        }
    }

    raze_nodiscard raze_always_inline constexpr unchecked_iterator_type ubegin() const
        requires(std::copy_constructible<iterator_type>)
    {
        return { traits::uiter(_it.base()), _it.count() };
    }

    raze_nodiscard raze_always_inline constexpr unchecked_sentinel_type uend() const {
        return {};
    }

    raze_nodiscard static raze_always_inline constexpr unchecked_iterator_type
        unwrap(iterator_type it)
    {
        const auto n = it.count();
        return { traits::uiter(std::move(it).base()), n };
    }

    raze_nodiscard raze_always_inline constexpr iterator_type
        wrap(unchecked_iterator_type it) const
    {
        if constexpr (std::same_as<iterator_type, unchecked_iterator_type>) {
            return it;
        }
        else {
            auto base = _it.base();
            traits::seek_iter(base, it.base());
            return { std::move(base), it.count() };
        }
    }

    iterator_type _it;
};

template <class It>
    requires(std::contiguous_iterator<traits::unwrapped_iterator_type<It>>)
struct iter_data_source<std::counted_iterator<It>, std::default_sentinel_t> {
    using iterator_type = std::counted_iterator<It>;
    using sentinel_type = std::default_sentinel_t;

    using base_iterator_type = It;
    using unchecked_iterator_type = traits::unwrapped_iterator_type<It>;
    using unchecked_sentinel_type = unchecked_iterator_type;

    raze_always_inline constexpr iter_data_source(iterator_type it, sentinel_type) :
        _it(std::move(it))
    {}

    raze_nodiscard raze_always_inline constexpr bool empty() const {
        return _it.count() == 0;
    }

    raze_nodiscard raze_always_inline constexpr auto size() const {
        return static_cast<sizetype>(_it.count())
            * sizeof(std::iter_value_t<unchecked_iterator_type>);
    }

    raze_nodiscard raze_always_inline constexpr iterator_type begin() const {
        return _it;
    }

    raze_nodiscard raze_always_inline constexpr sentinel_type end() const {
        return {};
    }

    raze_nodiscard raze_always_inline constexpr unchecked_iterator_type ubegin() const {
        return traits::uiter(_it.base());
    }

    raze_nodiscard raze_always_inline constexpr unchecked_sentinel_type uend() const {
        return traits::uiter(_it.base()) + _it.count();
    }

    template <class Iterator>
    raze_nodiscard static raze_always_inline constexpr unchecked_iterator_type
        unwrap(Iterator iter)
    {
        using Iter = std::remove_cvref_t<Iterator>;

        if constexpr (std::same_as<Iter, iterator_type>) {
            return traits::uiter(iter.base());
        }
        else if constexpr (std::is_pointer_v<unchecked_iterator_type> &&
            (std::same_as<Iter, std::iter_value_t<unchecked_iterator_type>*> ||
             std::same_as<Iter, const std::iter_value_t<unchecked_iterator_type>*>))
        {
            return const_cast<unchecked_iterator_type>(iter);
        }
        else {
            return std::move(iter);
        }
    }

    raze_nodiscard raze_always_inline constexpr iterator_type
        wrap(unchecked_iterator_type uit) const
    {
        auto base = _it.base();
        const auto advanced = uit - traits::uiter(base);
        traits::seek_iter(base, std::move(uit));
        return { std::move(base), _it.count() - advanced };
    }

    static raze_always_inline constexpr void from_ptr(unchecked_iterator_type& uit,
        std::iter_value_t<unchecked_iterator_type>* ptr)
    {
        traits::seek_iter(uit, ptr);
    }

    static raze_always_inline constexpr void from_ptr(unchecked_iterator_type& uit,
        const std::iter_value_t<unchecked_iterator_type>* ptr)
    {
        traits::seek_iter(uit, ptr);
    }

    template <class Ptr>
    static raze_always_inline constexpr void from_ptr(iterator_type& it, Ptr* ptr)
        requires std::same_as<std::remove_const_t<Ptr>, std::iter_value_t<iterator_type>>
    {
        auto base = it.base();
        const auto offset = ptr - std::to_address(base);
        std::ranges::advance(base, offset);
        it = iterator_type{ std::move(base), it.count() - offset };
    }

    static raze_always_inline auto to_raw_range(
        unchecked_iterator_type it, unchecked_sentinel_type sent)
    {
        return std::pair{ std::to_address(it), std::to_address(sent) };
    }

    iterator_type _it;
};

template <class T>
struct iter_data_source<T*, T*> {
    using iterator_type = T*;
    using sentinel_type = T*;
    using unchecked_iterator_type = T*;
    using unchecked_sentinel_type = T*;

    T* _it;
    T* _sent;

    raze_always_inline constexpr iter_data_source(T* it, T* sent) noexcept :
        _it(it), _sent(sent)
    {}

    raze_nodiscard raze_always_inline constexpr bool empty() const noexcept { return _it == _sent; }
    raze_nodiscard raze_always_inline constexpr auto size() const noexcept {
        return static_cast<sizetype>(_sent - _it) * sizeof(T);
    }

    raze_nodiscard raze_always_inline constexpr T* begin() const noexcept { return _it; }
    raze_nodiscard raze_always_inline constexpr T* end() const noexcept { return _sent; }
    raze_nodiscard raze_always_inline constexpr T* ubegin() const noexcept { return _it; }
    raze_nodiscard raze_always_inline constexpr T* uend() const noexcept { return _sent; }

    template <class Iter>
    raze_nodiscard static raze_always_inline constexpr T* unwrap(Iter iter) noexcept {
        return std::to_address(iter);
    }
    raze_nodiscard raze_always_inline constexpr T* wrap(T* uit) const noexcept { return uit; }

    static raze_always_inline constexpr void from_ptr(T*& uit, T* ptr) noexcept { uit = ptr; }
    static raze_always_inline constexpr void from_ptr(T*& uit, const T* ptr) noexcept
        requires(!std::is_const_v<T>)
    {
        uit = const_cast<T*>(ptr);
    }

    static raze_always_inline auto to_raw_range(T* it, T* sent) noexcept {
        return std::pair<T*, T*>{ it, sent };
    }
};

template <class It>
struct is_counted_iterator : std::false_type {};

template <class It>
struct is_counted_iterator<std::counted_iterator<It>> : std::true_type {};

template <class It>
inline constexpr bool is_counted_iterator_v = is_counted_iterator<It>::value;

template <class Range>
concept counted_range = is_counted_iterator_v<std::ranges::iterator_t<Range>> &&
    std::same_as<std::ranges::sentinel_t<Range>, std::default_sentinel_t>;

template <class Range>
    requires counted_range<Range>
struct range_data_source<Range>
    : iter_data_source<std::ranges::iterator_t<Range>, std::ranges::sentinel_t<Range>>
{
    using base_type = iter_data_source<std::ranges::iterator_t<Range>, std::ranges::sentinel_t<Range>>;

    constexpr explicit range_data_source(Range&& r) :
        base_type(std::ranges::begin(r), std::ranges::end(r))
    {}
};

template <class Range>
raze_nodiscard raze_always_inline constexpr auto get_source(Range&& r) {
    return range_data_source<Range>(std::forward<Range>(r));
}

template <class It, class Sent>
raze_nodiscard raze_always_inline constexpr auto get_source(It it, Sent sent) {
    return iter_data_source<It, Sent>(std::move(it), std::move(sent));
}

/**
 * @ingroup raze_algo_dispatch
 * @brief Concept for an algorithm input wrapper abstracting either a range (`range_data_source`)
 *        or an iterator-sentinel pair (`iter_data_source`) with unwrapped/unchecked iteration.
*/
template <class Source>
concept source = requires(
    Source src,
    typename Source::iterator_type it,
    typename Source::unchecked_iterator_type uit)
{
    typename Source::iterator_type;
    typename Source::sentinel_type;

    typename Source::unchecked_iterator_type;
    typename Source::unchecked_sentinel_type;

    { src.empty() } -> std::convertible_to<bool>;
    { src.size() } -> std::convertible_to<sizetype>;

    { src.begin() } -> std::same_as<typename Source::iterator_type>;
    { src.end() } -> std::same_as<typename Source::sentinel_type>;
    { src.ubegin() } -> std::same_as<typename Source::unchecked_iterator_type>;
    { src.uend() } -> std::same_as<typename Source::unchecked_sentinel_type>;

    { Source::unwrap(std::move(it)) } -> std::same_as<typename Source::unchecked_iterator_type>;
    { src.wrap(std::move(uit)) } -> std::same_as<typename Source::iterator_type>;
};

template <class It>
inline constexpr bool has_contiguous_storage_v =
    std::contiguous_iterator<std::remove_cvref_t<It>>;

template <class It>
inline constexpr bool has_contiguous_storage_v<std::counted_iterator<It>> =
    has_contiguous_storage_v<It>;

/**
 * @ingroup raze_algo_dispatch
 * @brief Concept for a @ref source backed by contiguous memory, enabling raw pointer conversion
 *        (`to_raw_range`), pointer re-seeking (`from_ptr`), and SIMD / `autovec` execution paths.
*/
template <class Source>
concept contiguous_source = source<Source> &&
    has_contiguous_storage_v<typename Source::unchecked_iterator_type> &&
    requires(
        typename Source::iterator_type it,
        typename Source::unchecked_iterator_type uit,
        std::iter_value_t<typename Source::unchecked_iterator_type>* ptr,
        const std::iter_value_t<typename Source::unchecked_iterator_type>* cptr,
        std::iter_value_t<typename Source::iterator_type>* iptr,
        const std::iter_value_t<typename Source::iterator_type>* ciptr,
        typename Source::unchecked_sentinel_type usent)
{
    { Source::from_ptr(uit, ptr) } -> std::same_as<void>;
    { Source::from_ptr(uit, cptr) } -> std::same_as<void>;
    { Source::from_ptr(it, iptr) } -> std::same_as<void>;
    { Source::from_ptr(it, ciptr) } -> std::same_as<void>;
    { Source::to_raw_range(uit, usent) } -> std::convertible_to<std::pair<
        const std::iter_value_t<typename Source::unchecked_iterator_type>*,
        const std::iter_value_t<typename Source::unchecked_iterator_type>*>>;
};

/**
 * @ingroup raze_algo_dispatch
 * @brief Concept for a @ref source whose byte size is known as a compile-time constant (`static_size()`).
*/
template <class Source>
concept constexpr_sized_source = source<Source> && requires(Source src) {
    { Source::static_size() } -> std::convertible_to<sizetype>;
};

/**
 * @ingroup raze_algo_dispatch
 * @brief Concept for a @ref source whose elements can be modified in place (`std::permutable`).
*/
template <class Source>
concept modifiable_source = source<Source> &&
    std::permutable<typename Source::unchecked_iterator_type>;

template <class It>
struct iter_value_or_void {
    using type = void;
};

template <std::indirectly_readable It>
struct iter_value_or_void<It> {
    using type = std::iter_value_t<It>;
};

template <class It>
using iter_value_or_void_t = typename iter_value_or_void<It>::type;

__RAZE_ALGORITHM_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
