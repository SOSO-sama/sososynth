#include "dsp/normalization.h"
#include <cmath>
#include <stdexcept>

double find_peak(const std::vector<double>& samples){
    double max_peak = 0.0;

    for (double sample : samples){
        if (!std::isfinite(sample)){
            throw std::invalid_argument ("Non-finite audio sample.");
        }//检测是否为有限数值
        double abs_sample=std::abs(sample);
        if (abs_sample>max_peak){
            max_peak = abs_sample;
        }
    }
    return max_peak;
}

std::vector<double> normalize_peak(
    const std::vector<double>& samples,
    double target_peak){

        std::vector<double>normalized_samples;
        normalized_samples.reserve(samples.size());

        double max_peak = find_peak(samples); 

        if (!std::isfinite(target_peak) || target_peak <= 0.0 ||target_peak > 1.0){
            throw std::invalid_argument("Invalid target peak.");
        }

        if (max_peak == 0){
            return samples;
        }

        for (double sample : samples){
            double new_sample = (sample / max_peak) * target_peak;
            normalized_samples.push_back(new_sample);
        }

        return normalized_samples;
    }
    
