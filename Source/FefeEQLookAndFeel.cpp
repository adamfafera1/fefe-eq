#include "FefeEQLookAndFeel.h"

FefeEQLookAndFeel::FefeEQLookAndFeel()
{
    setColour(juce::ResizableWindow::backgroundColourId, background());
    setColour(juce::Label::textColourId, textPrimary());
    setColour(juce::TextButton::buttonColourId, panel());
    setColour(juce::TextButton::buttonOnColourId, accentDim());
    setColour(juce::TextButton::textColourOffId, textPrimary());
    setColour(juce::TextButton::textColourOnId, textPrimary());
    setColour(juce::Slider::textBoxTextColourId, textPrimary());
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff12151a));
    setColour(juce::Slider::textBoxOutlineColourId, panelBorder());
    setColour(juce::Slider::textBoxHighlightColourId, accent().withAlpha(0.35f));

    titleFont = juce::Font(juce::FontOptions("Helvetica Neue", 18.0f, juce::Font::bold));
    uiFont = juce::Font(juce::FontOptions("Helvetica Neue", 13.0f, juce::Font::plain));
}

void FefeEQLookAndFeel::drawRotarySlider(juce::Graphics& g,
                                           int x,
                                           int y,
                                           int width,
                                           int height,
                                           float sliderPosProportional,
                                           float rotaryStartAngle,
                                           float rotaryEndAngle,
                                           juce::Slider& slider)
{
    juce::ignoreUnused(slider);

    const auto bounds = juce::Rectangle<float>(static_cast<float>(x),
                                               static_cast<float>(y),
                                               static_cast<float>(width),
                                               static_cast<float>(height))
                            .reduced(8.0f);

    const float radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const float centreX = bounds.getCentreX();
    const float centreY = bounds.getCentreY();
    const float arcRadius = radius - 6.0f;
    const float lineWidth = 4.0f;

    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    g.setColour(trackBackground());
    g.drawEllipse(centreX - arcRadius, centreY - arcRadius, arcRadius * 2.0f, arcRadius * 2.0f, lineWidth);

    juce::Path valueArc;
    valueArc.addCentredArc(centreX,
                           centreY,
                           arcRadius,
                           arcRadius,
                           0.0f,
                           rotaryStartAngle,
                           angle,
                           true);
    g.setColour(accent());
    g.strokePath(valueArc, juce::PathStrokeType(lineWidth, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::ColourGradient knobFill(juce::Colour(0xff2d333d), centreX, centreY - radius * 0.35f,
                                  juce::Colour(0xff171b22), centreX, centreY + radius * 0.55f,
                                  false);
    g.setGradientFill(knobFill);
    g.fillEllipse(centreX - radius * 0.62f, centreY - radius * 0.62f, radius * 1.24f, radius * 1.24f);

    g.setColour(panelBorder());
    g.drawEllipse(centreX - radius * 0.62f, centreY - radius * 0.62f, radius * 1.24f, radius * 1.24f, 1.0f);

    juce::Path pointer;
    const float pointerLength = radius * 0.42f;
    pointer.startNewSubPath(centreX, centreY - 4.0f);
    pointer.lineTo(centreX + std::sin(angle) * pointerLength, centreY - std::cos(angle) * pointerLength);
    g.setColour(textPrimary());
    g.strokePath(pointer, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float unityAngle = rotaryStartAngle + 0.5f * (rotaryEndAngle - rotaryStartAngle);
    const float tickInner = arcRadius - 8.0f;
    const float tickOuter = arcRadius + 2.0f;
    g.setColour(textMuted().withAlpha(0.85f));
    g.drawLine(centreX + std::sin(unityAngle) * tickInner,
               centreY - std::cos(unityAngle) * tickInner,
               centreX + std::sin(unityAngle) * tickOuter,
               centreY - std::cos(unityAngle) * tickOuter,
               1.5f);
}

void FefeEQLookAndFeel::drawLinearSlider(juce::Graphics& g,
                                         int x,
                                         int y,
                                         int width,
                                         int height,
                                         float sliderPos,
                                         float minSliderPos,
                                         float maxSliderPos,
                                         juce::Slider::SliderStyle style,
                                         juce::Slider& slider)
{
    juce::ignoreUnused(style, slider);

    const auto trackBounds = juce::Rectangle<float>(static_cast<float>(x),
                                                    static_cast<float>(y),
                                                    static_cast<float>(width),
                                                    static_cast<float>(height))
                                 .reduced(10.0f, 4.0f);

    const float trackWidth = 6.0f;
    const float trackX = trackBounds.getCentreX() - trackWidth * 0.5f;
    const float trackTop = trackBounds.getY();
    const float trackBottom = trackBounds.getBottom();
    const float trackHeight = trackBottom - trackTop;

    g.setColour(trackBackground());
    g.fillRoundedRectangle(trackX, trackTop, trackWidth, trackHeight, trackWidth * 0.5f);

    const float unityY = trackTop + trackHeight * 0.5f;
    g.setColour(panelBorder().withAlpha(0.9f));
    g.drawHorizontalLine(juce::roundToInt(unityY), trackX - 4.0f, trackX + trackWidth + 4.0f);

    const float thumbRadius = 7.0f;
    const float thumbCentreY = juce::jlimit(trackTop + thumbRadius, trackBottom - thumbRadius, sliderPos);
    const float thumbCentreX = trackBounds.getCentreX();

    const float valueTop = juce::jmin(thumbCentreY, unityY);
    const float valueBottom = juce::jmax(thumbCentreY, unityY);
    if (valueBottom - valueTop > 1.0f)
    {
        g.setColour(accent().withAlpha(0.85f));
        g.fillRoundedRectangle(trackX + 1.0f, valueTop, trackWidth - 2.0f, valueBottom - valueTop, 2.0f);
    }

    juce::ColourGradient thumbFill(juce::Colour(0xff3a424f), thumbCentreX, thumbCentreY - thumbRadius,
                                   juce::Colour(0xff1a1f27), thumbCentreX, thumbCentreY + thumbRadius,
                                   false);
    g.setGradientFill(thumbFill);
    g.fillEllipse(thumbCentreX - thumbRadius, thumbCentreY - thumbRadius, thumbRadius * 2.0f, thumbRadius * 2.0f);

    g.setColour(accent());
    g.drawEllipse(thumbCentreX - thumbRadius, thumbCentreY - thumbRadius, thumbRadius * 2.0f, thumbRadius * 2.0f, 1.5f);

    juce::ignoreUnused(minSliderPos, maxSliderPos);
}

void FefeEQLookAndFeel::drawButtonBackground(juce::Graphics& g,
                                               juce::Button& button,
                                               const juce::Colour& backgroundColour,
                                               bool shouldDrawButtonAsHighlighted,
                                               bool shouldDrawButtonAsDown)
{
    juce::ignoreUnused(backgroundColour);

    auto bounds = button.getLocalBounds().toFloat().reduced(0.5f);
    const float cornerSize = 8.0f;

    juce::Colour fill = panel();
    juce::Colour border = panelBorder();

    if (shouldDrawButtonAsDown)
    {
        fill = accentDim().withAlpha(0.35f);
        border = accent();
    }
    else if (shouldDrawButtonAsHighlighted)
    {
        fill = juce::Colour(0xff2a313c);
        border = accent().withAlpha(0.65f);
    }

    g.setColour(fill);
    g.fillRoundedRectangle(bounds, cornerSize);
    g.setColour(border);
    g.drawRoundedRectangle(bounds, cornerSize, 1.0f);
}

void FefeEQLookAndFeel::drawButtonText(juce::Graphics& g,
                                         juce::TextButton& button,
                                         bool shouldDrawButtonAsHighlighted,
                                         bool shouldDrawButtonAsDown)
{
    juce::ignoreUnused(shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);

    g.setFont(getTextButtonFont(button, button.getHeight()));
    g.setColour(textPrimary());
    g.drawText(button.getButtonText(), button.getLocalBounds(), juce::Justification::centred, false);
}

juce::Font FefeEQLookAndFeel::getLabelFont(juce::Label&)
{
    return uiFont;
}

juce::Font FefeEQLookAndFeel::getTextButtonFont(juce::TextButton&, int buttonHeight)
{
    return uiFont.withHeight(juce::jmin(13.0f, static_cast<float>(buttonHeight) * 0.55f));
}
