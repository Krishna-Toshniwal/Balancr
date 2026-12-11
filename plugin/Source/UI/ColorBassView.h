#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/ColorBassResonator.h"
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"

class ChromaKeyboardComponent : public juce::Component
{
public:
    ChromaKeyboardComponent();
    ~ChromaKeyboardComponent() override = default;

    void updateKeyboard (const std::vector<int>& activeNotes, int rootMidiNote);
    void paint (juce::Graphics& g) override;
    void mouseDown (const juce::MouseEvent& e) override;

    std::function<void(int midiNote)> onKeyClicked;

private:
    static constexpr int startMidi = 36; // C2
    static constexpr int numKeys = 25;   // 2 full octaves (C2 to C4)
    std::vector<int> activeMidiNotes;
    int currentRootMidi = 48;

    bool isBlackKey (int midi) const;
    juce::Rectangle<float> getKeyBounds (int midi) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChromaKeyboardComponent)
};

class ChromaHarmonicScope : public juce::Component
{
public:
    ChromaHarmonicScope() = default;
    ~ChromaHarmonicScope() override = default;

    void updateData (const std::vector<ColorBassResonator::ActiveVoiceInfo>& voices,
                     float transientActivity, bool isMidiTracking,
                     const juce::String& chordName, const juce::String& rootName);
    void paint (juce::Graphics& g) override;

private:
    std::vector<ColorBassResonator::ActiveVoiceInfo> activeVoices;
    float currentTransient = 0.0f;
    bool isMidiActive = false;
    juce::String chordText = "MINOR 7th";
    juce::String rootText = "D#";
    float animPhase = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChromaHarmonicScope)
};

class ColorBassView : public juce::Component, public juce::Timer
{
public:
    ColorBassView (juce::AudioProcessorValueTreeState& apvts, ColorBassResonator& resonatorRef, ModuleMeters& metersRef);
    ~ColorBassView() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

private:
    ColorBassResonator& resonator;
    ModuleMeters& meters;

    ChromaHarmonicScope harmonicScope;
    ChromaKeyboardComponent keyboard;

    juce::ComboBox rootSelector;
    juce::ComboBox octaveSelector;
    juce::ComboBox chordSelector;

    juce::Slider decaySlider;
    juce::Slider dampSlider;
    juce::Slider spreadSlider;
    juce::Slider punchSlider;
    juce::Slider mixSlider;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> rootAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> octaveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> chordAttachment;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> decayAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> dampAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> spreadAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> punchAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;

    juce::Rectangle<float> getScopeBounds() const;
    juce::Rectangle<float> getKeyboardBounds() const;
    juce::Rectangle<float> getControlsBayBounds() const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ColorBassView)
};
