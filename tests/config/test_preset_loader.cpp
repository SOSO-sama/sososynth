#include <iostream>
#include "config/preset_loader.h"

int main(){
    SynthConfig config = load_preset("presets/additive.json");

    std::cout << config.name << std::endl;
    std::cout << config.sample_rate << std::endl;
    std::cout << config.duration << std::endl;
    std::cout << config.synthesis.type << std::endl;

    for (const auto& osc : config.synthesis.oscillators){
        std::cout << osc.waveform << " "
                  << osc.frequency << " "
                  << osc.amplitude << std::endl;
    }

    return 0;
}