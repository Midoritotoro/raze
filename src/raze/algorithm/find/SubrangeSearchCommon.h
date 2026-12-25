#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_FIND_SUBRANGESEARCHCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_FIND_SUBRANGESEARCHCOMMON_H_
#include <raze/vx/Algorithm.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <predicated_vector_tag Tag, class Value, class Predicate, class Projection1, class Projection2>
raze_always_inline bool subrange_verify_middle(
    const Value* cand_mid, const Value* needle_mid, sizetype mid_len,
    Predicate& pred, Projection1& proj1, Projection2& proj2)
{
    if (mid_len == 0) return true;

    if constexpr (vx::vla_tag_type<Tag>) {
        return algorithm::for_each_predicated<Tag>(mid_len, [&](sizetype off, const typename Tag::mask_type& pg) raze_always_inline_lambda -> bool {
            const auto mask = vx::convert<Value>(algorithm::invoke_pred(pred,
                algorithm::invoke_pred(proj1, vx::load<Tag>[vx::safe][pg](cand_mid + off)),
                algorithm::invoke_pred(proj2, vx::load<Tag>[vx::safe][pg](needle_mid + off))));
            return vx::all_of[pg](mask);
        });
    }
    else {
        using SingleTag = vx::simd<Value,
            vx::resize_abi_t<vx::abi_t<Tag>, Tag::size() / meta::size_v<Tag>>>;
        constexpr auto step = static_cast<sizetype>(SingleTag::size());

        while (mid_len >= step) {
            const auto mask = pred(
                proj1(vx::load<SingleTag>(cand_mid)),
                proj2(vx::load<SingleTag>(needle_mid)));

            if (!vx::all_of(mask)) return false;

            cand_mid += step;
            needle_mid += step;
            mid_len -= step;
        }

        if (mid_len > 0) {
            const auto pg = vx::first_n(mid_len, options::as<typename SingleTag::mask_type>());
            const auto mask = vx::convert<Value>(pred(
                proj1(vx::load<SingleTag>[vx::safe][pg](cand_mid)),
                proj2(vx::load<SingleTag>[vx::safe][pg](needle_mid))));
            return vx::all_of[pg](mask);
        }

        return true;
    }
}

template <class Value, class Predicate, class Projection1, class Projection2, class LongVerifyFn>
raze_always_inline bool subrange_verify_tail_middle(
    const Value* cand_mid, const Value* needle_mid, sizetype mid_len,
    Predicate& pred, Projection1& proj1, Projection2& proj2, LongVerifyFn&& long_fn)
{
    if (mid_len == 0) return true;

    if (mid_len * sizeof(Value) < 32) {
        raze_novec_loop((sizetype i = 0; i < mid_len; ++i), {
            if (!algorithm::invoke(pred, algorithm::invoke(proj1, cand_mid[i]), algorithm::invoke(proj2, needle_mid[i]))) return false;
        })
        return true;
    }

    return long_fn(cand_mid, needle_mid, mid_len);
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
