#include "dsp/additive.h"
#include <stdexcept>
#include <cstddef>

std::vector<double> additive_synthesis(
    const std::vector<std::vector<double>>& signals
){
    std::vector<double> mixed_samples;

    // 检查输入是否为空
    if (signals.empty()){
        throw std::invalid_argument("Vector is empty.");
    }

    // 获取每个信号的采样点数量
    const std::size_t total_samples = signals[0].size();

    // 检查所有信号的长度是否一致
    for (const auto& signal : signals){
        if (signal.size() != total_samples){
            throw std::invalid_argument("Vector length mismatch.");
        }
    }

    // 预分配内存
    mixed_samples.reserve(total_samples);

    // 叠加所有信号
    for (std::size_t i = 0; i < total_samples; ++i){

        double mixed_sample = 0.0;

        for (const auto& signal : signals){
            mixed_sample += signal[i];
        }

        mixed_samples.push_back(mixed_sample);
    }

    return mixed_samples;
}