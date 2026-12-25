#include <raze/algorithm/find/FindNot.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_find_not(benchmark::State& state, Fn&& fn) {
    const auto n = rb::arg_size(state, 0);
    const auto pos = rb::arg_size(state, 1);
    std::vector<T> data(n, T(7));
    if (pos < n) data[pos] = T(9);
    rb::bench_read<T>(state, data, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    rb::register_triplet<T>("FindNot",
        [](benchmark::State& s) { run_find_not<T>(s, [](const auto& d) { return raze::algorithm::find_not(d, T(7)); }); },
        [](benchmark::State& s) { run_find_not<T>(s, [](const auto& d) { return std::ranges::find_if(d, [](T x) { return x != T(7); }); }); },
        [](benchmark::State& s) { run_find_not<T>(s, [](const auto& d) { return raze::algorithm::find_not[raze::options::fscalar](d, T(7)); }); },
        rb::end_pos_cases);
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

