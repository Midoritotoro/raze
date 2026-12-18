#pragma once

#include <src/raze/arch/TargetDispatchCore.h>
#include <array>
#include <atomic>
#include <bit>
#include <type_traits>
#include <utility>

namespace raze::algorithm {

template <class Ptr> struct mt_ptr_range { Ptr first; Ptr last; };
template <class Ptr> struct mt_ptr_dest  { Ptr out; };
template <class Ptr> struct mt_ptr_iter  { Ptr it; };
template <class Ptr> struct mt_subrange  { Ptr first; Ptr last; };
template <class T>   struct mt_optional  { T value{}; bool has_value = false; };

enum class mt_cmp_kind : u8 { eq, ne, lt, gt, le, ge };
template <mt_cmp_kind K, class T> struct mt_bound_cmp { T value; };

template <class T> struct is_mt_ptr_range_trait : std::false_type {};
template <class P> struct is_mt_ptr_range_trait<mt_ptr_range<P>> : std::true_type {};

template <class T> struct is_mt_ptr_dest_trait : std::false_type {};
template <class P> struct is_mt_ptr_dest_trait<mt_ptr_dest<P>> : std::true_type {};

template <class T> struct is_mt_ptr_iter_trait : std::false_type {};
template <class P> struct is_mt_ptr_iter_trait<mt_ptr_iter<P>> : std::true_type {};

template <class T> struct is_mt_subrange_trait : std::false_type {};
template <class P> struct is_mt_subrange_trait<mt_subrange<P>> : std::true_type {};

template <class T> struct is_mt_optional_trait : std::false_type {};
template <class V> struct is_mt_optional_trait<mt_optional<V>> : std::true_type {};

template <class T> struct is_mt_bound_cmp_trait : std::false_type {};
template <mt_cmp_kind K, class V> struct is_mt_bound_cmp_trait<mt_bound_cmp<K, V>> : std::true_type {};

// Second template parameter defers lookup until instantiation in target-independent code.
template <template <class> class AlgoTpl, class Dependent = void>
struct multitarget_invoker {
    static constexpr bool is_exported = false;
    static constexpr u32 extra_tiers = 0;
};

template <class F, class Dependent = void>
struct extract_algo_invoker {
    using type = void;
};

template <template <class> class AlgoTpl, class SupportsTraits, class Dependent>
struct extract_algo_invoker<AlgoTpl<SupportsTraits>, Dependent> {
    using type = multitarget_invoker<AlgoTpl, Dependent>;
};

template <class F, class Dependent = void>
using extract_algo_invoker_t = typename extract_algo_invoker<std::remove_cvref_t<F>, Dependent>::type;

#if defined(_WIN32)
constexpr inline sizetype __algo_reg_limit = sizeof(void*);

template <class T>
constexpr inline bool __algo_pass_by_value_v =
    sizeof(T) <= __algo_reg_limit &&
    std::has_single_bit(sizeof(T)) &&
    std::is_trivially_copyable_v<T>;
#else
constexpr inline sizetype __algo_reg_limit = 2 * sizeof(void*);

template <class T>
constexpr inline bool __algo_pass_by_value_v =
    sizeof(T) <= __algo_reg_limit &&
    std::is_trivially_copyable_v<T>;
#endif

template <class T>
using __algo_param_t = std::conditional_t<
    __algo_pass_by_value_v<std::remove_cvref_t<T>>,
    std::remove_cvref_t<T>,
    const std::remove_cvref_t<T>&>;

template <class TargetPolicy, class Value, u32 ExtraTiers = 0>
consteval std::array<bool, arch::dispatch_tier_count> make_tier_mask() noexcept {
    std::array<bool, arch::dispatch_tier_count> active{};
    arch::ISA prev = arch::ISA::None;
    bool has_any = false;

    for (int i = static_cast<int>(arch::dispatch_tier_count) - 1; i >= 0; --i) {
        const auto idx = static_cast<sizetype>(i);
        if (!vx_dispatch_detail::enabled_tiers[idx] && (((ExtraTiers >> idx) & 1u) == 0))
            continue;
        const arch::ISA resolved = TargetPolicy::template resolve_for_tier<Value>(arch::dispatch_tier_isas[idx]);
        if (!has_any || resolved != prev) {
            active[idx] = true;
            prev = resolved;
            has_any = true;
        }
    }
    return active;
}

template <class TargetPolicy, class Value, u32 ExtraTiers = 0>
struct tier_plan {
    static constexpr auto mask = make_tier_mask<TargetPolicy, Value, ExtraTiers>();

    static consteval sizetype lowest_tier() noexcept {
        for (int i = static_cast<int>(arch::dispatch_tier_count) - 1; i >= 0; --i)
            if (mask[static_cast<sizetype>(i)]) return static_cast<sizetype>(i);
        return arch::dispatch_tier_count - 1;
    }

    static consteval sizetype active_count() noexcept {
        sizetype n = 0;
        for (bool b : mask) n += static_cast<sizetype>(b);
        return n;
    }

    static consteval u32 allowed_tier_bits() noexcept {
        u32 bits = 0;
        for (sizetype i = 0; i < arch::dispatch_tier_count; ++i)
            if (mask[i]) bits |= (1u << i);
        return bits;
    }

    static constexpr arch::ISA lowest_tier_isa = arch::dispatch_tier_isas[lowest_tier()];
};

template <class Binder, class TargetPolicy, class Value, u32 ExtraTiers, class... ParamArgs>
struct multitarget_dispatcher {
    using Plan = tier_plan<TargetPolicy, Value, ExtraTiers>;
    static_assert(Plan::active_count() > 0);

    using FnPtr = decltype(
        Binder::template entry<static_cast<arch::dispatch_tier>(Plan::lowest_tier()), ParamArgs...>());
    static_assert(std::atomic<FnPtr>::is_always_lock_free);

    using Ret = std::invoke_result_t<FnPtr, __algo_param_t<ParamArgs>...>;

    template <sizetype I>
    static constexpr FnPtr entry_or_null() noexcept {
        if constexpr (Plan::mask[I])
            return Binder::template entry<static_cast<arch::dispatch_tier>(I), ParamArgs...>();
        else
            return nullptr;
    }

    template <sizetype... Is>
    static constexpr std::array<FnPtr, arch::dispatch_tier_count> make_table(
        std::index_sequence<Is...>) noexcept
    {
        return { entry_or_null<Is>()... };
    }

    raze_never_inline static Ret init_and_call(__algo_param_t<ParamArgs>... args) {
        static constexpr auto table = make_table(std::make_index_sequence<arch::dispatch_tier_count>{});
        const u32 hits = (::raze::arch::ProcessorFeatures::tier_mask() & Plan::allowed_tier_bits()) |
                         (1u << Plan::lowest_tier());
        FnPtr chosen = table[static_cast<sizetype>(std::countr_zero(hits))];
        ptr.store(chosen, std::memory_order_relaxed);
        return chosen(args...);
    }

    raze_always_inline static Ret invoke(__algo_param_t<ParamArgs>... args) {
        if constexpr (Plan::active_count() == 1) {
            return Binder::template entry<static_cast<arch::dispatch_tier>(Plan::lowest_tier()), ParamArgs...>()(args...);
        }
        else {
            return ptr.load(std::memory_order_relaxed)(args...);
        }
    }

    static inline std::atomic<FnPtr> ptr{ &init_and_call };
};

} // namespace raze::algorithm
