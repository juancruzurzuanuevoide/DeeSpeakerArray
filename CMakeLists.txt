cmake_minimum_required(VERSION 3.22)
project(DeeSpeakerArray VERSION 0.1.0)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(DeeSpeakerArray
    COMPANY_NAME "Zurkrax Audio"
    BUNDLE_ID "com.zurkrax.deespeakerarray"
    PLUGIN_MANUFACTURER_CODE ZrKx
    PLUGIN_CODE DsAr
    FORMATS VST3
    PRODUCT_NAME "DeeSpeaker Array"
    DESCRIPTION "Vintage stereo monitor-space processor"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    VST3_CATEGORIES Fx)

juce_generate_juce_header(DeeSpeakerArray)

target_sources(DeeSpeakerArray PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_compile_features(DeeSpeakerArray PRIVATE cxx_std_20)
target_compile_definitions(DeeSpeakerArray PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(DeeSpeakerArray PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags)
