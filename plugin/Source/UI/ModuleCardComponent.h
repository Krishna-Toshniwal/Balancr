#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "CustomLookAndFeel.h"
#include <functional>

class ModuleCardComponent : public juce::Component
{
public:
    ModuleCardComponent (const juce::String& moduleTitle,
                         juce::Colour moduleAccentColour,
                         bool hasInputJack = true,
                         bool hasOutputJack = true);
    ~ModuleCardComponent() override = default;

    void paint (juce::Graphics& g) override;
    void resized() override;

    void setBypassed (bool isBypassed);
    bool isBypassed() const { return bypassed; }

    juce::Point<float> getInputJackPosition() const;
    juce::Point<float> getOutputJackPosition() const;

    juce::Button& getBypassButton() { return bypassButton; }

    const juce::String& getTitle() const { return title; }
    juce::Colour getAccentColour() const { return accentColour; }

    void setContentComponent (juce::Component* content);

    std::function<void()> onPrevClicked;
    std::function<void()> onNextClicked;

private:
    juce::String title;
    juce::Colour accentColour;
    bool hasInput = true;
    bool hasOutput = true;
    bool bypassed = false;

    juce::TextButton prevButton { "◀" };
    juce::TextButton nextButton { "▶" };
    juce::TextButton bypassButton;
    juce::Component* contentComponent = nullptr;

    juce::Point<float> inJackPos;
    juce::Point<float> outJackPos;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ModuleCardComponent)
};
