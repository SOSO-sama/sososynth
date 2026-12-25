#include <vector>
#include <cmath>

std::vector<double> sine_wave(
    int sample_rate,
    double frequency,
    double duration,
    double amplitude
){
    constexpr double pi = 3.141592653589793;//表示该常量可以在编译期间确定
    int total_samples = sample_rate * duration;//全部的采样
    std::vector<double> samples;
    samples.reserve(total_samples);//reserve是提前申请内存



    for(int n = 0;n<total_samples;n++){
        double t = static_cast<double>(n)/sample_rate;
        //static_cast<double>(n)以double形式参与这次运算
        //但不改变本身的形式
        double phase = 2 * pi * frequency * t;
        double sample = amplitude * std::sin(phase);
        samples.push_back(sample);
    }
    return samples;
}