#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>

class DaftGrungeProcessor : public juce::AudioProcessor
{
public:
    DaftGrungeProcessor();
    ~DaftGrungeProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Daft Grunge"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

    // Données partagées pour le Visualiseur CRT et les barres dB
    static constexpr int scopeSize = 512;
    std::array<float, scopeSize> scopeData {};
    std::atomic<int> scopeWritePos { 0 };
    std::atomic<float> inputPeak { 0.0f };
    std::atomic<float> outputPeak { 0.0f };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // Filtres Low/High Cut pour les 3 distos (Saturation, Fuzz, Crunch)
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> satLow, satHigh;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> fuzzLow, fuzzHigh;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> crunchLow, crunchHigh;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> screamerFilter;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> toneFilter;

    double currentSampleRate = 44100.0;
    double killPhase = 0.0;
    double pitchPhase = 0.0;
    double gatePhase = 0.0;
    float gateEnv = 0.0f;

    // Buffers pour Reverse / Stutter / Tape Stop
    std::vector<float> revBuffer;
    int revWritePos = 0;
    int revReadPos = 0;
    bool revPlayingBack = false;
    int revBlockCounter = 0;

    std::vector<float> stutterBuffer;
    int stutterPos = 0;
    float reduxHold = 0.0f;
    int reduxCounter = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DaftGrungeProcessor)
};
