#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "CustomLookAndFeel.h"
#include <vector>

struct ChainTabInfo
{
    juce::String badge;
    juce::String name;
    juce::Colour color;
    bool isBypassed = false;
};

class ChainTabBarComponent : public juce::Component, public juce::Timer
{
public:
    ChainTabBarComponent();
    ~ChainTabBarComponent() override;

    void setActiveTab (int index);
    int getActiveTab() const { return activeTabIndex; }

    juce::Point<float> getTabBottomJackPosition (int index) const;

    void setModuleBypassed (int index, bool bypassed);
    void setSignalLevel (int wireIndex, float level);

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

    void mouseMove (const juce::MouseEvent& e) override;
    void mouseExit (const juce::MouseEvent& e) override;
    void mouseDown (const juce::MouseEvent& e) override;

    std::function<void(int newIndex)> onTabSelected;
    std::function<void()> onPrevClicked;
    std::function<void()> onNextClicked;

private:
    std::vector<ChainTabInfo> tabs;
    int activeTabIndex = 0;
    int hoveredTabIndex = -1;

    juce::TextButton prevButton { "◀ PREV" };
    juce::TextButton nextButton { "NEXT ▶" };

    float wireSignals[7] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    float animationPhase = 0.0f;

    juce::Rectangle<float> getTabBounds (int index) const;
    juce::Rectangle<float> getTabsArea() const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChainTabBarComponent)
};
