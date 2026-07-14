#pragma once

#include <JuceHeader.h>
#include <array>
#include <atomic>

class WaveformCapture
{
public:
    static constexpr int kCapacity = 4096;

    WaveformCapture();

    void reset();
    void push(float inputSample, float outputSample);
    void copyRecentSamples(juce::Array<float>& inputOut, juce::Array<float>& outputOut, int numSamples) const;

private:
    std::array<float, kCapacity> inputBuffer {};
    std::array<float, kCapacity> outputBuffer {};
    std::atomic<int> writeIndex { 0 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WaveformCapture)
};
