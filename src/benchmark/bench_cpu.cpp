#include <cmath>
#include <cstring>
#include <iostream>
#include <vector>

#include "bench.h"
#include "bench_utils.h"
#include "report.h"

using namespace std;

struct MatMulBench final : Benchmark {
        [[nodiscard]] std::string name() const override {
                return "matmul";
        }
        void run(const size_t N, const size_t iters, unsigned threads) override {
                // alloc
                vector<double> A(N * N), B(N * N), C(N * N);
                for (size_t i = 0; i < N * N; ++i) {
                        A[i] = 1.0;
                        B[i] = 1.0;
                        C[i] = 0.0;
                }

                auto single = [&] {
                        for (size_t i = 0; i < N; ++i) {
                                for (size_t k = 0; k < N; ++k) {
                                        const double aik = A[i * N + k];
                                        for (size_t j = 0; j < N; ++j) {
                                                C[i * N + j] += aik * B[k * N + j];
                                        }
                                }
                        }
                };

                vector<double> times;
                single();

                for (size_t it = 0; it < iters; ++it) {
                        ranges::fill(C, 0.0);
                        Timer t;
                        t.start();
                        single();
                        double ms = t.elapsed_ms();
                        times.push_back(ms);
                        cout << "run " << it << " time: " << ms << " ms" << endl;
                }

                const double med = median(times);
                const auto n = static_cast<double>(N);
                const double gflops = 2.0 * n * n * n / (med / 1000.0) / 1e9;
                cout << "Result: matmul N=" << N << " median_time_ms=" << med
                     << " GFLOPS=" << gflops << "\n";

                // Convert GFLOPS to ops/sec (approx): 1 GFLOP = 1e9 FLOPs
                const double ops_per_sec = gflops * 1e9;
                // No GPU data here; pass 0.0 for GPU
                bench::generate_report(ops_per_sec, 0.0);
        }
};

struct MemCpyBench final : Benchmark {
        [[nodiscard]] std::string name() const override {
                return "memcpy";
        }
        void run(const size_t bytes, const size_t iters, unsigned threads) override {
                vector<char> src(bytes), dst(bytes);
                for (size_t i = 0; i < bytes; ++i)
                        src[i] = static_cast<char>(i & 0xFF);
                memcpy(dst.data(), src.data(), bytes);

                vector<double> times;

                for (size_t it = 0; it < iters; ++it) {
                        Timer t;
                        t.start();
                        memcpy(dst.data(), src.data(), bytes);
                        double ms = t.elapsed_ms();
                        times.push_back(ms);
                        cout << "run " << it << " time: " << ms << " ms" << endl;
                }

                const double med = median(times);
                const double gbps = static_cast<double>(bytes) / (med / 1000.0) / 1e9;
                cout << "Result: memcpy bytes=" << bytes << " median_time_ms=" << med
                     << " GB/s=" << gbps << "\n";

                // Convert GB/s to bytes/sec (1 GB/s = 1e9 bytes/s)
                const double bytes_per_sec = gbps * 1e9;
                // treat bytes/sec as ops/sec for reporting purposes
                bench::generate_report(bytes_per_sec, 0.0);
        }
};

struct AXPYBench final : Benchmark {
        [[nodiscard]] std::string name() const override {
                return "axpy";
        }
        void run(const size_t N, const size_t iters, unsigned threads) override {
                vector<double> x(N), y(N);
                for (size_t i = 0; i < N; ++i) {
                        x[i] = 1.0;
                        y[i] = 2.0;
                }
                constexpr double a = 2.5;
                // warmup
                for (size_t i = 0; i < N; ++i)
                        y[i] = a * x[i] + y[i];

                vector<double> times;
                for (size_t it = 0; it < iters; ++it) {
                        // reset
                        for (size_t i = 0; i < N; ++i)
                                y[i] = 2.0;
                        Timer t;
                        t.start();
                        for (size_t i = 0; i < N; ++i)
                                y[i] = a * x[i] + y[i];
                        double ms = t.elapsed_ms();
                        times.push_back(ms);
                        cout << "run " << it << " time: " << ms << " ms" << endl;
                }
                const double med = median(times);
                const double bytes =
                        static_cast<double>(N) * sizeof(double) * 2; // read x and read/write y
                const double gbps = bytes / (med / 1000.0) / 1e9;
                cout << "Result: axpy N=" << N << " median_time_ms=" << med << " GB/s=" << gbps
                     << "\n";

                // Convert GB/s to bytes/sec
                const double bytes_per_sec = gbps * 1e9;
                bench::generate_report(bytes_per_sec, 0.0);
        }
};

Benchmark *create_cpu_bench(const std::string &bench_name) {
        if (bench_name == "matmul")
                return new MatMulBench();
        if (bench_name == "memcpy")
                return new MemCpyBench();
        if (bench_name == "axpy")
                return new AXPYBench();
        return nullptr;
}
