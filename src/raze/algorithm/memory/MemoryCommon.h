#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_MEMORY_MEMORYCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_MEMORY_MEMORYCOMMON_H_
#include <raze/Types.h>
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/arch/ProcessorFeatures.h>
#include <src/raze/arch/TargetDispatchCore.h>
#include <src/raze/vx/hw/SimdIntegralTypesCheck.h>
#include <raze/vx/Simd.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/algorithm/dispatch/PredicatedDriver.h>

#include <array>
#include <cstdint>
#include <cstring>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

struct memcpy_op {};
struct memmove_op {};
struct memset_op {};

#if !defined(RAZE_TARGET_NAMESPACE)
// Deferred-lookup hook specialized by src/raze/arch/MemoryMultiTargetExport.h
// after ForEachTarget.h builds all core per-ISA target passes.
template <class OpTag, class Dependent = void>
struct mem_mt_dispatcher {
    static constexpr bool is_exported = false;
};
#endif

namespace memory_detail {

// ISA-aware ERMS thresholds grounded in Tiger Lake benchmarks (AVX-512/AVX2
// dominate small/medium buffers; ERMS wins on large disjoint memcpy and >= 32 KB memset without FSRS).
template <arch::ISA Isa>
constexpr inline sizetype erms_copy_threshold_v =
#if defined(raze_processor_x86)
    vx::has_avx512f<Isa> ? sizetype(16384) :
    vx::has_avx2<Isa>    ? sizetype(8192)  :
                           sizetype(2048);
#else
    sizetype(4096);
#endif

template <arch::ISA Isa>
constexpr inline sizetype erms_set_threshold_v =
#if defined(raze_processor_x86)
    vx::has_avx2<Isa> ? sizetype(32768) : sizetype(4096);
#else
    sizetype(4096);
#endif

constexpr inline sizetype current_erms_copy_threshold = erms_copy_threshold_v<vx::target_isa()>;
constexpr inline sizetype current_erms_set_threshold  = erms_set_threshold_v<vx::target_isa()>;

consteval bool mem_target_has_bmi2() noexcept {
#if defined(RAZE_TARGET_BMI2_OVERRIDE)
    return RAZE_TARGET_BMI2_OVERRIDE != 0;
#elif defined(__BMI2__)
    return true;
#elif defined(raze_cpp_msvc_only) && defined(__AVX512BW__) && defined(__AVX512VL__)
    return true;
#else
    return false;
#endif
}

consteval bool mem_target_has_avx512bw_vl_bmi2() noexcept {
#if defined(raze_processor_x86)
    return vx::has_avx512bw<vx::target_isa()> &&
           vx::has_avx512vl<vx::target_isa()> &&
           mem_target_has_bmi2();
#else
    return false;
#endif
}

consteval bool mem_target_has_erms() noexcept {
#if defined(raze_processor_x86)
    return (RAZE_HAS_ERMS_SUPPORT != 0) || vx::has_avx512f<vx::target_isa()>;
#else
    return false;
#endif
}

consteval bool mem_target_has_fsrm() noexcept {
#if defined(raze_processor_x86)
    return RAZE_HAS_FSRM_SUPPORT != 0;
#else
    return false;
#endif
}

consteval bool mem_target_has_fsrs() noexcept {
#if defined(raze_processor_x86)
    return RAZE_HAS_FSRS_SUPPORT != 0;
#else
    return false;
#endif
}

template <class T>
raze_always_inline T load_u(const void* p) noexcept {
    T v;
    std::memcpy(&v, p, sizeof(T));
    return v;
}

template <class T>
raze_always_inline void store_u(void* p, T v) noexcept {
    std::memcpy(p, &v, sizeof(T));
}

#if defined(raze_processor_x86)
raze_always_inline void rep_movsb(u8* dst, const u8* src, sizetype bytes) noexcept {
#  if defined(raze_cpp_gnu) || defined(raze_cpp_clang)
    __asm__ __volatile__("rep movsb" : "+D"(dst), "+S"(src), "+c"(bytes) : : "memory");
#  elif defined(raze_cpp_msvc_only)
    __movsb(dst, src, bytes);
#  else
    std::memmove(dst, src, bytes);
#  endif
}

raze_always_inline void rep_stosb(u8* dst, u8 ch, sizetype count) noexcept {
#  if defined(raze_cpp_gnu) || defined(raze_cpp_clang)
    __asm__ __volatile__("rep stosb" : "+D"(dst), "+c"(count) : "a"(ch) : "memory");
#  elif defined(raze_cpp_msvc_only)
    __stosb(dst, ch, count);
#  else
    std::memset(dst, ch, count);
#  endif
}
#endif

raze_always_inline bool is_forward_safe(const void* dst, const void* src, sizetype n) noexcept {
    return (reinterpret_cast<std::uintptr_t>(dst) - reinterpret_cast<std::uintptr_t>(src)) >= n;
}

// True only when [dst, dst+n) and [src, src+n) do not overlap at all.
// Avoids catastrophic byte-at-a-time ERMS/FSRM microcode fallback on overlapping moves.
raze_always_inline bool is_disjoint_ranges(const void* dst, const void* src, sizetype n) noexcept {
    const auto d = reinterpret_cast<std::uintptr_t>(dst);
    const auto s = reinterpret_cast<std::uintptr_t>(src);
    return (d - s >= n) && (s - d >= n);
}

// Overlap-safe copy/fill for 0..15 bytes: loads both ends before storing either.
raze_always_inline void copy_small_lt16(u8* d, const u8* s, sizetype n) noexcept {
    if (n >= 8) {
        const u64 lo = load_u<u64>(s), hi = load_u<u64>(s + n - 8);
        store_u(d, lo); store_u(d + n - 8, hi);
    }
    else if (n >= 4) {
        const u32 lo = load_u<u32>(s), hi = load_u<u32>(s + n - 4);
        store_u(d, lo); store_u(d + n - 4, hi);
    }
    else if (n >= 2) {
        const u16 lo = load_u<u16>(s), hi = load_u<u16>(s + n - 2);
        store_u(d, lo); store_u(d + n - 2, hi);
    }
    else if (n == 1) d[0] = s[0];
}

raze_always_inline void set_small_lt16(u8* d, u8 b, sizetype n) noexcept {
    if (n >= 8) {
        const u64 p = u64{ b } * 0x0101010101010101ull;
        store_u(d, p); store_u(d + n - 8, p);
    }
    else if (n >= 4) {
        const u32 p = u32{ b } * 0x01010101u;
        store_u(d, p); store_u(d + n - 4, p);
    }
    else if (n >= 2) {
        const u16 p = static_cast<u16>(u32{ b } * 0x0101u);
        store_u(d, p); store_u(d + n - 2, p);
    }
    else if (n == 1) d[0] = b;
}

template <class Block>
raze_always_inline void copy_16_to_64_blocks(u8* d, const u8* s, sizetype n) noexcept {
    if (n <= 32) {
        const auto lo = load_u<Block>(s), hi = load_u<Block>(s + n - 16);
        store_u(d, lo); store_u(d + n - 16, hi);
        return;
    }
    const auto a = load_u<Block>(s), b = load_u<Block>(s + 16);
    const auto c = load_u<Block>(s + n - 32), e = load_u<Block>(s + n - 16);
    store_u(d, a); store_u(d + 16, b); store_u(d + n - 32, c); store_u(d + n - 16, e);
}

template <class Vec16>
raze_always_inline void set_16_to_64_blocks(u8* d, const Vec16& v, sizetype n) noexcept {
    store_u(d, v);
    if (n > 32) {
        store_u(d + 16, v);
        store_u(d + n - 32, v);
    }
    store_u(d + n - 16, v);
}

raze_always_inline void copy_small_const(u8* d, const u8* s, sizetype n) noexcept {
    if (n == 0) return;
    if (n < 16) { copy_small_lt16(d, s, n); return; }
#if defined(raze_processor_x86)
    constexpr auto isa = vx::target_isa();
    if constexpr (vx::has_avx2<isa>) {
        if (n >= 32) {
            using Vec32 = vx::simd<u8, vx::fixed_abi<32>>;
            const auto lo = vx::load<Vec32>(s), hi = vx::load<Vec32>(s + n - 32);
            vx::store(d, lo); vx::store(d + n - 32, hi);
            return;
        }
    }
    if constexpr (vx::has_sse2<isa>) {
        using Vec16 = vx::simd<u8, vx::fixed_abi<16>>;
        if (n <= 32) {
            const auto lo = vx::load<Vec16>(s), hi = vx::load<Vec16>(s + n - 16);
            vx::store(d, lo); vx::store(d + n - 16, hi);
            return;
        }
        const auto a = vx::load<Vec16>(s), b = vx::load<Vec16>(s + 16);
        const auto c = vx::load<Vec16>(s + n - 32), e = vx::load<Vec16>(s + n - 16);
        vx::store(d, a); vx::store(d + 16, b); vx::store(d + n - 32, c); vx::store(d + n - 16, e);
        return;
    }
#endif
    copy_16_to_64_blocks<std::array<u64, 2>>(d, s, n);
}

raze_always_inline void set_small_const(u8* d, u8 b, sizetype n) noexcept {
    if (n == 0) return;
    if (n < 16) { set_small_lt16(d, b, n); return; }
#if defined(raze_processor_x86)
    constexpr auto isa = vx::target_isa();
    if constexpr (vx::has_avx2<isa>) {
        if (n >= 32) {
            const vx::simd<u8, vx::fixed_abi<32>> v(b);
            vx::store(d, v); vx::store(d + n - 32, v);
            return;
        }
    }
    if constexpr (vx::has_sse2<isa>) {
        const vx::simd<u8, vx::fixed_abi<16>> v(b);
        vx::store(d, v);
        if (n > 32) { vx::store(d + 16, v); vx::store(d + n - 32, v); }
        vx::store(d + n - 16, v);
        return;
    }
#endif
    const u64 pat = u64{ b } * 0x0101010101010101ull;
    set_16_to_64_blocks(d, std::array<u64, 2>{ pat, pat }, n);
}

template <class Vec>
raze_always_inline void copy_small_le4w(u8* d, const u8* s, sizetype n) noexcept {
    constexpr sizetype W = Vec::size();
    if (n > 2 * W) {
        const auto v0 = vx::load<Vec>(s), v1 = vx::load<Vec>(s + W);
        const auto v2 = vx::load<Vec>(s + n - 2 * W), v3 = vx::load<Vec>(s + n - W);
        vx::store(d, v0); vx::store(d + W, v1); vx::store(d + n - 2 * W, v2); vx::store(d + n - W, v3);
    }
    else if (n >= W) {
        const auto lo = vx::load<Vec>(s), hi = vx::load<Vec>(s + n - W);
        vx::store(d, lo); vx::store(d + n - W, hi);
    }
    else if constexpr (W >= 32) {
        using Half = vx::simd<u8, vx::resize_abi_t<typename Vec::abi_type, W / 2>>;
        if (n >= W / 2) {
            const auto lo = vx::load<Half>(s), hi = vx::load<Half>(s + n - W / 2);
            vx::store(d, lo); vx::store(d + n - W / 2, hi);
        }
        else if constexpr (W >= 64) {
            using Qtr = vx::simd<u8, vx::resize_abi_t<typename Vec::abi_type, 16>>;
            if (n >= 16) {
                const auto lo = vx::load<Qtr>(s), hi = vx::load<Qtr>(s + n - 16);
                vx::store(d, lo); vx::store(d + n - 16, hi);
            }
            else copy_small_lt16(d, s, n);
        }
        else copy_small_lt16(d, s, n);
    }
    else copy_small_lt16(d, s, n);
}

template <class Vec>
raze_always_inline void set_small_le4w(u8* d, u8 b, sizetype n) noexcept {
    constexpr sizetype W = Vec::size();
    if (n >= W) {
        const Vec v(b);
        vx::store(d, v);
        if (n > 2 * W) { vx::store(d + W, v); vx::store(d + n - 2 * W, v); }
        vx::store(d + n - W, v);
    }
    else if constexpr (W >= 32) {
        using Half = vx::simd<u8, vx::resize_abi_t<typename Vec::abi_type, W / 2>>;
        if (n >= W / 2) {
            const Half v(b);
            vx::store(d, v); vx::store(d + n - W / 2, v);
        }
        else if constexpr (W >= 64) {
            using Qtr = vx::simd<u8, vx::resize_abi_t<typename Vec::abi_type, 16>>;
            if (n >= 16) {
                const Qtr v(b);
                vx::store(d, v); vx::store(d + n - 16, v);
            }
            else set_small_lt16(d, b, n);
        }
        else set_small_lt16(d, b, n);
    }
    else set_small_lt16(d, b, n);
}

template <class Vec>
raze_always_inline void copy_forward_simd_loop(u8* d, const u8* s, sizetype n) noexcept {
    constexpr sizetype W = Vec::size();
    u8* const d_end = d + n;
    const auto v_head = vx::load<Vec>(s);
    const auto v_tail = vx::load<Vec>(s + n - W);

    const sizetype advance = W - (reinterpret_cast<std::uintptr_t>(d) & (W - 1));
    u8* dc = d + advance;
    const u8* sc = s + advance;

    while (static_cast<sizetype>(d_end - dc) >= 4 * W) {
        const auto v0 = vx::load<Vec>(sc), v1 = vx::load<Vec>(sc + W);
        const auto v2 = vx::load<Vec>(sc + 2 * W), v3 = vx::load<Vec>(sc + 3 * W);
        vx::store[vx::aligned](dc, v0);
        vx::store[vx::aligned](dc + W, v1);
        vx::store[vx::aligned](dc + 2 * W, v2);
        vx::store[vx::aligned](dc + 3 * W, v3);
        dc += 4 * W; sc += 4 * W;
    }
    while (static_cast<sizetype>(d_end - dc) >= W) {
        vx::store[vx::aligned](dc, vx::load<Vec>(sc));
        dc += W; sc += W;
    }
    vx::store(d, v_head);
    vx::store(d_end - W, v_tail);
}

template <class Vec>
raze_always_inline void copy_backward_simd_loop(u8* d, const u8* s, sizetype n) noexcept {
    constexpr sizetype W = Vec::size();
    u8* const d_end = d + n;
    const u8* const s_end = s + n;
    const auto v_head = vx::load<Vec>(s);
    const auto v_tail = vx::load<Vec>(s + n - W);

    sizetype retreat = reinterpret_cast<std::uintptr_t>(d_end) & (W - 1);
    if (retreat == 0) retreat = W;
    u8* dc = d_end - retreat;
    const u8* sc = s_end - retreat;

    while (static_cast<sizetype>(dc - d) >= 4 * W) {
        dc -= 4 * W; sc -= 4 * W;
        const auto v3 = vx::load<Vec>(sc + 3 * W), v2 = vx::load<Vec>(sc + 2 * W);
        const auto v1 = vx::load<Vec>(sc + W), v0 = vx::load<Vec>(sc);
        vx::store[vx::aligned](dc + 3 * W, v3);
        vx::store[vx::aligned](dc + 2 * W, v2);
        vx::store[vx::aligned](dc + W, v1);
        vx::store[vx::aligned](dc, v0);
    }
    while (static_cast<sizetype>(dc - d) >= W) {
        dc -= W; sc -= W;
        vx::store[vx::aligned](dc, vx::load<Vec>(sc));
    }
    vx::store(d_end - W, v_tail);
    vx::store(d, v_head);
}

template <class Vec>
raze_always_inline void set_simd_loop(u8* d, u8 b, sizetype n) noexcept {
    constexpr sizetype W = Vec::size();
    u8* const d_end = d + n;
    const Vec v(b);

    vx::store(d, v);
    const sizetype advance = W - (reinterpret_cast<std::uintptr_t>(d) & (W - 1));
    u8* dc = d + advance;

    while (static_cast<sizetype>(d_end - dc) >= 4 * W) {
        vx::store[vx::aligned](dc, v);
        vx::store[vx::aligned](dc + W, v);
        vx::store[vx::aligned](dc + 2 * W, v);
        vx::store[vx::aligned](dc + 3 * W, v);
        dc += 4 * W;
    }
    if (static_cast<sizetype>(d_end - dc) > 2 * W) {
        vx::store(d_end - 4 * W, v);
        vx::store(d_end - 3 * W, v);
    }
    vx::store(d_end - 2 * W, v);
    vx::store(d_end - W, v);
}

template <class Vec, bool HasErms>
raze_always_inline void memcpy_simd_body(u8* d, const u8* s, sizetype n) noexcept {
    constexpr sizetype W = Vec::size();
    if (n <= 4 * W) { copy_small_le4w<Vec>(d, s, n); return; }
#if defined(raze_processor_x86)
    if constexpr (HasErms) {
        if (n >= erms_copy_threshold_v<Vec::isa>) { rep_movsb(d, s, n); return; }
    }
#else
    (void)HasErms;
#endif
    copy_forward_simd_loop<Vec>(d, s, n);
}

template <class Vec, bool HasErms>
raze_always_inline void memmove_simd_body(u8* d, const u8* s, sizetype n) noexcept {
    constexpr sizetype W = Vec::size();
    if (n <= 4 * W) { copy_small_le4w<Vec>(d, s, n); return; }
#if defined(raze_processor_x86)
    if (is_disjoint_ranges(d, s, n)) {
        if constexpr (HasErms) {
            if (n >= erms_copy_threshold_v<Vec::isa>) { rep_movsb(d, s, n); return; }
        }
        copy_forward_simd_loop<Vec>(d, s, n);
        return;
    }
#else
    (void)HasErms;
#endif
    if (is_forward_safe(d, s, n)) copy_forward_simd_loop<Vec>(d, s, n);
    else if (d != s) copy_backward_simd_loop<Vec>(d, s, n);
}

template <class Vec, bool HasErms>
raze_always_inline void memset_simd_body(u8* d, u8 b, sizetype n) noexcept {
    constexpr sizetype W = Vec::size();
    if (n <= 4 * W) { set_small_le4w<Vec>(d, b, n); return; }
#if defined(raze_processor_x86)
    if constexpr (HasErms) {
        if (n >= erms_set_threshold_v<Vec::isa>) { rep_stosb(d, b, n); return; }
    }
#else
    (void)HasErms;
#endif
    set_simd_loop<Vec>(d, b, n);
}

// =========================================================================
// Scalar fallback loops (used only when no SIMD ISA is available).
// =========================================================================
inline raze_never_inline void memcpy_scalar_outline(u8* d, const u8* s, sizetype n) noexcept {
    if (n < 16) { copy_small_lt16(d, s, n); return; }
    const u64 head = load_u<u64>(s), tail = load_u<u64>(s + n - 8);
    u8* const d_end = d + n;
    const sizetype advance = 8 - (reinterpret_cast<std::uintptr_t>(d) & 7);
    u8* dc = d + advance;
    const u8* sc = s + advance;
    while (static_cast<sizetype>(d_end - dc) >= 32) {
        const u64 v0 = load_u<u64>(sc), v1 = load_u<u64>(sc + 8);
        const u64 v2 = load_u<u64>(sc + 16), v3 = load_u<u64>(sc + 24);
        store_u(dc, v0); store_u(dc + 8, v1); store_u(dc + 16, v2); store_u(dc + 24, v3);
        dc += 32; sc += 32;
    }
    while (static_cast<sizetype>(d_end - dc) >= 8) {
        store_u(dc, load_u<u64>(sc));
        dc += 8; sc += 8;
    }
    store_u(d, head); store_u(d_end - 8, tail);
}

inline raze_never_inline void memmove_scalar_outline(u8* d, const u8* s, sizetype n) noexcept {
    if (n == 0 || d == s) return;
    if (is_forward_safe(d, s, n)) { memcpy_scalar_outline(d, s, n); return; }
    if (n < 16) { copy_small_lt16(d, s, n); return; }
    const u64 head = load_u<u64>(s), tail = load_u<u64>(s + n - 8);
    u8* const d_end = d + n;
    const u8* const s_end = s + n;
    sizetype retreat = reinterpret_cast<std::uintptr_t>(d_end) & 7;
    if (retreat == 0) retreat = 8;
    u8* dc = d_end - retreat;
    const u8* sc = s_end - retreat;
    while (static_cast<sizetype>(dc - d) >= 32) {
        dc -= 32; sc -= 32;
        const u64 v3 = load_u<u64>(sc + 24), v2 = load_u<u64>(sc + 16);
        const u64 v1 = load_u<u64>(sc + 8), v0 = load_u<u64>(sc);
        store_u(dc + 24, v3); store_u(dc + 16, v2); store_u(dc + 8, v1); store_u(dc, v0);
    }
    while (static_cast<sizetype>(dc - d) >= 8) {
        dc -= 8; sc -= 8;
        store_u(dc, load_u<u64>(sc));
    }
    store_u(d_end - 8, tail); store_u(d, head);
}

inline raze_never_inline void memset_scalar_outline(u8* d, u8 b, sizetype n) noexcept {
    if (n < 16) { set_small_lt16(d, b, n); return; }
    const u64 pat = u64{ b } * 0x0101010101010101ull;
    u8* const d_end = d + n;
    store_u(d, pat);
    u8* dc = d + (8 - (reinterpret_cast<std::uintptr_t>(d) & 7));
    while (static_cast<sizetype>(d_end - dc) >= 32) {
        store_u(dc, pat); store_u(dc + 8, pat); store_u(dc + 16, pat); store_u(dc + 24, pat);
        dc += 32;
    }
    while (static_cast<sizetype>(d_end - dc) >= 8) { store_u(dc, pat); dc += 8; }
    store_u(d_end - 8, pat);
}

// =========================================================================
// VLA predicated byte loops (shared between inline fast paths and kernels)
// =========================================================================
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
#  if __RAZE_SVE_VLA_ACTIVE
using vla_byte_tag = vx::vla_tag<u8, vx::target_isa(), 1>;
constexpr inline bool vla_compact_loop = false;
#  else
using vla_byte_tag = vx::vla_tag<u8, vx::target_isa(), 8>;
constexpr inline bool vla_compact_loop = true;
#  endif

raze_always_inline void* vla_copy(void* dst, const void* src, sizetype n) noexcept {
    auto* d = static_cast<u8*>(dst);
    const auto* s = static_cast<const u8*>(src);
    algorithm::for_each_predicated<vla_byte_tag, vla_compact_loop>(n, [&](sizetype off, const auto& pg) raze_always_inline_lambda {
        vx::store[vx::safe][pg](d + off, vx::load<vla_byte_tag>[vx::safe][pg](s + off));
    });
    return dst;
}

raze_always_inline void* vla_move(void* dst, const void* src, sizetype n) noexcept {
    auto* d = static_cast<u8*>(dst);
    const auto* s = static_cast<const u8*>(src);
    if (is_forward_safe(d, s, n))
        algorithm::for_each_predicated<vla_byte_tag, vla_compact_loop>(n, [&](sizetype off, const auto& pg) raze_always_inline_lambda {
            vx::store[vx::safe][pg](d + off, vx::load<vla_byte_tag>[vx::safe][pg](s + off));
        });
    else if (d != s)
        algorithm::for_each_predicated_backward<vla_byte_tag>(n, [&](sizetype off, const auto& pg, sizetype) raze_always_inline_lambda {
            vx::store[vx::safe][pg](d + off, vx::load<vla_byte_tag>[vx::safe][pg](s + off));
        });
    return dst;
}

raze_always_inline void* vla_set(void* dst, int ch, sizetype n) noexcept {
    auto* d = static_cast<u8*>(dst);
    const auto vec = vx::broadcast<vla_byte_tag>(static_cast<u8>(ch));
    algorithm::for_each_predicated<vla_byte_tag, vla_compact_loop>(n, [&](sizetype off, const auto& pg) raze_always_inline_lambda {
        vx::store[vx::safe][pg](d + off, vec);
    });
    return dst;
}
#endif

// =========================================================================
// x86 AVX-512BW+VL+BMI2 branchless small & aligned primitives.
// Dependent templates so non-AVX-512 target passes never instantiate them.
// =========================================================================
#if defined(raze_processor_x86) && (defined(raze_cpp_gnu) || defined(raze_cpp_clang) || defined(raze_cpp_msvc_only))

template <bool Enabled = true>
raze_always_inline __mmask64 mem_mask64_first_n(sizetype n) noexcept {
    if constexpr (Enabled) {
#  if defined(raze_processor_x86_64)
        return static_cast<__mmask64>(_bzhi_u64(~u64(0), static_cast<u32>(n)));
#  else
        return (n >= 64) ? ~__mmask64(0) : static_cast<__mmask64>((u64(1) << n) - 1u);
#  endif
    }
    else return 0;
}

template <bool Enabled = true>
raze_always_inline void copy_le64_avx512(u8* d, const u8* s, sizetype n) noexcept {
    if constexpr (Enabled) {
        const __mmask64 mask = mem_mask64_first_n<Enabled>(n);
        _mm512_mask_storeu_epi8(d, mask, _mm512_maskz_loadu_epi8(mask, s));
    }
}

template <bool Enabled = true>
raze_always_inline void set_le64_avx512(u8* d, u8 b, sizetype n) noexcept {
    if constexpr (Enabled) {
        const __mmask64 mask = mem_mask64_first_n<Enabled>(n);
        _mm512_mask_storeu_epi8(d, mask, _mm512_set1_epi8(static_cast<char>(b)));
    }
}

template <bool Enabled = true>
raze_always_inline void copy_65_to_128_avx512(u8* d, const u8* s, sizetype n) noexcept {
    if constexpr (Enabled) {
        const __m512i lo = _mm512_loadu_si512(s);
        const __m512i hi = _mm512_loadu_si512(s + n - 64);
        _mm512_storeu_si512(d, lo);
        _mm512_storeu_si512(d + n - 64, hi);
    }
}

template <bool Enabled = true>
raze_always_inline void set_65_to_128_avx512(u8* d, u8 b, sizetype n) noexcept {
    if constexpr (Enabled) {
        const __m512i v = _mm512_set1_epi8(static_cast<char>(b));
        _mm512_storeu_si512(d, v);
        _mm512_storeu_si512(d + n - 64, v);
    }
}

template <bool Enabled = true>
inline raze_never_inline void* copy_forward_avx512_outline(u8* d, const u8* s, sizetype n) noexcept {
    if constexpr (Enabled) copy_forward_simd_loop<vx::simd<u8, vx::runtime_abi<arch::ISA::AVX512F, 64>>>(d, s, n);
    return d;
}

template <bool Enabled = true>
inline raze_never_inline void* set_avx512_outline(u8* d, u8 b, sizetype n) noexcept {
    if constexpr (Enabled) {
        using Vec64 = vx::simd<u8, vx::runtime_abi<arch::ISA::AVX512F, 64>>;
        if (n <= 256) set_small_le4w<Vec64>(d, b, n);
        else set_simd_loop<Vec64>(d, b, n);
    }
    return d;
}

template <bool Enabled = true>
inline raze_never_inline void* memmove_backward_avx512_outline(u8* d, const u8* s, sizetype n) noexcept {
    if constexpr (Enabled) copy_backward_simd_loop<vx::simd<u8, vx::runtime_abi<arch::ISA::AVX512F, 64>>>(d, s, n);
    return d;
}

template <bool Enabled = true, bool HasErms = true>
inline raze_never_inline void* memmove_large_avx512_outline(u8* d, const u8* s, sizetype n) noexcept {
    if constexpr (Enabled) {
        if (is_disjoint_ranges(d, s, n)) {
            if constexpr (HasErms) {
                if (n >= erms_copy_threshold_v<arch::ISA::AVX512F>) { rep_movsb(d, s, n); return d; }
            }
            copy_forward_avx512_outline<true>(d, s, n);
        }
        else if (is_forward_safe(d, s, n)) copy_forward_avx512_outline<true>(d, s, n);
        else if (d != s) memmove_backward_avx512_outline<true>(d, s, n);
    }
    return d;
}

#endif

// =========================================================================
// Unified per-ISA out-of-line kernels (compiled once per target pass via
// CoreAlgorithmIncludes.h; dispatched via vx_dispatch_detail::cached_fn).
// =========================================================================
template <bool HasErms>
inline raze_never_inline void* memcpy_kernel(void* dst, const void* src, sizetype n) noexcept {
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
    (void)HasErms;
    return vla_copy(dst, src, n);
#else
    auto* d = static_cast<u8*>(dst);
    const auto* s = static_cast<const u8*>(src);
    constexpr auto isa = vx::target_isa();
#  if defined(raze_processor_x86)
    constexpr bool has_a512 = mem_target_has_avx512bw_vl_bmi2();
    if constexpr (has_a512) {
        if (n <= 64) { copy_le64_avx512<has_a512>(d, s, n); return dst; }
        if (n <= 128) { copy_65_to_128_avx512<has_a512>(d, s, n); return dst; }
        if constexpr (HasErms) {
            if (n >= erms_copy_threshold_v<isa>) { rep_movsb(d, s, n); return dst; }
        }
        return copy_forward_avx512_outline<has_a512>(d, s, n);
    }
    else if constexpr (vx::has_avx2<isa>) memcpy_simd_body<vx::simd<u8, vx::fixed_abi<32>>, HasErms>(d, s, n);
    else if constexpr (vx::has_sse2<isa>) memcpy_simd_body<vx::simd<u8, vx::fixed_abi<16>>, HasErms>(d, s, n);
    else memcpy_scalar_outline(d, s, n);
#  else
    (void)HasErms;
    if constexpr (vx::has_neon<isa> || vx::has_vsx<isa> || vx::has_wasm_simd128<isa>)
        memcpy_simd_body<vx::simd<u8, vx::fixed_abi<16>>, false>(d, s, n);
    else memcpy_scalar_outline(d, s, n);
#  endif
    return dst;
#endif
}

template <bool HasErms>
inline raze_never_inline void* memmove_kernel(void* dst, const void* src, sizetype n) noexcept {
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
    (void)HasErms;
    return vla_move(dst, src, n);
#else
    auto* d = static_cast<u8*>(dst);
    const auto* s = static_cast<const u8*>(src);
    constexpr auto isa = vx::target_isa();
#  if defined(raze_processor_x86)
    constexpr bool has_a512 = mem_target_has_avx512bw_vl_bmi2();
    if constexpr (has_a512) {
        if (n <= 64) { copy_le64_avx512<has_a512>(d, s, n); return dst; }
        if (n <= 128) { copy_65_to_128_avx512<has_a512>(d, s, n); return dst; }
        return memmove_large_avx512_outline<has_a512, HasErms>(d, s, n);
    }
    else if constexpr (vx::has_avx2<isa>) memmove_simd_body<vx::simd<u8, vx::fixed_abi<32>>, HasErms>(d, s, n);
    else if constexpr (vx::has_sse2<isa>) memmove_simd_body<vx::simd<u8, vx::fixed_abi<16>>, HasErms>(d, s, n);
    else memmove_scalar_outline(d, s, n);
#  else
    (void)HasErms;
    if constexpr (vx::has_neon<isa> || vx::has_vsx<isa> || vx::has_wasm_simd128<isa>)
        memmove_simd_body<vx::simd<u8, vx::fixed_abi<16>>, false>(d, s, n);
    else memmove_scalar_outline(d, s, n);
#  endif
    return dst;
#endif
}

template <bool HasErms>
inline raze_never_inline void* memset_kernel(void* dst, int ch, sizetype n) noexcept {
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
    (void)HasErms;
    return vla_set(dst, ch, n);
#else
    auto* d = static_cast<u8*>(dst);
    const u8 b = static_cast<u8>(ch);
    constexpr auto isa = vx::target_isa();
#  if defined(raze_processor_x86)
    constexpr bool has_a512 = mem_target_has_avx512bw_vl_bmi2();
    if constexpr (has_a512) {
        if (n <= 64) { set_le64_avx512<has_a512>(d, b, n); return dst; }
        if (n <= 128) { set_65_to_128_avx512<has_a512>(d, b, n); return dst; }
        if constexpr (HasErms) {
            if (n >= erms_set_threshold_v<isa>) { rep_stosb(d, b, n); return dst; }
        }
        return set_avx512_outline<has_a512>(d, b, n);
    }
    else if constexpr (vx::has_avx2<isa>) memset_simd_body<vx::simd<u8, vx::fixed_abi<32>>, HasErms>(d, b, n);
    else if constexpr (vx::has_sse2<isa>) memset_simd_body<vx::simd<u8, vx::fixed_abi<16>>, HasErms>(d, b, n);
    else memset_scalar_outline(d, b, n);
#  else
    (void)HasErms;
    if constexpr (vx::has_neon<isa> || vx::has_vsx<isa> || vx::has_wasm_simd128<isa>)
        memset_simd_body<vx::simd<u8, vx::fixed_abi<16>>, false>(d, b, n);
    else memset_scalar_outline(d, b, n);
#  endif
    return dst;
#endif
}

// =========================================================================
// MSVC single-pass runtime tiers (separate functions so VEX/EVEX/SSE2 never mix)
// =========================================================================
#if defined(raze_cpp_msvc_only) && defined(raze_processor_x86)
using msvc_avx2_byte_vec = vx::simd<u8, vx::runtime_abi<arch::ISA::AVX2, 32>>;

inline raze_never_inline void* msvc_memcpy_avx512_erms(void* dst, const void* src, sizetype n) noexcept {
    auto* d = static_cast<u8*>(dst);
    const auto* s = static_cast<const u8*>(src);
    if (n <= 64) { copy_le64_avx512<true>(d, s, n); return dst; }
    if (n <= 128) { copy_65_to_128_avx512<true>(d, s, n); return dst; }
    if (n >= erms_copy_threshold_v<arch::ISA::AVX512F>) { rep_movsb(d, s, n); return dst; }
    return copy_forward_avx512_outline<true>(d, s, n);
}

inline raze_never_inline void* msvc_memmove_avx512_erms(void* dst, const void* src, sizetype n) noexcept {
    auto* d = static_cast<u8*>(dst);
    const auto* s = static_cast<const u8*>(src);
    if (n <= 64) { copy_le64_avx512<true>(d, s, n); return dst; }
    if (n <= 128) { copy_65_to_128_avx512<true>(d, s, n); return dst; }
    return memmove_large_avx512_outline<true, true>(d, s, n);
}

inline raze_never_inline void* msvc_memset_avx512_erms(void* dst, int ch, sizetype n) noexcept {
    auto* d = static_cast<u8*>(dst);
    const u8 b = static_cast<u8>(ch);
    if (n <= 64) { set_le64_avx512<true>(d, b, n); return dst; }
    if (n <= 128) { set_65_to_128_avx512<true>(d, b, n); return dst; }
    if (n >= erms_set_threshold_v<arch::ISA::AVX512F>) { rep_stosb(d, b, n); return dst; }
    return set_avx512_outline<true>(d, b, n);
}

template <bool HasErms>
inline raze_never_inline void* msvc_memcpy_avx2(void* dst, const void* src, sizetype n) noexcept {
    memcpy_simd_body<msvc_avx2_byte_vec, HasErms>(static_cast<u8*>(dst), static_cast<const u8*>(src), n);
    return dst;
}

template <bool HasErms>
inline raze_never_inline void* msvc_memmove_avx2(void* dst, const void* src, sizetype n) noexcept {
    memmove_simd_body<msvc_avx2_byte_vec, HasErms>(static_cast<u8*>(dst), static_cast<const u8*>(src), n);
    return dst;
}

template <bool HasErms>
inline raze_never_inline void* msvc_memset_avx2(void* dst, int ch, sizetype n) noexcept {
    memset_simd_body<msvc_avx2_byte_vec, HasErms>(static_cast<u8*>(dst), static_cast<u8>(ch), n);
    return dst;
}
#endif

// =========================================================================
// Parameterized cached_fn export and dispatch helper
// =========================================================================
template <class OpTag>
struct mem_op_traits;

template <>
struct mem_op_traits<memcpy_op> {
    using FnPtr = void* (*)(void*, const void*, sizetype) noexcept;
    template <bool HasErms> static constexpr FnPtr kernel = &memcpy_kernel<HasErms>;
#if defined(raze_cpp_msvc_only) && defined(raze_processor_x86)
    static constexpr FnPtr msvc_avx512 = &msvc_memcpy_avx512_erms;
    template <bool HasErms> static constexpr FnPtr msvc_avx2 = &msvc_memcpy_avx2<HasErms>;
#endif
};

template <>
struct mem_op_traits<memmove_op> {
    using FnPtr = void* (*)(void*, const void*, sizetype) noexcept;
    template <bool HasErms> static constexpr FnPtr kernel = &memmove_kernel<HasErms>;
#if defined(raze_cpp_msvc_only) && defined(raze_processor_x86)
    static constexpr FnPtr msvc_avx512 = &msvc_memmove_avx512_erms;
    template <bool HasErms> static constexpr FnPtr msvc_avx2 = &msvc_memmove_avx2<HasErms>;
#endif
};

template <>
struct mem_op_traits<memset_op> {
    using FnPtr = void* (*)(void*, int, sizetype) noexcept;
    template <bool HasErms> static constexpr FnPtr kernel = &memset_kernel<HasErms>;
#if defined(raze_cpp_msvc_only) && defined(raze_processor_x86)
    static constexpr FnPtr msvc_avx512 = &msvc_memset_avx512_erms;
    template <bool HasErms> static constexpr FnPtr msvc_avx2 = &msvc_memset_avx2<HasErms>;
#endif
};

template <class OpTag>
struct local_mem_export {
    using Traits = mem_op_traits<OpTag>;
    using FnPtr  = typename Traits::FnPtr;
#if defined(raze_cpp_msvc_only) && defined(raze_processor_x86)
    static constexpr bool is_single = false;
    static constexpr FnPtr single() noexcept { return Traits::template kernel<false>; }
    static FnPtr resolve() noexcept {
        const u64 f = arch::ProcessorFeatures::all();
        const bool has_erms = arch::ProcessorFeatures::has<arch::features::ERMS>(f);
        if (has_erms &&
            arch::ProcessorFeatures::has<arch::features::AVX512F>(f) &&
            arch::ProcessorFeatures::has<arch::features::AVX512BW>(f) &&
            arch::ProcessorFeatures::has<arch::features::AVX512VL>(f) &&
            arch::ProcessorFeatures::has<arch::features::BMI2>(f))
            return Traits::msvc_avx512;
        if (arch::ProcessorFeatures::has<arch::features::AVX2>(f))
            return has_erms ? Traits::template msvc_avx2<true> : Traits::template msvc_avx2<false>;
        return has_erms ? Traits::template kernel<true> : Traits::template kernel<false>;
    }
#elif defined(raze_processor_x86)
    static constexpr bool is_single = false;
    static constexpr FnPtr single() noexcept { return Traits::template kernel<false>; }
    static FnPtr resolve() noexcept {
        return arch::ProcessorFeatures::ERMS()
            ? Traits::template kernel<true>
            : Traits::template kernel<false>;
    }
#else
    static constexpr bool is_single = true;
    static constexpr FnPtr single() noexcept { return Traits::template kernel<false>; }
    static FnPtr resolve() noexcept { return Traits::template kernel<false>; }
#endif
};

template <class OpTag, class Dummy, class... Args>
raze_always_inline void* dispatch_mem_outline(Args... args) noexcept {
#if !defined(RAZE_TARGET_NAMESPACE)
    if constexpr (mem_mt_dispatcher<OpTag, Dummy>::is_exported) return mem_mt_dispatcher<OpTag, Dummy>::invoke(args...);
    else return vx_dispatch_detail::cached_fn<local_mem_export<OpTag>>{}(args...);
#else
    return vx_dispatch_detail::cached_fn<local_mem_export<OpTag>>{}(args...);
#endif
}

} // namespace memory_detail

__RAZE_ALGORITHM_NAMESPACE_END
#endif
