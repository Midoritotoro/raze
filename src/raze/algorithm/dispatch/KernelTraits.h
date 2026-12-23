#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_KERNELTRAITS_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_DISPATCH_KERNELTRAITS_H_
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/vx/Concepts.h>
#include <raze/vx/DynamicSimd.h>
#include <iterator>
#include <type_traits>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Kernel>
raze_always_inline constexpr decltype(auto) kernel_result(Kernel& work) {
#if defined(RAZE_TARGET_NAMESPACE)
    if constexpr (requires { work.mt_result(); }) return work.mt_result();
    else
#endif
    return work.result();
}

template <class Kernel>
raze_always_inline constexpr decltype(auto) kernel_default_result(Kernel& work) {
#if defined(RAZE_TARGET_NAMESPACE)
    if constexpr (requires { work.mt_default_result(); }) return work.mt_default_result();
    else
#endif
    return work.default_result();
}

template <class Kernel>
raze_always_inline constexpr decltype(auto) finish_kernel(Kernel& work) {
    if constexpr (requires { work.result(); }) return algorithm::kernel_result(work);
}

template <class K>
consteval auto deduce_expected_kernel_ret() {
    if constexpr (requires(K& w) { w.result(); }) return std::type_identity<decltype(std::declval<K&>().result())>{};
    else return std::type_identity<void>{};
}

template <class Kernel>
consteval sizetype parallel_elem_size() noexcept {
    if constexpr (requires { typename Kernel::unchecked_iterator_type; })
        return sizeof(std::iter_value_t<typename Kernel::unchecked_iterator_type>);
    else if constexpr (requires { typename Kernel::unchecked_iterator1_type; })
        return sizeof(std::iter_value_t<typename Kernel::unchecked_iterator1_type>);
    else return sizeof(typename Kernel::vector_value_type);
}

template <class F, class... Args>
raze_always_inline constexpr auto make_kernel(Args&&... args) {
#if defined(raze_cpp_clang) && raze_cpp_clang < 1800
    if constexpr (requires { typename F::kernel(std::forward<Args>(args)...); })
        return typename F::kernel(std::forward<Args>(args)...);
    else if constexpr (requires { typename F::template kernel<Args...>(std::forward<Args>(args)...); })
        return typename F::template kernel<Args...>(std::forward<Args>(args)...);
    else return typename F::template kernel<std::remove_cvref_t<Args>...>(std::forward<Args>(args)...);
#else
    return typename F::kernel(std::forward<Args>(args)...);
#endif
}

template <class Tag>
raze_nodiscard raze_always_inline constexpr auto make_tag_arg() noexcept {
    if constexpr (vx::vla_tag_type<Tag>) return Tag{};
    else return Tag{ ::raze::uninitialized };
}

template <class T>
concept vectorizable_tag = !std::same_as<T, vx::scalar_tag> && vx::simd_type<T>;

template <class T>
concept predicated_vector_tag = vectorizable_tag<T> || vx::vla_tag_type<T>;

template <class Proj, class It, class VecVal>
concept same_width_proj = sizeof(std::decay_t<std::invoke_result_t<Proj&, std::iter_reference_t<It>>>) == sizeof(VecVal);

template <class Tag, class Proj, class It, class VecVal>
concept vla_same_width_tag = !vx::vla_tag_type<Tag> || same_width_proj<Proj, It, VecVal>;

template <class T>
concept scalar_tag = std::same_as<T, vx::scalar_tag>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
