#pragma once
#include <string>

struct Benchmark {
        virtual ~Benchmark() = default;
        [[nodiscard]] virtual std::string name() const = 0;
        virtual void run(size_t size, size_t iters, unsigned threads) = 0;
};

Benchmark *create_cpu_bench(const std::string &bench_name);