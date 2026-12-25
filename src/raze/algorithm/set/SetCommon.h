#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_SET_SETCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_SET_SETCOMMON_H_
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/memory/Memcpy.h>
#include <src/raze/algorithm/memory/Memmove.h>
#include <src/raze/vx/hw/configurable/bitwise/Not.h>
#include <src/raze/vx/hw/configurable/bitwise/Or.h>
#include <src/raze/vx/hw/configurable/compact/CompressStore.h>
#include <src/raze/vx/hw/configurable/compare/IsEqual.h>
#include <src/raze/vx/hw/configurable/compare/IsGreater.h>
#include <src/raze/vx/hw/configurable/compare/IsLess.h>
#include <src/raze/vx/hw/configurable/construct/Broadcast.h>
#include <src/raze/vx/hw/configurable/mask/AllOf.h>
#include <src/raze/vx/hw/configurable/mask/CountSet.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/configurable/shuffle/RotateLeft.h>
#include <src/raze/vx/hw/configurable/shuffle/Shuffle.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <bool IsGreater, class A, class B>
raze_always_inline constexpr auto set_cmp_lt(const A& a, const B& b) noexcept {
    if constexpr (IsGreater) return a > b;
    else return a < b;
}

template <class Source1, class Source2, class Comp, class Proj1, class Proj2>
consteval bool set_vectorizable_inputs() noexcept {
    using s1 = std::remove_cvref_t<Source1>;
    using s2 = std::remove_cvref_t<Source2>;
    using it1 = typename s1::iterator_type;
    using it2 = typename s2::iterator_type;
    using t1 = std::iter_value_t<typename s1::unchecked_iterator_type>;
    using t2 = std::iter_value_t<typename s2::unchecked_iterator_type>;
    return contiguous_source<s1> && contiguous_source<s2>
        && !traits::is_iterator_volatile_v<it1> && !traits::is_iterator_volatile_v<it2>
        && std::same_as<t1, t2> && vectorizable_value_type<t1>
        && meta::target_identity_like<traits::function_unwrapped<meta::unwrap_lazy_callable_t<Proj1>>>
        && meta::target_identity_like<traits::function_unwrapped<meta::unwrap_lazy_callable_t<Proj2>>>
        && (is_less_comparator<Comp, t1> || is_greater_comparator<Comp, t1>);
}

template <class Tag>
consteval auto set_allpairs_tag_helper() noexcept {
    using T = typename Tag::value_type;
    if constexpr (Tag::size() <= 8) return Tag{ ::raze::uninitialized };
    else return vx::simd<T, vx::resize_abi_t<vx::abi_t<Tag>, 8>>{ ::raze::uninitialized };
}

template <class Tag>
using set_allpairs_tag_t = std::remove_cvref_t<decltype(set_allpairs_tag_helper<Tag>())>;

template <bool IsGreater, class WorkTag, class T>
raze_always_inline bool set_is_strictly_monotone(const T* ptr, const WorkTag& v) noexcept {
    const auto next = vx::load<WorkTag>(ptr + 1);
    return vx::all_of(set_cmp_lt<IsGreater>(v, next));
}

template <class WorkTag>
raze_always_inline auto set_block_in_set(const WorkTag& va, WorkTag vb) noexcept {
    auto m = (va == vb);
    options::unroll_seq<WorkTag::size() - 1>([&](auto) raze_always_inline_lambda {
        vb = vx::rotate_left(vb, std::integral_constant<sizetype, 1>{});
        m = vx::bit_or(m, va == vb);
    });
    return m;
}

template <bool IsGreater, class T>
raze_always_inline void set_gallop_skip(const T*& ptr, const T* end, T target, sizetype w) noexcept {
    while (static_cast<sizetype>(end - ptr) > w && set_cmp_lt<IsGreater>(ptr[w - 1], target)) {
        sizetype step = w;
        while (static_cast<sizetype>(end - ptr) > step * 2 && set_cmp_lt<IsGreater>(ptr[step * 2 - 1], target))
            step *= 2;
        ptr += step;
    }
}

template <bool IsGreater, class T>
raze_always_inline void set_intersection_scalar_steps(
    const T*& p1, const T* e1, const T*& p2, const T* e2, T*& out, sizetype limit) noexcept
{
    for (sizetype s = 0; s < limit && p1 != e1 && p2 != e2; ++s) {
        if (set_cmp_lt<IsGreater>(*p1, *p2)) ++p1;
        else if (set_cmp_lt<IsGreater>(*p2, *p1)) ++p2;
        else { *out++ = *p1++; ++p2; }
    }
}

template <bool IsGreater, class T>
raze_always_inline void set_difference_scalar_steps(
    const T*& p1, const T* e1, const T*& p2, const T* e2, T*& out, sizetype limit) noexcept
{
    for (sizetype s = 0; s < limit && p1 != e1 && p2 != e2; ++s) {
        if (set_cmp_lt<IsGreater>(*p1, *p2)) *out++ = *p1++;
        else if (set_cmp_lt<IsGreater>(*p2, *p1)) ++p2;
        else { ++p1; ++p2; }
    }
}

template <bool IsGreater, class T>
raze_always_inline bool set_includes_scalar_steps(
    const T*& p1, const T* e1, const T*& p2, const T* e2, sizetype limit) noexcept
{
    for (sizetype s = 0; s < limit && p2 != e2; ++s) {
        if (p1 == e1 || set_cmp_lt<IsGreater>(*p2, *p1)) return false;
        if (!set_cmp_lt<IsGreater>(*p1, *p2)) ++p2;
        ++p1;
    }
    return true;
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
