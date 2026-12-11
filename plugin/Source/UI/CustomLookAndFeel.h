#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace PaperTheme {
    juce::FontOptions makeFont (float height, bool bold = false);

    namespace C {
        // Bloom Seafoam-Mint & Deep Slate-Teal Borderless Palette
        static const juce::Colour paperBg       { 0xff88c8b6 }; // Unified seafoam-mint canvas
        static const juce::Colour paperCard     { 0xff88c8b6 }; // Borderless card surface
        static const juce::Colour paperCardAlt  { 0xff7ebfae }; // Subtle inset
        static const juce::Colour paperScreen   { 0xff88c8b6 }; // Unified EQ screen
        static const juce::Colour inkGrid       { 0xff76b5a3 }; // Subtle grid lines
        static const juce::Colour inkGridMajor  { 0xff64a391 }; // Major grid lines

        // Deep Slate-Navy & Teal Strokes
        static const juce::Colour inkBlack      { 0xff182a2e }; // Deep slate-navy
        static const juce::Colour inkMuted      { 0xff3c5a60 }; // Muted slate-teal
        static const juce::Colour inkFaint      { 0xff6ca898 }; // Faint guide lines
        static const juce::Colour inkBorder     { 0xff2b4348 }; // Deep slate-teal

        // Cohesive Slate-Teal Accents
        static const juce::Colour inkTerracotta { 0xff2b4348 }; // Primary accent (EQ curve, active)
        static const juce::Colour inkBlueprint  { 0xff2b4348 }; // Active / meter accent
        static const juce::Colour inkForest     { 0xff182a2e }; // Play / active
        static const juce::Colour inkAmber      { 0xff2b4348 }; // Highlight
        static const juce::Colour inkPurple     { 0xff2b4348 }; // Accent

        // Active button fill
        static const juce::Colour paperButtonOn { 0xff76b5a3 };

        inline juce::FontOptions font (float height, bool bold = false)
        {
            return PaperTheme::makeFont (height, bold);
        }
    }
}

class CustomLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CustomLookAndFeel();
    ~CustomLookAndFeel() override = default;

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float minSliderPos, float maxSliderPos,
                           juce::Slider::SliderStyle style, juce::Slider& slider) override;

    void drawButtonBackground (juce::Graphics& g, juce::Button& button,
                               const juce::Colour& backgroundColour,
                               bool isMouseOver, bool isButtonDown) override;

    void drawButtonText (juce::Graphics& g, juce::TextButton& button,
                         bool isMouseOver, bool isButtonDown) override;

    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted,
                           bool shouldDrawButtonAsDown) override;

    void drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH,
                       juce::ComboBox& box) override;
    juce::Font getComboBoxFont (juce::ComboBox& box) override;
    void positionComboBoxText (juce::ComboBox& box, juce::Label& label) override;

    void drawPopupMenuBackground (juce::Graphics& g, int width, int height) override;
    void preparePopupMenuWindow (juce::Component& newWindow) override;
    void drawResizableFrame (juce::Graphics& g, int w, int h, const juce::BorderSize<int>& border) override;
    void drawPopupMenuItem (juce::Graphics& g, const juce::Rectangle<int>& area,
                            bool isSeparator, bool isActive, bool isHighlighted,
                            bool isTicked, bool hasSubMenu,
                            const juce::String& text, const juce::String& shortcutKeyText,
                            const juce::Drawable* icon, const juce::Colour* textColour) override;
    void drawPopupMenuSectionHeader (juce::Graphics& g, const juce::Rectangle<int>& area,
                                     const juce::String& sectionName) override;
    juce::Font getPopupMenuFont() override;
    juce::Component* getParentComponentForMenuOptions (const juce::PopupMenu::Options& options) override;
    juce::Typeface::Ptr getTypefaceForFont (const juce::Font& f) override;
    static juce::Typeface::Ptr getVarelaTypeface();

    // Hand-drawn Paper UI Helpers
    static void drawSketchRect (juce::Graphics& g, const juce::Rectangle<float>& bounds, float cornerRadius, juce::Colour strokeColour, float strokeWidth = 1.5f);
    static void drawSketchCard (juce::Graphics& g, const juce::Rectangle<float>& bounds, juce::Colour accentColour, const juce::String& title, bool isBypassed);
    static void drawSketchPort (juce::Graphics& g, float centerX, float centerY, float diameter, juce::Colour accentColour);
    static void drawSketchMeter (juce::Graphics& g, const juce::Rectangle<float>& bounds, float level0to1, bool isGainReduction, juce::Colour activeColour = PaperTheme::C::inkBlueprint);
};
