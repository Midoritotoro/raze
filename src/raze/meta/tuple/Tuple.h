#pragma once

#include <src/raze/meta/tuple/Storage.h>


__RAZE_META_NAMESPACE_BEGIN

template <class ... Ts>
struct __type_list {};

template <class TL, class ... Us> inline constexpr bool __tup_copy_assign_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_copy_assign_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_assignable_v<Ts&, const Us&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_nothrow_copy_assign_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_nothrow_copy_assign_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_assignable_v<Ts&, const Us&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_move_assign_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_move_assign_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_assignable_v<Ts&, Us&&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_nothrow_move_assign_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_nothrow_move_assign_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_assignable_v<Ts&, Us&&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_const_copy_assign_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_const_copy_assign_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_assignable_v<const Ts&, const Us&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_nothrow_const_copy_assign_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_nothrow_const_copy_assign_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_assignable_v<const Ts&, const Us&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_const_move_assign_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_const_move_assign_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_assignable_v<const Ts&, Us&&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_nothrow_const_move_assign_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_nothrow_const_move_assign_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_assignable_v<const Ts&, Us&&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_copy_conv_construct_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_copy_conv_construct_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_constructible_v<Us, const Ts&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_copy_conv_implicit_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_copy_conv_implicit_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_convertible_v<const Ts&, Us> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_nothrow_copy_conv_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_nothrow_copy_conv_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_constructible_v<Us, const Ts&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_move_conv_construct_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_move_conv_construct_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_constructible_v<Us, Ts&&> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_move_conv_implicit_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_move_conv_implicit_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_convertible_v<Ts&&, Us> && ...);

template <class TL, class ... Us> inline constexpr bool __tup_nothrow_move_conv_v = false;
template <class ... Ts, class ... Us>
inline constexpr bool __tup_nothrow_move_conv_v<__type_list<Ts...>, Us...> =
    (sizeof...(Ts) == sizeof...(Us)) && (std::is_nothrow_constructible_v<Us, Ts&&> && ...);

template <class TL> inline constexpr bool __tup_swappable_v = false;
template <class ... Ts>
inline constexpr bool __tup_swappable_v<__type_list<Ts...>> = (std::is_swappable_v<Ts> && ...);

template <class TL> inline constexpr bool __tup_nothrow_swappable_v = false;
template <class ... Ts>
inline constexpr bool __tup_nothrow_swappable_v<__type_list<Ts...>> = (std::is_nothrow_swappable_v<Ts> && ...);

template <class TL> inline constexpr bool __tup_const_swappable_v = false;
template <class ... Ts>
inline constexpr bool __tup_const_swappable_v<__type_list<Ts...>> = (std::is_swappable_v<const Ts> && ...);

template <class TL> inline constexpr bool __tup_nothrow_const_swappable_v = false;
template <class ... Ts>
inline constexpr bool __tup_nothrow_const_swappable_v<__type_list<Ts...>> = (std::is_nothrow_swappable_v<const Ts> && ...);

template <class Dst, class Src, sizetype ... Is>
raze_always_inline constexpr void __tuple_assign_copy_impl(
    std::index_sequence<Is...>, Dst& dst, const Src& src)
{
    ((dst.template get<Is>() = src.template get<Is>()), ...);
}

template <class Dst, class Src, sizetype ... Is>
raze_always_inline constexpr void __tuple_assign_move_impl(
    std::index_sequence<Is...>, Dst& dst, Src&& src)
{
    ((dst.template get<Is>() = std::move(src).template get<Is>()), ...);
}

template <class T, sizetype ... Is>
raze_always_inline constexpr void __tuple_swap_impl(
    std::index_sequence<Is...>, T& a, T& b)
{
    using std::swap;
    (swap(a.template get<Is>(), b.template get<Is>()), ...);
}

template <class ... Us, class Src, sizetype ... Is>
raze_always_inline constexpr tuple<Us...> __tuple_convert_impl(
    std::index_sequence<Is...>, Src&& src);

template <class ... Ts, sizetype ... Is, class ... Args>
raze_always_inline constexpr tuple<Ts...> __make_leaf_tuple(
    std::index_sequence<Is...>, Args&& ... args)
    noexcept((std::is_nothrow_constructible_v<Ts, Args&&> && ...));

/**
 * @ingroup raze_meta_tuple
 * @struct tuple raze/meta/Tuple.h <raze/meta/Tuple.h>
 * @brief Zero-overhead, ABI-friendly aggregate tuple with flat storage and full C++23 protocol support.
 *
 * `raze::meta::tuple` is a lightweight aggregate alternative to `std::tuple` designed for
 * register-friendly ABI passing (preserving Homogeneous Vector Aggregates / HVA on x86-64
 * and ARM64 without `#pragma pack`), fast compile times, and expressive compile-time indexing.
 *
 * ### Key Characteristics
 * - **Aggregate & triviality:** Non-reference tuples of 1..16 elements use flat fields without
 *   inheritance (`std::is_aggregate_v` is always `true`), preserving trivial copyability,
 *   standard layout (when element types allow), and native SIMD register passing.
 * - **Empty-element optimization:** Automatically applies `[[no_unique_address]]` only when
 *   empty element types are present, avoiding unnecessary ABI differences on dense numeric tuples.
 * - **Reference & proxy assignment:** Tuples holding lvalue/rvalue references (`tie`, `forward_as_tuple`,
 *   `*_ref` views) propagate assignments to their referents and support C++23 `const`-qualified
 *   proxy assignment (`const tuple<Ts...>& operator=`).
 * - **Standard protocol interoperability:** Specializes `std::tuple_size`, `std::tuple_element`,
 *   `std::common_type`, and `std::basic_common_reference`, and works seamlessly with structured
 *   bindings and ADL `get<I>` / `get<T>`.
 *
 * ### Example
 * ```cpp
 * #include <raze/meta/Tuple.h>
 *
 * using namespace raze::meta;
 *
 * constexpr auto t = make_tuple(42, 3.5, 'a');
 * static_assert(t[0_c] == 42);
 * static_assert(t[type_v<char>] == 'a');
 * auto [i, d, c] = t;
 * ```
 *
 * @tparam Ts Element types stored in the tuple.
 */
template <class ... Ts>
struct tuple {
    /** @brief Underlying storage backend type selected for `Ts...`. */
    using storage_type = __storage_t<Ts...>;

    /** @brief Number of elements in the tuple (`sizeof...(Ts)`). */
    static constexpr sizetype tuple_size_v = sizeof...(Ts);
    /** @brief `true` if any element type in `Ts...` is an lvalue or rvalue reference. */
    static constexpr bool has_references = !__no_refs_v<Ts...>;
    /** @brief `true` if the tuple is non-empty and all element types are identical. */
    static constexpr bool is_homogeneous = (sizeof...(Ts) >= 1) && __all_same_v<Ts...>;
    static constexpr bool __is_direct_flat = false;
    /// @cond
    storage_type _impl;
    /// @endcond

    /**
     * @brief Returns the number of elements in the tuple.
     * @return `sizeof...(Ts)`.
     */
    raze_nodiscard static raze_always_inline constexpr sizetype size() noexcept {
        return sizeof...(Ts);
    }

    /**
     * @brief Checks whether the tuple contains zero elements.
     * @return `false` for non-empty tuples (`true` for the `tuple<>` specialization).
     */
    raze_nodiscard static raze_always_inline constexpr bool empty() noexcept {
        return false;
    }

    /**
     * @brief Accesses the element at compile-time index `I`, preserving value category and cv-qualifiers.
     *
     * Follows exact `std::get<I>` reference-collapsing semantics for value, lvalue-reference,
     * and rvalue-reference members.
     *
     * @tparam I Zero-based element index (`I < sizeof...(Ts)`).
     * @return Reference to the `I`-th element.
     */
    template <sizetype I, class Self>
        requires (I < sizeof...(Ts))
    raze_nodiscard raze_always_inline constexpr decltype(auto) get(this Self&& self) noexcept {
        return std::forward<Self>(self)._impl.template get<I>();
    }

    /**
     * @brief Accesses the unique element of type `T`, preserving value category and cv-qualifiers.
     *
     * Participates in overload resolution only when `T` appears exactly once in `Ts...`.
     *
     * @tparam T Unique element type to retrieve.
     * @return Reference to the element of type `T`.
     */
    template <class T, class Self>
        requires (__index_of_unique_type<T, Ts...>() < sizeof...(Ts))
    raze_nodiscard raze_always_inline constexpr decltype(auto) get(this Self&& self) noexcept {
        constexpr sizetype idx = __index_of_unique_type<T, Ts...>();
        return std::forward<Self>(self)._impl.template get<idx>();
    }

    /**
     * @brief Subscripts the tuple with a compile-time `index_t<I>` tag (e.g., `t[0_c]` or `t[index<0>]`).
     * @tparam I Zero-based element index (`I < sizeof...(Ts)`).
     * @return Reference to the `I`-th element with preserved value category.
     */
    template <sizetype I, class Self>
        requires (I < sizeof...(Ts))
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](this Self&& self, index_t<I>) noexcept {
        return std::forward<Self>(self)._impl.template get<I>();
    }

    /**
     * @brief Subscripts the tuple with a `std::integral_constant<sizetype, I>` tag.
     * @tparam I Zero-based element index (`I < sizeof...(Ts)`).
     * @return Reference to the `I`-th element with preserved value category.
     */
    template <sizetype I, class Self>
        requires (I < sizeof...(Ts))
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](
        this Self&& self, std::integral_constant<sizetype, I>) noexcept
    {
        return std::forward<Self>(self)._impl.template get<I>();
    }

    /**
     * @brief Subscripts the tuple by unique element type using a `type_t<T>` tag (e.g., `t[type_v<int>]`).
     * @tparam T Unique element type present in `Ts...`.
     * @return Reference to the element of type `T` with preserved value category.
     */
    template <class T, class Self>
        requires (__index_of_unique_type<T, Ts...>() < sizeof...(Ts))
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](this Self&& self, type_t<T>) noexcept {
        constexpr sizetype idx = __index_of_unique_type<T, Ts...>();
        return std::forward<Self>(self)._impl.template get<idx>();
    }

    /**
     * @brief Element-wise converting copy assignment from a heterogeneous tuple of equal arity.
     * @tparam Us Element types of `rhs` (`sizeof...(Us) == sizeof...(Ts)`).
     * @param rhs Source tuple whose elements are assigned into `*this`.
     * @return `*this`.
     */
    template <class ... Us>
        requires (sizeof...(Us) == sizeof...(Ts))
              && (!std::same_as<tuple, tuple<Us...>>)
              && (std::is_assignable_v<Ts&, const Us&> && ...)
    raze_always_inline constexpr tuple& operator=(const tuple<Us...>& rhs)
        noexcept((std::is_nothrow_assignable_v<Ts&, const Us&> && ...))
    {
        __tuple_assign_copy_impl(std::index_sequence_for<Ts...>{}, *this, rhs); return *this;
        return *this;
    }

    /**
     * @brief Element-wise converting move assignment from a heterogeneous tuple of equal arity.
     * @tparam Us Element types of `rhs` (`sizeof...(Us) == sizeof...(Ts)`).
     * @param rhs Source rvalue tuple whose elements are move-assigned into `*this`.
     * @return `*this`.
     */
    template <class ... Us>
        requires (sizeof...(Us) == sizeof...(Ts))
              && (!std::same_as<tuple, tuple<Us...>>)
              && (std::is_assignable_v<Ts&, Us&&> && ...)
    raze_always_inline constexpr tuple& operator=(tuple<Us...>&& rhs)
        noexcept((std::is_nothrow_assignable_v<Ts&, Us&&> && ...))
    {
        __tuple_assign_move_impl(std::index_sequence_for<Ts...>{}, *this, std::move(rhs)); 
        return *this;
    }

    /**
     * @brief C++23 `const`-qualified proxy copy assignment (e.g., assigning through `const tuple<int&, double&>`).
     * @tparam Us Element types of `rhs` (`sizeof...(Us) == sizeof...(Ts)`).
     * @param rhs Source tuple whose elements are assigned into the const-assignable elements of `*this`.
     * @return `*this`.
     */
    template <class ... Us>
        requires (sizeof...(Us) == sizeof...(Ts))
              && (std::is_assignable_v<const Ts&, const Us&> && ...)
    raze_always_inline constexpr const tuple& operator=(const tuple<Us...>& rhs) const
        noexcept((std::is_nothrow_assignable_v<const Ts&, const Us&> && ...))
    {
        __tuple_assign_copy_impl(std::index_sequence_for<Ts...>{}, *this, rhs); 
        return *this;
    }

    /**
     * @brief C++23 `const`-qualified proxy move assignment.
     * @tparam Us Element types of `rhs` (`sizeof...(Us) == sizeof...(Ts)`).
     * @param rhs Source rvalue tuple whose elements are move-assigned into `*this`.
     * @return `*this`.
     */
    template <class ... Us>
        requires (sizeof...(Us) == sizeof...(Ts))
              && (std::is_assignable_v<const Ts&, Us&&> && ...)
    raze_always_inline constexpr const tuple& operator=(tuple<Us...>&& rhs) const
        noexcept((std::is_nothrow_assignable_v<const Ts&, Us&&> && ...))
    {
        __tuple_assign_move_impl(std::index_sequence_for<Ts...>{}, *this, std::move(rhs)); 
        return *this;
    }

    /**
     * @brief Element-wise converting copy conversion to `tuple<Us...>`.
     *
     * Conditionally `explicit` if any `const Ts&` is not implicitly convertible to its corresponding `Us`.
     *
     * @tparam Us Target element types (`sizeof...(Us) == sizeof...(Ts)`).
     * @return Converted `tuple<Us...>`.
     */
    template <class ... Us>
        requires (sizeof...(Us) == sizeof...(Ts))
              && (!std::same_as<tuple, tuple<Us...>>)
              && (std::is_constructible_v<Us, const Ts&> && ...)
#if !defined(RAZE_DOXYGEN_INVOKED)
    raze_nodiscard explicit(!(std::is_convertible_v<const Ts&, Us> && ...))
#endif
    raze_always_inline constexpr operator tuple<Us...>() const&
        noexcept((std::is_nothrow_constructible_v<Us, const Ts&> && ...))
    {
        return __tuple_convert_impl<Us...>(std::index_sequence_for<Ts...>{}, *this);
    }

    /**
     * @brief Element-wise converting move conversion to `tuple<Us...>`.
     *
     * Conditionally `explicit` if any `Ts&&` is not implicitly convertible to its corresponding `Us`.
     *
     * @tparam Us Target element types (`sizeof...(Us) == sizeof...(Ts)`).
     * @return Converted `tuple<Us...>`.
     */
    template <class ... Us>
        requires (sizeof...(Us) == sizeof...(Ts))
              && (!std::same_as<tuple, tuple<Us...>>)
              && (std::is_constructible_v<Us, Ts&&> && ...)
#if !defined(RAZE_DOXYGEN_INVOKED)
    raze_nodiscard explicit(!(std::is_convertible_v<Ts&&, Us> && ...))
#endif
    raze_always_inline constexpr operator tuple<Us...>() &&
        noexcept((std::is_nothrow_constructible_v<Us, Ts&&> && ...))
    {
        return __tuple_convert_impl<Us...>(std::index_sequence_for<Ts...>{}, std::move(*this));
    }

    /**
     * @brief Swaps every element of `*this` with the corresponding element of `rhs` via ADL `swap`.
     * @param rhs Tuple to swap elements with.
     */
    raze_always_inline constexpr void swap(tuple& rhs)
        noexcept((std::is_nothrow_swappable_v<Ts> && ...))
        requires (std::is_swappable_v<Ts> && ...)
    {
        __tuple_swap_impl(std::index_sequence_for<Ts...>{}, *this, rhs);
    }

    /**
     * @brief C++23 `const`-qualified proxy swap for tuples of swappable references/proxies.
     * @param rhs Tuple to swap referents with.
     */
    raze_always_inline constexpr void swap(const tuple& rhs) const
        noexcept((std::is_nothrow_swappable_v<const Ts> && ...))
        requires (std::is_swappable_v<const Ts> && ...)
    {
        __tuple_swap_impl(std::index_sequence_for<Ts...>{}, *this, rhs);
    }

    /**
     * @brief ADL-discoverable swap for two `tuple` instances.
     * @param a First tuple.
     * @param b Second tuple.
     */
    raze_always_inline friend constexpr void swap(tuple& a, tuple& b)
        noexcept(noexcept(a.swap(b)))
        requires (std::is_swappable_v<Ts> && ...)
    {
        a.swap(b);
    }

    /**
     * @brief ADL-discoverable `const`-qualified proxy swap for two `tuple` instances.
     * @param a First tuple.
     * @param b Second tuple.
     */
    raze_always_inline friend constexpr void swap(const tuple& a, const tuple& b)
        noexcept(noexcept(a.swap(b)))
        requires (std::is_swappable_v<const Ts> && ...)
    {
        a.swap(b);
    }
};

/**
 * @ingroup raze_meta_tuple
 * @brief Empty specialization of `raze::meta::tuple` containing zero elements.
 */
template <>
struct tuple<> {
    /** @brief Always `0`. */
    static constexpr sizetype tuple_size_v = 0;
    /** @brief Always `false`. */
    static constexpr bool has_references = false;
    /** @brief Always `false`. */
    static constexpr bool is_homogeneous = false;
    using storage_type = __empty_storage;
    static constexpr bool __is_direct_flat = true;
    /**
     * @brief Returns `0`.
     * @return `0`.
     */
    raze_nodiscard static raze_always_inline constexpr sizetype size() noexcept {
        return 0;
    }

    /**
     * @brief Returns `true`.
     * @return `true`.
     */
    raze_nodiscard static raze_always_inline constexpr bool empty() noexcept {
        return true;
    }

    /** @brief No-op swap for empty tuples. */
    raze_always_inline constexpr void swap(tuple&) noexcept {}
    /** @brief No-op `const`-qualified swap for empty tuples. */
    raze_always_inline constexpr void swap(const tuple&) const noexcept {}

    /** @brief ADL no-op swap for empty tuples. */
    friend raze_always_inline constexpr void swap(tuple&, tuple&) noexcept {}
    /** @brief ADL `const`-qualified no-op swap for empty tuples. */
    friend raze_always_inline constexpr void swap(const tuple&, const tuple&) noexcept {}
};

#define __RAZE_DT_TP1  class T0
#define __RAZE_DT_TP2  __RAZE_DT_TP1,  class T1
#define __RAZE_DT_TP3  __RAZE_DT_TP2,  class T2
#define __RAZE_DT_TP4  __RAZE_DT_TP3,  class T3
#define __RAZE_DT_TP5  __RAZE_DT_TP4,  class T4
#define __RAZE_DT_TP6  __RAZE_DT_TP5,  class T5
#define __RAZE_DT_TP7  __RAZE_DT_TP6,  class T6
#define __RAZE_DT_TP8  __RAZE_DT_TP7,  class T7
#define __RAZE_DT_TP9  __RAZE_DT_TP8,  class T8
#define __RAZE_DT_TP10 __RAZE_DT_TP9,  class T9
#define __RAZE_DT_TP11 __RAZE_DT_TP10, class T10
#define __RAZE_DT_TP12 __RAZE_DT_TP11, class T11
#define __RAZE_DT_TP13 __RAZE_DT_TP12, class T12
#define __RAZE_DT_TP14 __RAZE_DT_TP13, class T13
#define __RAZE_DT_TP15 __RAZE_DT_TP14, class T14
#define __RAZE_DT_TP16 __RAZE_DT_TP15, class T15

#define __RAZE_DT_TA1  T0
#define __RAZE_DT_TA2  __RAZE_DT_TA1,  T1
#define __RAZE_DT_TA3  __RAZE_DT_TA2,  T2
#define __RAZE_DT_TA4  __RAZE_DT_TA3,  T3
#define __RAZE_DT_TA5  __RAZE_DT_TA4,  T4
#define __RAZE_DT_TA6  __RAZE_DT_TA5,  T5
#define __RAZE_DT_TA7  __RAZE_DT_TA6,  T6
#define __RAZE_DT_TA8  __RAZE_DT_TA7,  T7
#define __RAZE_DT_TA9  __RAZE_DT_TA8,  T8
#define __RAZE_DT_TA10 __RAZE_DT_TA9,  T9
#define __RAZE_DT_TA11 __RAZE_DT_TA10, T10
#define __RAZE_DT_TA12 __RAZE_DT_TA11, T11
#define __RAZE_DT_TA13 __RAZE_DT_TA12, T12
#define __RAZE_DT_TA14 __RAZE_DT_TA13, T13
#define __RAZE_DT_TA15 __RAZE_DT_TA14, T14
#define __RAZE_DT_TA16 __RAZE_DT_TA15, T15

#define __RAZE_DT_F1  T0 _m0;
#define __RAZE_DT_F2  __RAZE_DT_F1  T1 _m1;
#define __RAZE_DT_F3  __RAZE_DT_F2  T2 _m2;
#define __RAZE_DT_F4  __RAZE_DT_F3  T3 _m3;
#define __RAZE_DT_F5  __RAZE_DT_F4  T4 _m4;
#define __RAZE_DT_F6  __RAZE_DT_F5  T5 _m5;
#define __RAZE_DT_F7  __RAZE_DT_F6  T6 _m6;
#define __RAZE_DT_F8  __RAZE_DT_F7  T7 _m7;
#define __RAZE_DT_F9  __RAZE_DT_F8  T8 _m8;
#define __RAZE_DT_F10 __RAZE_DT_F9  T9 _m9;
#define __RAZE_DT_F11 __RAZE_DT_F10 T10 _m10;
#define __RAZE_DT_F12 __RAZE_DT_F11 T11 _m11;
#define __RAZE_DT_F13 __RAZE_DT_F12 T12 _m12;
#define __RAZE_DT_F14 __RAZE_DT_F13 T13 _m13;
#define __RAZE_DT_F15 __RAZE_DT_F14 T14 _m14;
#define __RAZE_DT_F16 __RAZE_DT_F15 T15 _m15;

#define __RAZE_DT_GL1  if constexpr (I == 0) return (_m0);
#define __RAZE_DT_GL2  __RAZE_DT_GL1  else if constexpr (I == 1)  return (_m1);
#define __RAZE_DT_GL3  __RAZE_DT_GL2  else if constexpr (I == 2)  return (_m2);
#define __RAZE_DT_GL4  __RAZE_DT_GL3  else if constexpr (I == 3)  return (_m3);
#define __RAZE_DT_GL5  __RAZE_DT_GL4  else if constexpr (I == 4)  return (_m4);
#define __RAZE_DT_GL6  __RAZE_DT_GL5  else if constexpr (I == 5)  return (_m5);
#define __RAZE_DT_GL7  __RAZE_DT_GL6  else if constexpr (I == 6)  return (_m6);
#define __RAZE_DT_GL8  __RAZE_DT_GL7  else if constexpr (I == 7)  return (_m7);
#define __RAZE_DT_GL9  __RAZE_DT_GL8  else if constexpr (I == 8)  return (_m8);
#define __RAZE_DT_GL10 __RAZE_DT_GL9  else if constexpr (I == 9)  return (_m9);
#define __RAZE_DT_GL11 __RAZE_DT_GL10 else if constexpr (I == 10) return (_m10);
#define __RAZE_DT_GL12 __RAZE_DT_GL11 else if constexpr (I == 11) return (_m11);
#define __RAZE_DT_GL13 __RAZE_DT_GL12 else if constexpr (I == 12) return (_m12);
#define __RAZE_DT_GL14 __RAZE_DT_GL13 else if constexpr (I == 13) return (_m13);
#define __RAZE_DT_GL15 __RAZE_DT_GL14 else if constexpr (I == 14) return (_m14);

#define __RAZE_DT_GR1  if constexpr (I == 0) return static_cast<T0&&>(_m0);
#define __RAZE_DT_GR2  __RAZE_DT_GR1  else if constexpr (I == 1)  return static_cast<T1&&>(_m1);
#define __RAZE_DT_GR3  __RAZE_DT_GR2  else if constexpr (I == 2)  return static_cast<T2&&>(_m2);
#define __RAZE_DT_GR4  __RAZE_DT_GR3  else if constexpr (I == 3)  return static_cast<T3&&>(_m3);
#define __RAZE_DT_GR5  __RAZE_DT_GR4  else if constexpr (I == 4)  return static_cast<T4&&>(_m4);
#define __RAZE_DT_GR6  __RAZE_DT_GR5  else if constexpr (I == 5)  return static_cast<T5&&>(_m5);
#define __RAZE_DT_GR7  __RAZE_DT_GR6  else if constexpr (I == 6)  return static_cast<T6&&>(_m6);
#define __RAZE_DT_GR8  __RAZE_DT_GR7  else if constexpr (I == 7)  return static_cast<T7&&>(_m7);
#define __RAZE_DT_GR9  __RAZE_DT_GR8  else if constexpr (I == 8)  return static_cast<T8&&>(_m8);
#define __RAZE_DT_GR10 __RAZE_DT_GR9  else if constexpr (I == 9)  return static_cast<T9&&>(_m9);
#define __RAZE_DT_GR11 __RAZE_DT_GR10 else if constexpr (I == 10) return static_cast<T10&&>(_m10);
#define __RAZE_DT_GR12 __RAZE_DT_GR11 else if constexpr (I == 11) return static_cast<T11&&>(_m11);
#define __RAZE_DT_GR13 __RAZE_DT_GR12 else if constexpr (I == 12) return static_cast<T12&&>(_m12);
#define __RAZE_DT_GR14 __RAZE_DT_GR13 else if constexpr (I == 13) return static_cast<T13&&>(_m13);
#define __RAZE_DT_GR15 __RAZE_DT_GR14 else if constexpr (I == 14) return static_cast<T14&&>(_m14);

#define __RAZE_DT_GCR1  if constexpr (I == 0) return static_cast<const T0&&>(_m0);
#define __RAZE_DT_GCR2  __RAZE_DT_GCR1  else if constexpr (I == 1)  return static_cast<const T1&&>(_m1);
#define __RAZE_DT_GCR3  __RAZE_DT_GCR2  else if constexpr (I == 2)  return static_cast<const T2&&>(_m2);
#define __RAZE_DT_GCR4  __RAZE_DT_GCR3  else if constexpr (I == 3)  return static_cast<const T3&&>(_m3);
#define __RAZE_DT_GCR5  __RAZE_DT_GCR4  else if constexpr (I == 4)  return static_cast<const T4&&>(_m4);
#define __RAZE_DT_GCR6  __RAZE_DT_GCR5  else if constexpr (I == 5)  return static_cast<const T5&&>(_m5);
#define __RAZE_DT_GCR7  __RAZE_DT_GCR6  else if constexpr (I == 6)  return static_cast<const T6&&>(_m6);
#define __RAZE_DT_GCR8  __RAZE_DT_GCR7  else if constexpr (I == 7)  return static_cast<const T7&&>(_m7);
#define __RAZE_DT_GCR9  __RAZE_DT_GCR8  else if constexpr (I == 8)  return static_cast<const T8&&>(_m8);
#define __RAZE_DT_GCR10 __RAZE_DT_GCR9  else if constexpr (I == 9)  return static_cast<const T9&&>(_m9);
#define __RAZE_DT_GCR11 __RAZE_DT_GCR10 else if constexpr (I == 10) return static_cast<const T10&&>(_m10);
#define __RAZE_DT_GCR12 __RAZE_DT_GCR11 else if constexpr (I == 11) return static_cast<const T11&&>(_m11);
#define __RAZE_DT_GCR13 __RAZE_DT_GCR12 else if constexpr (I == 12) return static_cast<const T12&&>(_m12);
#define __RAZE_DT_GCR14 __RAZE_DT_GCR13 else if constexpr (I == 13) return static_cast<const T13&&>(_m13);
#define __RAZE_DT_GCR15 __RAZE_DT_GCR14 else if constexpr (I == 14) return static_cast<const T14&&>(_m14);

#define __RAZE_DT_COMMON(K, ...)                                                                   \
    using storage_type = tuple;                                                                    \
    using __tl_t = __type_list<__VA_ARGS__>;                                                       \
    static constexpr sizetype tuple_size_v     = K;                                                \
    static constexpr bool     has_references   = false;                                            \
    static constexpr bool     is_homogeneous   = __all_same_v<__VA_ARGS__>;                        \
    static constexpr bool     __is_direct_flat = true;                                             \
                                                                                                   \
    raze_nodiscard static raze_always_inline constexpr sizetype size() noexcept { return K; }      \
    raze_nodiscard static raze_always_inline constexpr bool empty() noexcept { return false; }     \
                                                                                                   \
    template <class T> requires (__index_of_unique_type<T, __VA_ARGS__>() < K)                     \
    raze_nodiscard raze_always_inline constexpr decltype(auto) get() & noexcept {                  \
        return get<__index_of_unique_type<T, __VA_ARGS__>()>();                                    \
    }                                                                                              \
    template <class T> requires (__index_of_unique_type<T, __VA_ARGS__>() < K)                     \
    raze_nodiscard raze_always_inline constexpr decltype(auto) get() const& noexcept {             \
        return get<__index_of_unique_type<T, __VA_ARGS__>()>();                                    \
    }                                                                                              \
    template <class T> requires (__index_of_unique_type<T, __VA_ARGS__>() < K)                     \
    raze_nodiscard raze_always_inline constexpr decltype(auto) get() && noexcept {                 \
        return std::move(*this).template get<__index_of_unique_type<T, __VA_ARGS__>()>();          \
    }                                                                                              \
    template <class T> requires (__index_of_unique_type<T, __VA_ARGS__>() < K)                     \
    raze_nodiscard raze_always_inline constexpr decltype(auto) get() const&& noexcept {            \
        return std::move(*this).template get<__index_of_unique_type<T, __VA_ARGS__>()>();          \
    }                                                                                              \
                                                                                                   \
    template <sizetype I> requires (I < K)                                                         \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](index_t<I>) & noexcept       { return get<I>(); } \
    template <sizetype I> requires (I < K)                                                         \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](index_t<I>) const& noexcept  { return get<I>(); } \
    template <sizetype I> requires (I < K)                                                         \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](index_t<I>) && noexcept      { return std::move(*this).template get<I>(); } \
    template <sizetype I> requires (I < K)                                                         \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](index_t<I>) const&& noexcept { return std::move(*this).template get<I>(); } \
                                                                                                   \
    template <sizetype I> requires (I < K)                                                         \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](std::integral_constant<sizetype, I>) & noexcept       { return get<I>(); } \
    template <sizetype I> requires (I < K)                                                         \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](std::integral_constant<sizetype, I>) const& noexcept  { return get<I>(); } \
    template <sizetype I> requires (I < K)                                                         \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](std::integral_constant<sizetype, I>) && noexcept      { return std::move(*this).template get<I>(); } \
    template <sizetype I> requires (I < K)                                                         \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](std::integral_constant<sizetype, I>) const&& noexcept { return std::move(*this).template get<I>(); } \
                                                                                                   \
    template <class T> requires (__index_of_unique_type<T, __VA_ARGS__>() < K)                     \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](type_t<T>) & noexcept       { return get<T>(); } \
    template <class T> requires (__index_of_unique_type<T, __VA_ARGS__>() < K)                     \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](type_t<T>) const& noexcept  { return get<T>(); } \
    template <class T> requires (__index_of_unique_type<T, __VA_ARGS__>() < K)                     \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](type_t<T>) && noexcept      { return std::move(*this).template get<T>(); } \
    template <class T> requires (__index_of_unique_type<T, __VA_ARGS__>() < K)                     \
    raze_nodiscard raze_always_inline constexpr decltype(auto) operator[](type_t<T>) const&& noexcept { return std::move(*this).template get<T>(); } \
                                                                                                   \
    template <class ... Us>                                                                        \
        requires (!std::same_as<tuple, tuple<Us...>>) && __tup_copy_assign_v<__tl_t, Us...>        \
    raze_always_inline constexpr tuple& operator=(const tuple<Us...>& rhs)                         \
        noexcept(__tup_nothrow_copy_assign_v<__tl_t, Us...>) {                                     \
        __tuple_assign_copy_impl(std::make_index_sequence<K>{}, *this, rhs);                       \
        return *this;                                                                              \
    }                                                                                              \
    template <class ... Us>                                                                        \
        requires (!std::same_as<tuple, tuple<Us...>>) && __tup_move_assign_v<__tl_t, Us...>        \
    raze_always_inline constexpr tuple& operator=(tuple<Us...>&& rhs)                              \
        noexcept(__tup_nothrow_move_assign_v<__tl_t, Us...>) {                                     \
        __tuple_assign_move_impl(std::make_index_sequence<K>{}, *this, std::move(rhs));            \
        return *this;                                                                              \
    }                                                                                              \
    template <class ... Us>                                                                        \
        requires __tup_const_copy_assign_v<__tl_t, Us...>                                          \
    raze_always_inline constexpr const tuple& operator=(const tuple<Us...>& rhs) const             \
        noexcept(__tup_nothrow_const_copy_assign_v<__tl_t, Us...>) {                               \
        __tuple_assign_copy_impl(std::make_index_sequence<K>{}, *this, rhs);                       \
        return *this;                                                                              \
    }                                                                                              \
    template <class ... Us>                                                                        \
        requires __tup_const_move_assign_v<__tl_t, Us...>                                          \
    raze_always_inline constexpr const tuple& operator=(tuple<Us...>&& rhs) const                  \
        noexcept(__tup_nothrow_const_move_assign_v<__tl_t, Us...>) {                               \
        __tuple_assign_move_impl(std::make_index_sequence<K>{}, *this, std::move(rhs));            \
        return *this;                                                                              \
    }                                                                                              \
    template <class ... Us>                                                                        \
        requires (!std::same_as<tuple, tuple<Us...>>) && __tup_copy_conv_construct_v<__tl_t, Us...> \
    raze_nodiscard explicit(!__tup_copy_conv_implicit_v<__tl_t, Us...>)                            \
    raze_always_inline constexpr operator tuple<Us...>() const&                                    \
        noexcept(__tup_nothrow_copy_conv_v<__tl_t, Us...>) {                                       \
        return __tuple_convert_impl<Us...>(std::make_index_sequence<K>{}, *this);                  \
    }                                                                                              \
    template <class ... Us>                                                                        \
        requires (!std::same_as<tuple, tuple<Us...>>) && __tup_move_conv_construct_v<__tl_t, Us...> \
    raze_nodiscard explicit(!__tup_move_conv_implicit_v<__tl_t, Us...>)                            \
    raze_always_inline constexpr operator tuple<Us...>() &&                                        \
        noexcept(__tup_nothrow_move_conv_v<__tl_t, Us...>) {                                       \
        return __tuple_convert_impl<Us...>(std::make_index_sequence<K>{}, std::move(*this));       \
    }                                                                                              \
    raze_always_inline constexpr void swap(tuple& rhs)                                             \
        noexcept(__tup_nothrow_swappable_v<__tl_t>)                                                \
        requires __tup_swappable_v<__tl_t> {                                                       \
        __tuple_swap_impl(std::make_index_sequence<K>{}, *this, rhs);                              \
    }                                                                                              \
    raze_always_inline constexpr void swap(const tuple& rhs) const                                 \
        noexcept(__tup_nothrow_const_swappable_v<__tl_t>)                                          \
        requires __tup_const_swappable_v<__tl_t> {                                                 \
        __tuple_swap_impl(std::make_index_sequence<K>{}, *this, rhs);                              \
    }                                                                                              \
    friend raze_always_inline constexpr void swap(tuple& a, tuple& b)                              \
        noexcept(__tup_nothrow_swappable_v<__tl_t>)                                                \
        requires __tup_swappable_v<__tl_t> {                                                       \
        a.swap(b);                                                                                 \
    }                                                                                              \
    friend raze_always_inline constexpr void swap(const tuple& a, const tuple& b)                  \
        noexcept(__tup_nothrow_const_swappable_v<__tl_t>)                                          \
        requires __tup_const_swappable_v<__tl_t> {                                                 \
        a.swap(b);                                                                                 \
    }

template <class T0>
    requires (__no_refs_v<T0> && !__has_empty_v<T0>)
struct tuple<T0> {
    T0 _m0;

    template <sizetype I> requires (I < 1) raze_nodiscard raze_always_inline constexpr decltype(auto) get() & noexcept       { return (_m0); }
    template <sizetype I> requires (I < 1) raze_nodiscard raze_always_inline constexpr decltype(auto) get() const& noexcept  { return (_m0); }
    template <sizetype I> requires (I < 1) raze_nodiscard raze_always_inline constexpr decltype(auto) get() && noexcept      { return static_cast<T0&&>(_m0); }
    template <sizetype I> requires (I < 1) raze_nodiscard raze_always_inline constexpr decltype(auto) get() const&& noexcept { return static_cast<const T0&&>(_m0); }

    __RAZE_DT_COMMON(1, T0)
};

#define __RAZE_DT_SPEC(K, PREV, LAST)                                                              \
template <__RAZE_DT_TP##K>                                                                         \
    requires (__no_refs_v<__RAZE_DT_TA##K> && !__has_empty_v<__RAZE_DT_TA##K>)                     \
struct tuple<__RAZE_DT_TA##K> {                                                                    \
    __RAZE_DT_F##K                                                                                 \
    template <sizetype I> requires (I < K) raze_nodiscard raze_always_inline constexpr decltype(auto) get() & noexcept { \
        __RAZE_DT_GL##PREV else return (_m##LAST);                                                 \
    }                                                                                              \
    template <sizetype I> requires (I < K) raze_nodiscard raze_always_inline constexpr decltype(auto) get() const& noexcept { \
        __RAZE_DT_GL##PREV else return (_m##LAST);                                                 \
    }                                                                                              \
    template <sizetype I> requires (I < K) raze_nodiscard raze_always_inline constexpr decltype(auto) get() && noexcept { \
        __RAZE_DT_GR##PREV else return static_cast<T##LAST&&>(_m##LAST);                           \
    }                                                                                              \
    template <sizetype I> requires (I < K) raze_nodiscard raze_always_inline constexpr decltype(auto) get() const&& noexcept { \
        __RAZE_DT_GCR##PREV else return static_cast<const T##LAST&&>(_m##LAST);                    \
    }                                                                                              \
    __RAZE_DT_COMMON(K, __RAZE_DT_TA##K)                                                           \
};

__RAZE_DT_SPEC(2,  1,  1)
__RAZE_DT_SPEC(3,  2,  2)
__RAZE_DT_SPEC(4,  3,  3)
__RAZE_DT_SPEC(5,  4,  4)
__RAZE_DT_SPEC(6,  5,  5)
__RAZE_DT_SPEC(7,  6,  6)
__RAZE_DT_SPEC(8,  7,  7)
__RAZE_DT_SPEC(9,  8,  8)
__RAZE_DT_SPEC(10, 9,  9)
__RAZE_DT_SPEC(11, 10, 10)
__RAZE_DT_SPEC(12, 11, 11)
__RAZE_DT_SPEC(13, 12, 12)
__RAZE_DT_SPEC(14, 13, 13)
__RAZE_DT_SPEC(15, 14, 14)
__RAZE_DT_SPEC(16, 15, 15)

#undef __RAZE_DT_SPEC
#undef __RAZE_DT_COMMON
#undef __RAZE_DT_TP1
#undef __RAZE_DT_TP2
#undef __RAZE_DT_TP3
#undef __RAZE_DT_TP4
#undef __RAZE_DT_TP5
#undef __RAZE_DT_TP6
#undef __RAZE_DT_TP7
#undef __RAZE_DT_TP8
#undef __RAZE_DT_TP9
#undef __RAZE_DT_TP10
#undef __RAZE_DT_TP11
#undef __RAZE_DT_TP12
#undef __RAZE_DT_TP13
#undef __RAZE_DT_TP14
#undef __RAZE_DT_TP15
#undef __RAZE_DT_TP16
#undef __RAZE_DT_TA1
#undef __RAZE_DT_TA2
#undef __RAZE_DT_TA3
#undef __RAZE_DT_TA4
#undef __RAZE_DT_TA5
#undef __RAZE_DT_TA6
#undef __RAZE_DT_TA7
#undef __RAZE_DT_TA8
#undef __RAZE_DT_TA9
#undef __RAZE_DT_TA10
#undef __RAZE_DT_TA11
#undef __RAZE_DT_TA12
#undef __RAZE_DT_TA13
#undef __RAZE_DT_TA14
#undef __RAZE_DT_TA15
#undef __RAZE_DT_TA16
#undef __RAZE_DT_F1
#undef __RAZE_DT_F2
#undef __RAZE_DT_F3
#undef __RAZE_DT_F4
#undef __RAZE_DT_F5
#undef __RAZE_DT_F6
#undef __RAZE_DT_F7
#undef __RAZE_DT_F8
#undef __RAZE_DT_F9
#undef __RAZE_DT_F10
#undef __RAZE_DT_F11
#undef __RAZE_DT_F12
#undef __RAZE_DT_F13
#undef __RAZE_DT_F14
#undef __RAZE_DT_F15
#undef __RAZE_DT_F16
#undef __RAZE_DT_GL1
#undef __RAZE_DT_GL2
#undef __RAZE_DT_GL3
#undef __RAZE_DT_GL4
#undef __RAZE_DT_GL5
#undef __RAZE_DT_GL6
#undef __RAZE_DT_GL7
#undef __RAZE_DT_GL8
#undef __RAZE_DT_GL9
#undef __RAZE_DT_GL10
#undef __RAZE_DT_GL11
#undef __RAZE_DT_GL12
#undef __RAZE_DT_GL13
#undef __RAZE_DT_GL14
#undef __RAZE_DT_GL15
#undef __RAZE_DT_GR1
#undef __RAZE_DT_GR2
#undef __RAZE_DT_GR3
#undef __RAZE_DT_GR4
#undef __RAZE_DT_GR5
#undef __RAZE_DT_GR6
#undef __RAZE_DT_GR7
#undef __RAZE_DT_GR8
#undef __RAZE_DT_GR9
#undef __RAZE_DT_GR10
#undef __RAZE_DT_GR11
#undef __RAZE_DT_GR12
#undef __RAZE_DT_GR13
#undef __RAZE_DT_GR14
#undef __RAZE_DT_GR15
#undef __RAZE_DT_GCR1
#undef __RAZE_DT_GCR2
#undef __RAZE_DT_GCR3
#undef __RAZE_DT_GCR4
#undef __RAZE_DT_GCR5
#undef __RAZE_DT_GCR6
#undef __RAZE_DT_GCR7
#undef __RAZE_DT_GCR8
#undef __RAZE_DT_GCR9
#undef __RAZE_DT_GCR10
#undef __RAZE_DT_GCR11
#undef __RAZE_DT_GCR12
#undef __RAZE_DT_GCR13
#undef __RAZE_DT_GCR14
#undef __RAZE_DT_GCR15

#define __RAZE_RETURN_TUPLE_BRACED(RET_T, ...)                                                     \
    if constexpr (sizeof...(Is) == 0) {                                                            \
        return tuple<>{};                                                                          \
    }                                                                                              \
    else if constexpr (RET_T::__is_direct_flat) {                                                  \
        return RET_T{ (__VA_ARGS__)... };                                                          \
    }                                                                                              \
    else if constexpr (requires { typename RET_T::storage_type::is_leaf_storage; }) {              \
        return RET_T{ typename RET_T::storage_type{                                                \
            __leaf<Is, std::tuple_element_t<Is, RET_T>>{ (__VA_ARGS__) }...                        \
        } };                                                                                       \
    }                                                                                              \
    else {                                                                                         \
        return RET_T{ { (__VA_ARGS__)... } };                                                      \
    }

template <class ... Us, class Src, sizetype ... Is>
raze_always_inline constexpr tuple<Us...> __tuple_convert_impl(
    std::index_sequence<Is...>, Src&& src)
{
    using ret_t = tuple<Us...>;
    if constexpr (ret_t::__is_direct_flat) {
        return ret_t{ static_cast<Us>(std::forward<Src>(src).template get<Is>())... };
    }
    else if constexpr (requires { typename ret_t::storage_type::is_leaf_storage; }) {
        return ret_t{ typename ret_t::storage_type{
            __leaf<Is, Us>{ static_cast<Us>(std::forward<Src>(src).template get<Is>()) }...
        } };
    }
    else {
        return ret_t{ { static_cast<Us>(std::forward<Src>(src).template get<Is>())... } };
    }
}

template <class ... Ts, sizetype ... Is, class ... Args>
raze_always_inline constexpr tuple<Ts...> __make_leaf_tuple(
    std::index_sequence<Is...>, Args&& ... args)
    noexcept((std::is_nothrow_constructible_v<Ts, Args&&> && ...))
{
    return tuple<Ts...>{
        typename tuple<Ts...>::storage_type{ __leaf<Is, Ts>{ std::forward<Args>(args) }... }
    };
}

template <class ... Ts>
tuple(Ts...) -> tuple<std::unwrap_ref_decay_t<Ts>...>;

template <class L, class R, sizetype ... Is>
raze_always_inline constexpr bool __tuple_eq_impl(
    std::index_sequence<Is...>, const L& lhs, const R& rhs)
    noexcept((noexcept(static_cast<bool>(lhs.template get<Is>() == rhs.template get<Is>())) && ...))
{
    return (static_cast<bool>(lhs.template get<Is>() == rhs.template get<Is>()) && ...);
}

template <sizetype I, sizetype N, class Cat, class L, class R>
raze_always_inline constexpr Cat __tuple_cmp_impl(const L& lhs, const R& rhs) {
    auto c = __synth_three_way(lhs.template get<I>(), rhs.template get<I>());
    if constexpr (I + 1 == N) {
        return c;
    }
    else {
        if (c != 0)
            return c;
        return __tuple_cmp_impl<I + 1, N, Cat>(lhs, rhs);
    }
}

template <class ... Ts, class ... Us>
    requires (sizeof...(Ts) == sizeof...(Us))
&& (requires (const Ts& a, const Us& b) { { a == b } -> std::convertible_to<bool>; } && ...)
raze_nodiscard raze_always_inline constexpr bool operator==(const tuple<Ts...>& lhs, const tuple<Us...>& rhs)
noexcept((noexcept(static_cast<bool>(std::declval<const Ts&>() == std::declval<const Us&>())) && ...))
{
    if constexpr (sizeof...(Ts) == 0)
        return true;
    else
        return __tuple_eq_impl(std::index_sequence_for<Ts...>{}, lhs, rhs);
}

template <class ... Ts, class ... Us>
    requires (sizeof...(Ts) == sizeof...(Us))
&& (requires (const Ts& a, const Us& b) { __synth_three_way(a, b); } && ...)
raze_nodiscard raze_always_inline constexpr auto operator<=>(const tuple<Ts...>& lhs, const tuple<Us...>& rhs)
noexcept((noexcept(__synth_three_way(std::declval<const Ts&>(), std::declval<const Us&>())) && ...))
{
    if constexpr (sizeof...(Ts) == 0) {
        return std::strong_ordering::equal;
    }
    else {
        using cat_t = std::common_comparison_category_t<
            decltype(__synth_three_way(std::declval<const Ts&>(), std::declval<const Us&>()))...>;
        return __tuple_cmp_impl<0, sizeof...(Ts), cat_t>(lhs, rhs);
    }
}

/**
 * @ingroup raze_meta_tuple
 * @brief ADL-discoverable indexed element accessor for mutable lvalue `tuple`.
 * @tparam I Zero-based element index (`I < sizeof...(Ts)`).
 * @tparam Ts Element types of `t`.
 * @param t Source tuple.
 * @return Reference to the `I`-th element of `t`.
 */
template <sizetype I, class ... Ts>
    requires (I < sizeof...(Ts))
raze_nodiscard raze_always_inline constexpr decltype(auto) get(tuple<Ts...>& t) noexcept {
    return t.template get<I>();
}

/**
 * @ingroup raze_meta_tuple
 * @brief ADL-discoverable indexed element accessor for `const` lvalue `tuple`.
 * @tparam I Zero-based element index (`I < sizeof...(Ts)`).
 * @tparam Ts Element types of `t`.
 * @param t Source tuple.
 * @return Const-qualified reference to the `I`-th element of `t`.
 */
template <sizetype I, class ... Ts>
    requires (I < sizeof...(Ts))
raze_nodiscard raze_always_inline constexpr decltype(auto) get(const tuple<Ts...>& t) noexcept {
    return t.template get<I>();
}

/**
 * @ingroup raze_meta_tuple
 * @brief ADL-discoverable indexed element accessor for mutable rvalue `tuple`.
 * @tparam I Zero-based element index (`I < sizeof...(Ts)`).
 * @tparam Ts Element types of `t`.
 * @param t Source rvalue tuple.
 * @return Rvalue/forwarded reference to the `I`-th element of `t`.
 */
template <sizetype I, class ... Ts>
    requires (I < sizeof...(Ts))
raze_nodiscard raze_always_inline constexpr decltype(auto) get(tuple<Ts...>&& t) noexcept {
    return std::move(t).template get<I>();
}

/**
 * @ingroup raze_meta_tuple
 * @brief ADL-discoverable indexed element accessor for `const` rvalue `tuple`.
 * @tparam I Zero-based element index (`I < sizeof...(Ts)`).
 * @tparam Ts Element types of `t`.
 * @param t Source const rvalue tuple.
 * @return Const rvalue/forwarded reference to the `I`-th element of `t`.
 */
template <sizetype I, class ... Ts>
    requires (I < sizeof...(Ts))
raze_nodiscard raze_always_inline constexpr decltype(auto) get(const tuple<Ts...>&& t) noexcept {
    return std::move(t).template get<I>();
}

/**
 * @ingroup raze_meta_tuple
 * @brief ADL-discoverable unique-type element accessor for mutable lvalue `tuple`.
 * @tparam T Unique element type present in `Ts...`.
 * @tparam Ts Element types of `t`.
 * @param t Source tuple.
 * @return Reference to the unique element of type `T`.
 */
template <class T, class ... Ts>
    requires (__index_of_unique_type<T, Ts...>() < sizeof...(Ts))
raze_nodiscard raze_always_inline constexpr decltype(auto) get(tuple<Ts...>& t) noexcept {
    return t.template get<T>();
}

/**
 * @ingroup raze_meta_tuple
 * @brief ADL-discoverable unique-type element accessor for `const` lvalue `tuple`.
 * @tparam T Unique element type present in `Ts...`.
 * @tparam Ts Element types of `t`.
 * @param t Source tuple.
 * @return Const-qualified reference to the unique element of type `T`.
 */
template <class T, class ... Ts>
    requires (__index_of_unique_type<T, Ts...>() < sizeof...(Ts))
raze_nodiscard raze_always_inline constexpr decltype(auto) get(const tuple<Ts...>& t) noexcept {
    return t.template get<T>();
}

/**
 * @ingroup raze_meta_tuple
 * @brief ADL-discoverable unique-type element accessor for mutable rvalue `tuple`.
 * @tparam T Unique element type present in `Ts...`.
 * @tparam Ts Element types of `t`.
 * @param t Source rvalue tuple.
 * @return Rvalue/forwarded reference to the unique element of type `T`.
 */
template <class T, class ... Ts>
    requires (__index_of_unique_type<T, Ts...>() < sizeof...(Ts))
raze_nodiscard raze_always_inline constexpr decltype(auto) get(tuple<Ts...>&& t) noexcept {
    return std::move(t).template get<T>();
}

/**
 * @ingroup raze_meta_tuple
 * @brief ADL-discoverable unique-type element accessor for `const` rvalue `tuple`.
 * @tparam T Unique element type present in `Ts...`.
 * @tparam Ts Element types of `t`.
 * @param t Source const rvalue tuple.
 * @return Const rvalue/forwarded reference to the unique element of type `T`.
 */
template <class T, class ... Ts>
    requires (__index_of_unique_type<T, Ts...>() < sizeof...(Ts))
raze_nodiscard raze_always_inline constexpr decltype(auto) get(const tuple<Ts...>&& t) noexcept {
    return std::move(t).template get<T>();
}

template <class T, class Seq>
struct __repeat_tuple_impl;

template <class T, sizetype ... Is>
struct __repeat_tuple_impl<T, std::index_sequence<Is...>> {
    using type = tuple<__repeat_elem_t<T, Is>...>;
};

/**
 * @ingroup raze_meta_tuple
 * @brief Type alias producing a homogeneous `tuple<T, ..., T>` with `N` copies of `T`.
 * @tparam T Element type to repeat.
 * @tparam N Number of elements.
 */
template <class T, sizetype N>
using repeat_tuple_t = typename __repeat_tuple_impl<T, std::make_index_sequence<N>>::type;

/**
 * @ingroup raze_meta_tuple
 * @brief Constructs a `tuple<Ts...>` with exact explicitly specified element types.
 *
 * Unlike `make_tuple`, does not decay or unwrap `Ts...`, allowing exact construction of
 * tuples containing references, cv-qualified types, or explicit target types.
 *
 * @tparam Ts Exact element types of the resulting tuple.
 * @tparam Args Deduced constructor argument types (`sizeof...(Args) == sizeof...(Ts)`).
 * @param args Values forwarded to initialize each element.
 * @return Newly constructed `tuple<Ts...>`.
 */
template <class ... Ts, class ... Args>
    requires (sizeof...(Ts) == sizeof...(Args))
raze_nodiscard raze_always_inline constexpr tuple<Ts...> make_tuple_exact(Args&& ... args)
noexcept((std::is_nothrow_constructible_v<Ts, Args&&> && ...))
{
    if constexpr (sizeof...(Ts) == 0) {
        return tuple<>{};
    }
    else if constexpr (tuple<Ts...>::__is_direct_flat) {
        return tuple<Ts...>{ std::forward<Args>(args)... };
    }
    else if constexpr (requires { typename tuple<Ts...>::storage_type::is_leaf_storage; }) {
        return __make_leaf_tuple<Ts...>(std::index_sequence_for<Ts...>{}, std::forward<Args>(args)...);
    }
    else {
        return tuple<Ts...>{ { std::forward<Args>(args)... } };
    }
}

/**
 * @ingroup raze_meta_tuple
 * @brief Constructs a `tuple` by decaying arguments and unwrapping `std::reference_wrapper`.
 *
 * Equivalent to `make_tuple_exact<std::unwrap_ref_decay_t<Ts>...>(std::forward<Ts>(ts)...)`.
 *
 * @tparam Ts Deduced argument types.
 * @param ts Values used to initialize tuple elements.
 * @return `tuple<std::unwrap_ref_decay_t<Ts>...>`.
 */
template <class ... Ts>
raze_nodiscard raze_always_inline constexpr auto make_tuple(Ts&& ... ts)
    noexcept((std::is_nothrow_constructible_v<std::unwrap_ref_decay_t<Ts>, Ts&&> && ...))
{
    return meta::make_tuple_exact<std::unwrap_ref_decay_t<Ts>...>(std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple
 * @brief Constructs a tuple of lvalue references bound to `ts...`.
 * @tparam Ts Referent types.
 * @param ts Lvalues to bind.
 * @return `tuple<Ts&...>`.
 */
template <class ... Ts>
raze_nodiscard raze_always_inline constexpr tuple<Ts&...> tie(Ts& ... ts) noexcept {
    return meta::make_tuple_exact<Ts&...>(ts...);
}

/**
 * @ingroup raze_meta_tuple
 * @brief Constructs a tuple of forwarding references preserving the exact value categories of `ts...`.
 * @tparam Ts Forwarded reference types.
 * @param ts Arguments to bind as forwarding references.
 * @return `tuple<Ts&&...>`.
 */
template <class ... Ts>
raze_nodiscard raze_always_inline constexpr tuple<Ts&&...> forward_as_tuple(Ts&& ... ts) noexcept {
    return meta::make_tuple_exact<Ts&&...>(std::forward<Ts>(ts)...);
}

template <class Gen, sizetype ... Is>
raze_always_inline constexpr auto __build_sequenced_impl(std::index_sequence<Is...>, Gen& gen) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(gen(index<Is>))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, gen(index<Is>))
}

template <sizetype N, class Gen>
raze_always_inline constexpr auto __build_sequenced(Gen&& gen) {
    if constexpr (N == 0)
        return tuple<>{};
    else
        return __build_sequenced_impl(std::make_index_sequence<N>{}, gen);
}

template <class ... Ts, class Gen, sizetype ... Is>
raze_always_inline constexpr tuple<Ts...> __build_typed_sequenced_impl(std::index_sequence<Is...>, Gen& gen) {
    using ret_t = tuple<Ts...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, gen(index<Is>))
}

template <class ... Ts, class Gen>
raze_always_inline constexpr tuple<Ts...> __build_typed_sequenced(Gen&& gen) {
    if constexpr (sizeof...(Ts) == 0)
        return tuple<>{};
    else
        return __build_typed_sequenced_impl<Ts...>(std::make_index_sequence<sizeof...(Ts)>{}, gen);
}

__RAZE_META_NAMESPACE_END

template <class ... Ts>
struct std::tuple_size<raze::meta::tuple<Ts...>> :
    std::integral_constant<std::size_t, sizeof...(Ts)>
{};

template <std::size_t I, class ... Ts>
    requires (I < sizeof...(Ts))
struct std::tuple_element<I, raze::meta::tuple<Ts...>> {
    using type = raze::meta::__nth_type_t<I, Ts...>;
};

template <class ... Ts, class ... Us,
          template <class> class TQual, template <class> class UQual>
    requires (sizeof...(Ts) == sizeof...(Us))
          && (requires { typename std::common_reference_t<TQual<Ts>, UQual<Us>>; } && ...)
struct std::basic_common_reference<raze::meta::tuple<Ts...>, raze::meta::tuple<Us...>, TQual, UQual> {
    using type = raze::meta::tuple<std::common_reference_t<TQual<Ts>, UQual<Us>>...>;
};

template <class ... Ts, class ... Us>
    requires (sizeof...(Ts) == sizeof...(Us))
          && (requires { typename std::common_type_t<Ts, Us>; } && ...)
struct std::common_type<raze::meta::tuple<Ts...>, raze::meta::tuple<Us...>> {
    using type = raze::meta::tuple<std::common_type_t<Ts, Us>...>;
};
