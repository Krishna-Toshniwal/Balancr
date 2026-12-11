#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"

// Full-chain time-domain inspector. It reads lightweight UI telemetry taps;
// it never sits in, or changes, the audio-processing path.
class SignalMapView : public juce::Component, private juce::Timer
{
public:
    explicit SignalMapView (ModuleMeters& metersRef);
    ~SignalMapView() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    std::function<void()> onClose;

private:
    ModuleMeters& meters;
    juce::TextButton closeButton { "CLOSE  ×" };
    std::array<std::array<float, ModuleMeters::kSignalMapScopeSize>, ModuleMeters::kSignalMapStages> snapshots {};
    std::array<float, ModuleMeters::kSignalMapStages> peakValues {};
    uint64_t lastAudioCounter = 0;

    void timerCallback() override;
    void drawNode (juce::Graphics&, juce::Rectangle<float>, int inputStage, int outputStage,
                   const juce::String& name, const juce::String& subtitle) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SignalMapView)
};
