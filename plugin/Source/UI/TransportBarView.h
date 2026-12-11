#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../PluginProcessor.h"

class WaveformProgressBar : public juce::Component
{
public:
    WaveformProgressBar() = default;
    ~WaveformProgressBar() override = default;

    void setProgress (double ratio)
    {
        progress = juce::jlimit (0.0, 1.0, ratio);
        repaint();
    }

    void paint (juce::Graphics& g) override;
    void mouseDown (const juce::MouseEvent& event) override;

    std::function<void(double ratio)> onSeek;

private:
    double progress = 0.0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WaveformProgressBar)
};

class TransportIconButton : public juce::Button
{
public:
    enum IconKind { LoadFolder, PlayPause, Loop };

    TransportIconButton (const juce::String& name, IconKind k)
        : juce::Button (name), kind (k) {}

    void setSecondaryState (bool state)
    {
        if (secondaryState != state)
        {
            secondaryState = state;
            repaint();
        }
    }

    void paintButton (juce::Graphics& g, bool isMouseOver, bool isButtonDown) override;

private:
    IconKind kind;
    bool secondaryState = false; // true = playing (for PlayPause)
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TransportIconButton)
};

class TransportBarView : public juce::Component, public juce::Timer
{
public:
    TransportBarView (MasteringChainAudioProcessor& processorRef);
    ~TransportBarView() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

    void loadPreset (int presetIndex);
    WaveformProgressBar& getProgressBar() { return progressBar; }

private:
    MasteringChainAudioProcessor& processor;

    TransportIconButton loadWavButton { "Load Audio", TransportIconButton::LoadFolder };
    juce::Label fileInfoLabel;

    juce::ComboBox presetSelector;

    TransportIconButton playButton { "Play / Pause", TransportIconButton::PlayPause };
    juce::TextButton pauseButton { "PAUSE" };
    juce::TextButton stopButton { "STOP" };
    TransportIconButton loopToggle { "Loop", TransportIconButton::Loop };

    WaveformProgressBar progressBar;

    juce::TextButton exportButton { "BOUNCE MASTER" };

    juce::Slider inputGainSlider;
    juce::Slider outputGainSlider;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inGainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outGainAttachment;

    std::unique_ptr<juce::FileChooser> fileChooser;
    float trackInfoAnim = 0.0f;

    void chooseWavFile();
    void exportMasterWav();

    void setParamValue (const juce::String& paramId, float value);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TransportBarView)
};
