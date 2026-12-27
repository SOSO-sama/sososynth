#pragma once

#include <string>
#include <vector>
#include <cstdint>

struct OscillatorConfig{
    std::string waveform;
    double frequency;
    double amplitude;
};//单个振荡器参数

struct SynthesisConfig{
    std::string type;
    std::vector<OscillatorConfig> oscillators;
};//合成算法类型以及多个振荡器参数

struct SynthConfig{
    int version;
    std::string name;
    std::uint32_t sample_rate;
    double duration;
    std::string output;
    SynthesisConfig synthesis;
};//整个合成器配置
