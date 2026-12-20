#include <iostream>
#include <vector>
#include <cmath>

int main(){
    const int sample_rate = 48000;//采样率
    const double frequency = 440.0;
    const double duration = 1.0;//持续时间
    const double amplitude = 1.0;
    const double pi = 3.141592653589793;
    std::vector<double> time_points;//采样点对应时间
    int total_samples = sample_rate * duration;
    
    std::vector<double> phase_point;



    for(int n = 0;n<total_samples;n++){
        double t = static_cast<double>(n)/sample_rate;
        //static_cast<double>(n)以double形式参与这次运算
        //但不改变本身的形式
        time_points.push_back(t);

    }

    for(double t : time_points){
        double phase = 2 * pi * frequency * t;
        phase_point.push_back(phase);

    }

    
    return 0;
}
