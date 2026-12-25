#include <raze/algorithm/find/NoneOfEqual.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_none_of_equal(benchmark::State& state, Fn&& fn) {
    const auto data = rb::make_iota<T>(rb::arg_size(state));
    rb::bench_read<T>(state, data, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    rb::register_triplet<T>("NoneOfEqual",
        [](benchmark::State& s) { run_none_of_equal<T>(s, [](const auto& d) { return raze::algorithm::none_of_equal(d, rb::needle_value<T>()); }); },
        [](benchmark::State& s) { run_none_of_equal<T>(s, [](const auto& d) { return std::ranges::none_of(d, [](T x) { return x == rb::needle_value<T>(); }); }); },
        [](benchmark::State& s) { run_none_of_equal<T>(s, [](const auto& d) { return raze::algorithm::none_of_equal[raze::options::fscalar](d, rb::needle_value<T>()); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

