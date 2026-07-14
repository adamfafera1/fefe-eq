#pragma once

#include <JuceHeader.h>
#include "WaveformCapture.h"
#include "FefeEQLookAndFeel.h"

class WaveformDisplay : public juce::Component,
                        private juce::Timer
{
public:
    explicit WaveformDisplay(WaveformCapture& capture);

    void paint(juce::Graphics& g) override;

private:
    void timerCallback() override;
    void rebuildPaths();

    WaveformCapture& capture;
    juce::Path inputPath;
    juce::Path outputPath;
    juce::Array<float> inputSamples;
    juce::Array<float> outputSamples;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WaveformDisplay)
};
