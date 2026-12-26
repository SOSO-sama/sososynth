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
        std::int16_t pcm_sample = static_cast<std::int16_t>(rounded_sample);//类型转换
        pcm_samples.push_back(pcm_sample);
    }
    return pcm_samples;
}


bool write_wav(
    const std::string& filename,
    const std::vector<std::int16_t>& pcm_samples,
    std::uint32_t sample_rate//声明一个 32 位无符号整数类型的参数，用来接收采样率，这个是文件规定
){
    // 计算 PCM 音频数据的总字节数
    std::uint32_t data_size =
    pcm_samples.size() * sizeof(std::int16_t);// 计算需要写入的总字节数：采样值数量 × 每个采样值的字节数
    // RIFF 大小 = 文件头 44 字节 - 开头 8 字节 + 音频数据大小
    std::uint32_t riff_size = 36 + data_size;

    constexpr std::uint32_t fmt_size = 16;
    std::ofstream file(filename,std::ios::binary);
    if (!file){
        return false;
    }
    
    file.write("RIFF",4);//"RIFF" 的起始地址开始，连续读取 4 个字节，写入文件。
    file.write(
        reinterpret_cast<const char*>(&riff_size),sizeof(riff_size)
        );
    file.write("WAVE",4);
    file.write("fmt ", 4);
    file.write(
        reinterpret_cast<const char*>(&fmt_size),sizeof(fmt_size)
        );
    file.write(
        reinterpret_cast<const char*>(pcm_samples.data()),// 获取音频数据的起始地址，并转换为按字节读取的指针类型
        data_size
        );//size() 计算有多少个元素，sizeof() 计算每个元素占多少字节。
    file.close();
    return file.good();
}