#include "WaveformDisplay.h"

namespace
{
constexpr int kDisplaySamples = 512;
constexpr int kRefreshHz = 30;
} // namespace

WaveformDisplay::WaveformDisplay(WaveformCapture& captureRef)
    : capture(captureRef)
{
    startTimerHz(kRefreshHz);
}

void WaveformDisplay::timerCallback()
{
    rebuildPaths();
    repaint();
}

void WaveformDisplay::rebuildPaths()
{
    capture.copyRecentSamples(inputSamples, outputSamples, kDisplaySamples);

    inputPath.clear();
    outputPath.clear();

    if (inputSamples.size() < 2)
        return;

    const auto bounds = getLocalBounds().toFloat().reduced(8.0f, 14.0f);
    const float midY = bounds.getCentreY();
    const float halfHeight = bounds.getHeight() * 0.42f;
    const float xStep = bounds.getWidth() / static_cast<float>(inputSamples.size() - 1);

    auto buildPath = [&](const juce::Array<float>& samples, juce::Path& path)
    {
        path.startNewSubPath(bounds.getX(), midY);

        for (int i = 0; i < samples.size(); ++i)
        {
            const float x = bounds.getX() + static_cast<float>(i) * xStep;
            const float y = midY - juce::jlimit(-1.0f, 1.0f, samples[i]) * halfHeight;
            path.lineTo(x, y);
        }
    };

    buildPath(inputSamples, inputPath);
    buildPath(outputSamples, outputPath);
}

void WaveformDisplay::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    g.setColour(FefeEQLookAndFeel::panel().darker(0.15f));
    g.fillRoundedRectangle(bounds, 10.0f);

    g.setColour(FefeEQLookAndFeel::panelBorder());
    g.drawRoundedRectangle(bounds.reduced(0.5f), 10.0f, 1.0f);

    const auto plotArea = bounds.reduced(8.0f, 14.0f);
    g.setColour(FefeEQLookAndFeel::panelBorder().withAlpha(0.45f));
    g.drawHorizontalLine(juce::roundToInt(plotArea.getCentreY()), plotArea.getX(), plotArea.getRight());

    g.setFont(juce::Font(juce::FontOptions("Helvetica Neue", 10.0f, juce::Font::bold)));
    g.setColour(FefeEQLookAndFeel::textMuted());
    g.drawText("INPUT", juce::Rectangle<float>(plotArea.getX(), plotArea.getY(), 48.0f, 12.0f),
               juce::Justification::centredLeft,
               false);

    g.setColour(FefeEQLookAndFeel::textMuted().withAlpha(0.8f));
    g.drawText("OUTPUT",
               juce::Rectangle<float>(plotArea.getRight() - 56.0f, plotArea.getY(), 56.0f, 12.0f),
               juce::Justification::centredRight,
               false);

    if (! inputPath.isEmpty())
    {
        g.setColour(FefeEQLookAndFeel::textMuted().withAlpha(0.85f));
        g.strokePath(inputPath, juce::PathStrokeType(1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    if (! outputPath.isEmpty())
    {
        g.setColour(FefeEQLookAndFeel::accent());
        g.strokePath(outputPath, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }
}
