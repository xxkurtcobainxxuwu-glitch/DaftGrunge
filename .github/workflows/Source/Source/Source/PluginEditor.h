#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class DaftLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider&) override;
};

class DaftGrungeEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit DaftGrungeEditor (DaftGrungeProcessor&);
    ~DaftGrungeEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void setupKnob (juce::Slider& s, const juce::String& name);

    DaftGrungeProcessor& processor;
    DaftLookAndFeel laf;

    juce::Slider satDrive, satLow, satHigh;
    juce::Slider fuzzDrive, fuzzLow, fuzzHigh;
    juce::Slider crunchDrive, crunchLow, crunchHigh;
    juce::Slider darkLight, gate, bitcrush, mix;
    juce::Slider masterIn, masterOut;
    juce::Slider killSpeed, pitchDepth, pitchSpeed, revDuration, tranceRate, tranceDepth, stutterRate, reduxDecim, tapeStop;

    juce::ToggleButton screamerBtn { "SCREAMER" };
    juce::ToggleButton holdBtn     { "HOLD" };
    juce::ToggleButton bypassBtn   { "BYPASS" };

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAtt;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> btnAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DaftGrungeEditor)
};
