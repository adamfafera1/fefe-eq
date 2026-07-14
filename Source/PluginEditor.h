#pragma once

#include <JuceHeader.h>
#include <array>

#include "PluginProcessor.h"
#include "FefeEQLookAndFeel.h"
#include "WaveformDisplay.h"

class FefeEQAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit FefeEQAudioProcessorEditor(FefeEQAudioProcessor&);
    ~FefeEQAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void configureBandSlider(juce::Slider& slider);
    void configureOutputKnob(juce::Slider& slider);
    void configureBandLabel(juce::Label& label, const juce::String& text);
    void configureFreqLabel(juce::Label& label, const juce::String& text);

    FefeEQAudioProcessor& processorRef;
    FefeEQLookAndFeel lookAndFeel;

    WaveformDisplay waveformDisplay;

    std::array<juce::Slider, FefeEQAudioProcessor::kNumBands> bandSliders;
    std::array<juce::Label, FefeEQAudioProcessor::kNumBands> bandLabels;
    std::array<juce::Label, FefeEQAudioProcessor::kNumBands> freqLabels;

    juce::Slider outputSlider;
    juce::Label outputLabel;
    juce::TextButton resetButton { "Reset" };

    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, FefeEQAudioProcessor::kNumBands> bandAttachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outputAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FefeEQAudioProcessorEditor)
};
