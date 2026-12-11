#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include "UI/CustomLookAndFeel.h"
#include "UI/PatchCableComponent.h"
#include "UI/ModuleCardComponent.h"
#include "UI/TransportBarView.h"
#include "UI/ChainTabBarComponent.h"
#include "UI/EQModuleView.h"
#include "UI/MultibandCompView.h"
#include "UI/SaturatorView.h"
#include "UI/StereoImagerView.h"
#include "UI/LimiterView.h"
#include "UI/ColorBassView.h"
#include "UI/SignalMapView.h"
#include <array>

class MasteringChainAudioProcessorEditor : public juce::AudioProcessorEditor, public juce::Timer
{
public:
    explicit MasteringChainAudioProcessorEditor (MasteringChainAudioProcessor&);
    ~MasteringChainAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

    bool keyPressed (const juce::KeyPress& key) override;

    void setActiveModule (int newIndex, int direction = 0);
    void navigatePrev();
    void navigateNext();

private:
    MasteringChainAudioProcessor& processorRef;
    CustomLookAndFeel customLookAndFeel;

    // 1. Top Transport / Track Control Bar
    TransportBarView transportBar;

    // 2. Mastering Signal Chain Tab Panel Strip
    ChainTabBarComponent chainTabBar;
    juce::TextButton signalMapButton { "SIGNAL MAP" };
    SignalMapView signalMap;

    // 3. Module Views
    EQModuleView eqView;
    MultibandCompView multibandCompView;
    SaturatorView saturatorView;
    StereoImagerView stereoImagerView;
    ColorBassView colorBassView;
    LimiterView limiterView;

    // 4. Module Rack Cards
    ModuleCardComponent eqCard;
    ModuleCardComponent multibandCard;
    ModuleCardComponent saturatorCard;
    ModuleCardComponent imagerCard;
    ModuleCardComponent colorBassCard;
    ModuleCardComponent limiterCard;

    // Color Bass remains implemented and bypassed, but is intentionally not a
    // navigable UI module. Keep this array in lockstep with the five visible
    // tabs/cards so editor timer and layout loops never dereference a null slot.
    std::array<ModuleCardComponent*, 5> moduleCards;

    // 5. Animated Patch Cables Overlay
    PatchCableComponent patchCables;

    // Navigation and Transition Animation State
    int currentModuleIndex = 0;
    int targetModuleIndex = 0;
    float transitionProgress = 1.0f;
    int transitionDirection = 0; // -1 for left, +1 for right
    bool signalMapPageShown = false;

    // APVTS Button Attachments for bypass toggles
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> eqBypassAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> mbBypassAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> satBypassAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> imgBypassAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> cbBypassAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> limBypassAttachment;

    juce::Rectangle<int> getCenterStageBounds() const;
    void updatePatchCables();
    void showSignalMapPage (bool show);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MasteringChainAudioProcessorEditor)
};
