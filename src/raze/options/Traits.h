#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_TRAITS_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_TRAITS_H_
#include <src/raze/options/OptionKeys.h>
#include <src/raze/options/Callable.h>
#include <src/raze/utility/Assert.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/memory/AlignedOption.h>

__RAZE_OPTIONS_NAMESPACE_BEGIN

#if defined(RAZE_TARGET_NAMESPACE)
using namespace ::raze::options::__option_keys;
#endif

template <class Traits>
constexpr bool is_par() noexcept {
#if defined(RAZE_TARGET_NAMESPACE)
    return false;
#else
    using Raw = std::remove_cvref_t<unwrap_traits_t<Traits>>;
    return Raw::contains(par) || Raw::contains(pool_key) ||
           Raw::contains(threads_key) || Raw::contains(grain_size_key);
#endif
}

template <template <class> class F, class Traits>
struct supports_traits {
    using traits_type = Traits;

    raze_always_inline constexpr Traits traits() const {
        return _traits;
    }

    constexpr supports_traits() = default;
    constexpr explicit supports_traits(Traits trs):
        _traits(trs)
    {}

    template <class Settings>
    raze_always_inline constexpr auto operator[](::raze::options::traits_t<Settings> tr) const {
        auto merged = ::raze::options::merge(tr, _traits);
        auto sum = ::raze::options::traits_t<decltype(merged)>(merged);
        static_assert(!::raze::options::is_dense<decltype(sum)>() || !::raze::options::is_sparse<decltype(sum)>(),
            "raze::options::dense and raze::options::sparse are mutually exclusive.");
        static_assert(!decltype(sum)::contains(::raze::options::associative) || !::raze::options::is_strict<decltype(sum)>(),
            "raze::options::associative and raze::options::strict are mutually exclusive.");

        using ReboundType = supports_traits<F, decltype(sum)>;
        return F<ReboundType>(ReboundType(sum));
    }

    template <::raze::options::concepts::option Trait>
    raze_always_inline constexpr auto operator[](Trait tr) const {
        return operator[](::raze::options::traits_t<::raze::options::settings<Trait>>(tr));
    }

    using __default_prefetch_opt_t = ::raze::options::option<
        ::raze::options::prefetch_key_t,
        std::integral_constant<sizetype, ::raze::options::default_prefetch_distance>>;

    raze_always_inline constexpr auto operator[](__default_prefetch_opt_t(*)() noexcept) const {
        return operator[](__default_prefetch_opt_t{});
    }

    template <class OptFn>
        requires (!::raze::options::concepts::option<OptFn> &&
                  requires(OptFn fn) { { fn() } -> ::raze::options::concepts::option; })
    raze_always_inline constexpr auto operator[](OptFn fn) const {
        using Opt = std::remove_cvref_t<decltype(fn())>;
        if constexpr (::raze::options::concepts::stateless_option<Opt>)
            return operator[](Opt{});
        else
            return operator[](fn());
    }
private:
    raze_no_unique_address Traits _traits;
};

template <template <class> class F>
static inline constexpr auto function_with_traits = F<supports_traits<F, decltype(no_traits)>>();

template <template <class> class F, class Settings>
raze_nodiscard constexpr raze_always_inline auto rebind_algo(const traits_t<Settings>& tr) noexcept {
    using ReboundType = supports_traits<F, traits_t<Settings>>;
    return F<ReboundType>(ReboundType(tr));
}

template <vx::simd_type V, sizetype N>
constexpr inline auto aligned_for = []() consteval {
    constexpr sizetype data_bytes = V::size() * sizeof(typename V::value_type);
    if constexpr (N >= alignof(V) && (data_bytes % alignof(V) == 0)) return vx::aligned;
    else return options<>{};
}();

template <class Traits, sizetype Arity>
struct alignments {
    using pack_type = alignment_pack_of<Traits>;

    static constexpr sizetype arity = Arity;

    static_assert(pack_type::count == 1 || pack_type::count == Arity,
        "raze::options::aligned<Ns...>: argument count must be 1 or match the number of ranges.");

    template <sizetype Index> requires (Index < Arity)
    static constexpr sizetype get = pack_type::template at<Index>();

    template <sizetype Index, class V>
        requires (Index < Arity && (vx::simd_type<V> || vx::vla_tag_type<V>))
    static consteval auto compute_policy_for() noexcept {
        if constexpr (vx::vla_tag_type<V>) {
            if constexpr (get<Index> >= 16) return vx::aligned;
            else return options<>{};
        }
        else {
            return aligned_for<V, get<Index>>;
        }
    }

    template <sizetype Index, class V>
        requires (Index < Arity && (vx::simd_type<V> || vx::vla_tag_type<V>))
    static constexpr auto policy_for = compute_policy_for<Index, V>();

    template <sizetype Index, class T>
    raze_nodiscard static raze_always_inline constexpr T* assume(T* ptr) noexcept
        requires (Index < Arity)
    {
        if constexpr (get<Index> > alignof(T)) return std::assume_aligned<get<Index>>(ptr);
        else return ptr;
    }

    template <sizetype Index, class Arg>
    static raze_always_inline constexpr void verify(const Arg& arg) noexcept
        requires (Index < Arity)
    {
        if (!std::is_constant_evaluated()) {
            if constexpr (get<Index> > 1) {
                if (!is_empty_arg(arg))
                    verify_one<Index>(arg);
            }
        }
    }

    template <class... Args>
    static raze_always_inline constexpr void verify(const Args&... args) noexcept
        requires (sizeof...(Args) == Arity)
    {
        if (!std::is_constant_evaluated()) {
            if constexpr (!pack_type::is_unaligned()) {
                if ((is_empty_arg(args) || ...))
                    return;

                [&]<sizetype... Is>(std::index_sequence<Is...>) {
                    (verify_one<Is>(args), ...);
                }(std::make_index_sequence<Arity>{});
            }
        }
    }

private:
    template <class Arg>
    static raze_always_inline constexpr bool is_empty_arg(const Arg& arg) noexcept {
        using Raw = std::remove_cvref_t<Arg>;
        if constexpr (requires { typename Raw::unchecked_iterator_type; { arg.empty() } -> std::convertible_to<bool>; }) {
            if constexpr (std::forward_iterator<typename Raw::unchecked_iterator_type>)
                return arg.empty();
            else
                return false;
        }
        else if constexpr (std::ranges::forward_range<Raw> && requires { { arg.empty() } -> std::convertible_to<bool>; }) {
            return arg.empty();
        }
        else {
            return false;
        }
    }

    template <sizetype Index, class T>
    static raze_always_inline void verify_ptr(const T* ptr) noexcept {
        if constexpr (get<Index> > 1)
            raze_debug_assert(reinterpret_cast<std::uintptr_t>(ptr) % get<Index> == 0);
    }

    template <sizetype Index, class Arg>
    static raze_always_inline void verify_one(const Arg& arg) noexcept {
        if constexpr (get<Index> > 1) {
            if constexpr (std::is_pointer_v<Arg>) {
                verify_ptr<Index>(arg);
            }
            else if constexpr (std::contiguous_iterator<Arg>) {
                verify_ptr<Index>(std::to_address(arg));
            }
            else if constexpr (requires { std::remove_cvref_t<Arg>::to_raw_range(arg.ubegin(), arg.uend()); }) {
                verify_ptr<Index>(std::remove_cvref_t<Arg>::to_raw_range(arg.ubegin(), arg.uend()).first);
            }
            else if constexpr (requires { arg.ubegin(); }) {
                if constexpr (std::contiguous_iterator<std::remove_cvref_t<decltype(arg.ubegin())>>)
                    verify_ptr<Index>(std::to_address(arg.ubegin()));
            }
        }
    }
};

__RAZE_OPTIONS_NAMESPACE_END
#endif
