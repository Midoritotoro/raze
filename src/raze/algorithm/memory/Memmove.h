#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_MEMORY_MEMMOVE_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_MEMORY_MEMMOVE_H_

#include <src/raze/algorithm/memory/MemoryCommon.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Dummy = void>
raze_always_inline void* __raze_memmove(void* dst,
    const void* src, sizetype bytes) noexcept
{
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
    return memory_detail::vla_move(dst, src, bytes);
#elif defined(raze_processor_x86) && (defined(raze_cpp_gnu) || defined(raze_cpp_clang) || defined(raze_cpp_msvc_only))
    auto* d = static_cast<u8*>(dst);
    const auto* s = static_cast<const u8*>(src);

    constexpr bool has_avx512_inline = memory_detail::mem_target_has_avx512bw_vl_bmi2();
    if constexpr (has_avx512_inline) {
        if (bytes <= 64) { memory_detail::copy_le64_avx512<has_avx512_inline>(d, s, bytes); return dst; }
        if (bytes <= 128) { memory_detail::copy_65_to_128_avx512<has_avx512_inline>(d, s, bytes); return dst; }
        return memory_detail::memmove_large_avx512_outline<has_avx512_inline>(d, s, bytes);
    }
    else {
#  if defined(raze_cpp_gnu) || defined(raze_cpp_clang)
        if (__builtin_constant_p(bytes) && bytes <= 64) {
            memory_detail::copy_small_const(d, s, bytes);
            return dst;
        }
#  endif
        if constexpr (memory_detail::mem_target_has_fsrm()) {
            if (memory_detail::is_disjoint_ranges(d, s, bytes)) {
                memory_detail::rep_movsb(d, s, bytes);
                return dst;
            }
            return memory_detail::memmove_kernel<false>(dst, src, bytes);
        }
        else if constexpr (memory_detail::mem_target_has_erms()) {
            if (bytes >= memory_detail::current_erms_copy_threshold && memory_detail::is_disjoint_ranges(d, s, bytes)) {
                memory_detail::rep_movsb(d, s, bytes);
                return dst;
            }
            return memory_detail::memmove_kernel<false>(dst, src, bytes);
        }
        else return memory_detail::dispatch_mem_outline<memmove_op, Dummy>(dst, src, bytes);
    }
#else
#  if defined(raze_cpp_gnu) || defined(raze_cpp_clang)
    if (__builtin_constant_p(bytes) && bytes <= 64) {
        memory_detail::copy_small_const(static_cast<u8*>(dst), static_cast<const u8*>(src), bytes);
        return dst;
    }
#  endif
    return memory_detail::dispatch_mem_outline<memmove_op, Dummy>(dst, src, bytes);
#endif
}

__RAZE_ALGORITHM_NAMESPACE_END

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(__RAZE_MT_MEMORY_EXPORTED)
#  define RAZE_ALGO_CORE_ALREADY_INCLUDED 1
#  include <src/raze/arch/AutoMultiTarget.h>
#  undef  RAZE_ALGO_CORE_ALREADY_INCLUDED
#endif

#endif
