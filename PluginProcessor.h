#pragma once
#include <JuceHeader.h>
#include <array>
#include <vector>

class DeeSpeakerArrayAudioProcessor final : public juce::AudioProcessor
{
public:
    DeeSpeakerArrayAudioProcessor();
    ~DeeSpeakerArrayAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.12; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    struct Stage
    {
        std::vector<float> leftDelay, rightDelay;
        int writePosition = 0;
        float crossLowL = 0.0f, crossLowR = 0.0f;
        void prepare(int maxDelaySamples);
        void reset();
        inline void process(float& left, float& right, float sampleRate);
    };

    std::array<Stage, 8> stages;
    double currentSampleRate = 44100.0;
    std::atomic<float>* arrayParam = nullptr;
    std::atomic<float>* powerParam = nullptr;
    std::atomic<float>* mixParam = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeeSpeakerArrayAudioProcessor)
};
