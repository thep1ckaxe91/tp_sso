#include <benchmark/benchmark.h>
#include <string>
#include <algorithm>
#include <vector>
#include "tp_string.h"

static double p99(const std::vector<double>& v) {
    if (v.empty()) return 0.0;
    std::vector<double> copy = v;
    std::sort(copy.begin(), copy.end());
    size_t idx = static_cast<size_t>(0.99 * copy.size());
    return copy[std::min(idx, copy.size() - 1)];
}

static void BenchStdString_Small(benchmark::State& state) {
    for (auto _ : state) {
        std::string s("small");
        benchmark::DoNotOptimize(s);
    }
}
BENCHMARK(BenchStdString_Small)->Repetitions(100)->ComputeStatistics("p99", p99)->DisplayAggregatesOnly(true);

static void BenchTpString_Small(benchmark::State& state) {
    for (auto _ : state) {
        tp::string s("small");
        benchmark::DoNotOptimize(s);
    }
}
BENCHMARK(BenchTpString_Small)->Repetitions(100)->ComputeStatistics("p99", p99)->DisplayAggregatesOnly(true);

static void BenchStdString_Large(benchmark::State& state) {
    for (auto _ : state) {
        std::string s("this is a relatively large string that should bypass sso");
        benchmark::DoNotOptimize(s);
    }
}
BENCHMARK(BenchStdString_Large)->Repetitions(100)->ComputeStatistics("p99", p99)->DisplayAggregatesOnly(true);

static void BenchTpString_Large(benchmark::State& state) {
    for (auto _ : state) {
        tp::string s("this is a relatively large string that should bypass sso");
        benchmark::DoNotOptimize(s);
    }
}
BENCHMARK(BenchTpString_Large)->Repetitions(100)->ComputeStatistics("p99", p99)->DisplayAggregatesOnly(true);

BENCHMARK_MAIN();
