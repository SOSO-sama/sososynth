#include "config/config_validator.h"
#include <stdexcept>//异常处理头文件
#include <cmath>
#include <limits>

void validate_config(const SynthConfig& config){
    if (config.version != 1){//验证配置格式，目前只支持1
        throw std::invalid_argument("unsupported preset version");
    }
    if (config.name.empty()){
        throw std::invalid_argument("Preset name cannot be empty.");
    }
    if (config.sample_rate<8000 || config.sample_rate>192000){//&&是and ||是or
        throw std::invalid_argument("Sample rate must be between 8000 and 192000 Hz.");
    }
    if (config.duration<=0 || !std::isfinite(config.duration)==true){//std::isfinite检查数值是否有限
        throw std::invalid_argument("Invalid duration.");
    }

    double total_samples = config.sample_rate * config.duration;

    if (!std::isfinite(total_samples) || total_samples < 1.0 || total_samples > std::numeric_limits<int>::max()){
        throw std::invalid_argument("Invalid total sample count.");
    }
    if (config.output.empty()){
        throw std::invalid_argument("output filename cannot be empty.");
    }
    if (config.synthesis.oscillators.empty()){
        throw std::invalid_argument("At least one oscillator is required.");
    }

    const double estimated_bytes = total_samples * sizeof(double) * config.synthesis.oscillators.size();
    constexpr double max_memory_bytes = 256.0 * 1024 * 1024;
    if (estimated_bytes>max_memory_bytes){
        throw std::invalid_argument("Audio memory budget exceeded.");
    }

    for (const auto& osc : config.synthesis.oscillators){
        if (osc.frequency<=0 || !std::isfinite(osc.frequency)){
        throw std::invalid_argument("Invalid oscillator frequency.");
        }
        if(osc.amplitude<0. ||osc.amplitude>1. ||!std::isfinite(osc.amplitude)){
            throw std::invalid_argument("Invalid oscillator amplitude.");
        }
    }
    
}