#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_
#include <src/raze/RazeNamespace.h>
#include <iterator>
#include <type_traits>


__RAZE_VX_NAMESPACE_BEGIN

template <class Mem>
concept any_iterator_or_pointer = std::input_or_output_iterator<Mem> || std::is_pointer_v<Mem>;

struct aligned_policy {
    static constexpr bool alignment = true;
};

struct unaligned_policy {
    static constexpr bool alignment = false;
};

template <class Policy>
constexpr inline auto is_aligned_v = std::remove_cvref_t<Policy>::alignment;

__RAZE_VX_NAMESPACE_END
#endif
