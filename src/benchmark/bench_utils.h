#pragma once
#include <chrono>
#include <vector>

using Clock = std::chrono::high_resolution_clock;

struct Timer {
        using time_point = Clock::time_point;
        time_point start_time;
        void start() {
                start_time = Clock::now();
        }
        [[nodiscard]] double elapsed_ms() const {
                return std::chrono::duration<double, std::milli>(Clock::now() - start_time).count();
        }
};

double median(std::vector<double> v);
double mean(const std::vector<double> &v);
