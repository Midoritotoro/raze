#include <raze/algorithm/numeric/Power.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

static void BM_RazePower(benchmark::State& s) {
    const auto n = rb::arg_size(s);
    std::uint64_t x = 3;
    for (auto _ : s) {
        benchmark::DoNotOptimize(x);
        auto r = raze::algorithm::power(x, n);
        benchmark::DoNotOptimize(r);
    }
}

static void BM_LinearPower(benchmark::State& s) {
    const auto n = rb::arg_size(s);
    std::uint64_t x = 3;
    for (auto _ : s) {
        benchmark::DoNotOptimize(x);
        std::uint64_t r = 1;
        for (std::size_t i = 0; i < n; ++i) r *= x;
        benchmark::DoNotOptimize(r);
    }
}

void RegisterAll() {
    constexpr std::array<std::int64_t, 4> exps{ 7, 15, 31, 63 };
    rb::register_one<raze::u64>("BM_RazePower", BM_RazePower, exps);
    rb::register_one<raze::u64>("BM_LinearPower", BM_LinearPower, exps);
}
RAZE_BENCHMARK_MAIN();
