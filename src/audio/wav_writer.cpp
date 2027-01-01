#include "audio/wav_writer.h"
#include <fstream>
#include <cstdint>
#include <cmath>
#include <stdexcept>


std::vector<std::int16_t> convert_to_pcm16(
    const std::vector<double>& samples
){
    constexpr double pcm_max = 32767.0;
    std::vector<std::int16_t> pcm_samples;
    pcm_samples.reserve(samples.size());

    for(double sample : samples){
        if (!std::isfinite(sample)){
            throw std::invalid_argument ("Non-finite audio sample.");
        }//检测是否为有限数值
        if (sample < -1.0 ){
            sample = -1.0;      
        }
        if (sample > 1.0){
            sample = 1.0;
        }//硬削波算法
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
    std::uint32_t data_size = pcm_samples.size() * sizeof(std::int16_t);// 计算需要写入的总字节数：采样值数量 × 每个采样值的字节数
    // RIFF 大小 = 文件头 44 字节 - 开头 8 字节 + 音频数据大小
    std::uint32_t riff_size = 36 + data_size;

    constexpr std::uint32_t fmt_size = 16;

    constexpr std::uint16_t audio_format = 1;//Audio Format 用于告诉播放器，后面的音频数据应该按照什么编码方式进行解析。

    constexpr std::uint16_t num_channels = 1;

    constexpr std::uint16_t bits_per_sample = 16;//位深度，在数字音频中，它决定了我们能够多精细地记录声音的振幅。

    constexpr std::uint16_t block_align = num_channels * bits_per_sample/8;//采样帧

    std::uint32_t byte_rate = sample_rate * block_align;

    std::ofstream file(filename,std::ios::binary);
    if (!file){
        return false;
    }


    //一定要按照这个顺序写入
    file.write("RIFF",4);//"RIFF" 的起始地址开始，连续读取 4 个字节，写入文件。
    file.write(
        reinterpret_cast<const char*>(&riff_size),sizeof(riff_size)
        );
    file.write("WAVE",4);
    file.write("fmt ", 4);
    file.write(
        reinterpret_cast<const char*>(&fmt_size),sizeof(fmt_size)
        );

        // 写入 audio_format
    file.write(reinterpret_cast<const char*>(&audio_format),sizeof(audio_format));

        // 写入 num_channels
    file.write(reinterpret_cast<const char*>(&num_channels),sizeof(num_channels));
    
    file.write(reinterpret_cast<const char*>(&sample_rate),sizeof(sample_rate));

    file.write(reinterpret_cast<const char*>(&byte_rate),sizeof(byte_rate));
    
    file.write(reinterpret_cast<const char*>(&block_align),sizeof(block_align));

    file.write(reinterpret_cast<const char*>(&bits_per_sample),sizeof(bits_per_sample));

    file.write("data",4);

    file.write(reinterpret_cast<const char*>(&data_size),sizeof(data_size));

    file.write(
        reinterpret_cast<const char*>(pcm_samples.data()),// 获取音频数据的起始地址，并转换为按字节读取的指针类型
        data_size
        );//size() 计算有多少个元素，sizeof() 计算每个元素占多少字节。
    file.close();
    return file.good();
}