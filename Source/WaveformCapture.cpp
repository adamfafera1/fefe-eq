#include "WaveformCapture.h"

WaveformCapture::WaveformCapture() = default;

void WaveformCapture::reset()
{
    inputBuffer.fill(0.0f);
    outputBuffer.fill(0.0f);
    writeIndex.store(0, std::memory_order_relaxed);
}

void WaveformCapture::push(float inputSample, float outputSample)
{
    const int index = writeIndex.fetch_add(1, std::memory_order_relaxed) % kCapacity;
    inputBuffer[static_cast<size_t>(index)] = inputSample;
    outputBuffer[static_cast<size_t>(index)] = outputSample;
}

void WaveformCapture::copyRecentSamples(juce::Array<float>& inputOut,
                                        juce::Array<float>& outputOut,
                                        int numSamples) const
{
    const int totalWritten = writeIndex.load(std::memory_order_acquire);
    const int count = juce::jmin(numSamples, totalWritten, kCapacity);
    inputOut.resize(count);
    outputOut.resize(count);

    if (count <= 0)
        return;

    const int newestIndex = (totalWritten - 1) % kCapacity;

    for (int i = 0; i < count; ++i)
    {
        const int sourceIndex = (newestIndex - (count - 1 - i) + kCapacity) % kCapacity;
        inputOut.set(i, inputBuffer[static_cast<size_t>(sourceIndex)]);
        outputOut.set(i, outputBuffer[static_cast<size_t>(sourceIndex)]);
    }
}
