#include <raze/algorithm/find/OneOf.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_one_of(benchmark::State& state, Fn&& fn) {
    auto data = rb::make_iota<T>(rb::arg_size(state));
    if (!data.empty()) data[data.size() / 2] = rb::needle_value<T>();
    rb::bench_read<T>(state, data, std::forward<Fn>(fn));
}

template <class T>
static void register_type() {
    rb::register_triplet<T>("OneOf",
        [](benchmark::State& s) { run_one_of<T>(s, [](const auto& d) { return raze::algorithm::one_of(d, rb::unary_pred<T>()); }); },
        [](benchmark::State& s) { run_one_of<T>(s, [](const auto& d) { auto it = std::ranges::find_if(d, rb::unary_pred<T>()); return it != d.end() && std::ranges::none_of(++it, d.end(), rb::unary_pred<T>()); }); },
        [](benchmark::State& s) { run_one_of<T>(s, [](const auto& d) { return raze::algorithm::one_of[raze::options::fscalar](d, rb::unary_pred<T>()); }); });
}

void RegisterAll() { rb::register_all_types([]<class T>() { register_type<T>(); }); }
RAZE_BENCHMARK_MAIN();

