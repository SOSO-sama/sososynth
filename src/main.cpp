
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>

#include "audio/wav_writer.h"
#include "dsp/oscillator.h"
#include "dsp/additive.h"

int main(){

    constexpr int sample_rate = 48000;
    constexpr double duration = 3.0;

    const std::string filename = "additive.wav";

    // 存储多个振荡器信号
    std::vector<std::vector<double>> signals;

    // 生成振荡器 A
    signals.push_back(
        sine_wave(sample_rate, 440.0, duration, 0.5)
    );

    // 生成振荡器 B
    signals.push_back(
        sine_wave(sample_rate, 880.0, duration, 0.3)
    );

    // 生成振荡器 C
    signals.push_back(
        sine_wave(sample_rate, 1320.0, duration, 0.1)
    );

    // 多振荡器加法合成
    std::vector<double> mixed_samples =
        additive_synthesis(signals);

    // PCM16 量化
    std::vector<std::int16_t> pcm_samples =
        convert_to_pcm16(mixed_samples);

    // 导出 WAV 文件
    bool success = write_wav(
        filename,
        pcm_samples,
        sample_rate
    );

    if (!success){
        std::cerr << "Failed to write WAV file." << std::endl;
        return 1;
    }

    std::cout << "WAV file created successfully." << std::endl;

    return 0;
}
