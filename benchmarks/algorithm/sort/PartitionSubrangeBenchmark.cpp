#include <raze/algorithm/sort/PartitionSubrange.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T>
static void register_type() {
    rb::register_one<T>("BM_RazePartitionSubrange", [](benchmark::State& s) {
        const auto src = rb::make_unsorted<T>(rb::arg_size(s));
        rb::bench_inplace_reset<T>(s, src, [](auto& w) {
            const auto n = w.size();
            raze::algorithm::partition_subrange(w, w.begin() + n / 4, w.begin() + (3 * n) / 4);
        });
    });
}

void RegisterAll() { rb::register_all_types<rb::type_list<raze::i32, raze::i64>>([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

