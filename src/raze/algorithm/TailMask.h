#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_ALGORITHM_TAILMASK_H_)
#    define RAZE_P10_SRC_RAZE_ALGORITHM_TAILMASK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_ALGORITHM_TAILMASK_H_)
#    define RAZE_P20_SRC_RAZE_ALGORITHM_TAILMASK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_ALGORITHM_TAILMASK_H_)
#    define RAZE_P30_SRC_RAZE_ALGORITHM_TAILMASK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_ALGORITHM_TAILMASK_H_)
#    define RAZE_P40_SRC_RAZE_ALGORITHM_TAILMASK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_ALGORITHM_TAILMASK_H_)
#    define RAZE_P50_SRC_RAZE_ALGORITHM_TAILMASK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_TAILMASK_H_)
#  define RAZE_GUARD_SRC_RAZE_ALGORITHM_TAILMASK_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/vx/Concepts.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN


/**
 * @ingroup raze_algo_dispatch
 * @brief Lazy generator wrapper representing a SIMD tail mask for partial final vector iterations.
 *
 * Stores the exact remaining byte count (`tail_bytes()`) and a callable generator `Gen` that
 * materializes the underlying `simd_mask` on demand.
*/
template <class Gen>
struct tail_mask {
	using mask_type = decltype(std::declval<Gen>()());
	tail_mask(sizetype tail_bytes, Gen&& gen) : _gen(std::move(gen)), _tail_bytes(tail_bytes) {}

	raze_always_inline operator mask_type() const {
		return _gen();
	}

	raze_always_inline mask_type operator()() const {
		return _gen();
	}

	raze_always_inline mask_type mask() const {
		return _gen();
	}

	raze_always_inline sizetype tail_bytes() const {
		return _tail_bytes;
	}

	raze_always_inline sizetype tail_elements() const {
		return _tail_bytes / sizeof(typename mask_type::value_type);
	}
private:
	Gen _gen;
	sizetype _tail_bytes;
};

/**
 * @ingroup raze_algo_dispatch
 * @brief Concept satisfied by lazy tail-mask descriptors passed to masked tail kernel overloads
 *        and mask inspection functions (e.g., `vx::all_of`, `vx::any_of`, `vx::find_first_set`).
*/
template <class T>
concept tail_mask_type = requires(T const& ignore, sizetype bytes) {
	typename T::mask_type;

    { ignore.tail_bytes() } -> std::convertible_to<sizetype>;
    { ignore.tail_elements() } -> std::convertible_to<sizetype>;
	{ ignore.mask() } -> std::same_as<typename T::mask_type>;
    { ignore() } -> std::same_as<typename T::mask_type>;
	{ static_cast<typename T::mask_type>(ignore) } -> std::same_as<typename T::mask_type>;
};

__RAZE_ALGORITHM_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
