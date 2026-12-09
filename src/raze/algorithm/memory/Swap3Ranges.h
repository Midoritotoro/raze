#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_MEMORY_SWAP3RANGES_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_MEMORY_SWAP3RANGES_H_
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/options/Traits.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct swap_3_ranges_t : Traits, dispatchable<swap_3_ranges_t<Traits>> {
    struct kernel {
        using vector_value_type = i32;

        static consteval auto targets() noexcept {
            return algorithm::targets<arch::ISA::AVX512F, arch::ISA::AVX, arch::ISA::SSE2>{};
        }

        static consteval bool vectorizable() noexcept {
            return true;
        }

        void* _first1;
        void* _last1;
        void* _first2;
        void* _first3;

        raze_always_inline explicit kernel(void* first1, void* last1, void* first2, void* first3) noexcept
            : _first1(first1),
              _last1(last1),
              _first2(first2),
              _first3(first3)
        {}

        raze_always_inline void operator()() noexcept {
            auto* ch_first1 = static_cast<char*>(_first1);
            auto* ch_first2 = static_cast<char*>(_first2);
            auto* ch_first3 = static_cast<char*>(_first3);
            const auto* ch_last1 = static_cast<const char*>(_last1);

            raze_disable_unrolling
            for (; ch_first1 != ch_last1; ++ch_first1, ++ch_first2, ++ch_first3) {
                const char v1 = *ch_first1;
                const char v2 = *ch_first2;
                const char v3 = *ch_first3;

                *ch_first1 = v2;
                *ch_first2 = v3;
                *ch_first3 = v1;
            }
        }

        template <vectorizable_tag Tag>
        raze_always_inline void operator()(Tag, sizetype aligned_size) noexcept {
            auto* p1 = _first1;
            auto* p2 = _first2;
            auto* p3 = _first3;
            const auto aligned_end = bytes_pointer_offset(p1, aligned_size);

            raze_disable_unrolling do {
                const auto v1 = vx::load<Tag>(p1);
                const auto v2 = vx::load<Tag>(p2);
                const auto v3 = vx::load<Tag>(p3);

                vx::store(p1, v2);
                vx::store(p2, v3);
                vx::store(p3, v1);

                advance_bytes(p1, p3, sizeof(Tag));
                advance_bytes(p2, sizeof(Tag));
            } while (p1 != aligned_end);

            _first1 = p1;
            _first2 = p2;
            _first3 = p3;
        }

        template <predicated_vector_tag Tag>
        raze_always_inline void operator()(predicated_tag, Tag) noexcept {
            auto run = [this] <class ByteTag> () raze_always_inline_lambda {
                auto* p1 = static_cast<u8*>(_first1);
                auto* p2 = static_cast<u8*>(_first2);
                auto* p3 = static_cast<u8*>(_first3);
                const sizetype total = size();

                __RAZE_ALGORITHM_NS::for_each_predicated<ByteTag>(total, [&](sizetype off, const auto& pg) raze_always_inline_lambda {
                    const auto v1 = vx::load<ByteTag>[vx::safe][pg](p1 + off);
                    const auto v2 = vx::load<ByteTag>[vx::safe][pg](p2 + off);
                    const auto v3 = vx::load<ByteTag>[vx::safe][pg](p3 + off);
                    vx::store[vx::safe][pg](p1 + off, v2);
                    vx::store[vx::safe][pg](p2 + off, v3);
                    vx::store[vx::safe][pg](p3 + off, v1);
                });

                _first1 = _last1;
                advance_bytes(_first2, _first3, total);
            };

            if constexpr (vx::vla_tag_type<Tag>)
                run.template operator()<vx::vla_tag<u8, Tag::isa>>();
            else
                run.template operator()<vx::simd<u8, vx::runtime_abi<Tag::abi_type::isa, sizeof(Tag)>>>();
        }

        raze_always_inline void result() const noexcept {}

        raze_nodiscard raze_always_inline sizetype size() const noexcept {
            return static_cast<sizetype>(static_cast<const char*>(_last1) - static_cast<const char*>(_first1));
        }
    };

    raze_always_inline void operator()(void* first1, void* last1, void* first2, void* first3) const noexcept {
        this->dispatch(first1, last1, first2, first3);
    }
};

constexpr inline auto __swap_3_ranges = options::function_with_traits<swap_3_ranges_t>;

__RAZE_ALGORITHM_NAMESPACE_END

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(__RAZE_MT_SWAP3RANGES_EXPORTED)
#  define RAZE_ALGO_CORE_ALREADY_INCLUDED 1
#  include <src/raze/arch/AutoMultiTarget.h>
#  undef  RAZE_ALGO_CORE_ALREADY_INCLUDED
#endif
#endif
