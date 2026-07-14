#include "PluginEditor.h"

namespace
{
constexpr int kEditorWidth = 480;
constexpr int kEditorHeight = 520;
constexpr int kWaveformHeight = 110;

const std::array<const char*, FefeEQAudioProcessor::kNumBands> kBandNames {
    "LOW", "LOW-MID", "MID", "HIGH-MID", "HIGH"
};

const std::array<const char*, FefeEQAudioProcessor::kNumBands> kBandFreqLabels {
    "80 Hz", "250 Hz", "1 kHz", "4 kHz", "12 kHz"
};

const std::array<const char*, FefeEQAudioProcessor::kNumBands> kBandParamIds {
    "band1", "band2", "band3", "band4", "band5"
};
} // namespace

FefeEQAudioProcessorEditor::FefeEQAudioProcessorEditor(FefeEQAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      processorRef(processor),
      waveformDisplay(processor.getWaveformCapture())
{
    setLookAndFeel(&lookAndFeel);

    addAndMakeVisible(waveformDisplay);

    for (int band = 0; band < FefeEQAudioProcessor::kNumBands; ++band)
    {
        configureBandSlider(bandSliders[static_cast<size_t>(band)]);
        addAndMakeVisible(bandSliders[static_cast<size_t>(band)]);

        configureBandLabel(bandLabels[static_cast<size_t>(band)], kBandNames[static_cast<size_t>(band)]);
        configureFreqLabel(freqLabels[static_cast<size_t>(band)], kBandFreqLabels[static_cast<size_t>(band)]);

        bandAttachments[static_cast<size_t>(band)] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                processorRef.getApvts(), kBandParamIds[static_cast<size_t>(band)], bandSliders[static_cast<size_t>(band)]);
    }

    configureOutputKnob(outputSlider);
    addAndMakeVisible(outputSlider);

    outputLabel.setText("OUTPUT", juce::dontSendNotification);
    outputLabel.setJustificationType(juce::Justification::centred);
    outputLabel.setColour(juce::Label::textColourId, FefeEQLookAndFeel::textMuted());
    outputLabel.setFont(juce::Font(juce::FontOptions("Helvetica Neue", 11.0f, juce::Font::bold)));
    addAndMakeVisible(outputLabel);

    resetButton.setLookAndFeel(&lookAndFeel);
    resetButton.onClick = [this]()
    {
        processorRef.resetParameters();
    };
    addAndMakeVisible(resetButton);

    outputAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processorRef.getApvts(), "output", outputSlider);

    setSize(kEditorWidth, kEditorHeight);
}

FefeEQAudioProcessorEditor::~FefeEQAudioProcessorEditor()
{
    for (auto& slider : bandSliders)
        slider.setLookAndFeel(nullptr);

    outputSlider.setLookAndFeel(nullptr);
    resetButton.setLookAndFeel(nullptr);
    setLookAndFeel(nullptr);
}

void FefeEQAudioProcessorEditor::configureBandSlider(juce::Slider& slider)
{
    slider.setLookAndFeel(&lookAndFeel);
    slider.setSliderStyle(juce::Slider::LinearVertical);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 24);
    slider.setNumDecimalPlacesToDisplay(1);
    slider.setTextValueSuffix(" dB");
    slider.setColour(juce::Slider::textBoxTextColourId, FefeEQLookAndFeel::textPrimary());
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff12151a));
    slider.setColour(juce::Slider::textBoxOutlineColourId, FefeEQLookAndFeel::panelBorder());
}

void FefeEQAudioProcessorEditor::configureOutputKnob(juce::Slider& slider)
{
    slider.setLookAndFeel(&lookAndFeel);
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setRotaryParameters(juce::MathConstants<float>::pi * 1.25f,
                               juce::MathConstants<float>::pi * 2.75f,
                               true);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 96, 26);
    slider.setNumDecimalPlacesToDisplay(1);
    slider.setTextValueSuffix(" dB");
    slider.setColour(juce::Slider::textBoxTextColourId, FefeEQLookAndFeel::textPrimary());
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff12151a));
    slider.setColour(juce::Slider::textBoxOutlineColourId, FefeEQLookAndFeel::panelBorder());
}

void FefeEQAudioProcessorEditor::configureBandLabel(juce::Label& label, const juce::String& text)
{
    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, FefeEQLookAndFeel::textMuted());
    label.setFont(juce::Font(juce::FontOptions("Helvetica Neue", 10.0f, juce::Font::bold)));
    addAndMakeVisible(label);
}

void FefeEQAudioProcessorEditor::configureFreqLabel(juce::Label& label, const juce::String& text)
{
    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, FefeEQLookAndFeel::textPrimary().withAlpha(0.75f));
    label.setFont(juce::Font(juce::FontOptions("Helvetica Neue", 10.0f, juce::Font::plain)));
    addAndMakeVisible(label);
}

void FefeEQAudioProcessorEditor::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    juce::ColourGradient backgroundGradient(FefeEQLookAndFeel::background().brighter(0.08f),
                                            bounds.getCentreX(),
                                            bounds.getY(),
                                            FefeEQLookAndFeel::background().darker(0.12f),
                                            bounds.getCentreX(),
                                            bounds.getBottom(),
                                            false);
    g.setGradientFill(backgroundGradient);
    g.fillAll();

    auto panelBounds = bounds.reduced(18.0f, 16.0f);
    panelBounds.removeFromTop(52.0f);

    g.setColour(FefeEQLookAndFeel::panel().withAlpha(0.95f));
    g.fillRoundedRectangle(panelBounds, 16.0f);

    g.setColour(FefeEQLookAndFeel::panelBorder());
    g.drawRoundedRectangle(panelBounds.reduced(0.5f), 16.0f, 1.0f);

    g.setFont(juce::Font(juce::FontOptions("Helvetica Neue", 22.0f, juce::Font::bold)));
    g.setColour(FefeEQLookAndFeel::textPrimary());
    g.drawText("FefeEQ", getLocalBounds().removeFromTop(42), juce::Justification::centred, false);

    g.setFont(juce::Font(juce::FontOptions("Helvetica Neue", 12.0f, juce::Font::plain)));
    g.setColour(FefeEQLookAndFeel::textMuted());
    g.drawText("5-Band Equalizer", getLocalBounds().withTrimmedTop(28).removeFromTop(20), juce::Justification::centred, false);
}

void FefeEQAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds().reduced(18, 16);
    bounds.removeFromTop(52);

    auto panel = bounds.reduced(14, 12);

    waveformDisplay.setBounds(panel.removeFromTop(kWaveformHeight));
    panel.removeFromTop(10);

    auto bottomRow = panel.removeFromBottom(118);
    panel.removeFromBottom(8);

    constexpr int resetWidth = 88;
    constexpr int resetHeight = 28;
    constexpr int outputWidth = 110;

    auto outputArea = bottomRow.removeFromLeft(outputWidth);
    bottomRow.removeFromLeft(12);
    resetButton.setBounds(bottomRow.getX(), bottomRow.getCentreY() - resetHeight / 2, resetWidth, resetHeight);

    outputLabel.setBounds(outputArea.removeFromTop(18));
    outputSlider.setBounds(outputArea);

    const int bandColumnWidth = panel.getWidth() / FefeEQAudioProcessor::kNumBands;

    for (int band = 0; band < FefeEQAudioProcessor::kNumBands; ++band)
    {
        auto column = panel.removeFromLeft(bandColumnWidth);

        bandLabels[static_cast<size_t>(band)].setBounds(column.removeFromTop(16));
        freqLabels[static_cast<size_t>(band)].setBounds(column.removeFromTop(16));
        column.removeFromTop(4);
        bandSliders[static_cast<size_t>(band)].setBounds(column);
    }
}
