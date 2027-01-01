#include "dsp/normalization.h"
#include <cassert>
#include <iostream>
#include <cmath>

int main(){
    std::vector<double> samples = {0.5, -2.0, 1.0};

    double peak = find_peak(samples);

    assert(peak == 2.0);

    std::cout << "Test passed." << std::endl;

    std::vector<double> normalized = normalize_peak(samples, 1.0);

    assert(normalized.size() == samples.size());

    assert(std::abs(normalized[0] - 0.25) < 1e-9);
    assert(std::abs(normalized[1] - (-1.0)) < 1e-9);
    assert(std::abs(normalized[2] - 0.5) < 1e-9);

    std::cout << "Normalization test passed." << std::endl;

    //静音信号测试
    std::vector<double> silence = {0.0, 0.0, 0.0};

    std::vector<double> normalized_silence =
    normalize_peak(silence, 1.0);

    assert(normalized_silence == silence);

    std::cout << "Silence test passed." << std::endl;


    //空数组测试
    std::vector<double> empty_samples = {};

    std::vector<double> empty_sample = normalize_peak(empty_samples,1.0);
    assert(empty_sample == empty_samples);
    std::cout << "empty test passed." << std::endl;

    //非法目标峰值测试
    bool exception_caught = false;
    try{
        normalize_peak(samples,2.0);
    }
    catch (const std::invalid_argument& e){
        exception_caught=true;
    }
    assert(exception_caught);
    std::cout<<"Invalid target peak test passed."<<std::endl;

    return 0;
}