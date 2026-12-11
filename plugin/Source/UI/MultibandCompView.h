#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"
#include <array>
#include <functional>
#include <vector>

class BloomDynamicsKnob : public juce::Slider
{
public:
    enum class GlyphKind
    {
        Threshold,
        Ratio,
        MakeupGain,
        Attack,
        Release
    };

    BloomDynamicsKnob (GlyphKind kind, const juce::String& labelText);
    ~BloomDynamicsKnob() override = default;

    void paint (juce::Graphics& g) override;

private:
    GlyphKind glyphKind;
    juce::String paramLabel;

    juce::String formatValueText() const;
    void drawGlyph (juce::Graphics& g, float cx, float cy, float norm, juce::Colour col) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BloomDynamicsKnob)
};

class CrossoverSpectrumComponent : public juce::Component
{
public:
    CrossoverSpectrumComponent (juce::AudioProcessorValueTreeState& apvtsRef, ModuleMeters& metersRef);
    ~CrossoverSpectrumComponent() override = default;

    struct BandVisualState
    {
        float threshDb = -12.0f;
        float grDb = 0.0f;
        bool soloed = false;
        bool muted = false;
        bool bypassed = false;
    };

    std::function<void (int)> onBandSelected;

    void setSelectedBand (int idx);
    void updateData (float lowMidFreq,
                     float midHighFreq,
                     const std::array<BandVisualState, 3>& bandStates,
                     float phase);

    void paint (juce::Graphics& g) override;
    void mouseMove (const juce::MouseEvent& e) override;
    void mouseDown (const juce::MouseEvent& e) override;
    void mouseDrag (const juce::MouseEvent& e) override;
    void mouseUp (const juce::MouseEvent& e) override;

private:
    juce::AudioProcessorValueTreeState& apvts;
    ModuleMeters& meters;
    SpectrumProcessor spectrumProcessor;

    float xover1 = 250.0f;
    float xover2 = 3500.0f;
    int selectedBand = 0;
    std::array<BandVisualState, 3> bands;
    float organicPhase = 0.0f;

    int draggingSplit = -1;   // 0 = lowmid, 1 = midhigh
    int draggingThresh = -1;  // 0 = low, 1 = mid, 2 = high
    int hoveredSplit = -1;

    juce::Rectangle<float> getPlotBounds() const;
    float freqToX (float freq, const juce::Rectangle<float>& bounds) const;
    float xToFreq (float x, const juce::Rectangle<float>& bounds) const;
    float threshToY (float threshDb, const juce::Rectangle<float>& bounds) const;
    float yToThresh (float y, const juce::Rectangle<float>& bounds) const;

    void beginGesture (const juce::String& paramId);
    void setParamNormalizedValue (const juce::String& paramId, float rawValue);
    void endGesture (const juce::String& paramId);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CrossoverSpectrumComponent)
};

class MultibandCompView : public juce::Component, public juce::Timer
{
public:
    MultibandCompView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef);
    ~MultibandCompView() override;

    void selectBand (int bandIdx);

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

private:
    juce::AudioProcessorValueTreeState& state;
    ModuleMeters& meters;

    CrossoverSpectrumComponent spectrumVisualizer;

    int activeBandIndex = 0;
    float organicPhase = 0.0f;
    float activeGrDb = 0.0f;
    juce::String activeRangeText;

    // Band selector underline tabs (LOW / MID / HIGH)
    juce::TextButton lowTabBtn { "LOW" };
    juce::TextButton midTabBtn { "MID" };
    juce::TextButton highTabBtn { "HIGH" };

    // Selected band underline toggles (S / M / BP)
    juce::TextButton soloBtn { "S" };
    juce::TextButton muteBtn { "M" };
    juce::TextButton bypassBtn { "BP" };

    // 5 spacious Bloom knobs for the active band
    BloomDynamicsKnob threshKnob  { BloomDynamicsKnob::GlyphKind::Threshold,  "THR" };
    BloomDynamicsKnob ratioKnob   { BloomDynamicsKnob::GlyphKind::Ratio,      "RAT" };
    BloomDynamicsKnob attackKnob  { BloomDynamicsKnob::GlyphKind::Attack,     "ATK" };
    BloomDynamicsKnob releaseKnob { BloomDynamicsKnob::GlyphKind::Release,    "REL" };
    BloomDynamicsKnob makeupKnob  { BloomDynamicsKnob::GlyphKind::MakeupGain, "GAIN" };

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAttachments;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAttachments;

    juce::Rectangle<int> grMeterArea;
    juce::Rectangle<int> rangeLabelArea;

    float readParam (const juce::String& paramId) const;
    void attachControlsForBand (int bandIdx);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MultibandCompView)
};
