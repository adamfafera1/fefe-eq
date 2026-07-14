#pragma once

#include <JuceHeader.h>

class FefeEQLookAndFeel : public juce::LookAndFeel_V4
{
public:
    FefeEQLookAndFeel();

    void drawRotarySlider(juce::Graphics& g,
                          int x,
                          int y,
                          int width,
                          int height,
                          float sliderPosProportional,
                          float rotaryStartAngle,
                          float rotaryEndAngle,
                          juce::Slider& slider) override;

    void drawLinearSlider(juce::Graphics& g,
                          int x,
                          int y,
                          int width,
                          int height,
                          float sliderPos,
                          float minSliderPos,
                          float maxSliderPos,
                          juce::Slider::SliderStyle style,
                          juce::Slider& slider) override;

    void drawButtonBackground(juce::Graphics& g,
                              juce::Button& button,
                              const juce::Colour& backgroundColour,
                              bool shouldDrawButtonAsHighlighted,
                              bool shouldDrawButtonAsDown) override;

    void drawButtonText(juce::Graphics& g,
                        juce::TextButton& button,
                        bool shouldDrawButtonAsHighlighted,
                        bool shouldDrawButtonAsDown) override;

    juce::Font getLabelFont(juce::Label&) override;
    juce::Font getTextButtonFont(juce::TextButton&, int buttonHeight) override;

    static juce::Colour background() { return juce::Colour(0xff15181e); }
    static juce::Colour panel() { return juce::Colour(0xff1f242d); }
    static juce::Colour panelBorder() { return juce::Colour(0xff2f3642); }
    static juce::Colour accent() { return juce::Colour(0xff5ec8ff); }
    static juce::Colour accentDim() { return juce::Colour(0xff3a8fbf); }
    static juce::Colour textPrimary() { return juce::Colour(0xffeef1f6); }
    static juce::Colour textMuted() { return juce::Colour(0xff8d96a3); }
    static juce::Colour trackBackground() { return juce::Colour(0xff2a303a); }

private:
    juce::Font titleFont;
    juce::Font uiFont;
};
