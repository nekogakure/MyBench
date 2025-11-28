#include "bench_utils.h"

#include <algorithm>

double median(std::vector<double> v) {
        if (v.empty())
                return 0.0;
        std::ranges::sort(v);
        const size_t n = v.size();
        if (n % 2 == 1)
                return v[n / 2];
        return 0.5 * (v[n / 2 - 1] + v[n / 2]);
}

double mean(const std::vector<double> &v) {
        if (v.empty())
                return 0.0;
        double s = 0.0;
        for (const double x : v)
                s += x;
        return s / static_cast<double>(v.size());
}