#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_MEMORY_MEMSET_H_

#include <src/raze/algorithm/memory/MemoryCommon.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Dummy = void>
raze_always_inline void* __raze_memset(void* dst, int ch, sizetype count) noexcept {
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
    return memory_detail::vla_set(dst, ch, count);
#elif defined(raze_processor_x86) && (defined(raze_cpp_gnu) || defined(raze_cpp_clang) || defined(raze_cpp_msvc_only))
    auto* d = static_cast<u8*>(dst);
    const u8 b = static_cast<u8>(ch);

    constexpr bool has_avx512_inline = memory_detail::mem_target_has_avx512bw_vl_bmi2();
    if constexpr (has_avx512_inline) {
        if (count <= 64) { memory_detail::set_le64_avx512<has_avx512_inline>(d, b, count); return dst; }
        if (count <= 128) { memory_detail::set_65_to_128_avx512<has_avx512_inline>(d, b, count); return dst; }
        if (count >= memory_detail::current_erms_set_threshold) { memory_detail::rep_stosb(d, b, count); return dst; }
        return memory_detail::set_avx512_outline<has_avx512_inline>(d, b, count);
    }
    else {
#  if defined(raze_cpp_gnu) || defined(raze_cpp_clang)
        if (__builtin_constant_p(count) && count <= 64) {
            memory_detail::set_small_const(d, b, count);
            return dst;
        }
#  endif
        if constexpr (memory_detail::mem_target_has_fsrs()) {
            memory_detail::rep_stosb(d, b, count);
            return dst;
        }
        else if constexpr (memory_detail::mem_target_has_erms()) {
            if (count >= memory_detail::current_erms_set_threshold) {
                memory_detail::rep_stosb(d, b, count);
                return dst;
            }
            return memory_detail::memset_kernel<false>(dst, ch, count);
        }
        else return memory_detail::dispatch_mem_outline<memset_op, Dummy>(dst, ch, count);
    }
#else
#  if defined(raze_cpp_gnu) || defined(raze_cpp_clang)
    if (__builtin_constant_p(count) && count <= 64) {
        memory_detail::set_small_const(static_cast<u8*>(dst), static_cast<u8>(ch), count);
        return dst;
    }
#  endif
    return memory_detail::dispatch_mem_outline<memset_op, Dummy>(dst, ch, count);
#endif
}

__RAZE_ALGORITHM_NAMESPACE_END

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(__RAZE_MT_MEMORY_EXPORTED)
#  define RAZE_ALGO_CORE_ALREADY_INCLUDED 1
#  include <src/raze/arch/AutoMultiTarget.h>
#  undef  RAZE_ALGO_CORE_ALREADY_INCLUDED
#endif

#endif
