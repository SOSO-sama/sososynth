#include "dsp/additive.h"
#include <stdexcept>
#include <cstddef>

std::vector<double>additive_synthesis(
    const std::vector<double>& sample_a,
    const std::vector<double>& sample_b
){
    std::vector<double> mixed_samples;
    
    if (sample_a.size() != sample_b.size()){
        throw std::invalid_argument("Vector length mismatch.");
    }//异常抛出

    mixed_samples.reserve(sample_a.size());

    for (std::size_t i = 0;i < sample_a.size();++i){
        mixed_samples.push_back(sample_a[i]+sample_b[i]);
    }
    return mixed_samples;
}