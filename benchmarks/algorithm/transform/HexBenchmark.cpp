#include <raze/algorithm/transform/Hex.h>
#include <benchmarks/tools/BenchmarkHelper.h>

namespace rb = raze::bench;

static void BM_RazeHex(benchmark::State& s) {
    const auto n = rb::arg_size(s);
    const auto src = rb::make_iota<raze::u8>(n, 256);
    std::vector<char> dst(n * 2);
    for (auto _ : s) {
        benchmark::DoNotOptimize(src);
        auto r = raze::algorithm::hex(src, dst.begin());
        benchmark::DoNotOptimize(r);
        benchmark::DoNotOptimize(dst);
        benchmark::ClobberMemory();
    }
    s.SetBytesProcessed(s.iterations() * static_cast<std::int64_t>(n * 3));
}

static void BM_RazeHexScalar(benchmark::State& s) {
    const auto n = rb::arg_size(s);
    const auto src = rb::make_iota<raze::u8>(n, 256);
    std::vector<char> dst(n * 2);
    for (auto _ : s) {
        benchmark::DoNotOptimize(src);
        auto r = raze::algorithm::hex[raze::options::fscalar](src, dst.begin());
        benchmark::DoNotOptimize(r);
        benchmark::DoNotOptimize(dst);
        benchmark::ClobberMemory();
    }
    s.SetBytesProcessed(s.iterations() * static_cast<std::int64_t>(n * 3));
}

void RegisterAll() {
    rb::register_one<raze::u8>("BM_RazeHex", BM_RazeHex);
    rb::register_one<raze::u8>("BM_RazeHexScalar", BM_RazeHexScalar);
}
RAZE_BENCHMARK_MAIN();

