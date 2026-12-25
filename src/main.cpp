#include <iostream>
#include <vector>
#include <cmath>
#include "audio/wav_writer.h"

#include "dsp/oscillator.h"


int main(){
    const int sample_rate = 48000;//采样率
    const double frequency = 440.0;
    const double duration = 1.0;//持续时间
    const double amplitude = 1.0;

    auto samples=sine_wave(sample_rate,frequency,duration,amplitude);
    std::cout<<samples.size()<<"\n";

    return 0;
}
