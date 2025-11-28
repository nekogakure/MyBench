#pragma once

namespace bench {

struct ReportOptions {
    double cpu_ref = 1e9;   // CPU の基準 ops/sec
    double gpu_ref = 5e9;   // GPU の基準 ops/sec
    int max_score = 1000;   // スコアの最大値
    int bar_width = 40;     // 表示するバー幅
};

void generate_report(double cpu_ops_per_sec, double gpu_ops_per_sec, const ReportOptions &opt = ReportOptions());

} // namespace bench
