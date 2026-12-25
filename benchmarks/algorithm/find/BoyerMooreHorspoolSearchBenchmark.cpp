#include <raze/algorithm/find/BoyerMooreHorspoolSearch.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

template <class T, class Fn>
static void run_bmh(benchmark::State& state, Fn&& fn) {
    const auto [hay, pat] = rb::make_subrange_data<T>(rb::arg_size(state, 0), rb::arg_size(state, 1), rb::arg_size(state, 2));
    rb::bench_binary_read<T>(state, hay, pat, std::forward<Fn>(fn), 1);
}

template <class T>
static void register_type() {
    rb::register_one<T>("BM_RazeBoyerMooreHorspoolSearch",
        [](benchmark::State& s) { run_bmh<T>(s, [](const auto& h, const auto& p) { return raze::algorithm::boyer_moore_horspool_search(h, p); }); },
        rb::search_end_cases);
    rb::register_one<T>("BM_StdSearch_ForBMH",
        [](benchmark::State& s) { run_bmh<T>(s, [](const auto& h, const auto& p) { return std::ranges::search(h, p); }); },
        rb::search_end_cases);
}

void RegisterAll() {
    register_type<raze::i8>();
    register_type<raze::i32>();
}
RAZE_BENCHMARK_MAIN();

