#ifndef RAZE_GUARD_SRC_RAZE_VX_VLAREF_H_
#define RAZE_GUARD_SRC_RAZE_VX_VLAREF_H_
#include <raze/vx/Algorithm.h>

__RAZE_VX_NAMESPACE_BEGIN

template <vla_simd_type V>
struct vla_ref {
    using __raze_vla_ref_tag = void;
    using value_type = vla_value_type_t<V>;

    V& _raw;
#if __RAZE_RVV_VLA_ACTIVE
    vla_pred<value_type, vla_lmul_v<V>> _pg;

    template <class PredT, sizetype PredLmul>
        requires (sizeof(PredT) == sizeof(value_type))
    raze_always_inline explicit vla_ref(V& raw, const vla_pred<PredT, PredLmul>& pg) noexcept
        : _raw(raw), _pg{ static_cast<decltype(_pg.vl)>(pg.vl) }
    {}
#else
    template <class Pred>
    raze_always_inline explicit vla_ref(V& raw, const Pred&) noexcept
        : _raw(raw)
    {}
#endif

    raze_always_inline operator V() const noexcept {
        return _raw;
    }

    raze_always_inline vla_ref& operator=(V other) noexcept {
        _raw = other;
        return *this;
    }

    raze_always_inline vla_ref& operator=(const vla_ref& other) noexcept {
        _raw = other._raw;
        return *this;
    }

    template <arithmetic_type S>
        requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_always_inline vla_ref& operator=(S s) noexcept {
#if __RAZE_RVV_VLA_ACTIVE
        _raw = broadcast_<target_isa(), V>(arch_tag<target_isa()>, static_cast<value_type>(s), static_cast<std::size_t>(_pg.vl));
#else
        _raw = broadcast_<target_isa(), V>(arch_tag<target_isa()>, static_cast<value_type>(s));
#endif
        return *this;
    }

    template <class Op, class... Args>
    raze_nodiscard raze_always_inline auto _apply(Op op, Args&&... args) const noexcept {
#if __RAZE_RVV_VLA_ACTIVE
        return op[_pg](std::forward<Args>(args)...);
#else
        return op(std::forward<Args>(args)...);
#endif
    }

    raze_always_inline vla_ref& operator+=(const vla_ref& y) noexcept { _raw = _apply(vx::add, _raw, y._raw); return *this; }
    raze_always_inline vla_ref& operator+=(V y) noexcept { _raw = _apply(vx::add, _raw, y); return *this; }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_always_inline vla_ref& operator+=(S s) noexcept { _raw = _apply(vx::add, _raw, static_cast<value_type>(s)); return *this; }

    raze_always_inline vla_ref& operator-=(const vla_ref& y) noexcept { _raw = _apply(vx::sub, _raw, y._raw); return *this; }
    raze_always_inline vla_ref& operator-=(V y) noexcept { _raw = _apply(vx::sub, _raw, y); return *this; }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_always_inline vla_ref& operator-=(S s) noexcept { _raw = _apply(vx::sub, _raw, static_cast<value_type>(s)); return *this; }

    raze_always_inline vla_ref& operator*=(const vla_ref& y) noexcept { _raw = _apply(vx::mul, _raw, y._raw); return *this; }
    raze_always_inline vla_ref& operator*=(V y) noexcept { _raw = _apply(vx::mul, _raw, y); return *this; }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_always_inline vla_ref& operator*=(S s) noexcept { _raw = _apply(vx::mul, _raw, static_cast<value_type>(s)); return *this; }

    raze_always_inline vla_ref& operator/=(const vla_ref& y) noexcept { _raw = _apply(vx::div, _raw, y._raw); return *this; }
    raze_always_inline vla_ref& operator/=(V y) noexcept { _raw = _apply(vx::div, _raw, y); return *this; }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_always_inline vla_ref& operator/=(S s) noexcept { _raw = _apply(vx::div, _raw, static_cast<value_type>(s)); return *this; }

    raze_always_inline vla_ref& operator%=(const vla_ref& y) noexcept requires vla_integral_simd_type<V> { _raw = _apply(vx::rem, _raw, y._raw); return *this; }
    raze_always_inline vla_ref& operator%=(V y) noexcept requires vla_integral_simd_type<V> { _raw = _apply(vx::rem, _raw, y); return *this; }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_always_inline vla_ref& operator%=(S s) noexcept { _raw = _apply(vx::rem, _raw, static_cast<value_type>(s)); return *this; }

    raze_always_inline vla_ref& operator&=(const vla_ref& y) noexcept requires vla_integral_simd_type<V> { _raw = _apply(vx::bit_and, _raw, y._raw); return *this; }
    raze_always_inline vla_ref& operator&=(V y) noexcept requires vla_integral_simd_type<V> { _raw = _apply(vx::bit_and, _raw, y); return *this; }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_always_inline vla_ref& operator&=(S s) noexcept { _raw = _apply(vx::bit_and, _raw, static_cast<value_type>(s)); return *this; }

    raze_always_inline vla_ref& operator|=(const vla_ref& y) noexcept requires vla_integral_simd_type<V> { _raw = _apply(vx::bit_or, _raw, y._raw); return *this; }
    raze_always_inline vla_ref& operator|=(V y) noexcept requires vla_integral_simd_type<V> { _raw = _apply(vx::bit_or, _raw, y); return *this; }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_always_inline vla_ref& operator|=(S s) noexcept { _raw = _apply(vx::bit_or, _raw, static_cast<value_type>(s)); return *this; }

    raze_always_inline vla_ref& operator^=(const vla_ref& y) noexcept requires vla_integral_simd_type<V> { _raw = _apply(vx::bit_xor, _raw, y._raw); return *this; }
    raze_always_inline vla_ref& operator^=(V y) noexcept requires vla_integral_simd_type<V> { _raw = _apply(vx::bit_xor, _raw, y); return *this; }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_always_inline vla_ref& operator^=(S s) noexcept { _raw = _apply(vx::bit_xor, _raw, static_cast<value_type>(s)); return *this; }

    template <std::integral Int> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<Int>, bool>)
    raze_always_inline vla_ref& operator<<=(Int s) noexcept { _raw = _apply(vx::bit_shl, _raw, static_cast<u32>(s)); return *this; }

    template <std::integral Int> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<Int>, bool>)
    raze_always_inline vla_ref& operator>>=(Int s) noexcept { _raw = _apply(vx::bit_shr, _raw, static_cast<u32>(s)); return *this; }

    raze_nodiscard raze_always_inline V operator+() const noexcept { return _raw; }
    raze_nodiscard raze_always_inline V operator-() const noexcept { return _apply(vx::neg, _raw); }
    raze_nodiscard raze_always_inline V operator~() const noexcept requires vla_integral_simd_type<V> { return _apply(vx::bit_not, _raw); }

    raze_nodiscard friend raze_always_inline V operator+(const vla_ref& a, const vla_ref& b) noexcept { return a._apply(vx::add, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline V operator+(const vla_ref& a, V b) noexcept { return a._apply(vx::add, a._raw, b); }
    raze_nodiscard friend raze_always_inline V operator+(V a, const vla_ref& b) noexcept { return b._apply(vx::add, a, b._raw); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator+(const vla_ref& a, S b) noexcept { return a._apply(vx::add, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator+(S a, const vla_ref& b) noexcept { return b._apply(vx::add, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline V operator-(const vla_ref& a, const vla_ref& b) noexcept { return a._apply(vx::sub, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline V operator-(const vla_ref& a, V b) noexcept { return a._apply(vx::sub, a._raw, b); }
    raze_nodiscard friend raze_always_inline V operator-(V a, const vla_ref& b) noexcept { return b._apply(vx::sub, a, b._raw); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator-(const vla_ref& a, S b) noexcept { return a._apply(vx::sub, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator-(S a, const vla_ref& b) noexcept { return b._apply(vx::sub, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline V operator*(const vla_ref& a, const vla_ref& b) noexcept { return a._apply(vx::mul, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline V operator*(const vla_ref& a, V b) noexcept { return a._apply(vx::mul, a._raw, b); }
    raze_nodiscard friend raze_always_inline V operator*(V a, const vla_ref& b) noexcept { return b._apply(vx::mul, a, b._raw); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator*(const vla_ref& a, S b) noexcept { return a._apply(vx::mul, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator*(S a, const vla_ref& b) noexcept { return b._apply(vx::mul, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline V operator/(const vla_ref& a, const vla_ref& b) noexcept { return a._apply(vx::div, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline V operator/(const vla_ref& a, V b) noexcept { return a._apply(vx::div, a._raw, b); }
    raze_nodiscard friend raze_always_inline V operator/(V a, const vla_ref& b) noexcept { return b._apply(vx::div, a, b._raw); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator/(const vla_ref& a, S b) noexcept { return a._apply(vx::div, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator/(S a, const vla_ref& b) noexcept { return b._apply(vx::div, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline V operator%(const vla_ref& a, const vla_ref& b) noexcept requires vla_integral_simd_type<V> { return a._apply(vx::rem, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline V operator%(const vla_ref& a, V b) noexcept requires vla_integral_simd_type<V> { return a._apply(vx::rem, a._raw, b); }
    raze_nodiscard friend raze_always_inline V operator%(V a, const vla_ref& b) noexcept requires vla_integral_simd_type<V> { return b._apply(vx::rem, a, b._raw); }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator%(const vla_ref& a, S b) noexcept { return a._apply(vx::rem, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator%(S a, const vla_ref& b) noexcept { return b._apply(vx::rem, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline V operator&(const vla_ref& a, const vla_ref& b) noexcept requires vla_integral_simd_type<V> { return a._apply(vx::bit_and, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline V operator&(const vla_ref& a, V b) noexcept requires vla_integral_simd_type<V> { return a._apply(vx::bit_and, a._raw, b); }
    raze_nodiscard friend raze_always_inline V operator&(V a, const vla_ref& b) noexcept requires vla_integral_simd_type<V> { return b._apply(vx::bit_and, a, b._raw); }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator&(const vla_ref& a, S b) noexcept { return a._apply(vx::bit_and, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator&(S a, const vla_ref& b) noexcept { return b._apply(vx::bit_and, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline V operator|(const vla_ref& a, const vla_ref& b) noexcept requires vla_integral_simd_type<V> { return a._apply(vx::bit_or, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline V operator|(const vla_ref& a, V b) noexcept requires vla_integral_simd_type<V> { return a._apply(vx::bit_or, a._raw, b); }
    raze_nodiscard friend raze_always_inline V operator|(V a, const vla_ref& b) noexcept requires vla_integral_simd_type<V> { return b._apply(vx::bit_or, a, b._raw); }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator|(const vla_ref& a, S b) noexcept { return a._apply(vx::bit_or, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator|(S a, const vla_ref& b) noexcept { return b._apply(vx::bit_or, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline V operator^(const vla_ref& a, const vla_ref& b) noexcept requires vla_integral_simd_type<V> { return a._apply(vx::bit_xor, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline V operator^(const vla_ref& a, V b) noexcept requires vla_integral_simd_type<V> { return a._apply(vx::bit_xor, a._raw, b); }
    raze_nodiscard friend raze_always_inline V operator^(V a, const vla_ref& b) noexcept requires vla_integral_simd_type<V> { return b._apply(vx::bit_xor, a, b._raw); }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator^(const vla_ref& a, S b) noexcept { return a._apply(vx::bit_xor, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline V operator^(S a, const vla_ref& b) noexcept { return b._apply(vx::bit_xor, static_cast<value_type>(a), b._raw); }

    template <std::integral Int> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<Int>, bool>)
    raze_nodiscard friend raze_always_inline V operator<<(const vla_ref& a, Int s) noexcept { return a._apply(vx::bit_shl, a._raw, static_cast<u32>(s)); }

    template <std::integral Int> requires (vla_integral_simd_type<V> && !std::same_as<std::remove_cvref_t<Int>, bool>)
    raze_nodiscard friend raze_always_inline V operator>>(const vla_ref& a, Int s) noexcept { return a._apply(vx::bit_shr, a._raw, static_cast<u32>(s)); }

    raze_nodiscard friend raze_always_inline auto operator==(const vla_ref& a, const vla_ref& b) noexcept { return a._apply(vx::is_equal, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline auto operator==(const vla_ref& a, V b) noexcept { return a._apply(vx::is_equal, a._raw, b); }
    raze_nodiscard friend raze_always_inline auto operator==(V a, const vla_ref& b) noexcept { return b._apply(vx::is_equal, a, b._raw); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator==(const vla_ref& a, S b) noexcept { return a._apply(vx::is_equal, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator==(S a, const vla_ref& b) noexcept { return b._apply(vx::is_equal, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline auto operator!=(const vla_ref& a, const vla_ref& b) noexcept { return a._apply(vx::is_not_equal, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline auto operator!=(const vla_ref& a, V b) noexcept { return a._apply(vx::is_not_equal, a._raw, b); }
    raze_nodiscard friend raze_always_inline auto operator!=(V a, const vla_ref& b) noexcept { return b._apply(vx::is_not_equal, a, b._raw); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator!=(const vla_ref& a, S b) noexcept { return a._apply(vx::is_not_equal, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator!=(S a, const vla_ref& b) noexcept { return b._apply(vx::is_not_equal, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline auto operator<(const vla_ref& a, const vla_ref& b) noexcept { return a._apply(vx::is_less, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline auto operator<(const vla_ref& a, V b) noexcept { return a._apply(vx::is_less, a._raw, b); }
    raze_nodiscard friend raze_always_inline auto operator<(V a, const vla_ref& b) noexcept { return b._apply(vx::is_less, a, b._raw); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator<(const vla_ref& a, S b) noexcept { return a._apply(vx::is_less, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator<(S a, const vla_ref& b) noexcept { return b._apply(vx::is_less, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline auto operator<=(const vla_ref& a, const vla_ref& b) noexcept { return a._apply(vx::is_less_equal, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline auto operator<=(const vla_ref& a, V b) noexcept { return a._apply(vx::is_less_equal, a._raw, b); }
    raze_nodiscard friend raze_always_inline auto operator<=(V a, const vla_ref& b) noexcept { return b._apply(vx::is_less_equal, a, b._raw); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator<=(const vla_ref& a, S b) noexcept { return a._apply(vx::is_less_equal, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator<=(S a, const vla_ref& b) noexcept { return b._apply(vx::is_less_equal, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline auto operator>(const vla_ref& a, const vla_ref& b) noexcept { return a._apply(vx::is_greater, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline auto operator>(const vla_ref& a, V b) noexcept { return a._apply(vx::is_greater, a._raw, b); }
    raze_nodiscard friend raze_always_inline auto operator>(V a, const vla_ref& b) noexcept { return b._apply(vx::is_greater, a, b._raw); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator>(const vla_ref& a, S b) noexcept { return a._apply(vx::is_greater, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator>(S a, const vla_ref& b) noexcept { return b._apply(vx::is_greater, static_cast<value_type>(a), b._raw); }

    raze_nodiscard friend raze_always_inline auto operator>=(const vla_ref& a, const vla_ref& b) noexcept { return a._apply(vx::is_greater_equal, a._raw, b._raw); }
    raze_nodiscard friend raze_always_inline auto operator>=(const vla_ref& a, V b) noexcept { return a._apply(vx::is_greater_equal, a._raw, b); }
    raze_nodiscard friend raze_always_inline auto operator>=(V a, const vla_ref& b) noexcept { return b._apply(vx::is_greater_equal, a, b._raw); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator>=(const vla_ref& a, S b) noexcept { return a._apply(vx::is_greater_equal, a._raw, static_cast<value_type>(b)); }
    template <arithmetic_type S> requires (!std::same_as<std::remove_cvref_t<S>, bool>)
    raze_nodiscard friend raze_always_inline auto operator>=(S a, const vla_ref& b) noexcept { return b._apply(vx::is_greater_equal, static_cast<value_type>(a), b._raw); }
};

template <bool Enable = true, class V, class Pred>
raze_nodiscard raze_always_inline decltype(auto) vla_wrap(V& v, const Pred& pg) noexcept {
    if constexpr (Enable && vla_simd_type<V>)
        return vla_ref<V>{ v, pg };
    else
        return (v);
}

__RAZE_VX_NAMESPACE_END
#endif
