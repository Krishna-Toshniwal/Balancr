#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/MasteringEQ.h"
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"
#include <vector>

class InteractiveEQGraph : public juce::Component, public juce::Timer
{
public:
    InteractiveEQGraph (juce::AudioProcessorValueTreeState& state, MasteringEQ& eqProcessor, ModuleMeters& metersRef);
    ~InteractiveEQGraph() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

    void mouseMove (const juce::MouseEvent& e) override;
    void mouseExit (const juce::MouseEvent& e) override;
    void mouseDown (const juce::MouseEvent& e) override;
    void mouseDrag (const juce::MouseEvent& e) override;
    void mouseUp (const juce::MouseEvent& e) override;
    void mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override;
    void mouseDoubleClick (const juce::MouseEvent& e) override;

    int getSelectedBand() const { return selectedBandIndex; }
    void setSelectedBand (int idx);

    std::function<void(int bandIndex)> onSelectionChanged;

    void resetAllBands();
    void applyPreset (int presetId);
    void toggleDedicatedFilter (bool isLowCut);
    bool isDedicatedFilterActive (bool isLowCut) const;

    void setFftEnabled (bool enabled) { showFft = enabled; repaint(); }
    bool isFftEnabled() const { return showFft; }

    // Selected band helpers for the floating Pro-Q4 control pill
    void cycleSelectedType();
    void toggleSelectedSlope();
    void cycleSelectedRouting();
    void toggleSelectedBypass();
    void deleteSelectedBand();
    void setListenActive (bool listen);
    bool isListenActive() const;

    MasteringEQ::BandParams readBandFromAPVTS (int idx) const;
    void writeBandToAPVTS (int idx, const MasteringEQ::BandParams& bp);

    float getParamValue (const juce::String& paramId) const;
    void setParamValue (const juce::String& paramId, float value);

private:
    juce::AudioProcessorValueTreeState& apvts;
    MasteringEQ& eq;
    ModuleMeters& meters;

    SpectrumProcessor spectrumProcessor;
    bool showFft = true;

    int hoveredBandIndex = -1;
    int selectedBandIndex = 2;
    bool isDragging = false;
    bool listenEnabled = false;
    float qHighlightEnergy = 0.0f;
    float routingPulseEnergy = 0.0f;
    int routingPulseBand = -1;
    MasteringEQ::Routing routingPulseMode = MasteringEQ::Routing::Stereo;
    float organicPhase = 0.0f;

    juce::Rectangle<float> getPlotBounds() const;
    float freqToX (float freq, const juce::Rectangle<float>& bounds) const;
    float xToFreq (float x, const juce::Rectangle<float>& bounds) const;
    float gainToY (float gainDb, const juce::Rectangle<float>& bounds) const;
    float yToGain (float y, const juce::Rectangle<float>& bounds) const;

    juce::Point<float> getNodePosition (int bandIdx, const juce::Rectangle<float>& bounds) const;
    void syncEQFromAPVTS();
    void showBandContextMenu (int bandIdx);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InteractiveEQGraph)
};

class EQModuleView : public juce::Component, public juce::Timer
{
public:
    EQModuleView (juce::AudioProcessorValueTreeState& apvts, MasteringEQ& eq, ModuleMeters& metersRef);
    ~EQModuleView() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

private:
    InteractiveEQGraph graph;

    // Pro-Q4 compact band strip (updates to reflect selected band)
    juce::TextButton bandTypeBtn    { "PEAK" };
    juce::TextButton bandSlopeBtn   { "12dB" };
    juce::TextButton bandRouteBtn   { "STEREO" };
    juce::TextButton bandListenBtn  { "LISTEN" };
    juce::TextButton bandBypassBtn  { "BYPASS" };
    juce::TextButton bandDeleteBtn  { "DELETE" };

    // Bottom options bar controls
    juce::TextButton lowCutBtn    { "HPF" };
    juce::TextButton highCutBtn   { "LPF" };
    juce::TextButton fftToggleBtn { "FFT" };
    juce::TextButton flatBtn      { "RESET" };
    juce::TextButton bassBoostBtn { "BASS +" };
    juce::TextButton airShineBtn  { "AIR +" };

    void updateControlStates();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EQModuleView)
};
