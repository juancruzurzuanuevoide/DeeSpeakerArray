# DeeSpeaker Array — VST3 source project

A JUCE-based stereo monitor-space effect prototype with a vintage hardware-style interface.

## Controls
- **ARRAY:** 4, 6, or 8 cascaded spatial stages.
- **POWER:** processing bypass.
- **MIX:** dry/wet blend.

## DSP status / important limitation
This is an original, experimental approximation. It uses cascaded frequency-dependent interaural crossfeed and low-level early-reflection taps. It is **not** a recovered copy of DOTEC-AUDIO DeeSpeaker's proprietary algorithm, and it has not yet been calibrated against controlled measurements of the original plugin. The 4/6/8 selector changes the number of cascaded stages, so higher settings intentionally produce a stronger effect and may alter tonal balance. Listen at matched loudness.

The current prototype has zero reported latency and stereo I/O. It is intended as a starting point for listening tests and further DSP tuning, not as a validated replacement for the commercial plugin.

## Build on Windows 10/11 (64-bit)

Requirements:
- Visual Studio 2022 with **Desktop development with C++**
- CMake 3.22+
- Git
- Internet connection on the first configure (CMake downloads JUCE 8.0.6)

Run `build_windows.bat`. The VST3 is generated under `build\DeeSpeakerArray_artefacts\Release\VST3\DeeSpeaker Array.vst3` and CMake is configured to copy it to the system VST3 folder after building when supported.

Then in Ableton Live: Preferences → Plug-Ins → enable VST3, rescan if necessary.

## Project layout
- `Source/PluginProcessor.*` — audio processing and parameters
- `Source/PluginEditor.*` — vintage front panel
- `CMakeLists.txt` — JUCE VST3 build configuration

## Future calibration work
To get closer to a specific monitor simulator, compare the original and this prototype using identical swept-sine, impulse, and stereo correlation tests at matched levels. Tune crossfeed spectrum, interaural delay, early-reflection timing/level, and frequency response based on those measurements.

## Easier Windows setup
For a mostly automatic setup, run `install_and_build_windows.bat`. It uses Windows Package Manager (winget) to install Git, CMake, and Visual Studio 2022 Build Tools with the C++ workload, then configures, builds, and copies the VST3 into the system VST3 folder. This downloads several gigabytes and may require Windows administrator approval. An internet connection is required.
