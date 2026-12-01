#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_STORAGE_CONCEPTS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Pack.h>

__RAZE_META_NAMESPACE_BEGIN

template <class ... Ts>
struct type_list {};

template <class TL, class ... Us> 
constexpr inline bool tup_copy_assign_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_copy_assign_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_assignable_v<Ts&, const Us&> && ...);

template <class TL, class ... Us> 
constexpr inline bool tup_nothrow_copy_assign_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_nothrow_copy_assign_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_assignable_v<Ts&, const Us&> && ...);

template <class TL, class ... Us>
constexpr inline bool tup_move_assign_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_move_assign_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_assignable_v<Ts&, Us&&> && ...);

template <class TL, class ... Us> 
constexpr inline bool tup_nothrow_move_assign_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_nothrow_move_assign_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_assignable_v<Ts&, Us&&> && ...);

template <class TL, class ... Us> 
constexpr inline bool tup_const_copy_assign_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_const_copy_assign_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_assignable_v<const Ts&, const Us&> && ...);

template <class TL, class ... Us> 
constexpr inline bool tup_nothrow_const_copy_assign_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_nothrow_const_copy_assign_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_assignable_v<const Ts&, const Us&> && ...);

template <class TL, class ... Us>
constexpr inline bool tup_const_move_assign_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_const_move_assign_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_assignable_v<const Ts&, Us&&> && ...);

template <class TL, class ... Us>
constexpr inline bool tup_nothrow_const_move_assign_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_nothrow_const_move_assign_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_assignable_v<const Ts&, Us&&> && ...);

template <class TL, class ... Us>
constexpr inline bool tup_copy_conv_construct_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_copy_conv_construct_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_constructible_v<Us, const Ts&> && ...);

template <class TL, class ... Us>
constexpr inline bool tup_copy_conv_implicit_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_copy_conv_implicit_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_convertible_v<const Ts&, Us> && ...);

template <class TL, class ... Us>
constexpr inline bool tup_nothrow_copy_conv_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_nothrow_copy_conv_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_constructible_v<Us, const Ts&> && ...);

template <class TL, class ... Us>
constexpr inline bool tup_move_conv_construct_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_move_conv_construct_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_constructible_v<Us, Ts&&> && ...);

template <class TL, class ... Us>
constexpr inline bool tup_move_conv_implicit_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_move_conv_implicit_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_convertible_v<Ts&&, Us> && ...);

template <class TL, class ... Us>
constexpr inline bool tup_nothrow_move_conv_v = false;

template <class ... Ts, class ... Us>
constexpr inline bool tup_nothrow_move_conv_v<type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_constructible_v<Us, Ts&&> && ...);

template <class TL> 
constexpr inline bool tup_swappable_v = false;

template <class ... Ts>
constexpr inline bool tup_swappable_v<type_list<Ts...>> = (std::is_swappable_v<Ts> && ...);

template <class TL> 
constexpr inline bool tup_nothrow_swappable_v = false;

template <class ... Ts>
constexpr inline bool tup_nothrow_swappable_v<type_list<Ts...>> = (std::is_nothrow_swappable_v<Ts> && ...);

template <class TL>
constexpr inline bool tup_const_swappable_v = false;

template <class ... Ts>
constexpr inline bool tup_const_swappable_v<type_list<Ts...>> = (std::is_swappable_v<const Ts> && ...);

template <class TL>
constexpr inline bool tup_nothrow_const_swappable_v = false;

template <class ... Ts>
constexpr inline bool tup_nothrow_const_swappable_v<type_list<Ts...>> = (std::is_nothrow_swappable_v<const Ts> && ...);

template <class Dst, class Src, sizetype ... Is>
raze_always_inline constexpr void tuple_assign_copy_impl(
    std::index_sequence<Is...>, Dst& dst, const Src& src)
{
    ((dst.template get<Is>() = src.template get<Is>()), ...);
}

template <class Dst, class Src, sizetype ... Is>
raze_always_inline constexpr void tuple_assign_move_impl(
    std::index_sequence<Is...>, Dst& dst, Src&& src)
{
    ((dst.template get<Is>() = std::move(src).template get<Is>()), ...);
}

template <class T, sizetype ... Is>
raze_always_inline constexpr void tuple_swap_impl(
    std::index_sequence<Is...>, T& a, T& b)
{
    using std::swap;
    (swap(a.template get<Is>(), b.template get<Is>()), ...);
}

template <class ... Us, class Src, sizetype ... Is>
raze_always_inline constexpr tuple<Us...> tuple_convert_impl(
    std::index_sequence<Is...>, Src&& src);

template <class ... Ts, sizetype ... Is, class ... Args>
raze_always_inline constexpr tuple<Ts...> make_leaf_tuple(
    std::index_sequence<Is...>, Args&& ... args)
    noexcept((std::is_nothrow_constructible_v<Ts, Args&&> && ...));

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
