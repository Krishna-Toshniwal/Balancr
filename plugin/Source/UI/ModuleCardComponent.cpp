#include "ModuleCardComponent.h"

ModuleCardComponent::ModuleCardComponent (const juce::String& moduleTitle,
                                          juce::Colour moduleAccentColour,
                                          bool hasIn,
                                          bool hasOut)
    : title (moduleTitle),
      accentColour (moduleAccentColour),
      hasInput (hasIn),
      hasOutput (hasOut)
{
    prevButton.setButtonText ("<");
    prevButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    prevButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlack);
    addAndMakeVisible (prevButton);
    prevButton.onClick = [this]
    {
        if (onPrevClicked)
            onPrevClicked();
    };

    nextButton.setButtonText (">");
    nextButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    nextButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlack);
    addAndMakeVisible (nextButton);
    nextButton.onClick = [this]
    {
        if (onNextClicked)
            onNextClicked();
    };

        bypassButton.setButtonText ("ON");
    bypassButton.setClickingTogglesState (true);
    bypassButton.setToggleState (false, juce::dontSendNotification); // false = not bypassed (ON)
    bypassButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    bypassButton.setColour (juce::TextButton::buttonOnColourId, PaperTheme::C::paperButtonOn);
    bypassButton.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkTerracotta);
    bypassButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkForest);
    addAndMakeVisible (bypassButton);

    bypassButton.onClick = [this]
    {
        // Toggle state true == parameter is bypassed
        setBypassed (bypassButton.getToggleState());
    };
}

void ModuleCardComponent::setBypassed (bool isBypassed)
{
    bypassed = isBypassed;
    bypassButton.setToggleState (bypassed, juce::dontSendNotification);
    bypassButton.setButtonText (bypassed ? "BYPASS" : "ON");
    repaint();
}

void ModuleCardComponent::setContentComponent (juce::Component* content)
{
    if (contentComponent != nullptr)
        removeChildComponent (contentComponent);

    contentComponent = content;
    if (contentComponent != nullptr)
    {
        addAndMakeVisible (contentComponent);
        resized();
    }
}

juce::Point<float> ModuleCardComponent::getInputJackPosition() const
{
    return getBounds().toFloat().getTopLeft() + inJackPos;
}

juce::Point<float> ModuleCardComponent::getOutputJackPosition() const
{
    return getBounds().toFloat().getTopLeft() + outJackPos;
}

void ModuleCardComponent::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Hand-drawn Paper Card
    CustomLookAndFeel::drawSketchCard (g, bounds, accentColour, title, bypassed);

    // Ports omitted for clean UI border
}

void ModuleCardComponent::resized()
{
    auto bounds = getLocalBounds();
    prevButton.setVisible (false);
    nextButton.setVisible (false);
    bypassButton.setVisible (false);

    inJackPos = juce::Point<float> (0.0f, static_cast<float> (bounds.getHeight() * 0.5f));
    outJackPos = juce::Point<float> (static_cast<float> (bounds.getWidth()), static_cast<float> (bounds.getHeight() * 0.5f));

    if (contentComponent != nullptr)
    {
        contentComponent->setBounds (bounds);
    }
}
