# pragma once

#include <vector>

double find_peak(const std::vector<double>& samples);

std::vector<double> normalize_peak(
    const std::vector<double>& samples,
    double target_peak
);
