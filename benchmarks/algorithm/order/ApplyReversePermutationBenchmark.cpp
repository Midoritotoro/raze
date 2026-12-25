#include <raze/algorithm/order/ApplyReversePermutation.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T>
static void register_type() {
    rb::register_one<T>("BM_RazeApplyReversePermutation", [](benchmark::State& s) {
        const auto n = rb::arg_size(s);
        auto src = rb::make_iota<T>(n);
        std::vector<std::size_t> idx(n);
        std::iota(idx.begin(), idx.end(), 0);
        std::mt19937 rng(42u);
        std::shuffle(idx.begin(), idx.end(), rng);
        rb::bench_inplace_reset<T>(s, src, [&](auto& w) { raze::algorithm::apply_reverse_permutation(w, idx); }, 2);
    });
}

void RegisterAll() { rb::register_all_types<rb::type_list<raze::i32, raze::i64>>([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

