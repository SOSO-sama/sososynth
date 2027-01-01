# sososynth

> An experimental C++ sound synthesis engine exploring digital signal processing, glitch aesthetics, and future LLM-assisted sound design.

![C++](https://img.shields.io/badge/C%2B%2B-DSP-purple)
![Status](https://img.shields.io/badge/Status-Early%20Prototype-orange)

## Overview

sososynth is a personal research and engineering project focused on understanding digital audio from the ground up. The current prototype renders sound offline using multiple sinusoidal oscillators and exports a mono PCM16 WAV file. LLM control is planned, not yet implemented.

**Audio example:** [additive.wav](./additive.wav)

## Quick start

Requirements: Git and a C++17-compatible compiler. The offline renderer does not require an external audio library.

```bash
git clone https://github.com/SOSO-sama/sososynth.git
cd sososynth
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/dsp/oscillator.cpp src/dsp/additive.cpp src/audio/wav_writer.cpp -o build/sososynth
(cd build && ./sososynth)
```

The current entry point is configured to render a three-second, 48 kHz mono file named `additive.wav` using sine oscillators at 440, 880 and 1320 Hz.

## Development status

| Feature | Status |
| --- | --- |
| Sine-wave oscillator | Implemented |
| Additive synthesis | Implemented |
| PCM16 conversion and WAV export | Implemented |
| JSON preset loader | Implemented separately |
| Preset validation | Initial implementation |
| Preset-driven renderer | In development; main still uses fixed parameters |
| FM, envelopes, glitch processing | Planned |
| LLM-assisted parameter generation | Planned |
| Real-time audio, GUI, VST3 / AU | Planned |

## Signal flow

```text
Oscillator A ─┐
Oscillator B ─┼─> Additive mixing ─> PCM16 conversion ─> WAV
Oscillator C ─┘
```

## Project structure

```text
sososynth/
├── include/    # Public headers
├── src/
│   ├── audio/  # WAV writer
│   ├── config/ # Preset loading and validation
│   ├── dsp/    # Oscillator and additive synthesis
│   └── main.cpp
├── presets/
├── tests/
└── third_party/
```

The preset loader uses [nlohmann/json](https://github.com/nlohmann/json).

## Roadmap

- **v0.1 — Offline engine:** preset integration, safe sample-range handling, explicit WAV byte order, automated tests and reproducible builds.
- **Next — Sound synthesis:** FM, envelopes, additional oscillators and glitch processing.
- **Future — Intelligent sound design:** LLM-based parameter generation and experimental sound optimization.
- **Long term — Interactive audio:** real-time processing, GUI and potential plugin integration.

## Author

[SOSO-sama](https://github.com/SOSO-sama) · Computer music, DSP and audio software.

[Portfolio](https://soso-sama.github.io/)
