#include "PluginProcessor.h"
#include "PluginEditor.h"

DeeSpeakerArrayAudioProcessor::DeeSpeakerArrayAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    arrayParam = parameters.getRawParameterValue("ARRAY");
    powerParam = parameters.getRawParameterValue("POWER");
    mixParam = parameters.getRawParameterValue("MIX");
}

juce::AudioProcessorValueTreeState::ParameterLayout DeeSpeakerArrayAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back(std::make_unique<juce::AudioParameterChoice>("ARRAY", "Array", juce::StringArray { "4", "6", "8" }, 0));
    p.push_back(std::make_unique<juce::AudioParameterBool>("POWER", "Power", true));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("MIX", "Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.5f));
    return { p.begin(), p.end() };
}

void DeeSpeakerArrayAudioProcessor::Stage::prepare(int maxDelaySamples)
{
    leftDelay.assign((size_t) maxDelaySamples, 0.0f);
    rightDelay.assign((size_t) maxDelaySamples, 0.0f);
    reset();
}

void DeeSpeakerArrayAudioProcessor::Stage::reset()
{
    std::fill(leftDelay.begin(), leftDelay.end(), 0.0f);
    std::fill(rightDelay.begin(), rightDelay.end(), 0.0f);
    writePosition = 0;
    crossLowL = crossLowR = 0.0f;
}

inline void DeeSpeakerArrayAudioProcessor::Stage::process(float& left, float& right, float sampleRate)
{
    const int size = (int) leftDelay.size();
    if (size < 32) return;

    const int crossDelay = juce::jlimit(1, size - 1, (int) std::round(sampleRate * 0.00022));
    const int reflectionA = juce::jlimit(1, size - 1, (int) std::round(sampleRate * 0.0067));
    const int reflectionB = juce::jlimit(1, size - 1, (int) std::round(sampleRate * 0.0109));

    leftDelay[(size_t) writePosition] = left;
    rightDelay[(size_t) writePosition] = right;

    const auto read = [this, size](const std::vector<float>& buffer, int delay)
    {
        int index = writePosition - delay;
        while (index < 0) index += size;
        return buffer[(size_t) index];
    };

    const float oppositeL = read(rightDelay, crossDelay);
    const float oppositeR = read(leftDelay, crossDelay);
    const float alpha = 1.0f - std::exp(-juce::MathConstants<float>::twoPi * 1850.0f / sampleRate);
    crossLowL += alpha * (oppositeL - crossLowL);
    crossLowR += alpha * (oppositeR - crossLowR);

    const float earlyL = read(leftDelay, reflectionA) * 0.024f + read(leftDelay, reflectionB) * 0.014f;
    const float earlyR = read(rightDelay, reflectionA) * 0.024f + read(rightDelay, reflectionB) * 0.014f;
    constexpr float crossfeed = 0.075f;
    const float inL = left;
    const float inR = right;
    left  = inL * (1.0f - crossfeed * 0.48f) + crossLowL * crossfeed + earlyL;
    right = inR * (1.0f - crossfeed * 0.48f) + crossLowR * crossfeed + earlyR;

    if (++writePosition >= size) writePosition = 0;
}

void DeeSpeakerArrayAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;
    const int maxDelay = juce::jmax(2048, (int) std::ceil(sampleRate * 0.02) + 8);
    for (auto& stage : stages) stage.prepare(maxDelay);
}

void DeeSpeakerArrayAudioProcessor::releaseResources()
{
    for (auto& stage : stages) stage.reset();
}

bool DeeSpeakerArrayAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void DeeSpeakerArrayAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int samples = buffer.getNumSamples();
    if (buffer.getNumChannels() < 2) return;

    const bool powered = powerParam->load() > 0.5f;
    const float wet = juce::jlimit(0.0f, 1.0f, mixParam->load());
    const int choice = juce::jlimit(0, 2, (int) std::round(arrayParam->load()));
    const int activeStages = choice == 0 ? 4 : (choice == 1 ? 6 : 8);
    if (!powered || wet <= 0.0001f) return;

    auto* left = buffer.getWritePointer(0);
    auto* right = buffer.getWritePointer(1);
    for (int i = 0; i < samples; ++i)
    {
        const float dryL = left[i], dryR = right[i];
        float wetL = dryL, wetR = dryR;
        for (int s = 0; s < activeStages; ++s)
            stages[(size_t) s].process(wetL, wetR, (float) currentSampleRate);
        left[i] = dryL + (wetL - dryL) * wet;
        right[i] = dryR + (wetR - dryR) * wet;
    }
}

juce::AudioProcessorEditor* DeeSpeakerArrayAudioProcessor::createEditor()
{
    return new DeeSpeakerArrayAudioProcessorEditor(*this);
}

void DeeSpeakerArrayAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void DeeSpeakerArrayAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DeeSpeakerArrayAudioProcessor();
}
