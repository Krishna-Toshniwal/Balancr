#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"
#include <vector>

class BloomLimiterKnob : public juce::Slider
{
public:
    enum class GlyphKind
    {
        Drive,
        Ceiling,
        Release
    };

    BloomLimiterKnob (GlyphKind kind, const juce::String& labelText);
    ~BloomLimiterKnob() override = default;

    void paint (juce::Graphics& g) override;

private:
    GlyphKind glyphKind;
    juce::String paramLabel;

    juce::String formatValueText() const;
    void drawGlyph (juce::Graphics& g, float cx, float cy, float norm, juce::Colour col) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BloomLimiterKnob)
};

class ScrollingLimiterScope : public juce::Component
{
public:
    ScrollingLimiterScope();
    ~ScrollingLimiterScope() override = default;

    void pushSample (float prePeakDb, float outTruePeakDb, float grDb, float ceilingDb);
    void setStatusInfo (const juce::String& lookaheadQualText, bool held);
    void paint (juce::Graphics& g) override;

private:
    // Eight seconds at 10 Hz: long enough to read limiting events without the
    // scope rushing past the listener's eye.
    static constexpr int bufferSize = 80;
    std::vector<float> prePeakHistory;
    std::vector<float> peakHistory;
    std::vector<float> grHistory;
    float currentCeiling = -1.0f;
    juce::String statusInfoText { "3 ms · 4x TP" };
    bool isHeld = false;
    int writeIndex = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ScrollingLimiterScope)
};

class LimiterView : public juce::Component, public juce::Timer
{
public:
    LimiterView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef);
    ~LimiterView() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

private:
    ModuleMeters& meters;

    ScrollingLimiterScope scope;

    BloomLimiterKnob threshKnob  { BloomLimiterKnob::GlyphKind::Drive,   "DRIVE" };
    BloomLimiterKnob ceilingKnob { BloomLimiterKnob::GlyphKind::Ceiling, "CEILING" };
    BloomLimiterKnob releaseKnob { BloomLimiterKnob::GlyphKind::Release, "RELEASE" };

    juce::TextButton fastLookaheadBtn { "FAST LOOKAHEAD" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> threshAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ceilingAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> releaseAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> fastAttachment;

    uint64_t lastAudioCounter = 0;
    int idleFrames = 0;
    bool isHeld = false;
    bool hasValidFrame = false;

    float currentGrDb = 0.0f;
    float maxGrDb = 0.0f;
    float currentInPeakDb = -60.0f;
    float currentOutTruePeakDb = -60.0f;
    float currentShortTermLufs = -60.0f;
    float currentOutPeak = 0.0f;
    int scopeFrameDivider = 0;

    juce::Rectangle<float> metersArea;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LimiterView)
};
