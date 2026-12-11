#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "DSP/AudioPlayer.h"
#include "DSP/MasteringEQ.h"
#include "DSP/MultibandCompressor.h"
#include "DSP/Saturator.h"
#include "DSP/StereoImager.h"
#include "DSP/BrickwallLimiter.h"
#include "DSP/MasterMeters.h"
#include "DSP/ColorBassResonator.h"

class MasteringChainAudioProcessor : public juce::AudioProcessor
{
public:
    MasteringChainAudioProcessor();
    ~MasteringChainAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // Module & engine accessors
    AudioPlayer& getAudioPlayer()              { return audioPlayer; }
    MasteringEQ& getEQ()                      { return eq; }
    MultibandCompressor& getMultibandComp()   { return multibandComp; }
    Saturator& getSaturator()                 { return saturator; }
    StereoImager& getStereoImager()           { return stereoImager; }
    ColorBassResonator& getColorBass()        { return colorBass; }
    BrickwallLimiter& getLimiter()            { return limiter; }
    ModuleMeters& getMeters()                 { return meters; }

    // Synchronously process an audio buffer through the entire mastering chain (used for real-time and offline bounce)
    void processMasteringChain (juce::AudioBuffer<float>& buffer);

private:
    void updateParametersFromAPVTS();

    juce::AudioProcessorValueTreeState apvts;

    AudioPlayer audioPlayer;
    MasteringEQ eq;
    MultibandCompressor multibandComp;
    Saturator saturator;
    StereoImager stereoImager;
    ColorBassResonator colorBass;
    BrickwallLimiter limiter;

    ModuleMeters meters;

    double currentSampleRate = 44100.0;
    int currentBlockSize = 512;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MasteringChainAudioProcessor)
};
