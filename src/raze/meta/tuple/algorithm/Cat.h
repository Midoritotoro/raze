#ifndef RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_CAT_H_
#define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_CAT_H_
#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

/// @cond
struct cat_entry {
    sizetype ti;
    sizetype ei;
};

template <sizetype Total>
struct cat_table {
    cat_entry data[Total]{};
};

template <class ... Ts>
consteval auto build_cat_table() noexcept {
    constexpr sizetype total = (size_v<Ts> + ... + sizetype{ 0 });
    cat_table<total> out{};

    constexpr sizetype sizes[] = { size_v<Ts>... };
    sizetype pos = 0;

    for (sizetype ti = 0; ti < sizeof...(Ts); ++ti)
        for (sizetype ei = 0; ei < sizes[ti]; ++ei)
            out.data[pos++] = { ti, ei };

    return out;
}

template <auto Tbl, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto cat_impl(std::index_sequence<Is...>, Ts&& ... ts) {
    using ret_t = tuple<element_t<Tbl.data[Is].ei, nth_type_t<Tbl.data[Is].ti, Ts...>>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, adl_get<Tbl.data[Is].ei>(nth_arg<Tbl.data[Is].ti>(std::forward<Ts>(ts)...)))
}

template <auto Tbl, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto cat_ref_impl(std::index_sequence<Is...>, Ts&& ... ts) noexcept {
    return meta::forward_as_tuple(adl_get<Tbl.data[Is].ei>(nth_arg<Tbl.data[Is].ti>(std::forward<Ts>(ts)...))...);
}
/// @endcond

/**
 * @ingroup raze_meta_tuple_structural
 * @razeheader{raze/meta/Meta.h}
 * @brief Concatenates zero or more `tuple_like` objects into a single flat `raze::meta::tuple` in one pass.
 *
 * Uses a compile-time lookup table to move/copy every element directly into its final slot without
 * intermediate recursive tuple construction. Returns `tuple<>{}` when all inputs are empty or no
 * arguments are provided.
 *
 * @tparam Ts Zero or more `tuple_like` types.
 * @param ts Source tuple-like objects to concatenate.
 * @return Concatenated `raze::meta::tuple`.
 */
template <tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto cat(Ts&& ... ts) {
    constexpr sizetype total = (size_v<Ts> + ... + sizetype{ 0 });

    if constexpr (total == 0) return tuple<>{};
    else {
        constexpr auto tbl = build_cat_table<Ts...>();
        return cat_impl<tbl>(std::make_index_sequence<total>{}, std::forward<Ts>(ts)...);
    }
}

/**
 * @ingroup raze_meta_tuple_structural
 * @razeheader{raze/meta/Meta.h}
 * @brief Creates a zero-copy forwarding-reference tuple view concatenating all elements of `ts...`.
 * @tparam Ts Zero or more `tuple_like` types.
 * @param ts Source tuple-like objects.
 * @return `tuple` of references spanning every element across `ts...` in order.
 */
template <tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto cat_ref(Ts&& ... ts) noexcept {
    constexpr sizetype total = (size_v<Ts> + ... + sizetype{ 0 });

    if constexpr (total == 0) return tuple<>{};
    else {
        constexpr auto tbl = build_cat_table<Ts...>();
        return cat_ref_impl<tbl>(std::make_index_sequence<total>{}, std::forward<Ts>(ts)...);
    }
}

__RAZE_META_NAMESPACE_END
#endif
