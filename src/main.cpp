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

    constexpr double frequency_a = 440.0;
    constexpr double frequency_b = 880.0;

    constexpr double amplitude_a = 0.5;
    constexpr double amplitude_b = 0.3;

    const std::string filename = "additive.wav";

    // 生成信号 A
    std::vector<double> samples_a = sine_wave(
        sample_rate,
        frequency_a,
        duration,
        amplitude_a
    );

    // 生成信号 B
    std::vector<double> samples_b = sine_wave(
        sample_rate,
        frequency_b,
        duration,
        amplitude_b
    );

    // 加法合成
    std::vector<double> mixed_samples = additive_synthesis(
        samples_a,
        samples_b
    );

    // PCM16 量化
    std::vector<std::int16_t> pcm_samples = convert_to_pcm16(
        mixed_samples
    );

    // 导出 WAV 文件
    bool success = write_wav(
        filename,
        pcm_samples,
        sample_rate
    );

    // 检查写入状态
    if (!success){
        std::cerr << "Failed to write WAV file." << std::endl;
        return 1;
    }

    std::cout << "WAV file created successfully." << std::endl;

    return 0;
}