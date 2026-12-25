#include <raze/algorithm/find/OneOfEqual.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_one_of_equal(benchmark::State& state, Fn&& fn) {
    auto data = rb::make_iota<T>(rb::arg_size(state));
    if (!data.empty()) data[data.size() / 2] = rb::needle_value<T>();
    rb::bench_read<T>(state, data, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    rb::register_triplet<T>("OneOfEqual",
        [](benchmark::State& s) { run_one_of_equal<T>(s, [](const auto& d) { return raze::algorithm::one_of_equal(d, rb::needle_value<T>()); }); },
        [](benchmark::State& s) { run_one_of_equal<T>(s, [](const auto& d) { auto it = std::ranges::find(d, rb::needle_value<T>()); return it != d.end() && std::ranges::find(++it, d.end(), rb::needle_value<T>()) == d.end(); }); },
        [](benchmark::State& s) { run_one_of_equal<T>(s, [](const auto& d) { return raze::algorithm::one_of_equal[raze::options::fscalar](d, rb::needle_value<T>()); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

