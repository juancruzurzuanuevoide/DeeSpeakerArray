#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class DeeSpeakerArrayAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit DeeSpeakerArrayAudioProcessorEditor(DeeSpeakerArrayAudioProcessor&);
    ~DeeSpeakerArrayAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    DeeSpeakerArrayAudioProcessor& processor;
    juce::ComboBox arrayBox;
    juce::ToggleButton powerButton { "POWER" };
    juce::Slider mixSlider;
    juce::Label arrayLabel, mixLabel, brandLabel, modelLabel, footerLabel;
    juce::AudioProcessorValueTreeState::ComboBoxAttachment arrayAttachment;
    juce::AudioProcessorValueTreeState::ButtonAttachment powerAttachment;
    juce::AudioProcessorValueTreeState::SliderAttachment mixAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeeSpeakerArrayAudioProcessorEditor)
};
