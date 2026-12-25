#include <raze/algorithm/transform/Hex.h>
#include <raze/algorithm/transform/Unhex.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

static void BM_RazeUnhex(benchmark::State& s) {
    const auto n = rb::arg_size(s);
    const auto raw = rb::make_iota<raze::u8>(n, 256);
    std::string hex(n * 2, '\0');
    raze::algorithm::hex(raw, hex.begin());
    std::vector<raze::u8> dst(n);
    for (auto _ : s) {
        benchmark::DoNotOptimize(hex);
        auto r = raze::algorithm::unhex(hex, dst.begin());
        benchmark::DoNotOptimize(r);
        benchmark::DoNotOptimize(dst);
        benchmark::ClobberMemory();
    }
    s.SetBytesProcessed(s.iterations() * static_cast<std::int64_t>(n * 3));
}

static void BM_RazeUnhexScalar(benchmark::State& s) {
    const auto n = rb::arg_size(s);
    const auto raw = rb::make_iota<raze::u8>(n, 256);
    std::string hex(n * 2, '\0');
    raze::algorithm::hex(raw, hex.begin());
    std::vector<raze::u8> dst(n);
    for (auto _ : s) {
        benchmark::DoNotOptimize(hex);
        auto r = raze::algorithm::unhex[raze::options::fscalar](hex, dst.begin());
        benchmark::DoNotOptimize(r);
        benchmark::DoNotOptimize(dst);
        benchmark::ClobberMemory();
    }
    s.SetBytesProcessed(s.iterations() * static_cast<std::int64_t>(n * 3));
}

void RegisterAll() {
    rb::register_one<raze::u8>("BM_RazeUnhex", BM_RazeUnhex);
    rb::register_one<raze::u8>("BM_RazeUnhexScalar", BM_RazeUnhexScalar);
}
RAZE_BENCHMARK_MAIN();

