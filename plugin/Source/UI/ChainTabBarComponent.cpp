#include "ChainTabBarComponent.h"
#include <cmath>

ChainTabBarComponent::ChainTabBarComponent()
{
    tabs.push_back ({ "", "EQ", PaperTheme::C::inkBorder, false });
    tabs.push_back ({ "", "DYNAMICS", PaperTheme::C::inkBorder, false });
    tabs.push_back ({ "", "EXCITER", PaperTheme::C::inkBorder, false });
    tabs.push_back ({ "", "IMAGER", PaperTheme::C::inkBorder, false });
    tabs.push_back ({ "", "LIMITER", PaperTheme::C::inkBorder, false });

    prevButton.setButtonText ("< PREV");
    prevButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    prevButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlack);
    addAndMakeVisible (prevButton);
    prevButton.onClick = [this]
    {
        if (onPrevClicked)
            onPrevClicked();
    };

    nextButton.setButtonText ("NEXT >");
    nextButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    nextButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlack);
    addAndMakeVisible (nextButton);
    nextButton.onClick = [this]
    {
        if (onNextClicked)
            onNextClicked();
    };

    setMouseCursor (juce::MouseCursor::PointingHandCursor);
    startTimerHz (30);
}

ChainTabBarComponent::~ChainTabBarComponent()
{
    stopTimer();
}

void ChainTabBarComponent::setActiveTab (int index)
{
    if (index >= 0 && index < static_cast<int> (tabs.size()))
    {
        activeTabIndex = index;
        repaint();
    }
}

void ChainTabBarComponent::setModuleBypassed (int index, bool bypassed)
{
    if (index >= 0 && index < static_cast<int> (tabs.size()))
    {
        if (tabs[index].isBypassed != bypassed)
        {
            tabs[index].isBypassed = bypassed;
            repaint();
        }
    }
}

void ChainTabBarComponent::setSignalLevel (int wireIndex, float level)
{
    if (wireIndex >= 0 && wireIndex < 7)
    {
        wireSignals[wireIndex] = level;
    }
}

void ChainTabBarComponent::timerCallback()
{
    animationPhase += 0.04f;
    if (animationPhase > 1.0f)
        animationPhase -= 1.0f;

    repaint();
}

juce::Rectangle<float> ChainTabBarComponent::getTabsArea() const
{
    auto bounds = getLocalBounds().toFloat();
    float dockW = std::min (bounds.getWidth(), 560.0f);
    return bounds.withSizeKeepingCentre (dockW, bounds.getHeight());
}

juce::Rectangle<float> ChainTabBarComponent::getTabBounds (int index) const
{
    if (tabs.empty())
        return {};

    auto area = getTabsArea().reduced (4.0f, 2.0f);
    int numTabs = static_cast<int> (tabs.size());
    float gapW = 24.0f;
    float totalGaps = gapW * (numTabs - 1);
    float tabW = (area.getWidth() - totalGaps) / numTabs;

    float tabX = area.getX() + index * (tabW + gapW);
    float tabH = area.getHeight() - 4.0f;

    return juce::Rectangle<float> (tabX, area.getY() + 1.0f, tabW, tabH);
}

juce::Point<float> ChainTabBarComponent::getTabBottomJackPosition (int index) const
{
    auto tb = getTabBounds (index);
    return getBounds().toFloat().getTopLeft() + juce::Point<float> (tb.getCentreX(), tb.getBottom());
}

void ChainTabBarComponent::paint (juce::Graphics& g)
{
    int numTabs = static_cast<int> (tabs.size());
    for (int i = 0; i < numTabs; ++i)
    {
        auto tabBounds = getTabBounds (i);
        const auto& info = tabs[i];
        bool isActive = (i == activeTabIndex);
        bool isHover = (i == hoveredTabIndex);

        g.setColour ((isActive || isHover) ? PaperTheme::C::inkBlack : PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (13.0f, true));
        g.drawFittedText (info.name, tabBounds.toNearestInt(), juce::Justification::centred, 1);

        if (isActive)
        {
            float lineW = std::min (tabBounds.getWidth() * 0.45f, 36.0f);
            float cx = tabBounds.getCentreX();
            float ly = tabBounds.getBottom() - 2.0f;
            g.setColour (PaperTheme::C::inkBlack);
            g.fillRect (cx - lineW * 0.5f, ly, lineW, 2.0f);
        }
    }
}

void ChainTabBarComponent::resized()
{
    prevButton.setVisible (false);
    nextButton.setVisible (false);
}

void ChainTabBarComponent::mouseMove (const juce::MouseEvent& e)
{
    int newHover = -1;
    for (int i = 0; i < static_cast<int> (tabs.size()); ++i)
    {
        if (getTabBounds (i).contains (e.position))
        {
            newHover = i;
            break;
        }
    }

    if (newHover != hoveredTabIndex)
    {
        hoveredTabIndex = newHover;
        repaint();
    }
}

void ChainTabBarComponent::mouseExit (const juce::MouseEvent&)
{
    if (hoveredTabIndex != -1)
    {
        hoveredTabIndex = -1;
        repaint();
    }
}

void ChainTabBarComponent::mouseDown (const juce::MouseEvent& e)
{
    for (int i = 0; i < static_cast<int> (tabs.size()); ++i)
    {
        if (getTabBounds (i).contains (e.position))
        {
            if (activeTabIndex != i)
            {
                setActiveTab (i);
                if (onTabSelected)
                    onTabSelected (i);
            }
            break;
        }
    }
}
