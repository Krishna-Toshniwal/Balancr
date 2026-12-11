#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"
#include <vector>

class BloomImagerKnob : public juce::Slider
{
public:
    enum class GlyphKind
    {
        Width,
        MonoCut,
        Pan
    };

    BloomImagerKnob (GlyphKind kind, const juce::String& labelText);
    ~BloomImagerKnob() override = default;

    void paint (juce::Graphics& g) override;

private:
    GlyphKind glyphKind;
    juce::String paramLabel;

    juce::String formatValueText() const;
    void drawGlyph (juce::Graphics& g, float cx, float cy, float norm, juce::Colour col) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BloomImagerKnob)
};

class PolarGoniometerComponent : public juce::Component
{
public:
    enum class ViewMode
    {
        PolarLevel = 0,
        PolarSample,
        Lissajous
    };

    PolarGoniometerComponent();
    ~PolarGoniometerComponent() override = default;

    void setViewMode (ViewMode mode) { viewMode = mode; repaint(); }
    ViewMode getViewMode() const { return viewMode; }

    void updateData (const ModuleMeters& meters, float correlation, bool held);
    void paint (juce::Graphics& g) override;

private:
    ViewMode viewMode = ViewMode::PolarSample;
    static constexpr int numAngleBins = 64;
    static constexpr int numDots = 360;
    std::array<float, numAngleBins> envBins {};
    std::array<float, numAngleBins> peakBins {};
    struct Dot { float x = 0.0f; float y = 0.0f; float alpha = 0.0f; };
    std::array<Dot, numDots> polarDots {};
    std::array<Dot, numDots> lissDots {};
    float correlationVal = 1.0f;
    bool isHeld = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PolarGoniometerComponent)
};

class StereoImagerView : public juce::Component, public juce::Timer
{
public:
    StereoImagerView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef);
    ~StereoImagerView() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

private:
    ModuleMeters& meters;

    PolarGoniometerComponent goniometer;

    class ModeIconButton : public juce::Button
    {
    public:
        ModeIconButton (PolarGoniometerComponent::ViewMode m, const juce::String& tip)
            : juce::Button (tip), mode (m) { setTooltip (tip); setClickingTogglesState (true); }
        void paintButton (juce::Graphics& g, bool isMouseOver, bool isButtonDown) override;
    private:
        PolarGoniometerComponent::ViewMode mode;
    };
    ModeIconButton polarLevelBtn  { PolarGoniometerComponent::ViewMode::PolarLevel,  "Polar Level" };
    ModeIconButton polarSampleBtn { PolarGoniometerComponent::ViewMode::PolarSample, "Polar Sample" };
    ModeIconButton lissajousBtn   { PolarGoniometerComponent::ViewMode::Lissajous,   "Lissajous" };

    BloomImagerKnob widthKnob     { BloomImagerKnob::GlyphKind::Width,   "WIDTH" };
    BloomImagerKnob monoMakerKnob { BloomImagerKnob::GlyphKind::MonoCut, "MONO CUT" };
    BloomImagerKnob panKnob       { BloomImagerKnob::GlyphKind::Pan,     "BALANCE" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> widthAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> monoMakerAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> panAttachment;

    uint64_t lastAudioCounter = 0;
    int idleFrames = 0;
    bool isHeld = false;
    bool hasValidFrame = false;

    float currentCorrelation = 1.0f;
    float currentEffWidth = 1.0f;
    bool currentSafeWidthActive = false;
    bool currentMonoMakerEnabled = false;
    float currentMonoMakerFreq = 100.0f;
    int currentMonoMakerSlope = 0;

    juce::Rectangle<float> topStageArea;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StereoImagerView)
};
