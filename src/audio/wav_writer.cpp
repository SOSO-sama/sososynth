#include "audio/wav_writer.h"
#include <fstream>
#include <cstdint>
#include <cmath>

std::vector<std::int16_t> convert_to_pcm16(
    const std::vector<double>& samples
){
    constexpr double pcm_max = 32767.0;
    std::vector<std::int16_t> pcm_samples;
    pcm_samples.reserve(samples.size());

    for(double sample : samples){
        double scaled_sample = sample * pcm_max;
        double rounded_sample = std::round(scaled_sample);//四舍五入
        std::int16_t pcm_sample = static_cast<std::int16_t>(rounded_sample);
        pcm_samples.push_back(pcm_sample);
    }
    return pcm_samples;
}