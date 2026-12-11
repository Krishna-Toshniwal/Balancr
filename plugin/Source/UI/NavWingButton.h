#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "CustomLookAndFeel.h"

class NavWingButton : public juce::Component
{
public:
    enum Direction { Left, Right };

    NavWingButton (Direction dir);
    ~NavWingButton() override = default;

    void setTargetModule (int moduleIndex, const juce::String& name, juce::Colour color);
    
    void paint (juce::Graphics& g) override;
    void mouseEnter (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;

    juce::Point<float> getJackPosition() const;

    std::function<void()> onClick;

private:
    Direction direction;
    int targetIndex = 0;
    juce::String moduleName { "01 EQ" };
    juce::Colour moduleColor { PaperTheme::C::inkTerracotta };
    bool isHovered = false;
    bool isDown = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NavWingButton)
};
