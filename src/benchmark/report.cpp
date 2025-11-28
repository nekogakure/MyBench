#include "report.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <sstream>

namespace bench {

static std::string human_readable(double v) {
    const char* units[] = {"", "K", "M", "G", "T"};
    int u = 0;
    while (v >= 1000.0 && u < 4) {
        v /= 1000.0;
        ++u;
    }
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(v < 10.0 ? 2 : v < 100.0 ? 1 : 0) << v << units[u];
    return ss.str();
}

static int calc_score(const double ops, const double reference, const int max_score) {
    if (reference <= 0.0) return 0;
    const double raw = ops / reference * static_cast<double>(max_score);
    int s = static_cast<int>(std::lround(raw));
    s = std::clamp(s, 0, max_score);
    return s;
}

static std::string make_bar(const int score, const int max_score, const int width) {
    if (width <= 0 || max_score <= 0) return "";
    int filled = static_cast<int>(std::round(static_cast<double>(score) / static_cast<double>(max_score) * width));
    filled = std::clamp(filled, 0, width);
    std::string bar;
    bar.reserve(width);
    for (int i = 0; i < filled; ++i) bar.push_back('#');
    for (int i = filled; i < width; ++i) bar.push_back('-');
    return bar;
}

void generate_report(const double cpu_ops_per_sec, const double gpu_ops_per_sec, const ReportOptions &opt) {
    const int cpu_score = calc_score(cpu_ops_per_sec, opt.cpu_ref, opt.max_score);
    const int gpu_score = calc_score(gpu_ops_per_sec, opt.gpu_ref, opt.max_score);
    const int combined = static_cast<int>(std::lround((cpu_score + gpu_score) / 2.0));

    std::cout << "\n=== Benchmark Report ===\n\n";

    std::cout << std::left << std::setw(8) << "Target" << std::setw(16) << "Throughput" << std::setw(12)
              << "Score" << "Visualization\n";
    std::cout << std::string(60, '-') << "\n";

    std::cout << std::left << std::setw(8) << "CPU"
              << std::setw(16) << (human_readable(cpu_ops_per_sec) + " ops/s")
              << std::setw(6) << cpu_score << " / " << opt.max_score << "  "
              << "[" << make_bar(cpu_score, opt.max_score, opt.bar_width) << "]\n";

    std::cout << std::left << std::setw(8) << "GPU"
              << std::setw(16) << (human_readable(gpu_ops_per_sec) + " ops/s")
              << std::setw(6) << gpu_score << " / " << opt.max_score << "  "
              << "[" << make_bar(gpu_score, opt.max_score, opt.bar_width) << "]\n";

    std::cout << std::string(60, '-') << "\n";
    std::cout << "Combined score: " << combined << " / " << opt.max_score << "  "
              << "[" << make_bar(combined, opt.max_score, opt.bar_width) << "]\n\n";
}

} // namespace bench

