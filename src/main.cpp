#include <iostream>
#include <vector>

#include "audio/wav_writer.h"
#include "dsp/oscillator.h"


int main(){

    constexpr int sample_rate = 48000;
    constexpr double frequency = 440.0;
    constexpr double duration = 3.0;
    constexpr double amplitude = 0.5;
    const std::string filename = "out_put.wav";

    std::vector<double>samples =sine_wave(
        sample_rate,
        frequency,
        duration,
        amplitude
    );

    std::vector<std::int16_t>pcm_samples=convert_to_pcm16(
        samples
    );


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
