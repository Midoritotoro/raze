#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_COMPACTSTORE_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_COMPACTSTORE_H_
#include <src/raze/RazeNamespace.h>
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/compatibility/Inline.h>
#include <src/raze/options/Traits.h>
#include <src/raze/vx/hw/configurable/bitwise/Not.h>
#include <src/raze/vx/hw/configurable/bitwise/Or.h>
#include <src/raze/vx/hw/configurable/compact/CompressStore.h>
#include <src/raze/vx/hw/configurable/mask/AllOf.h>
#include <src/raze/vx/hw/configurable/mask/CountSet.h>
#include <src/raze/vx/hw/configurable/mask/NoneOf.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits, class Tag, bool Unsafe = false, class OutPtr, class Vec, class Mask>
raze_always_inline OutPtr compact_store(
	OutPtr out_ptr, const Vec& loaded, const Mask& mask)
{
	if constexpr (options::is_sparse<Traits>()) {
		if (vx::none_of(mask)) {
			vx::store(out_ptr, loaded);
			return out_ptr + Tag::size();
		}
		if (vx::all_of(mask)) return out_ptr;
	}
	if constexpr (Unsafe) return vx::compress_store[vx::unsafe](out_ptr, loaded, mask);
	else return vx::compress_store(out_ptr, loaded, mask);
}

template <class Traits, class Tag, class OutPtr, class Vec, class Mask, class Pred>
raze_always_inline OutPtr compact_store_predicated(
	OutPtr out_ptr, const Vec& loaded, const Mask& mask, const Pred& pg)
{
	if constexpr (options::is_sparse<Traits>()) {
		if (vx::none_of[pg](mask)) {
			vx::store[vx::safe][pg](out_ptr, loaded);
			if constexpr (vx::vla_tag_type<Tag>) {
				constexpr auto isa = vx::target_isa();
				return out_ptr + vx::count_set_<isa, 0, typename Tag::value_type>(vx::arch_tag<isa>, pg);
			}
			else return out_ptr + vx::count_set(pg);
		}
		if (vx::all_of[pg](mask)) return out_ptr;
	}
	return vx::compress_store(out_ptr, loaded, vx::bit_or(mask, vx::bit_not(pg)));
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
