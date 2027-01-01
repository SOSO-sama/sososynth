#include <iostream>
#include <exception>
#include "config/preset_loader.h"
#include "config/config_validator.h"

int main(){
    try{
        SynthConfig config = load_preset("presets/additive.json");

        validate_config(config);

        std::cout << "Configuration is valid." << std::endl;
    }
    catch (const std::exception& e){
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}