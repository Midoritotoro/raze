#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_KEYS_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_KEYS_H_
#include <src/raze/compatibility/Compatibility.h>
#include <array>
#include <cstddef>
#include <tuple>
#include <type_traits>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class ... Keys> 
struct keys {};

#if defined(RAZE_TARGET_NAMESPACE)
using ::raze::options::keyword_order;
using ::raze::options::keyword_order_v;
#else
template <class Key>
struct keyword_order : std::integral_constant<unsigned, 0xFFFFu> {};

template <class Key>
constexpr inline unsigned keyword_order_v = keyword_order<std::remove_cvref_t<Key>>::value;
#endif

template <std::size_t N>
consteval std::array<std::size_t, N> __canonical_key_order(std::array<unsigned, N> ids) noexcept {
    std::array<std::size_t, N> idx{};
    for (std::size_t i = 0; i < N; ++i) idx[i] = i;
    for (std::size_t i = 1; i < N; ++i) {
        const auto cur = idx[i];
        const auto cur_id = ids[cur];
        std::size_t j = i;
        while (j > 0 && ids[idx[j - 1]] > cur_id) {
            idx[j] = idx[j - 1];
            --j;
        }
        idx[j] = cur;
    }
    return idx;
}

template <class Keys>
struct canonical_keys {
    using type = Keys;
};

template <class ... Ks>
    requires (sizeof...(Ks) > 1)
struct canonical_keys<keys<Ks...>> {
    using tuple_t = std::tuple<Ks...>;
    static constexpr std::array<unsigned, sizeof...(Ks)> ids{ ::raze::options::keyword_order_v<Ks>... };
    static constexpr auto order = __canonical_key_order(ids);

    template <class Seq>
    struct rebuild;

    template <std::size_t ... Is>
    struct rebuild<std::index_sequence<Is...>> {
        using type = keys<std::tuple_element_t<order[Is], tuple_t>...>;
    };

    using type = typename rebuild<std::make_index_sequence<sizeof...(Ks)>>::type;
};

template <class Key, class Keys> 
struct contains;

template <class ... Keys, class Key>
struct contains<Key, keys<Keys...>>: 
    std::bool_constant<(std::same_as<Key, Keys> || ...)>
{};

template <class Key, class Keys, bool> 
struct append_if_impl;

template <class ... Keys, class Key> 
struct append_if_impl<Key, keys<Keys...>, true> {
    using type = keys<Keys...>;
};

template <class ... Keys, class Key> 
struct append_if_impl<Key, keys<Keys...>, false> {
    using type = keys<Keys..., Key>;
};

template <class Key, class Keys> 
struct append_if;

template <class Key, class Keys> 
struct append_if: 
    append_if_impl<Key, Keys, contains<Key, Keys>::value>
{};

template <class Key1, class Key2> 
struct uniques;

template <class Keys1, class Key2, class ... Keys2>
struct uniques<Keys1, keys<Key2, Keys2...>>:
    uniques<typename append_if<Key2, Keys1>::type, keys<Keys2...>>
{};

template <class Keys1> 
struct uniques<Keys1, keys<>> {
    using type = Keys1; 
};

template <class Key1, class Key2> 
struct contain_all;

template <class ... Keys1, class ... Keys2>
struct contain_all<keys<Keys1...>, keys<Keys2...>>: 
    std::bool_constant<(contains<Keys2, keys<Keys1...>>::value && ...)>
{};

template <class Key1, class Key2>
struct is_equivalent: 
    std::bool_constant<contain_all<Key2, Key1>::value && contain_all<Key1, Key2>::value>
{};

__RAZE_OPTIONS_NAMESPACE_END
#endif
