#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_INCLUDE_RAZE_VX_SIMD_H_)
#    define RAZE_P10_INCLUDE_RAZE_VX_SIMD_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_INCLUDE_RAZE_VX_SIMD_H_)
#    define RAZE_P20_INCLUDE_RAZE_VX_SIMD_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_INCLUDE_RAZE_VX_SIMD_H_)
#    define RAZE_P30_INCLUDE_RAZE_VX_SIMD_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_INCLUDE_RAZE_VX_SIMD_H_)
#    define RAZE_P40_INCLUDE_RAZE_VX_SIMD_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_INCLUDE_RAZE_VX_SIMD_H_)
#    define RAZE_P50_INCLUDE_RAZE_VX_SIMD_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_INCLUDE_RAZE_VX_SIMD_H_)
#  define RAZE_GUARD_INCLUDE_RAZE_VX_SIMD_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/reference/SimdElementReference.h>
#include <raze/vx/Mask.h>
#include <raze/vx/Abi.h>

#include <src/raze/vx/Storage.h>
#include <src/raze/vx/hw/configurable/arithmetic/Add.h>
#include <src/raze/vx/hw/configurable/arithmetic/Sub.h>
#include <src/raze/vx/hw/configurable/arithmetic/Mul.h>
#include <src/raze/vx/hw/configurable/arithmetic/Div.h>
#include <src/raze/vx/hw/configurable/arithmetic/Rem.h>
#include <src/raze/vx/hw/configurable/arithmetic/Negate.h>
#include <src/raze/vx/hw/configurable/bitwise/ShiftRight.h>
#include <src/raze/vx/hw/configurable/bitwise/ShiftLeft.h>
#include <src/raze/vx/hw/configurable/compare/IsEqual.h>
#include <src/raze/vx/hw/configurable/compare/IsGreater.h>
#include <src/raze/vx/hw/configurable/compare/IsGreaterEqual.h>
#include <src/raze/vx/hw/configurable/compare/IsLess.h>
#include <src/raze/vx/hw/configurable/compare/IsLessEqual.h>
#include <src/raze/vx/hw/configurable/compare/IsNotEqual.h>
#include <src/raze/vx/hw/configurable/construct/Broadcast.h>


raze_disable_warning_msvc(26495)


__RAZE_VX_NAMESPACE_BEGIN

template <class V, class L, class R>
concept correct_simd_binary_op = simd_type<V> &&
    ((std::same_as<std::remove_cvref_t<L>, V> && (
        std::convertible_to<std::remove_cvref_t<R>, typename V::value_type> ||
        std::same_as<std::remove_cvref_t<R>, V>)) ||
    (std::same_as<std::remove_cvref_t<R>, V> && (
        std::convertible_to<std::remove_cvref_t<L>, typename V::value_type> ||
        std::same_as<std::remove_cvref_t<L>, V>)));

/**
 * @class simd
 * @brief A fixed-size SIMD vector abstraction with ISA/ABI‑aware backend dispatch.
 *
 * The `simd` class provides a high-level, type-safe interface for performing
 * vectorized arithmetic, logical, comparison, and shift operations across
 * multiple hardware instruction sets (SSE2, SSE4.1, AVX2, AVX‑512, etc.).
 * It wraps architecture-specific intrinsic types and exposes a uniform API
 * that behaves consistently across all supported ABIs.
 *
 * ## Key Characteristics
 * - Represents a vector of `value_type` elements stored in a native SIMD register.
 * - All operations are performed element-wise.
 *
 * ## Template Parameters
 * @tparam T  The scalar element type (e.g., i32, f32, f64).
 * @tparam Abi   ABI descriptor specifying ISA and register width.
*/

template <class T, class Abi>
class simd : public vector_storage<T, Abi> {
    static_assert(traits::is_vector_type_supported_v<std::decay_t<T>>, "Unsupported element type. ");
public:
    static constexpr auto isa = Abi::isa;
    static constexpr auto width = (Abi::size * sizeof(T) * 8);
    static constexpr auto has_scalar_chunks = ((Abi::size * sizeof(T)) % 16) != 0 || !has_sse2<Abi::isa>;

    using storage_type  = vector_storage<T, Abi>;
    using reference     = simd_element_reference<simd>;
    using value_type    = T;
    using mask_type     = simd_mask<T, Abi>;
    using abi_type      = Abi;
 
    raze_no_stack_protector simd() noexcept = default;
    raze_no_stack_protector ~simd() noexcept = default;
    raze_no_stack_protector simd(const simd&) noexcept = default;
    raze_no_stack_protector simd(simd&&) noexcept = default;
    raze_no_stack_protector simd& operator=(const simd&) noexcept = default;
    raze_no_stack_protector simd& operator=(simd&&) noexcept = default;
    raze_no_stack_protector simd(uninitialized_tag) noexcept {}

    /**
     * @brief Constructs a SIMD vector by broadcasting a scalar value.
     *
     * @param v  The scalar value to broadcast into all lanes.
    */
    raze_no_stack_protector raze_always_inline explicit(false) simd(value_type v) noexcept
        : simd(broadcast<simd>(v))
    {}

    raze_no_stack_protector raze_always_inline simd(const storage_type& s) noexcept :
        storage_type(s)
    {}

    /**
     * @brief Element-wise left shift.
     * @see raze::vx::bit_shl
     * @return The result of `bit_shl(x, shift)`.
    */
    raze_always_inline friend simd operator<<(const simd& x, u32 shift) noexcept {
        return bit_shl(x, shift);
    }

    /**
     * @brief Element-wise right shift.
     * @see raze::vx::bit_shr
     * @return The result of `bit_shr(x, shift)`.
    */
    raze_always_inline friend simd operator>>(const simd& x, u32 shift) noexcept {
        return bit_shr(x, shift);
    }

    /**
     * @brief Element-wise subtraction.
     * @see raze::vx::sub
     * @return The result of `sub(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator-(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return sub(x, y);
    }

    /**
     * @brief Element-wise addition.
     * @see raze::vx::add
     * @return The result of `add(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator+(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return add(x, y);
    }

    /**
     * @brief Element-wise multiplication.
     * @see raze::vx::mul
     * @return The result of `mul(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator*(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return mul(x, y);
    }

    /**
     * @brief Element-wise division.
     * @see raze::vx::div
     * @return The result of `div(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator/(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return div(x, y);
    }

    /**
     * @brief Element-wise remainder (modulo).
     * @see raze::vx::rem
     * @return The result of `rem(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator%(const L& x, const R& y) noexcept
        requires(std::integral<T> && correct_simd_binary_op<simd, L, R>)
    {
        return rem(x, y);
    }

    /**
     * @brief Element-wise bitwise AND.
     * @see raze::vx::bit_and
     * @return The result of `bit_and(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator&(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return bit_and(x, y);
    }

    /**
     * @brief Element-wise bitwise OR.
     * @see raze::vx::bit_or
     * @return The result of `bit_or(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator|(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return bit_or(x, y);
    }

    /**
     * @brief Element-wise bitwise XOR.
     * @see raze::vx::bit_xor
     * @return The result of `bit_xor(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend simd operator^(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return bit_xor(x, y);
    }

    /**
     * @brief Element-wise bitwise NOT.
     * @see raze::vx::bit_not
     * @return The result of `bit_not(*this)`.
    */
    raze_always_inline simd operator~() const noexcept {
        return bit_not(*this);
    }

    /**
     * @brief Element-wise bitwise NOT.
     * @see raze::vx::bit_not
     * @return The result of `bit_not(*this)`.
    */
    raze_always_inline simd operator!() const noexcept {
        return bit_not(*this);
    }

    /**
     * @brief Element-wise equality comparison.
     * @see raze::vx::is_equal
     * @return The result of `is_equal(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator==(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return is_equal(x, y);
    }

    /**
     * @brief Element-wise inequality comparison.
     * @see raze::vx::is_not_equal
     * @return The result of `is_not_equal(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator!=(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return is_not_equal(x, y);
    }

    /**
     * @brief Element-wise less-than comparison.
     * @see raze::vx::is_less
     * @return The result of `is_less(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator<(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return is_less(x, y);
    }

    /**
     * @brief Element-wise less-or-equal comparison.
     * @see raze::vx::is_less_equal
     * @return The result of `is_less_equal(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator<=(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return is_less_equal(x, y);
    }

    /**
     * @brief Element-wise greater-than comparison.
     * @see raze::vx::is_greater
     * @return The result of `is_greater(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator>(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>)
    {
        return is_greater(x, y);
    }

    /**
     * @brief Element-wise greater-or-equal comparison.
     * @see raze::vx::is_greater_equal
     * @return The result of `is_greater_equal(x, y)`.
    */
    template <class L, class R>
    raze_always_inline friend mask_type operator>=(const L& x, const R& y) noexcept
        requires(correct_simd_binary_op<simd, L, R>) 
    {
        return is_greater_equal(x, y);
    }

    /**
     * @brief In-place element-wise right shift.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator>>=(u32 shift) noexcept {
        return *this = (*this >> shift);
    }

    /**
     * @brief In-place element-wise left shift.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator<<=(u32 shift) noexcept {
        return *this = (*this << shift);
    }

    /**
     * @brief In-place element-wise bitwise AND.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator&=(const simd& other) noexcept {
        return *this = (*this & other);
    }

    /**
     * @brief In-place element-wise bitwise OR.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator|=(const simd& other) noexcept {
        return *this = (*this | other);
    }

    /**
     * @brief In-place element-wise bitwise XOR.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator^=(const simd& other) noexcept {
        return *this = (*this ^ other);
    }

    /**
     * @brief In-place element-wise addition.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator+=(const simd& other) noexcept {
        return *this = (*this + other);
    }

    /**
     * @brief In-place element-wise subtraction.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator-=(const simd& other) noexcept {
        return *this = (*this - other);
    }

    /**
     * @brief In-place element-wise multiplication.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator*=(const simd& other) noexcept {
        return *this = (*this * other);
    }

    /**
     * @brief In-place element-wise division.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator/=(const simd& other) noexcept {
        return *this = (*this / other);
    }

    /**
     * @brief In-place element-wise remainder (modulo).
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator%=(const simd& other) noexcept
        requires(std::integral<T>)
    {
        return *this = (*this % other);
    }

    /**
     * @brief In-place element-wise remainder (modulo) with a scalar divisor.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator%=(value_type other) noexcept
        requires(std::integral<T>)
    {
        return *this = (*this % other);
    }

    /**
     * @brief Unary plus: returns a copy of `*this`.
     * @return A copy of `*this`.
    */
    raze_always_inline simd operator+() const noexcept {
        return *this;
    }

    /**
     * @brief Element-wise negation.
     * @see raze::vx::neg
     * @return The result of `neg(*this)`.
    */
    raze_always_inline simd operator-() const noexcept {
        return neg(*this);
    }

    /**
     * @brief Postfix increment: returns a copy, then adds 1 to every lane.
     * @return A copy of `*this` before the increment.
    */
    raze_nodiscard raze_always_inline simd operator++(int) noexcept {
        simd self = *this;
        *this += simd(1);
        return self;
    }
    
    /**
     * @brief Prefix increment: adds 1 to every lane, returns `*this`.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator++() noexcept {
        return *this += simd(1);
    }

    /**
     * @brief Postfix decrement: returns a copy, then subtracts 1 from every lane.
     * @return A copy of `*this` before the decrement.
    */
    raze_always_inline simd operator--(int) noexcept {
        simd self = *this;
        *this -= simd(1);
        return self;
    }

    /**
     * @brief Prefix decrement: subtracts 1 from every lane, returns `*this`.
     * @return Reference to `*this`.
    */
    raze_always_inline simd& operator--() noexcept {
        return *this -= simd(1);
    }

    /**
     * @brief Returns the value of lane `i` (runtime index, read-only).
     *
     * @param i  Lane index; must satisfy `0 <= i < size()`.
     * @return The scalar value stored in lane `i`.
    */
    raze_nodiscard raze_always_inline T operator[](i32 i) const noexcept {
        return __extract(i);
    }

    /**
     * @brief Returns a mutable proxy referring to lane `i` (runtime index).
     *
     * @param i  Lane index; must satisfy `0 <= i < size()`.
     * @return A proxy referring to lane `i` of `*this`.
    */
    raze_nodiscard raze_always_inline reference operator[](i32 i) noexcept {
        return reference(*this, i);
    }

    /**
     * @brief Returns a mutable proxy referring to lane `I` (compile-time index).
     *
     * @tparam I  Compile-time lane index; must satisfy `0 <= I < size()`.
     * @return A proxy referring to lane `I` of `*this`.
    */
    template <sizetype I>
    raze_nodiscard raze_always_inline reference operator[](std::integral_constant<sizetype, I>) noexcept {
        return reference(*this, I);
    }

    /**
     * @brief Returns the value of lane `I` (compile-time index, read-only).
     *
     * @tparam I  Compile-time lane index; must satisfy `0 <= I < size()`.
     * @return The scalar value stored in lane `I`.
    */
    template <sizetype I>
    raze_nodiscard raze_always_inline T operator[](std::integral_constant<sizetype, I> i) const noexcept {
        return __extract(i);
    }

    raze_nodiscard static raze_always_inline constexpr i32 size() noexcept {
        return abi_type::size;
    }

    raze_nodiscard static raze_always_inline constexpr i32 length() noexcept {
        return size();
    }

    raze_nodiscard static constexpr bool is_native() noexcept {
        return storage_type::is_native();
    }
private:
    raze_always_inline void __insert(i32 position, value_type value) noexcept {
        storage_type::insert(position, value);
    }

    raze_nodiscard raze_always_inline T __extract(i32 i) const noexcept {
        return storage_type::extract(i);
    }

    template <sizetype I>
    raze_nodiscard raze_always_inline T __extract(std::integral_constant<sizetype, I> i) const noexcept {
        return storage_type::extract(i);
    }

    friend simd_element_reference<simd>;
};

template <arithmetic_type T, simd_type V>
using rebind_simd_width_t = simd<T, resize_abi_t<abi_t<V>, sizeof(V) / sizeof(T)>>;

template <arithmetic_type T, simd_type V>
using rebind_simd_lanes_t = simd<T, abi_t<V>>;

__RAZE_VX_NAMESPACE_END

template <class T, class Abi>
struct std::tuple_size<__RAZE_VX_NS::simd<T, Abi>> :
    std::tuple_size<typename __RAZE_VX_NS::simd<T, Abi>::storage_type>
{};

template <std::size_t I, class T, class Abi>
    requires (I < std::tuple_size_v<typename __RAZE_VX_NS::simd<T, Abi>::storage_type>)
struct std::tuple_element<I, __RAZE_VX_NS::simd<T, Abi>> :
    std::tuple_element<I, typename __RAZE_VX_NS::simd<T, Abi>::storage_type>
{};
#else
#  undef __RAZE_HDR_ENTER__
#endif
