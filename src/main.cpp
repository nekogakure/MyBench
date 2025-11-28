#include <iostream>
#include <string>
#include <thread>

#include "benchmark/bench.h"

int main(const int argc, char **argv) {
        std::string bench = "matmul";
        size_t size = 512;
        size_t iters = 3;
        unsigned threads = std::thread::hardware_concurrency();

        for (int i = 1; i < argc; ++i) {
                std::string a = argv[i];
                if (a == "--bench" && i + 1 < argc) {
                        bench = argv[++i];
                } else if (a == "--size" && i + 1 < argc) {
                        size = std::stoul(argv[++i]);
                } else if (a == "--iters" && i + 1 < argc) {
                        iters = std::stoul(argv[++i]);
                } else if (a == "--threads" && i + 1 < argc) {
                        threads = static_cast<unsigned>(std::stoul(argv[++i]));
                } else if (a == "--help") {
                        std::cout << "Usage: MyBench [--bench matmul|memcpy|axpy] [--size N|bytes] "
                                     "[--iters n] [--threads n]\n";
                        return 0;
                }
        }

        Benchmark *b = create_cpu_bench(bench);
        if (!b) {
                std::cerr << "Unknown bench: " << bench << "\n";
                return 1;
        }

        std::cout << "Running bench=" << bench << " size=" << size << " iters=" << iters
                  << " threads=" << threads << "\n";
        b->run(size, iters, threads);
        delete b;
        return 0;
}