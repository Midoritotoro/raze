#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_)
#    define RAZE_P10_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_)
#    define RAZE_P20_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_)
#    define RAZE_P30_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_)
#    define RAZE_P40_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_)
#    define RAZE_P50_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_STORAGE_ELEMENTWISE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/meta/Meta.h>
#include <src/raze/traits/TypeTraits.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class T>
concept wrapped_type = requires (const T& x) {
    x.data();
};

template <class T>
raze_always_inline auto ustorage(const T& x) noexcept {
    if constexpr (wrapped_type<T>) return x.data();
    else return x;
}

template <class T>
raze_always_inline auto& ustorage(T& x) noexcept {
    if constexpr (wrapped_type<T>) return x.data();
    else return x;
}

template <class Chunk, class Reg>
raze_always_inline void assign_chunk(Chunk& slot, Reg&& reg) noexcept {
    auto& s = ustorage(slot);
    using S = std::remove_cvref_t<decltype(s)>;

    if constexpr (intrin_type<S>) s = as<S>(std::forward<Reg>(reg));
    else s = std::forward<Reg>(reg);
}

template <sizetype Offset, meta::tuple_like Dst, class Reg>
raze_always_inline void assign_regs(Dst& dst, Reg&& reg) noexcept
    requires (!meta::tuple_like<Reg>)
{
    assign_chunk(meta::get<Offset>(dst), std::forward<Reg>(reg));
}

template <sizetype Offset, meta::tuple_like Dst, meta::tuple_like Tuple>
raze_always_inline void assign_regs(Dst& dst, Tuple&& regs) noexcept {
    meta::for_each_index([&] (auto i, auto&& reg) raze_always_inline_lambda {
        assign_chunk(meta::get<Offset + i.value>(dst), std::forward<decltype(reg)>(reg));
    }, std::forward<Tuple>(regs));
}

template <meta::tuple_like Tuple, class F>
raze_always_inline void visit_chunk_by_index(Tuple& tuple, sizetype i, F&& f) noexcept {
    if constexpr (meta::size_v<Tuple> == 1) {
        f(meta::front(tuple), i);
    }
    else {
        auto current = i;

        static_cast<void>(meta::any_of([&] <class Chunk> (Chunk& chunk) raze_always_inline_lambda {
            if (current < Chunk::size) {
                f(chunk, current);
                return true;
            }

            current -= Chunk::size;
            return false;
        }, tuple));
    }
}

template <sizetype Idx, sizetype CurrentI, meta::tuple_like Tuple, class F>
raze_always_inline void __visit_chunk_at(Tuple& tuple, F&& f) noexcept {
    if constexpr (Idx < meta::size_v<Tuple>) {
        using Chunk = std::remove_cvref_t<meta::element_t<Idx, Tuple>>;

        if constexpr (CurrentI < Chunk::size) f(meta::get<Idx>(tuple), std::integral_constant<sizetype, CurrentI>{});
        else __visit_chunk_at<Idx + 1, CurrentI - Chunk::size>(tuple, std::forward<F>(f));
    }
}

template <meta::tuple_like Tuple, sizetype I, class F>
raze_always_inline void visit_chunk_by_index(Tuple& tuple,
    std::integral_constant<sizetype, I>, F&& f) noexcept
{
    __visit_chunk_at<0, I>(tuple, std::forward<F>(f));
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
