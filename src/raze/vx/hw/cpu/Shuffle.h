#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_SHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_SHUFFLE_H_
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <src/raze/vx/hw/cpu/Memory.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> generic_shuffle_(cpu_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype N = V::size();

    alignas(64) T src[N]{};
    alignas(64) T dst[N]{};

    for (sizetype i = 0; i < N; ++i)
        src[i] = x[i];

    constexpr auto pat = Pattern::template to_array<sizetype>();
    for (sizetype i = 0; i < N; ++i) {
        const sizetype idx = pat[i];
        dst[i] = (idx < N) ? src[idx] : T(0);
    }

    V r;
    for (sizetype i = 0; i < N; ++i)
        r[static_cast<i32>(i)] = dst[i];
    return r;
}

template <simd_type V, index_simd_type Index>
raze_nodiscard raze_always_inline V generic_shuffle_(cpu_tag, const V& x, const Index& idx) noexcept
    requires (index_type_for<Index, V>)
{
    constexpr sizetype N = V::size();
    V r;
    for (sizetype i = 0; i < N; ++i) {
        const auto lane = idx[static_cast<i32>(i)];
        r[static_cast<i32>(i)] = (lane < N) ? x[static_cast<i32>(lane)] : typename V::value_type(0);
    }
    return r;
}

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> reverse_(cpu_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept {
    using V = pattern_vector_t<Pattern>;
    constexpr sizetype N = V::size();
    V r;
    for (sizetype i = 0; i < N; ++i)
        r[static_cast<i32>(i)] = x[static_cast<i32>(N - 1 - i)];
    return r;
}

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> splat_(cpu_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype idx = Pattern::template at<0>();
    if constexpr (idx >= V::size())
        return V(T(0));
    else
        return V(x[static_cast<i32>(idx)]);
}

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> shuffle_(cpu_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    if constexpr (is_reverse(p)) return reverse_(cpu_tag{}, x, p);
    else if constexpr (is_splat(p)) return splat_(cpu_tag{}, x, p);
    else return generic_shuffle_(cpu_tag{}, x, p);
}

template <simd_type V, index_simd_type Index>
raze_nodiscard raze_always_inline V shuffle_(cpu_tag, const V& x, const Index& idx) noexcept
    requires (index_type_for<Index, V>)
{
    return generic_shuffle_(cpu_tag{}, x, idx);
}

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> slide_left_(cpu_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype N = V::size();
    constexpr sizetype sh = get_slide_left_shift(p) == shuffle_zero ? p.size() : get_slide_left_shift(p);
    if constexpr (sh == 0) return x;
    else if constexpr (sh >= N) return V(T(0));
    else {
        V r;
        for (sizetype i = 0; i < N; ++i)
            r[static_cast<i32>(i)] = (i + sh < N) ? x[static_cast<i32>(i + sh)] : T(0);
        return r;
    }
}

template <simd_type V>
raze_nodiscard raze_always_inline V slide_left_(cpu_tag, const V& x, i32 shift) noexcept {
    using T = typename V::value_type;
    constexpr sizetype N = V::size();
    if (shift <= 0) return x;
    if (static_cast<sizetype>(shift) >= N) return V(T(0));
    V r;
    for (sizetype i = 0; i < N; ++i)
        r[static_cast<i32>(i)] = (i + static_cast<sizetype>(shift) < N) ? x[static_cast<i32>(i + shift)] : T(0);
    return r;
}

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> slide_right_(cpu_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype N = V::size();
    constexpr sizetype sh = get_slide_right_shift(p) == shuffle_zero ? p.size() : get_slide_right_shift(p);
    if constexpr (sh == 0) return x;
    else if constexpr (sh >= N) return V(T(0));
    else {
        V r;
        for (sizetype i = 0; i < N; ++i)
            r[static_cast<i32>(i)] = (i >= sh) ? x[static_cast<i32>(i - sh)] : T(0);
        return r;
    }
}

template <simd_type V>
raze_nodiscard raze_always_inline V slide_right_(cpu_tag, const V& x, i32 shift) noexcept {
    using T = typename V::value_type;
    constexpr sizetype N = V::size();
    if (shift <= 0) return x;
    if (static_cast<sizetype>(shift) >= N) return V(T(0));
    V r;
    for (sizetype i = 0; i < N; ++i)
        r[static_cast<i32>(i)] = (i >= static_cast<sizetype>(shift)) ? x[static_cast<i32>(i - shift)] : T(0);
    return r;
}

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> rotate_left_(cpu_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    constexpr sizetype sh = get_rotate_left_shift(p);
    return rotate_left_(cpu_tag{}, x, std::integral_constant<sizetype, sh>{});
}

template <simd_type V, sizetype Shift>
raze_nodiscard raze_always_inline V rotate_left_(cpu_tag, const V& x, std::integral_constant<sizetype, Shift>) noexcept {
    constexpr sizetype N = V::size();
    constexpr sizetype sh = Shift % N;
    V r;
    for (sizetype i = 0; i < N; ++i)
        r[static_cast<i32>(i)] = x[static_cast<i32>((i + sh) % N)];
    return r;
}

template <simd_type V>
raze_nodiscard raze_always_inline V rotate_left_(cpu_tag, const V& x, i32 shift) noexcept {
    constexpr sizetype N = V::size();
    const sizetype sh = static_cast<sizetype>(shift) % N;
    V r;
    for (sizetype i = 0; i < N; ++i)
        r[static_cast<i32>(i)] = x[static_cast<i32>((i + sh) % N)];
    return r;
}

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> rotate_right_(cpu_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    constexpr sizetype sh = get_rotate_right_shift(p);
    return rotate_right_(cpu_tag{}, x, std::integral_constant<sizetype, sh>{});
}

template <simd_type V, sizetype Shift>
raze_nodiscard raze_always_inline V rotate_right_(cpu_tag, const V& x, std::integral_constant<sizetype, Shift>) noexcept {
    constexpr sizetype N = V::size();
    constexpr sizetype sh = Shift % N;
    V r;
    for (sizetype i = 0; i < N; ++i)
        r[static_cast<i32>(i)] = x[static_cast<i32>((i + N - sh) % N)];
    return r;
}

template <simd_type V>
raze_nodiscard raze_always_inline V rotate_right_(cpu_tag, const V& x, i32 shift) noexcept {
    constexpr sizetype N = V::size();
    const sizetype sh = static_cast<sizetype>(shift) % N;
    V r;
    for (sizetype i = 0; i < N; ++i)
        r[static_cast<i32>(i)] = x[static_cast<i32>((i + N - sh) % N)];
    return r;
}

template <simd_type V, sizetype Slide>
raze_nodiscard raze_always_inline V slide_right_merge_(cpu_tag, const V& x, const V& y, std::integral_constant<sizetype, Slide>) noexcept {
    constexpr sizetype N = V::size();
    V r;
    for (sizetype i = 0; i < N; ++i) {
        const sizetype pos = i + (N - Slide);
        r[static_cast<i32>(i)] = (pos < N) ? y[static_cast<i32>(pos)] : x[static_cast<i32>(pos - N)];
    }
    return r;
}

template <simd_type V>
raze_nodiscard raze_always_inline V slide_right_merge_(cpu_tag, const V& x, const V& y, i32 sh) noexcept {
    constexpr sizetype N = V::size();
    V r;
    for (sizetype i = 0; i < N; ++i) {
        const sizetype pos = i + (N - static_cast<sizetype>(sh));
        r[static_cast<i32>(i)] = (pos < N) ? y[static_cast<i32>(pos)] : x[static_cast<i32>(pos - N)];
    }
    return r;
}

template <simd_type V, sizetype Slide>
raze_nodiscard raze_always_inline V slide_left_merge_(cpu_tag, const V& x, const V& y, std::integral_constant<sizetype, Slide>) noexcept {
    return slide_right_merge_(cpu_tag{}, y, x, std::integral_constant<sizetype, V::size() - Slide>{});
}

template <simd_type V>
raze_nodiscard raze_always_inline V slide_left_merge_(cpu_tag, const V& x, const V& y, i32 sh) noexcept {
    return slide_right_merge_(cpu_tag{}, y, x, static_cast<i32>(V::size()) - sh);
}

__RAZE_VX_NAMESPACE_END
#endif
