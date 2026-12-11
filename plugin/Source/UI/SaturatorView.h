#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"

class BloomExciterKnob : public juce::Slider
{
public:
    enum class GlyphKind
    {
        Drive,
        Warmth,
        Mix
    };

    BloomExciterKnob (GlyphKind kind, const juce::String& labelText);
    ~BloomExciterKnob() override = default;

    void paint (juce::Graphics& g) override;

private:
    GlyphKind glyphKind;
    juce::String paramLabel;

    juce::String formatValueText() const;
    void drawGlyph (juce::Graphics& g, float cx, float cy, float norm, juce::Colour col) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BloomExciterKnob)
};

class SaturatorView : public juce::Component, public juce::Timer
{
public:
    SaturatorView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef);
    ~SaturatorView() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

private:
    ModuleMeters& meters;
    juce::AudioProcessorValueTreeState& state;

    // Mode Selector Underline Buttons
    juce::TextButton tapeModeBtn     { "TAPE" };
    juce::TextButton tubeModeBtn     { "TUBE" };
    juce::TextButton softClipModeBtn { "SOFT CLIP" };
    juce::ComboBox modeSelector; // Hidden proxy for APVTS attachment

    // 3 Spacious Bloom Knobs
    BloomExciterKnob driveKnob  { BloomExciterKnob::GlyphKind::Drive,  "DRIVE" };
    BloomExciterKnob warmthKnob { BloomExciterKnob::GlyphKind::Warmth, "WARMTH" };
    BloomExciterKnob mixKnob    { BloomExciterKnob::GlyphKind::Mix,    "MIX" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> driveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> warmthAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;

    static constexpr int numSpecBins = 128;
    juce::dsp::FFT exciterFFT { SpectrumProcessor::fftOrder };
    juce::dsp::WindowingFunction<float> exciterWindow { SpectrumProcessor::fftSize, juce::dsp::WindowingFunction<float>::hann };
    std::array<float, SpectrumProcessor::fftSize * 2> exciterWorkFft {};
    std::array<float, numSpecBins> preSpecBins {};
    std::array<float, numSpecBins> postSpecBins {};
    // Display-only spectra. They are spatially and temporally smoothed so
    // adjacent FFT bins do not make the analyser look like a stepped waveform.
    std::array<float, numSpecBins> displayPreSpecBins {};
    std::array<float, numSpecBins> displayPostSpecBins {};
    bool spectrumDisplayInitialised = false;

    uint64_t lastAudioCounter = 0;
    int idleFrames = 0;
    bool isHeld = false;
    bool hasValidFrame = false;

    float processDeltaDb = 0.0f;
    float highLiftDb = 0.0f;
    float outRmsDb = -60.0f;
    juce::Rectangle<float> analyzerArea;

    void updateModeButtons (int selectedId);
    void setMode (int modeId);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SaturatorView)
};
