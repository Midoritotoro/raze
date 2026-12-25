#include <raze/algorithm/partition/Gather.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T>
static void register_type() {
    auto pred = [](T x) { return x > T(100); };
    rb::register_one<T>("BM_RazeGather", [=](benchmark::State& s) {
        const auto src = rb::make_half_match<T>(rb::arg_size(s));
        rb::bench_inplace_reset<T>(s, src, [=](auto& w) { return raze::algorithm::gather(w, w.begin() + w.size() / 2, pred); }, 2);
    });
}

void RegisterAll() { rb::register_all_types<rb::type_list<raze::i32, raze::i64>>([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

