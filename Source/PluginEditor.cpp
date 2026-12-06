#include "PluginEditor.h"

namespace
{
    const juce::Colour panel { 0xff252923 };
    const juce::Colour inset { 0xff171b18 };
    const juce::Colour brass { 0xffc49b60 };
    const juce::Colour cream { 0xffe8dfc8 };
    const juce::Colour muted { 0xffa89e88 };
}

DeeSpeakerArrayAudioProcessorEditor::DeeSpeakerArrayAudioProcessorEditor(DeeSpeakerArrayAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p),
      arrayAttachment(p.parameters, "ARRAY", arrayBox),
      powerAttachment(p.parameters, "POWER", powerButton),
      mixAttachment(p.parameters, "MIX", mixSlider)
{
    setSize(620, 360);
    arrayBox.setJustificationType(juce::Justification::centred);
    arrayBox.setColour(juce::ComboBox::backgroundColourId, inset);
    arrayBox.setColour(juce::ComboBox::textColourId, cream);
    arrayBox.setColour(juce::ComboBox::outlineColourId, brass);
    arrayBox.setColour(juce::ComboBox::arrowColourId, brass);
    addAndMakeVisible(arrayBox);

    powerButton.setClickingTogglesState(true);
    powerButton.setColour(juce::ToggleButton::textColourId, cream);
    powerButton.setColour(juce::ToggleButton::tickColourId, brass);
    addAndMakeVisible(powerButton);

    mixSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    mixSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 76, 22);
    mixSlider.setNumDecimalPlacesToDisplay(0);
    mixSlider.textFromValueFunction = [](double value)
    {
        return juce::String((int) std::round(value * 100.0)) + " %";
    };
    mixSlider.valueFromTextFunction = [](const juce::String& text)
    {
        return text.retainCharacters("0123456789.-").getDoubleValue() / 100.0;
    };
    mixSlider.setColour(juce::Slider::rotarySliderFillColourId, brass);
    mixSlider.setColour(juce::Slider::rotarySliderOutlineColourId, inset);
    mixSlider.setColour(juce::Slider::thumbColourId, cream);
    mixSlider.setColour(juce::Slider::textBoxTextColourId, cream);
    mixSlider.setColour(juce::Slider::textBoxBackgroundColourId, inset);
    mixSlider.setColour(juce::Slider::textBoxOutlineColourId, brass.withAlpha(0.5f));
    addAndMakeVisible(mixSlider);

    auto setupLabel = [this](juce::Label& label, const juce::String& text, int size, juce::Colour colour)
    {
        label.setText(text, juce::dontSendNotification);
        label.setFont(juce::Font(juce::FontOptions((float) size, juce::Font::bold)));
        label.setColour(juce::Label::textColourId, colour);
        label.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(label);
    };
    setupLabel(brandLabel, "ZURKRAX AUDIO  /  FIELD EQUIPMENT", 13, brass);
    setupLabel(modelLabel, "DEESPEAKER ARRAY", 27, cream);
    setupLabel(arrayLabel, "ARRAY CONFIGURATION", 11, muted);
    setupLabel(mixLabel, "DRY  -  WET", 11, muted);
    setupLabel(footerLabel, "STEREO MONITOR SPACE PROCESSOR  /  V. 0.1", 10, muted);
}

void DeeSpeakerArrayAudioProcessorEditor::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    g.fillAll(panel);
    g.setColour(juce::Colour(0xff343a32));
    g.fillRoundedRectangle(bounds.reduced(8.0f), 8.0f);
    g.setColour(brass.withAlpha(0.8f));
    g.drawRoundedRectangle(bounds.reduced(8.0f), 8.0f, 1.2f);
    g.setColour(inset);
    g.fillRoundedRectangle(juce::Rectangle<float>(28, 104, 564, 218), 5.0f);
    g.setColour(brass.withAlpha(0.55f));
    g.drawRoundedRectangle(juce::Rectangle<float>(28, 104, 564, 218), 5.0f, 1.0f);

    // Four engraved corner screws
    const std::array<juce::Point<float>, 4> screwPoints { juce::Point<float>(19,19), juce::Point<float>(601,19), juce::Point<float>(19,341), juce::Point<float>(601,341) };
    for (auto point : screwPoints)
    {
        g.setColour(juce::Colour(0xff77766b)); g.fillEllipse(point.x - 4, point.y - 4, 8, 8);
        g.setColour(juce::Colour(0xff272923)); g.drawLine(point.x - 2, point.y, point.x + 2, point.y, 1.0f);
    }
    g.setColour(brass.withAlpha(0.7f));
    g.drawLine(52, 91, 568, 91, 1.0f);
}

void DeeSpeakerArrayAudioProcessorEditor::resized()
{
    brandLabel.setBounds(40, 20, 540, 20);
    modelLabel.setBounds(40, 43, 540, 40);
    arrayLabel.setBounds(74, 128, 190, 22);
    mixLabel.setBounds(354, 128, 190, 22);
    arrayBox.setBounds(84, 169, 170, 42);
    powerButton.setBounds(262, 176, 96, 30);
    mixSlider.setBounds(362, 151, 174, 151);
    footerLabel.setBounds(40, 325, 540, 18);
}
