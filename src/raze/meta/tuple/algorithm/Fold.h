#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FOLD_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <sizetype I, sizetype N, class F, class T, class Acc>
raze_always_inline constexpr decltype(auto) fold_left_impl(F& f, T&& t, Acc&& acc) {
    if constexpr (I + 1 == N) return invoke(f, std::forward<Acc>(acc), adl_get<I>(std::forward<T>(t)));
    else {
        decltype(auto) next = invoke(f, std::forward<Acc>(acc), adl_get<I>(std::forward<T>(t)));
        return fold_left_impl<I + 1, N>(f, std::forward<T>(t), std::forward<decltype(next)>(next));
    }
}

template <sizetype I, sizetype N, class F, class T, class Acc>
raze_always_inline constexpr decltype(auto) fold_left_index_impl(F& f, T&& t, Acc&& acc) {
    if constexpr (I + 1 == N) return invoke(f, std::forward<Acc>(acc), index<I>, adl_get<I>(std::forward<T>(t)));
    else {
        decltype(auto) next = invoke(f, std::forward<Acc>(acc), index<I>, adl_get<I>(std::forward<T>(t)));
        return fold_left_index_impl<I + 1, N>(f, std::forward<T>(t), std::forward<decltype(next)>(next));
    }
}

template <sizetype I, sizetype N, class F, class T, class Init>
raze_always_inline constexpr decltype(auto) fold_right_impl(F& f, T&& t, Init&& init) {
    if constexpr (I + 1 == N) return invoke(f, adl_get<I>(std::forward<T>(t)), std::forward<Init>(init));
    else {
        decltype(auto) tail = fold_right_impl<I + 1, N>(f, std::forward<T>(t), std::forward<Init>(init));
        return invoke(f, adl_get<I>(std::forward<T>(t)), std::forward<decltype(tail)>(tail));
    }
}

template <sizetype I, sizetype N, class F, class T, class Init>
raze_always_inline constexpr decltype(auto) fold_right_index_impl(F& f, T&& t, Init&& init) {
    if constexpr (I + 1 == N) return invoke(f, index<I>, adl_get<I>(std::forward<T>(t)), std::forward<Init>(init));
    else {
        decltype(auto) tail = fold_right_index_impl<I + 1, N>(f, std::forward<T>(t), std::forward<Init>(init));
        return invoke(f, index<I>, adl_get<I>(std::forward<T>(t)), std::forward<decltype(tail)>(tail));
    }
}

template <sizetype B, sizetype E, class Op, class T>
raze_always_inline constexpr decltype(auto) tree_reduce(Op& op, T&& t) {
    constexpr sizetype len = E - B;

    if constexpr (len == 1) return adl_get<B>(std::forward<T>(t));
    else if constexpr (len == 2) return invoke(op, adl_get<B>(std::forward<T>(t)), adl_get<B + 1>(std::forward<T>(t)));
    else {
        constexpr sizetype mid = B + len / 2;
        return invoke(op, tree_reduce<B, mid>(op, std::forward<T>(t)),
            tree_reduce<mid, E>(op, std::forward<T>(t)));
    }
}

template <sizetype B, sizetype E, class F, class Op, class ... Ts>
raze_always_inline constexpr decltype(auto) tree_map_reduce(F& f, Op& op, Ts&& ... ts) {
    constexpr sizetype len = E - B;

    if constexpr (len == 1) return invoke(f, adl_get<B>(std::forward<Ts>(ts))...);
    else if constexpr (len == 2) {
        return invoke(op, invoke(f, adl_get<B>(std::forward<Ts>(ts))...),
            invoke(f, adl_get<B + 1>(std::forward<Ts>(ts))...));
    }
    else {
        constexpr sizetype mid = B + len / 2;
        return invoke(op, tree_map_reduce<B, mid>(f, op, std::forward<Ts>(ts)...),
            tree_map_reduce<mid, E>(f, op, std::forward<Ts>(ts)...));
    }
}
 
struct plus_op {
    template <class A, class B>
    raze_always_inline constexpr decltype(auto) operator()(A&& a, B&& b) const {
        return std::forward<A>(a) + std::forward<B>(b);
    }
};

struct multiplies_op {
    template <class A, class B>
    raze_always_inline constexpr decltype(auto) operator()(A&& a, B&& b) const {
        return std::forward<A>(a) * std::forward<B>(b);
    }
};

struct bit_and_op {
    template <class A, class B>
    raze_always_inline constexpr decltype(auto) operator()(A&& a, B&& b) const {
        return std::forward<A>(a) & std::forward<B>(b);
    }
};

struct bit_or_op {
    template <class A, class B>
    raze_always_inline constexpr decltype(auto) operator()(A&& a, B&& b) const {
        return std::forward<A>(a) | std::forward<B>(b);
    }
};

struct bit_xor_op {
    template <class A, class B>
    raze_always_inline constexpr decltype(auto) operator()(A&& a, B&& b) const {
        return std::forward<A>(a) ^ std::forward<B>(b);
    }
};

struct min_op {
    template <class A, class B>
    raze_always_inline constexpr auto operator()(const A& a, const B& b) const {
        return b < a ? b : a;
    }
};

struct max_op {
    template <class A, class B>
    raze_always_inline constexpr auto operator()(const A& a, const B& b) const {
        return a < b ? b : a;
    }
};

template <class F, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_left(F&& f, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return std::forward<Init>(init);
    else return fold_left_impl<0, size_v<T>>(f, std::forward<T>(t), std::forward<Init>(init));
}

template <class F, non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_left(F&& f, T&& t) {
    if constexpr (size_v<T> == 1) return adl_get<0>(std::forward<T>(t));
    else return fold_left_impl<1, size_v<T>>(f, std::forward<T>(t), adl_get<0>(std::forward<T>(t)));
}

template <class F, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_left_index(F&& f, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return std::forward<Init>(init);
    else return fold_left_index_impl<0, size_v<T>>(f, std::forward<T>(t), std::forward<Init>(init));
}

template <class F, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_right(F&& f, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return std::forward<Init>(init);
    else return fold_right_impl<0, size_v<T>>(f, std::forward<T>(t), std::forward<Init>(init));
}

template <class F, non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_right(F&& f, T&& t) {
    constexpr sizetype n = size_v<T>;
    if constexpr (n == 1) return adl_get<0>(std::forward<T>(t));
    else return fold_right_impl<0, n - 1>(f, std::forward<T>(t), adl_get<n - 1>(std::forward<T>(t)));
}

template <class F, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_right_index(F&& f, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return std::forward<Init>(init);
    else return fold_right_index_impl<0, size_v<T>>(f, std::forward<T>(t), std::forward<Init>(init));
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
