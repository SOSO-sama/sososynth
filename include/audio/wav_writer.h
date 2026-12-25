#pragma once
#include <vector>
#include <cstdint>

std::vector<std::int16_t> convert_to_pcm16(
    const std::vector<double>& samples
);