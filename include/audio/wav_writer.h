#pragma once
#include <vector>
#include <cstdint>
#include <string>

std::vector<std::int16_t> convert_to_pcm16(
    const std::vector<double>& samples
);
bool write_wav(
    const std::string& filename,
    const std::vector<std::int16_t>& pcm_samples,
    std::uint32_t sample_rate//声明一个 32 位无符号整数类型的参数，用来接收采样率，这个是文件规定
);