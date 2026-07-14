#pragma once

#include <JuceHeader.h>
#include <array>

#include "WaveformCapture.h"

class FefeEQAudioProcessor : public juce::AudioProcessor
{
public:
    static constexpr int kNumBands = 5;

    FefeEQAudioProcessor();
    ~FefeEQAudioProcessor() override;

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
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getApvts() { return apvts; }
    void resetParameters();
    WaveformCapture& getWaveformCapture() { return waveformCapture; }

private:
    using Filter = juce::dsp::IIR::Filter<float>;
    using EQChain = juce::dsp::ProcessorChain<Filter, Filter, Filter, Filter, Filter>;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void resetParametersToDefault();
    void updateBandCoefficients(int bandIndex, float gainDb);
    void updateAllBandCoefficients();
    float readMonoSum(const juce::AudioBuffer<float>& buffer, int sampleIndex) const;

    juce::AudioProcessorValueTreeState apvts;
    WaveformCapture waveformCapture;

    EQChain eqChain;
    std::array<juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear>, kNumBands> smoothedBandGains;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedOutputGain;

    std::array<juce::dsp::IIR::Coefficients<float>::Ptr, kNumBands> bandCoefficients;
    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FefeEQAudioProcessor)
};
