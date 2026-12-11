#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

MasteringChainAudioProcessorEditor::MasteringChainAudioProcessorEditor (MasteringChainAudioProcessor& p)
    : AudioProcessorEditor (&p),
      processorRef (p),
      transportBar (p),
      eqView (p.getAPVTS(), p.getEQ(), p.getMeters()),
      multibandCompView (p.getAPVTS(), p.getMeters()),
      saturatorView (p.getAPVTS(), p.getMeters()),
      stereoImagerView (p.getAPVTS(), p.getMeters()),
      colorBassView (p.getAPVTS(), p.getColorBass(), p.getMeters()),
      limiterView (p.getAPVTS(), p.getMeters()),
      signalMap (p.getMeters()),
      eqCard ("01  PARAMETRIC EQUALIZER", PaperTheme::C::inkTerracotta, false, true),
      multibandCard ("02  3-BAND DYNAMICS PROCESSOR", PaperTheme::C::inkAmber, true, true),
      saturatorCard ("03  HARMONIC EXCITER & SATURATOR", PaperTheme::C::inkTerracotta, true, true),
      imagerCard ("04  STEREO IMAGING & CORRELATION", PaperTheme::C::inkBlueprint, true, true),
      colorBassCard ("05  COLOR BASS RESONATOR", PaperTheme::C::inkPurple, true, true),
      limiterCard ("06  TRUE-PEAK BRICKWALL LIMITER", PaperTheme::C::inkForest, true, false)
{
    setLookAndFeel (&customLookAndFeel);
    juce::LookAndFeel::setDefaultLookAndFeel (&customLookAndFeel);

    moduleCards = { &eqCard, &multibandCard, &saturatorCard, &imagerCard, &limiterCard };

    // Host views inside cards
    eqCard.setContentComponent (&eqView);
    multibandCard.setContentComponent (&multibandCompView);
    saturatorCard.setContentComponent (&saturatorView);
    imagerCard.setContentComponent (&stereoImagerView);
    colorBassCard.setContentComponent (&colorBassView);
    limiterCard.setContentComponent (&limiterView);

    // 1. Top Transport Bar
    addAndMakeVisible (transportBar);
    addAndMakeVisible (transportBar.getProgressBar());

    // 2. Tab Bar Strip
    addAndMakeVisible (chainTabBar);
    signalMapButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    signalMapButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlack);
    signalMapButton.getProperties().set ("fontSize", 10.0f);
    signalMapButton.onClick = [this] { showSignalMapPage (! signalMapPageShown); };
    addAndMakeVisible (signalMapButton);
    signalMap.onClose = [this] { showSignalMapPage (false); };
    addChildComponent (signalMap);

    // 3. Module Rack Cards (only active is visible initially)
    for (int i = 0; i < static_cast<int> (moduleCards.size()); ++i)
    {
        addChildComponent (moduleCards[i]);
        moduleCards[i]->setVisible (i == 0);

        // Header Faceplate Navigation Callbacks
        moduleCards[i]->onPrevClicked = [this] { navigatePrev(); };
        moduleCards[i]->onNextClicked = [this] { navigateNext(); };
    }

    // 4. Patch Cables Overlay disabled for clean UI
    patchCables.setVisible (false);

    // Tab Ribbon Navigation Callbacks
    chainTabBar.onPrevClicked = [this] { navigatePrev(); };
    chainTabBar.onNextClicked = [this] { navigateNext(); };

    chainTabBar.onTabSelected = [this] (int newIdx)
    {
        int dir = (newIdx >= currentModuleIndex) ? 1 : -1;
        setActiveModule (newIdx, dir);
    };

    // APVTS Bypass button attachments
    eqBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "eq_bypass", eqCard.getBypassButton());
    mbBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "mb_bypass", multibandCard.getBypassButton());
    satBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "sat_bypass", saturatorCard.getBypassButton());
    imgBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "img_bypass", imagerCard.getBypassButton());
    cbBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "cb_bypass", colorBassCard.getBypassButton());
    limBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "lim_bypass", limiterCard.getBypassButton());

    setSize (1180, 700);
    setResizable (true, true);
    setResizeLimits (960, 580, 1920, 1200);
    setWantsKeyboardFocus (true);

    startTimerHz (30);
}

MasteringChainAudioProcessorEditor::~MasteringChainAudioProcessorEditor()
{
    stopTimer();
    juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
    setLookAndFeel (nullptr);
}

void MasteringChainAudioProcessorEditor::navigatePrev()
{
    if (signalMapPageShown) { showSignalMapPage (false); return; }
    int count = static_cast<int> (moduleCards.size());
    int prevIdx = (currentModuleIndex - 1 + count) % count;
    setActiveModule (prevIdx, -1);
}

void MasteringChainAudioProcessorEditor::navigateNext()
{
    if (signalMapPageShown) { showSignalMapPage (false); return; }
    int count = static_cast<int> (moduleCards.size());
    int nextIdx = (currentModuleIndex + 1) % count;
    setActiveModule (nextIdx, 1);
}

void MasteringChainAudioProcessorEditor::setActiveModule (int newIndex, int direction)
{
    if (signalMapPageShown)
        showSignalMapPage (false);
    if (newIndex < 0 || newIndex >= static_cast<int> (moduleCards.size()))
        return;

    if (newIndex == currentModuleIndex && transitionProgress >= 1.0f)
        return;

    targetModuleIndex = newIndex;
    if (direction == 0)
        direction = (targetModuleIndex >= currentModuleIndex) ? 1 : -1;

    transitionDirection = direction;
    transitionProgress = 0.0f;

    // Trigger physical wire spring wobble (disabled)

    // Make both outgoing and incoming cards visible for slide transition
    for (int i = 0; i < static_cast<int> (moduleCards.size()); ++i)
    {
        moduleCards[i]->setVisible (i == currentModuleIndex || i == targetModuleIndex);
    }

    chainTabBar.setActiveTab (targetModuleIndex);
    resized();
}

void MasteringChainAudioProcessorEditor::showSignalMapPage (bool show)
{
    signalMapPageShown = show;
    signalMapButton.setButtonText (show ? "BACK TO CHAIN" : "SIGNAL MAP");
    signalMap.setVisible (show);
    if (show)
        signalMap.toFront (true);
    resized();
}

bool MasteringChainAudioProcessorEditor::keyPressed (const juce::KeyPress& key)
{
    if (key == juce::KeyPress::leftKey)
    {
        navigatePrev();
        return true;
    }
    else if (key == juce::KeyPress::rightKey)
    {
        navigateNext();
        return true;
    }

    return false;
}

juce::Rectangle<int> MasteringChainAudioProcessorEditor::getCenterStageBounds() const
{
    auto bounds = getLocalBounds().reduced (28, 16);
    bounds.removeFromTop (64 + 8 + 44 + 8);
    return bounds;
}

void MasteringChainAudioProcessorEditor::updatePatchCables()
{
    // Disabled for clean UI
}

void MasteringChainAudioProcessorEditor::timerCallback()
{
    auto& meters = processorRef.getMeters();

        // 1. Update Tab Bar signals and sync bypass states from APVTS attachments
    for (int i = 0; i < static_cast<int> (moduleCards.size()); ++i)
    {
        moduleCards[i]->setBypassed (moduleCards[i]->getBypassButton().getToggleState());
        chainTabBar.setSignalLevel (i, meters.wireSignalLevel[i].load());
        chainTabBar.setModuleBypassed (i, moduleCards[i]->isBypassed());
    }

    // 2. Animate module card transition if in progress
    if (transitionProgress < 1.0f)
    {
        transitionProgress += 0.14f;
        if (transitionProgress >= 1.0f)
        {
            transitionProgress = 1.0f;
            currentModuleIndex = targetModuleIndex;

            for (int i = 0; i < static_cast<int> (moduleCards.size()); ++i)
                moduleCards[i]->setVisible (i == currentModuleIndex);
        }

        resized();
    }

    // 3. Main stage patch cables disabled
}

void MasteringChainAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (PaperTheme::C::paperBg);
}

void MasteringChainAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds().reduced (28, 16);

    // 1. Top Transport Bar (Height 44px)
    transportBar.setBounds (bounds.removeFromTop (44));
    bounds.removeFromTop (6);

    // 2. Bottom Module Dock (Height 32px) + Scrubber (Height 6px)
    auto tabDock = bounds.removeFromBottom (32);
    chainTabBar.setBounds (tabDock);
    signalMapButton.setBounds (tabDock.getRight() - 122, tabDock.getY() + 1, 118, 29);
    bounds.removeFromBottom (4);
    transportBar.getProgressBar().setBounds (bounds.removeFromBottom (6));
    bounds.removeFromBottom (4);

    // 3. Main Stage: Module Rack Card takes full available area
    auto centerStage = bounds;

    if (signalMapPageShown)
    {
        for (auto* card : moduleCards)
            card->setVisible (false);
        signalMap.setBounds (centerStage);
        return;
    }

    if (transitionProgress >= 1.0f)
    {
        for (int i = 0; i < static_cast<int> (moduleCards.size()); ++i)
        {
            if (i == currentModuleIndex)
            {
                moduleCards[i]->setVisible (true);
                moduleCards[i]->setBounds (centerStage);
            }
            else
            {
                moduleCards[i]->setVisible (false);
            }
        }
    }
    else
    {
        // Smooth cubic ease-out slide animation
        float ease = 1.0f - std::pow (1.0f - transitionProgress, 3.0f);
        int slideDist = centerStage.getWidth() + 24;

        // Outgoing card
        int outX = centerStage.getX() - static_cast<int> (transitionDirection * ease * slideDist);
        moduleCards[currentModuleIndex]->setBounds (outX, centerStage.getY(), centerStage.getWidth(), centerStage.getHeight());
        moduleCards[currentModuleIndex]->setVisible (true);

        // Incoming card
        int inX = centerStage.getX() + static_cast<int> (transitionDirection * (1.0f - ease) * slideDist);
        moduleCards[targetModuleIndex]->setBounds (inX, centerStage.getY(), centerStage.getWidth(), centerStage.getHeight());
        moduleCards[targetModuleIndex]->setVisible (true);
    }

    // 4. Overlay animated patch cables disabled
    signalMap.setBounds (centerStage);
}
