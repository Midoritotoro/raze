#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_STORAGE_STORAGE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Pack.h>
#include <src/raze/meta/Tags.h>

#if defined(raze_cpp_msvc)
#  define __RAZE_META_EMPTY_BASES __declspec(empty_bases)
#else
#  define __RAZE_META_EMPTY_BASES
#endif

__RAZE_META_NAMESPACE_BEGIN

struct empty_storage {};

template <bool UseNUA, class ... Ts>
struct flat_storage;

#define __RAZE_TUP_FIELD_0(T, M) T M;
#define __RAZE_TUP_FIELD_1(T, M) raze_no_unique_address T M;

#define __RAZE_TUP_TP1  class T0
#define __RAZE_TUP_TP2  __RAZE_TUP_TP1,  class T1
#define __RAZE_TUP_TP3  __RAZE_TUP_TP2,  class T2
#define __RAZE_TUP_TP4  __RAZE_TUP_TP3,  class T3
#define __RAZE_TUP_TP5  __RAZE_TUP_TP4,  class T4
#define __RAZE_TUP_TP6  __RAZE_TUP_TP5,  class T5
#define __RAZE_TUP_TP7  __RAZE_TUP_TP6,  class T6
#define __RAZE_TUP_TP8  __RAZE_TUP_TP7,  class T7
#define __RAZE_TUP_TP9  __RAZE_TUP_TP8,  class T8
#define __RAZE_TUP_TP10 __RAZE_TUP_TP9,  class T9
#define __RAZE_TUP_TP11 __RAZE_TUP_TP10, class T10
#define __RAZE_TUP_TP12 __RAZE_TUP_TP11, class T11
#define __RAZE_TUP_TP13 __RAZE_TUP_TP12, class T12
#define __RAZE_TUP_TP14 __RAZE_TUP_TP13, class T13
#define __RAZE_TUP_TP15 __RAZE_TUP_TP14, class T14
#define __RAZE_TUP_TP16 __RAZE_TUP_TP15, class T15

#define __RAZE_TUP_TA1  T0
#define __RAZE_TUP_TA2  __RAZE_TUP_TA1,  T1
#define __RAZE_TUP_TA3  __RAZE_TUP_TA2,  T2
#define __RAZE_TUP_TA4  __RAZE_TUP_TA3,  T3
#define __RAZE_TUP_TA5  __RAZE_TUP_TA4,  T4
#define __RAZE_TUP_TA6  __RAZE_TUP_TA5,  T5
#define __RAZE_TUP_TA7  __RAZE_TUP_TA6,  T6
#define __RAZE_TUP_TA8  __RAZE_TUP_TA7,  T7
#define __RAZE_TUP_TA9  __RAZE_TUP_TA8,  T8
#define __RAZE_TUP_TA10 __RAZE_TUP_TA9,  T9
#define __RAZE_TUP_TA11 __RAZE_TUP_TA10, T10
#define __RAZE_TUP_TA12 __RAZE_TUP_TA11, T11
#define __RAZE_TUP_TA13 __RAZE_TUP_TA12, T12
#define __RAZE_TUP_TA14 __RAZE_TUP_TA13, T13
#define __RAZE_TUP_TA15 __RAZE_TUP_TA14, T14
#define __RAZE_TUP_TA16 __RAZE_TUP_TA15, T15

#define __RAZE_TUP_F1(N)  __RAZE_TUP_FIELD_##N(T0,  _m0)
#define __RAZE_TUP_F2(N)  __RAZE_TUP_F1(N)  __RAZE_TUP_FIELD_##N(T1,  _m1)
#define __RAZE_TUP_F3(N)  __RAZE_TUP_F2(N)  __RAZE_TUP_FIELD_##N(T2,  _m2)
#define __RAZE_TUP_F4(N)  __RAZE_TUP_F3(N)  __RAZE_TUP_FIELD_##N(T3,  _m3)
#define __RAZE_TUP_F5(N)  __RAZE_TUP_F4(N)  __RAZE_TUP_FIELD_##N(T4,  _m4)
#define __RAZE_TUP_F6(N)  __RAZE_TUP_F5(N)  __RAZE_TUP_FIELD_##N(T5,  _m5)
#define __RAZE_TUP_F7(N)  __RAZE_TUP_F6(N)  __RAZE_TUP_FIELD_##N(T6,  _m6)
#define __RAZE_TUP_F8(N)  __RAZE_TUP_F7(N)  __RAZE_TUP_FIELD_##N(T7,  _m7)
#define __RAZE_TUP_F9(N)  __RAZE_TUP_F8(N)  __RAZE_TUP_FIELD_##N(T8,  _m8)
#define __RAZE_TUP_F10(N) __RAZE_TUP_F9(N)  __RAZE_TUP_FIELD_##N(T9,  _m9)
#define __RAZE_TUP_F11(N) __RAZE_TUP_F10(N) __RAZE_TUP_FIELD_##N(T10, _m10)
#define __RAZE_TUP_F12(N) __RAZE_TUP_F11(N) __RAZE_TUP_FIELD_##N(T11, _m11)
#define __RAZE_TUP_F13(N) __RAZE_TUP_F12(N) __RAZE_TUP_FIELD_##N(T12, _m12)
#define __RAZE_TUP_F14(N) __RAZE_TUP_F13(N) __RAZE_TUP_FIELD_##N(T13, _m13)
#define __RAZE_TUP_F15(N) __RAZE_TUP_F14(N) __RAZE_TUP_FIELD_##N(T14, _m14)
#define __RAZE_TUP_F16(N) __RAZE_TUP_F15(N) __RAZE_TUP_FIELD_##N(T15, _m15)

#define __RAZE_TUP_GL1  if constexpr (I == 0) return (_m0);
#define __RAZE_TUP_GL2  __RAZE_TUP_GL1  else if constexpr (I == 1)  return (_m1);
#define __RAZE_TUP_GL3  __RAZE_TUP_GL2  else if constexpr (I == 2)  return (_m2);
#define __RAZE_TUP_GL4  __RAZE_TUP_GL3  else if constexpr (I == 3)  return (_m3);
#define __RAZE_TUP_GL5  __RAZE_TUP_GL4  else if constexpr (I == 4)  return (_m4);
#define __RAZE_TUP_GL6  __RAZE_TUP_GL5  else if constexpr (I == 5)  return (_m5);
#define __RAZE_TUP_GL7  __RAZE_TUP_GL6  else if constexpr (I == 6)  return (_m6);
#define __RAZE_TUP_GL8  __RAZE_TUP_GL7  else if constexpr (I == 7)  return (_m7);
#define __RAZE_TUP_GL9  __RAZE_TUP_GL8  else if constexpr (I == 8)  return (_m8);
#define __RAZE_TUP_GL10 __RAZE_TUP_GL9  else if constexpr (I == 9)  return (_m9);
#define __RAZE_TUP_GL11 __RAZE_TUP_GL10 else if constexpr (I == 10) return (_m10);
#define __RAZE_TUP_GL12 __RAZE_TUP_GL11 else if constexpr (I == 11) return (_m11);
#define __RAZE_TUP_GL13 __RAZE_TUP_GL12 else if constexpr (I == 12) return (_m12);
#define __RAZE_TUP_GL14 __RAZE_TUP_GL13 else if constexpr (I == 13) return (_m13);
#define __RAZE_TUP_GL15 __RAZE_TUP_GL14 else if constexpr (I == 14) return (_m14);

#define __RAZE_TUP_GR1  if constexpr (I == 0) return static_cast<T0&&>(_m0);
#define __RAZE_TUP_GR2  __RAZE_TUP_GR1  else if constexpr (I == 1)  return static_cast<T1&&>(_m1);
#define __RAZE_TUP_GR3  __RAZE_TUP_GR2  else if constexpr (I == 2)  return static_cast<T2&&>(_m2);
#define __RAZE_TUP_GR4  __RAZE_TUP_GR3  else if constexpr (I == 3)  return static_cast<T3&&>(_m3);
#define __RAZE_TUP_GR5  __RAZE_TUP_GR4  else if constexpr (I == 4)  return static_cast<T4&&>(_m4);
#define __RAZE_TUP_GR6  __RAZE_TUP_GR5  else if constexpr (I == 5)  return static_cast<T5&&>(_m5);
#define __RAZE_TUP_GR7  __RAZE_TUP_GR6  else if constexpr (I == 6)  return static_cast<T6&&>(_m6);
#define __RAZE_TUP_GR8  __RAZE_TUP_GR7  else if constexpr (I == 7)  return static_cast<T7&&>(_m7);
#define __RAZE_TUP_GR9  __RAZE_TUP_GR8  else if constexpr (I == 8)  return static_cast<T8&&>(_m8);
#define __RAZE_TUP_GR10 __RAZE_TUP_GR9  else if constexpr (I == 9)  return static_cast<T9&&>(_m9);
#define __RAZE_TUP_GR11 __RAZE_TUP_GR10 else if constexpr (I == 10) return static_cast<T10&&>(_m10);
#define __RAZE_TUP_GR12 __RAZE_TUP_GR11 else if constexpr (I == 11) return static_cast<T11&&>(_m11);
#define __RAZE_TUP_GR13 __RAZE_TUP_GR12 else if constexpr (I == 12) return static_cast<T12&&>(_m12);
#define __RAZE_TUP_GR14 __RAZE_TUP_GR13 else if constexpr (I == 13) return static_cast<T13&&>(_m13);
#define __RAZE_TUP_GR15 __RAZE_TUP_GR14 else if constexpr (I == 14) return static_cast<T14&&>(_m14);

#define __RAZE_TUP_GCR1  if constexpr (I == 0) return static_cast<const T0&&>(_m0);
#define __RAZE_TUP_GCR2  __RAZE_TUP_GCR1  else if constexpr (I == 1)  return static_cast<const T1&&>(_m1);
#define __RAZE_TUP_GCR3  __RAZE_TUP_GCR2  else if constexpr (I == 2)  return static_cast<const T2&&>(_m2);
#define __RAZE_TUP_GCR4  __RAZE_TUP_GCR3  else if constexpr (I == 3)  return static_cast<const T3&&>(_m3);
#define __RAZE_TUP_GCR5  __RAZE_TUP_GCR4  else if constexpr (I == 4)  return static_cast<const T4&&>(_m4);
#define __RAZE_TUP_GCR6  __RAZE_TUP_GCR5  else if constexpr (I == 5)  return static_cast<const T5&&>(_m5);
#define __RAZE_TUP_GCR7  __RAZE_TUP_GCR6  else if constexpr (I == 6)  return static_cast<const T6&&>(_m6);
#define __RAZE_TUP_GCR8  __RAZE_TUP_GCR7  else if constexpr (I == 7)  return static_cast<const T7&&>(_m7);
#define __RAZE_TUP_GCR9  __RAZE_TUP_GCR8  else if constexpr (I == 8)  return static_cast<const T8&&>(_m8);
#define __RAZE_TUP_GCR10 __RAZE_TUP_GCR9  else if constexpr (I == 9)  return static_cast<const T9&&>(_m9);
#define __RAZE_TUP_GCR11 __RAZE_TUP_GCR10 else if constexpr (I == 10) return static_cast<const T10&&>(_m10);
#define __RAZE_TUP_GCR12 __RAZE_TUP_GCR11 else if constexpr (I == 11) return static_cast<const T11&&>(_m11);
#define __RAZE_TUP_GCR13 __RAZE_TUP_GCR12 else if constexpr (I == 12) return static_cast<const T12&&>(_m12);
#define __RAZE_TUP_GCR14 __RAZE_TUP_GCR13 else if constexpr (I == 13) return static_cast<const T13&&>(_m13);
#define __RAZE_TUP_GCR15 __RAZE_TUP_GCR14 else if constexpr (I == 14) return static_cast<const T14&&>(_m14);

#define __RAZE_TUP_FLAT_SPEC(USE_NUA, N, K, PREV, LAST)                                           \
template <__RAZE_TUP_TP##K>                                                                       \
struct flat_storage<USE_NUA, __RAZE_TUP_TA##K> {                                                  \
    __RAZE_TUP_F##K(N)                                                                            \
    template <sizetype I> raze_always_inline constexpr decltype(auto) get() & noexcept {          \
        __RAZE_TUP_GL##PREV else return (_m##LAST);                                               \
    }                                                                                             \
    template <sizetype I> raze_always_inline constexpr decltype(auto) get() const& noexcept {     \
        __RAZE_TUP_GL##PREV else return (_m##LAST);                                               \
    }                                                                                             \
    template <sizetype I> raze_always_inline constexpr decltype(auto) get() && noexcept {         \
        __RAZE_TUP_GR##PREV else return static_cast<T##LAST&&>(_m##LAST);                         \
    }                                                                                             \
    template <sizetype I> raze_always_inline constexpr decltype(auto) get() const&& noexcept {    \
        __RAZE_TUP_GCR##PREV else return static_cast<const T##LAST&&>(_m##LAST);                  \
    }                                                                                             \
};

#define __RAZE_TUP_DEFINE_FLAT_FAMILY(USE_NUA, N)                                                 \
template <class T0>                                                                               \
struct flat_storage<USE_NUA, T0> {                                                                \
    __RAZE_TUP_FIELD_##N(T0, _m0)                                                                 \
    template <sizetype I> raze_always_inline constexpr decltype(auto) get() & noexcept { return (_m0); }                      \
    template <sizetype I> raze_always_inline constexpr decltype(auto) get() const& noexcept { return (_m0); }                 \
    template <sizetype I> raze_always_inline constexpr decltype(auto) get() && noexcept { return static_cast<T0&&>(_m0); }    \
    template <sizetype I> raze_always_inline constexpr decltype(auto) get() const&& noexcept { return static_cast<const T0&&>(_m0); } \
};                                                                                                \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 2,  1,  1)                                                       \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 3,  2,  2)                                                       \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 4,  3,  3)                                                       \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 5,  4,  4)                                                       \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 6,  5,  5)                                                       \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 7,  6,  6)                                                       \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 8,  7,  7)                                                       \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 9,  8,  8)                                                       \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 10, 9,  9)                                                       \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 11, 10, 10)                                                      \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 12, 11, 11)                                                      \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 13, 12, 12)                                                      \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 14, 13, 13)                                                      \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 15, 14, 14)                                                      \
__RAZE_TUP_FLAT_SPEC(USE_NUA, N, 16, 15, 15)

__RAZE_TUP_DEFINE_FLAT_FAMILY(false, 0)
__RAZE_TUP_DEFINE_FLAT_FAMILY(true, 1)

#undef __RAZE_TUP_DEFINE_FLAT_FAMILY
#undef __RAZE_TUP_FLAT_SPEC

template <sizetype I, class T>
struct leaf {
    raze_no_unique_address T _value;
};

template <sizetype I, class T>
struct leaf<I, T&> {
    T& _value;

    raze_always_inline constexpr leaf(T& v) noexcept :
        _value(v)
    {}

    constexpr leaf(const leaf&) noexcept = default;
    constexpr leaf(leaf&&) noexcept = default;

    constexpr raze_always_inline leaf& operator=(const leaf& rhs)
        noexcept(std::is_nothrow_copy_assignable_v<T>)
        requires (std::is_copy_assignable_v<T>)
    {
        _value = rhs._value;
        return *this;
    }

    constexpr raze_always_inline leaf& operator=(leaf&& rhs)
        noexcept(std::is_nothrow_copy_assignable_v<T>)
        requires (std::is_copy_assignable_v<T>)
    {
        _value = rhs._value;
        return *this;
    }
};

template <sizetype I, class T>
struct leaf<I, T&&> {
    T&& _value;

    raze_always_inline constexpr leaf(T&& v) noexcept :
        _value(std::forward<T>(v))
    {}

    constexpr leaf(const leaf&) noexcept = default;
    constexpr leaf(leaf&&) noexcept = default;

    constexpr raze_always_inline leaf& operator=(const leaf& rhs)
        noexcept(std::is_nothrow_assignable_v<T&, const T&>)
        requires (std::is_assignable_v<T&, const T&>)
    {
        _value = rhs._value;
        return *this;
    }

    constexpr raze_always_inline leaf& operator=(leaf&& rhs)
        noexcept(std::is_nothrow_assignable_v<T&, T&&>)
        requires (std::is_assignable_v<T&, T&&>)
    {
        _value = std::move(rhs._value);
        return *this;
    }
};

template <sizetype I, class T>
    requires (std::is_empty_v<T> && !std::is_final_v<T>&& std::same_as<T, std::remove_cv_t<T>>)
struct leaf<I, T> : T {};

template <class Seq, class ... Ts>
struct indexed_storage;

template <sizetype ... Is, class ... Ts>
struct __RAZE_META_EMPTY_BASES indexed_storage<std::index_sequence<Is...>, Ts...> :
    leaf<Is, Ts>...
{
    static constexpr bool is_leaf_storage = true;

    template <sizetype I, class Self>
    raze_always_inline constexpr decltype(auto) get(this Self&& self) noexcept {
        using elem_t = nth_type_t<I, Ts...>;
        using leaf_t = std::conditional_t<std::is_const_v<std::remove_reference_t<Self>>, const leaf<I, elem_t>, leaf<I, elem_t>>;

        if constexpr (std::is_empty_v<elem_t> && !std::is_final_v<elem_t> &&
            std::same_as<elem_t, std::remove_cv_t<elem_t>>)
        {
            using base_t = std::conditional_t<std::is_const_v<std::remove_reference_t<Self>>, const elem_t, elem_t>;
            return forward_member<elem_t, Self>(static_cast<base_t&>(static_cast<leaf_t&>(self)));
        }
        else return forward_member<elem_t, Self>(static_cast<leaf_t&>(self)._value);
    }
};

#undef __RAZE_META_EMPTY_BASES

template <class ... Ts>
consteval auto select_storage_type() {
    constexpr sizetype n = sizeof...(Ts);

    if constexpr (n == 0) return std::type_identity<empty_storage>{};
    else if constexpr (!no_refs_v<Ts...>) return std::type_identity<indexed_storage<std::index_sequence_for<Ts...>, Ts...>>{};
    else if constexpr (n <= 16 && !has_empty_v<Ts...>) return std::type_identity<flat_storage<false, Ts...>>{};
#if !(defined(raze_cpp_clang) && raze_cpp_clang < 1900)
    else if constexpr (n <= 16) return std::type_identity<flat_storage<true, Ts...>>{};
#endif
    else return std::type_identity<indexed_storage<std::index_sequence_for<Ts...>, Ts...>>{};
}

template <class ... Ts>
using tuple_storage_t = typename decltype(select_storage_type<Ts...>())::type;

template <class Storage, class ... Ts, sizetype ... Is, class ... Args>
raze_always_inline constexpr Storage make_indexed_storage(
    std::index_sequence<Is...>, Args&& ... args) noexcept((std::is_nothrow_constructible_v<Ts, Args&&> && ...))
{
    return Storage{ leaf<Is, Ts>{ std::forward<Args>(args) }... };
}


template <class ... Ts, class ... Args>
raze_always_inline constexpr tuple_storage_t<Ts...> make_storage(Args&& ... args)
    noexcept((std::is_nothrow_constructible_v<Ts, Args&&> && ...))
{
    using storage_type = tuple_storage_t<Ts...>;

    if constexpr (sizeof...(Ts) == 0) return storage_type{};
    else if constexpr (requires { storage_type::is_leaf_storage; }) return make_indexed_storage<storage_type, Ts...>(
        std::index_sequence_for<Ts...>{}, std::forward<Args>(args)...);
    else return storage_type{ std::forward<Args>(args)... };
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
