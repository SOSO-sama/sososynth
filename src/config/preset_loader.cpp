#include "config/preset_loader.h"

#include <fstream>//文件读取
#include <stdexcept>//异常处理
#include <nlohmann/json.hpp>//JSON解析
#include <vector>

SynthConfig load_preset(
    const std::string& filename
){
    // 1. 打开 JSON 文件
    std::ifstream file(filename);

    // 2. 检查文件是否成功打开
    if (!file){
        throw std::runtime_error("Failed to open preset file.");
    }
    //解析json
    nlohmann::json data;
    file>>data;
    // 3. 创建 SynthConfig 对象
    SynthConfig config {};
    config.version = data.at("version").get<int>();
    config.name = data.at("name").get<std::string>();
    config.duration = data.at("duration").get<double>();
    config.output = data.at("output").get<std::string>();
    config.sample_rate = data.at("sample_rate").get<std::uint32_t>();
    
    //解析嵌套对象
    config.synthesis.type=data.at("synthesis").at("type").get<std::string>();
    //获取振荡器数组
    const auto& oscillators = data.at("synthesis").at("oscillators");

    //遍历振荡器数组
    for (const auto& oscillator :oscillators){
        OscillatorConfig osc{};
        osc.waveform = oscillator.at("waveform").get<std::string>();
        osc.frequency = oscillator.at("frequency").get<double>();
        osc.amplitude = oscillator.at("amplitude").get<double>();
        config.synthesis.oscillators.push_back(osc);
    }
    
    
    // 4. 返回 SynthConfig 对象
    return config;
}
