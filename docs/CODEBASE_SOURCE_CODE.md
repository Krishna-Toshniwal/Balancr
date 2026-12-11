# Mastering Chain - Complete Codebase Source Code

Generated on: 2026-10-25 17:58:59
Total Files: 40

## Table of Contents

- [CMakeLists.txt](#cmakeliststxt)
- [Source/DSP/AudioPlayer.cpp](#sourcedspaudioplayercpp)
- [Source/DSP/AudioPlayer.h](#sourcedspaudioplayerh)
- [Source/DSP/BrickwallLimiter.cpp](#sourcedspbrickwalllimitercpp)
- [Source/DSP/BrickwallLimiter.h](#sourcedspbrickwalllimiterh)
- [Source/DSP/MasteringEQ.cpp](#sourcedspmasteringeqcpp)
- [Source/DSP/MasteringEQ.h](#sourcedspmasteringeqh)
- [Source/DSP/MasterMeters.h](#sourcedspmastermetersh)
- [Source/DSP/MultibandCompressor.cpp](#sourcedspmultibandcompressorcpp)
- [Source/DSP/MultibandCompressor.h](#sourcedspmultibandcompressorh)
- [Source/DSP/Saturator.cpp](#sourcedspsaturatorcpp)
- [Source/DSP/Saturator.h](#sourcedspsaturatorh)
- [Source/DSP/StereoImager.cpp](#sourcedspstereoimagercpp)
- [Source/DSP/StereoImager.h](#sourcedspstereoimagerh)
- [Source/PluginEditor.cpp](#sourceplugineditorcpp)
- [Source/PluginEditor.h](#sourceplugineditorh)
- [Source/PluginProcessor.cpp](#sourcepluginprocessorcpp)
- [Source/PluginProcessor.h](#sourcepluginprocessorh)
- [Source/UI/ChainTabBarComponent.cpp](#sourceuichaintabbarcomponentcpp)
- [Source/UI/ChainTabBarComponent.h](#sourceuichaintabbarcomponenth)
- [Source/UI/CustomLookAndFeel.cpp](#sourceuicustomlookandfeelcpp)
- [Source/UI/CustomLookAndFeel.h](#sourceuicustomlookandfeelh)
- [Source/UI/EQModuleView.cpp](#sourceuieqmoduleviewcpp)
- [Source/UI/EQModuleView.h](#sourceuieqmoduleviewh)
- [Source/UI/LimiterView.cpp](#sourceuilimiterviewcpp)
- [Source/UI/LimiterView.h](#sourceuilimiterviewh)
- [Source/UI/ModuleCardComponent.cpp](#sourceuimodulecardcomponentcpp)
- [Source/UI/ModuleCardComponent.h](#sourceuimodulecardcomponenth)
- [Source/UI/MultibandCompView.cpp](#sourceuimultibandcompviewcpp)
- [Source/UI/MultibandCompView.h](#sourceuimultibandcompviewh)
- [Source/UI/NavWingButton.cpp](#sourceuinavwingbuttoncpp)
- [Source/UI/NavWingButton.h](#sourceuinavwingbuttonh)
- [Source/UI/PatchCableComponent.cpp](#sourceuipatchcablecomponentcpp)
- [Source/UI/PatchCableComponent.h](#sourceuipatchcablecomponenth)
- [Source/UI/SaturatorView.cpp](#sourceuisaturatorviewcpp)
- [Source/UI/SaturatorView.h](#sourceuisaturatorviewh)
- [Source/UI/StereoImagerView.cpp](#sourceuistereoimagerviewcpp)
- [Source/UI/StereoImagerView.h](#sourceuistereoimagerviewh)
- [Source/UI/TransportBarView.cpp](#sourceuitransportbarviewcpp)
- [Source/UI/TransportBarView.h](#sourceuitransportbarviewh)

---

## CMakeLists.txt
<a id='cmakeliststxt'></a>

```cmake
cmake_minimum_required(VERSION 3.22)

project(MasteringChain VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE from local directory
add_subdirectory("D:/vst-dev/JUCE" JUCE)

juce_add_plugin(MasteringChain
    COMPANY_NAME "MasteringLab"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE MLab
    PLUGIN_CODE MstC
    FORMATS VST3 Standalone
    PRODUCT_NAME "Mastering Chain"
)

target_sources(MasteringChain
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
        
        Source/DSP/MasterMeters.h
        Source/DSP/AudioPlayer.h
        Source/DSP/AudioPlayer.cpp
        Source/DSP/MasteringEQ.h
        Source/DSP/MasteringEQ.cpp
        Source/DSP/MultibandCompressor.h
        Source/DSP/MultibandCompressor.cpp
        Source/DSP/Saturator.h
        Source/DSP/Saturator.cpp
        Source/DSP/StereoImager.h
        Source/DSP/StereoImager.cpp
        Source/DSP/BrickwallLimiter.h
        Source/DSP/BrickwallLimiter.cpp

        Source/UI/CustomLookAndFeel.h
        Source/UI/CustomLookAndFeel.cpp
        Source/UI/PatchCableComponent.h
        Source/UI/PatchCableComponent.cpp
        Source/UI/ModuleCardComponent.h
        Source/UI/ModuleCardComponent.cpp
        Source/UI/ChainTabBarComponent.h
        Source/UI/ChainTabBarComponent.cpp
        Source/UI/NavWingButton.h
        Source/UI/NavWingButton.cpp
        Source/UI/TransportBarView.h
        Source/UI/TransportBarView.cpp
        Source/UI/EQModuleView.h
        Source/UI/EQModuleView.cpp
        Source/UI/MultibandCompView.h
        Source/UI/MultibandCompView.cpp
        Source/UI/SaturatorView.h
        Source/UI/SaturatorView.cpp
        Source/UI/StereoImagerView.h
        Source/UI/StereoImagerView.cpp
        Source/UI/LimiterView.h
        Source/UI/LimiterView.cpp
)

target_compile_definitions(MasteringChain
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(MasteringChain
    PRIVATE
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

```

---

## Source/DSP/AudioPlayer.cpp
<a id='sourcedspaudioplayercpp'></a>

```cpp
#include "AudioPlayer.h"

AudioPlayer::AudioPlayer()
{
    formatManager.registerBasicFormats();
}

AudioPlayer::~AudioPlayer()
{
    releaseResources();
}

void AudioPlayer::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    currentBlockSize = samplesPerBlock;
    transportSource.prepareToPlay (samplesPerBlock, sampleRate);
}

void AudioPlayer::releaseResources()
{
    transportSource.releaseResources();
}

bool AudioPlayer::loadFile (const juce::File& file)
{
    if (! file.existsAsFile())
        return false;

    auto* reader = formatManager.createReaderFor (file);
    if (reader == nullptr)
        return false;

    const juce::ScopedLock sl (lock);

    transportSource.stop();
    transportSource.setSource (nullptr);
    readerSource.reset();

    currentFile = file;
    readerSource = std::make_unique<juce::AudioFormatReaderSource> (reader, true);
    readerSource->setLooping (loop);

    transportSource.setSource (readerSource.get(), 0, nullptr, reader->sampleRate);
    if (currentSampleRate > 0.0)
        transportSource.prepareToPlay (currentBlockSize, currentSampleRate);

    return true;
}

void AudioPlayer::unloadFile()
{
    const juce::ScopedLock sl (lock);
    transportSource.stop();
    transportSource.setSource (nullptr);
    readerSource.reset();
    currentFile = juce::File();
}

void AudioPlayer::play()
{
    const juce::ScopedLock sl (lock);
    transportSource.start();
}

void AudioPlayer::pause()
{
    const juce::ScopedLock sl (lock);
    transportSource.stop();
}

void AudioPlayer::stop()
{
    const juce::ScopedLock sl (lock);
    transportSource.stop();
    transportSource.setPosition (0.0);
}

void AudioPlayer::setLooping (bool shouldLoop)
{
    const juce::ScopedLock sl (lock);
    loop = shouldLoop;
    if (readerSource != nullptr)
        readerSource->setLooping (loop);
}

void AudioPlayer::setPosition (double positionInSeconds)
{
    const juce::ScopedLock sl (lock);
    transportSource.setPosition (positionInSeconds);
}

void AudioPlayer::setPositionRatio (double ratio0to1)
{
    const juce::ScopedLock sl (lock);
    auto length = getLengthInSeconds();
    if (length > 0.0)
    {
        auto pos = juce::jlimit (0.0, length, ratio0to1 * length);
        transportSource.setPosition (pos);
    }
}

bool AudioPlayer::isPlaying() const
{
    return transportSource.isPlaying();
}

bool AudioPlayer::isLooping() const
{
    return loop;
}

bool AudioPlayer::hasFileLoaded() const
{
    return readerSource != nullptr;
}

double AudioPlayer::getCurrentPosition() const
{
    return transportSource.getCurrentPosition();
}

double AudioPlayer::getLengthInSeconds() const
{
    return transportSource.getLengthInSeconds();
}

double AudioPlayer::getProgressRatio() const
{
    auto len = getLengthInSeconds();
    if (len <= 0.0)
        return 0.0;
    return juce::jlimit (0.0, 1.0, getCurrentPosition() / len);
}

juce::String AudioPlayer::getLoadedFileName() const
{
    return currentFile.getFileName();
}

int AudioPlayer::getLoadedSampleRate() const
{
    if (readerSource != nullptr && readerSource->getAudioFormatReader() != nullptr)
        return static_cast<int> (readerSource->getAudioFormatReader()->sampleRate);
    return 0;
}

int AudioPlayer::getLoadedNumChannels() const
{
    if (readerSource != nullptr && readerSource->getAudioFormatReader() != nullptr)
        return static_cast<int> (readerSource->getAudioFormatReader()->numChannels);
    return 0;
}

bool AudioPlayer::getNextAudioBlock (juce::AudioBuffer<float>& buffer, int numSamples)
{
    const juce::ScopedTryLock stl (lock);
    if (! stl.isLocked())
        return false;

    if (! transportSource.isPlaying() || readerSource == nullptr)
        return false;

    juce::AudioSourceChannelInfo info (&buffer, 0, numSamples);
    transportSource.getNextAudioBlock (info);

    // Auto-loop / stop check if reached end
    if (! loop && transportSource.getCurrentPosition() >= transportSource.getLengthInSeconds() - 0.01)
    {
        transportSource.stop();
        transportSource.setPosition (0.0);
    }

    return true;
}

bool AudioPlayer::renderMasterToFile (const juce::File& outputFile,
                                      std::function<void(juce::AudioBuffer<float>&)> processCallback,
                                      std::function<void(float progress)> progressCallback)
{
    if (! currentFile.existsAsFile())
        return false;

    std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (currentFile));
    if (reader == nullptr)
        return false;

    outputFile.deleteFile();
    std::unique_ptr<juce::FileOutputStream> outStream (outputFile.createOutputStream());
    if (outStream == nullptr)
        return false;

    juce::WavAudioFormat wavFormat;
    std::unique_ptr<juce::AudioFormatWriter> writer (wavFormat.createWriterFor (
        outStream.get(),
        reader->sampleRate,
        2,
        24,
        {},
        0));

    if (writer == nullptr)
        return false;

    // The writer owns the stream after createWriterFor succeeds
    outStream.release();

    const int blockSize = 1024;
    juce::AudioBuffer<float> blockBuffer (2, blockSize);
    auto totalSamples = reader->lengthInSamples;
    int64_t samplesRead = 0;

    while (samplesRead < totalSamples)
    {
        int samplesToRead = static_cast<int> (std::min<int64_t> (blockSize, totalSamples - samplesRead));
        blockBuffer.clear();

        reader->read (&blockBuffer, 0, samplesToRead, samplesRead, true, true);

        if (processCallback)
        {
            // Process block
            juce::AudioBuffer<float> activeView (blockBuffer.getArrayOfWritePointers(), 2, samplesToRead);
            processCallback (activeView);
        }

        writer->writeFromAudioSampleBuffer (blockBuffer, 0, samplesToRead);
        samplesRead += samplesToRead;

        if (progressCallback)
            progressCallback (static_cast<float> (samplesRead) / static_cast<float> (totalSamples));
    }

    if (progressCallback)
        progressCallback (1.0f);

    return true;
}

```

---

## Source/DSP/AudioPlayer.h
<a id='sourcedspaudioplayerh'></a>

```cpp
#pragma once

#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_devices/juce_audio_devices.h>
#include <functional>

class AudioPlayer
{
public:
    AudioPlayer();
    ~AudioPlayer();

    void prepareToPlay (double sampleRate, int samplesPerBlock);
    void releaseResources();

    bool loadFile (const juce::File& file);
    void unloadFile();

    void play();
    void pause();
    void stop();
    void setLooping (bool shouldLoop);
    void setPosition (double positionInSeconds);
    void setPositionRatio (double ratio0to1);

    bool isPlaying() const;
    bool isLooping() const;
    bool hasFileLoaded() const;

    double getCurrentPosition() const;
    double getLengthInSeconds() const;
    double getProgressRatio() const;

    juce::String getLoadedFileName() const;
    int getLoadedSampleRate() const;
    int getLoadedNumChannels() const;

    // Fills audio buffer during real-time playback. Returns true if audio was output.
    bool getNextAudioBlock (juce::AudioBuffer<float>& buffer, int numSamples);

    // Render loaded file offline through processor function and write to output file
    bool renderMasterToFile (const juce::File& outputFile,
                             std::function<void(juce::AudioBuffer<float>&)> processCallback,
                             std::function<void(float progress)> progressCallback);

private:
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;

    juce::File currentFile;
    juce::CriticalSection lock;

    double currentSampleRate = 44100.0;
    int currentBlockSize = 512;
    bool loop = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPlayer)
};

```

---

## Source/DSP/BrickwallLimiter.cpp
<a id='sourcedspbrickwalllimitercpp'></a>

```cpp
#include "BrickwallLimiter.h"
#include <cmath>

// ==============================================================================
// BRICKWALL PEAK LIMITER
//
// Math & Theory:
// 1. Lookahead Delay Buffer:
//    Audio is delayed through a circular FIFO buffer by a few milliseconds (e.g. 1.5ms).
//    This allows the peak detector to "see the future" and begin ramping down gain
//    BEFORE the transient peak hits the output, preventing clipping without harsh distortion.
//
// 2. Target Limiting Gain:
//    InputPeak = max(|Left|, |Right|) * InputDriveGain
//    If InputPeak > CeilingLinear:
//       TargetGain = CeilingLinear / InputPeak
//    Else:
//       TargetGain = 1.0 (No reduction)
//
// 3. Envelope Ballistics:
//    - Instantaneous attack when TargetGain < CurrentGain (prevents overshoots)
//    - Smooth exponential recovery during release:
//      CurrentGain = ReleaseCoeff * CurrentGain + (1 - ReleaseCoeff) * TargetGain
//
// 4. Output Stage:
//    Output = DelayedSample * InputDriveGain * CurrentGain
//    Safety clamp guarantees Output <= Ceiling.
// ==============================================================================

BrickwallLimiter::BrickwallLimiter()
{
}

void BrickwallLimiter::prepare (const juce::dsp::ProcessSpec& spec)
{
    sampleRate = spec.sampleRate;

    // Allocate lookahead circular delay buffer (10ms maximum delay)
    int maxDelaySamples = static_cast<int> (sampleRate * 0.01) + 64;
    delayBuffer.setSize (2, maxDelaySamples);

    updateCoefficients();
    reset();
}

void BrickwallLimiter::reset()
{
    delayBuffer.clear();
    writeIndex = 0;
    envelopeState = 1.0f;
    heldTargetGain = 1.0f;
    holdCounter = 0;
    currentGainReductionDb = 0.0f;
}

void BrickwallLimiter::updateCoefficients()
{
    if (sampleRate <= 0.0) return;

    // Lookahead time in samples (1.2ms for standard, 2.5ms for fast lookahead)
    float lookaheadMs = fastMode ? 1.2f : 2.5f;
    lookaheadSamples = juce::jlimit (1, delayBuffer.getNumSamples() - 1,
                                     static_cast<int> (sampleRate * lookaheadMs * 0.001f));

    // Smooth attack over the lookahead window (~99% convergence in lookaheadSamples)
    attackCoeff = std::exp (-4.6f / static_cast<float> (lookaheadSamples));

    // Release time constant
    float releaseSec = std::max (0.005f, releaseMs * 0.001f);
    releaseCoeff = std::exp (-1.0f / (static_cast<float> (sampleRate) * releaseSec));
}

void BrickwallLimiter::setParameters (float thresh, float ceil, float rel, bool fast)
{
    thresholdDb = thresh;
    ceilingDb = juce::jlimit (-12.0f, 0.0f, ceil);
    releaseMs = juce::jlimit (10.0f, 600.0f, rel);
    fastMode = fast;

    updateCoefficients();
}
void BrickwallLimiter::process (juce::AudioBuffer<float>& buffer)
{
    if (bypassed)
    {
        currentGainReductionDb = 0.0f;
        return;
    }

    int numSamples = buffer.getNumSamples();
    int numChannels = buffer.getNumChannels();
    int delayBufferSize = delayBuffer.getNumSamples();

    // 1. Linear Conversion of Parameters
    float driveGain = juce::Decibels::decibelsToGain (thresholdDb);
    float ceilingLinear = juce::Decibels::decibelsToGain (ceilingDb);

    float maxGrInBlock = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        // 2. Measure incoming peak across channels with drive applied
        float peak = 0.0f;
        for (int ch = 0; ch < numChannels; ++ch)
        {
            float s = buffer.getSample (ch, i) * driveGain;
            delayBuffer.setSample (ch, writeIndex, s); // Write to lookahead circular buffer
            peak = std::max (peak, std::abs (s));
        }

        // 3. Compute Required Target Gain
        float targetGain = 1.0f;
        if (peak > ceilingLinear)
        {
            targetGain = ceilingLinear / (peak + 1e-6f);
        }

        // 4. Smooth Gain Ballistics
        if (targetGain < envelopeState)
        {
            // Fast instantaneous attack to catch true peaks
            envelopeState = targetGain;
        }
        else
        {
            // Smooth exponential recovery during release
            envelopeState = releaseCoeff * envelopeState + (1.0f - releaseCoeff) * targetGain;
        }

        // 5. Read delayed audio from lookahead buffer
        int readPos = writeIndex - lookaheadSamples;
        if (readPos < 0)
            readPos += delayBufferSize;

        for (int ch = 0; ch < numChannels; ++ch)
        {
            float delayedSample = delayBuffer.getSample (ch, readPos);
            float limitedSample = delayedSample * envelopeState;

            // 6. Hard safety clamp at ceiling
            limitedSample = juce::jlimit (-ceilingLinear, ceilingLinear, limitedSample);

            buffer.setSample (ch, i, limitedSample);
        }

        // Circular buffer increment
        if (++writeIndex >= delayBufferSize)
            writeIndex = 0;

        // Measure Gain Reduction in dB
        float grDb = juce::Decibels::gainToDecibels (envelopeState);
        maxGrInBlock = std::min (maxGrInBlock, grDb);
    }

    currentGainReductionDb = std::abs (maxGrInBlock);
}

```

---

## Source/DSP/BrickwallLimiter.h
<a id='sourcedspbrickwalllimiterh'></a>

```cpp
#pragma once

#include <juce_dsp/juce_dsp.h>
#include <juce_audio_basics/juce_audio_basics.h>

class BrickwallLimiter
{
public:
    BrickwallLimiter();
    ~BrickwallLimiter() = default;

    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    void setParameters (float thresholdDb, float ceilingDb, float releaseMs, bool fastLookahead);
    void setBypass (bool shouldBypass) { bypassed = shouldBypass; }

    bool isBypassed() const { return bypassed; }

    void process (juce::AudioBuffer<float>& buffer);

    float getCurrentGainReductionDb() const { return currentGainReductionDb; }
    int getLatencySamples() const { return lookaheadSamples; }

private:
    double sampleRate = 44100.0;
    bool bypassed = false;

    float thresholdDb = 0.0f;
    float ceilingDb = -0.1f;
    float releaseMs = 50.0f;
    bool fastMode = false;

    int lookaheadSamples = 128;
    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;
    float currentGainReductionDb = 0.0f;

    // Lookahead delay circular buffer
    juce::AudioBuffer<float> delayBuffer;
    int writeIndex = 0;
    float envelopeState = 1.0f;
    float heldTargetGain = 1.0f;
    int holdCounter = 0;

    void updateCoefficients();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BrickwallLimiter)
};

```

---

## Source/DSP/MasteringEQ.cpp
<a id='sourcedspmasteringeqcpp'></a>

```cpp
#include "MasteringEQ.h"
#include <cmath>

// ==============================================================================
// MASTERING EQ (5-Band Parametric Equalizer)
//
// DSP Architecture:
// 1. High-Pass Filter (Low-Cut): 2nd-order Butterworth IIR removes inaudible sub-rumble (< 30Hz)
// 2. Low-Shelf Filter: Shapes bass body & warmth (30Hz - 800Hz)
// 3. Mid-Peak Filter: Bell/Parametric filter for surgical correction or presence boost (100Hz - 10kHz)
// 4. High-Shelf Filter: Shapes high-end air & sheen (1kHz - 18kHz)
// 5. Low-Pass Filter (High-Cut): Removes harsh ultrasonic frequencies (> 18kHz)
// ==============================================================================

MasteringEQ::MasteringEQ()
{
}

void MasteringEQ::prepare (const juce::dsp::ProcessSpec& spec)
{
    sampleRate = spec.sampleRate;

    lowCutFilter.prepare (spec);
    lowShelfFilter.prepare (spec);
    midPeakFilter.prepare (spec);
    highShelfFilter.prepare (spec);
    highCutFilter.prepare (spec);

    updateLowCut();
    updateLowShelf();
    updateMidPeak();
    updateHighShelf();
    updateHighCut();

    reset();
}

void MasteringEQ::reset()
{
    lowCutFilter.reset();
    lowShelfFilter.reset();
    midPeakFilter.reset();
    highShelfFilter.reset();
    highCutFilter.reset();
}

// ------------------------------------------------------------------------------
// Filter Coefficient Calculation (Standard Biquad IIR)
// ------------------------------------------------------------------------------
using ArrayCoeffs = juce::dsp::IIR::ArrayCoefficients<float>;

void MasteringEQ::updateLowCut()
{
    if (sampleRate <= 0.0) return;

    if (lowCutEnabled)
        *lowCutFilter.state = ArrayCoeffs::makeHighPass (sampleRate, lowCutFreq, 0.707f);
    else
        *lowCutFilter.state = ArrayCoeffs::makeAllPass (sampleRate, 1000.0f);
}

void MasteringEQ::updateLowShelf()
{
    if (sampleRate <= 0.0) return;
    float linearGain = juce::Decibels::decibelsToGain (lowShelfGain);
    *lowShelfFilter.state = ArrayCoeffs::makeLowShelf (sampleRate, lowShelfFreq, lowShelfQ, linearGain);
}

void MasteringEQ::updateMidPeak()
{
    if (sampleRate <= 0.0) return;
    float linearGain = juce::Decibels::decibelsToGain (midPeakGain);
    *midPeakFilter.state = ArrayCoeffs::makePeakFilter (sampleRate, midPeakFreq, midPeakQ, linearGain);
}

void MasteringEQ::updateHighShelf()
{
    if (sampleRate <= 0.0) return;
    float linearGain = juce::Decibels::decibelsToGain (highShelfGain);
    *highShelfFilter.state = ArrayCoeffs::makeHighShelf (sampleRate, highShelfFreq, highShelfQ, linearGain);
}

void MasteringEQ::updateHighCut()
{
    if (sampleRate <= 0.0) return;

    if (highCutEnabled)
        *highCutFilter.state = ArrayCoeffs::makeLowPass (sampleRate, highCutFreq, 0.707f);
    else
        *highCutFilter.state = ArrayCoeffs::makeAllPass (sampleRate, 1000.0f);
}

void MasteringEQ::setLowCut (bool enabled, float freqHz)
{
    float clampedFreq = juce::jlimit (20.0f, 500.0f, freqHz);
    if (lowCutEnabled == enabled && std::abs (lowCutFreq - clampedFreq) < 1e-3f)
        return;

    lowCutEnabled = enabled;
    lowCutFreq = clampedFreq;
    updateLowCut();
}

void MasteringEQ::setLowShelf (float freqHz, float gainDb, float q)
{
    float f = juce::jlimit (30.0f, 800.0f, freqHz);
    float g = juce::jlimit (-18.0f, 18.0f, gainDb);
    float cQ = juce::jlimit (0.3f, 3.0f, q);
    if (std::abs (lowShelfFreq - f) < 1e-3f && std::abs (lowShelfGain - g) < 1e-3f && std::abs (lowShelfQ - cQ) < 1e-3f)
        return;

    lowShelfFreq = f;
    lowShelfGain = g;
    lowShelfQ = cQ;
    updateLowShelf();
}

void MasteringEQ::setMidPeak (float freqHz, float gainDb, float q)
{
    float f = juce::jlimit (100.0f, 10000.0f, freqHz);
    float g = juce::jlimit (-18.0f, 18.0f, gainDb);
    float cQ = juce::jlimit (0.1f, 10.0f, q);
    if (std::abs (midPeakFreq - f) < 1e-3f && std::abs (midPeakGain - g) < 1e-3f && std::abs (midPeakQ - cQ) < 1e-3f)
        return;

    midPeakFreq = f;
    midPeakGain = g;
    midPeakQ = cQ;
    updateMidPeak();
}

void MasteringEQ::setHighShelf (float freqHz, float gainDb, float q)
{
    float f = juce::jlimit (1000.0f, 18000.0f, freqHz);
    float g = juce::jlimit (-18.0f, 18.0f, gainDb);
    float cQ = juce::jlimit (0.3f, 3.0f, q);
    if (std::abs (highShelfFreq - f) < 1e-3f && std::abs (highShelfGain - g) < 1e-3f && std::abs (highShelfQ - cQ) < 1e-3f)
        return;

    highShelfFreq = f;
    highShelfGain = g;
    highShelfQ = cQ;
    updateHighShelf();
}

void MasteringEQ::setHighCut (bool enabled, float freqHz)
{
    float clampedFreq = juce::jlimit (5000.0f, 22000.0f, freqHz);
    if (highCutEnabled == enabled && std::abs (highCutFreq - clampedFreq) < 1e-3f)
        return;

    highCutEnabled = enabled;
    highCutFreq = clampedFreq;
    updateHighCut();
}

void MasteringEQ::setBypass (bool shouldBypass)
{
    bypassed = shouldBypass;
}

// ------------------------------------------------------------------------------
// Real-time Audio Processing
// ------------------------------------------------------------------------------
void MasteringEQ::process (juce::dsp::ProcessContextReplacing<float>& context)
{
    if (bypassed)
        return;

    // Series cascade processing:
    // Input -> LowCut -> LowShelf -> MidPeak -> HighShelf -> HighCut -> Output
    if (lowCutEnabled)
        lowCutFilter.process (context);

    lowShelfFilter.process (context);
    midPeakFilter.process (context);
    highShelfFilter.process (context);

    if (highCutEnabled)
        highCutFilter.process (context);
}

// ------------------------------------------------------------------------------
// Magnitude Response for UI Curve Visualizer
// ------------------------------------------------------------------------------
double MasteringEQ::getMagnitudeForFrequency (double freqHz) const
{
    if (bypassed || sampleRate <= 0.0)
        return 1.0;

    double mag = 1.0;

    if (lowCutEnabled && lowCutFilter.state != nullptr)
        mag *= lowCutFilter.state->getMagnitudeForFrequency (freqHz, sampleRate);

    if (lowShelfFilter.state != nullptr)
        mag *= lowShelfFilter.state->getMagnitudeForFrequency (freqHz, sampleRate);

    if (midPeakFilter.state != nullptr)
        mag *= midPeakFilter.state->getMagnitudeForFrequency (freqHz, sampleRate);

    if (highShelfFilter.state != nullptr)
        mag *= highShelfFilter.state->getMagnitudeForFrequency (freqHz, sampleRate);

    if (highCutEnabled && highCutFilter.state != nullptr)
        mag *= highCutFilter.state->getMagnitudeForFrequency (freqHz, sampleRate);

    return mag;
}

```

---

## Source/DSP/MasteringEQ.h
<a id='sourcedspmasteringeqh'></a>

```cpp
#pragma once

#include <juce_dsp/juce_dsp.h>
#include <juce_audio_basics/juce_audio_basics.h>

class MasteringEQ
{
public:
    MasteringEQ();
    ~MasteringEQ() = default;

    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    void process (juce::dsp::ProcessContextReplacing<float>& context);

    // Filter parameter updates
    void setLowCut (bool enabled, float freqHz);
    void setLowShelf (float freqHz, float gainDb, float q);
    void setMidPeak (float freqHz, float gainDb, float q);
    void setHighShelf (float freqHz, float gainDb, float q);
    void setHighCut (bool enabled, float freqHz);
    void setBypass (bool shouldBypass);

    bool isBypassed() const { return bypassed; }

    // Evaluates the EQ response magnitude (in linear amplitude) for a given frequency
    double getMagnitudeForFrequency (double freqHz) const;

private:
    void updateLowCut();
    void updateLowShelf();
    void updateMidPeak();
    void updateHighShelf();
    void updateHighCut();

    double sampleRate = 44100.0;
    bool bypassed = false;

    // Filter states
    bool lowCutEnabled = true;
    float lowCutFreq = 30.0f;

    float lowShelfFreq = 100.0f;
    float lowShelfGain = 0.0f;
    float lowShelfQ = 0.707f;

    float midPeakFreq = 1000.0f;
    float midPeakGain = 0.0f;
    float midPeakQ = 1.0f;

    float highShelfFreq = 8000.0f;
    float highShelfGain = 0.0f;
    float highShelfQ = 0.707f;

    bool highCutEnabled = false;
    float highCutFreq = 20000.0f;

    // Filter coefficient pointers & filters (stereo)
    using Filter = juce::dsp::IIR::Filter<float>;
    using Coeffs = juce::dsp::IIR::Coefficients<float>;

    juce::dsp::ProcessorDuplicator<Filter, Coeffs> lowCutFilter;
    juce::dsp::ProcessorDuplicator<Filter, Coeffs> lowShelfFilter;
    juce::dsp::ProcessorDuplicator<Filter, Coeffs> midPeakFilter;
    juce::dsp::ProcessorDuplicator<Filter, Coeffs> highShelfFilter;
    juce::dsp::ProcessorDuplicator<Filter, Coeffs> highCutFilter;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MasteringEQ)
};

```

---

## Source/DSP/MasterMeters.h
<a id='sourcedspmastermetersh'></a>

```cpp
#pragma once

#include <juce_core/juce_core.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <atomic>
#include <array>
#include <vector>
#include <cmath>

struct ModuleMeters
{
    // Meter levels
    std::atomic<float> inputPeakL { 0.0f };
    std::atomic<float> inputPeakR { 0.0f };
    std::atomic<float> outputPeakL { 0.0f };
    std::atomic<float> outputPeakR { 0.0f };

    std::atomic<float> eqGainReduction { 0.0f };
    std::atomic<float> compLowGR { 0.0f };
    std::atomic<float> compMidGR { 0.0f };
    std::atomic<float> compHighGR { 0.0f };
    std::atomic<float> saturatorDriveAmount { 0.0f };
    std::atomic<float> stereoCorrelation { 1.0f };
    std::atomic<float> limiterGR { 0.0f };

    // Active signal indicators for patch cables
    std::atomic<float> wireSignalLevel[6] { { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f } };
    std::atomic<float> currentSampleRate { 44100.0f };

    // --- REAL-TIME FFT & WAVEFORM BUFFERS ---
    static constexpr int fftOrder = 11;
    static constexpr int fftSize = 1 << fftOrder; // 2048 samples

    float fifo[fftSize] = { 0.0f };
    std::atomic<int> fifoIndex { 0 };
    float fftBlock[fftSize * 2] = { 0.0f };
    std::atomic<bool> nextFftBlockReady { false };

    // Stereo sample ring buffer for Goniometer & Oscilloscope
    static constexpr int stereoBufferSize = 512;
    float stereoBufferL[stereoBufferSize] = { 0.0f };
    float stereoBufferR[stereoBufferSize] = { 0.0f };
    std::atomic<int> stereoWriteIndex { 0 };

    // Waveform envelope buffer for Limiter
    static constexpr int waveformBufferSize = 256;
    float waveformBuffer[waveformBufferSize] = { 0.0f };
    std::atomic<int> waveformWriteIndex { 0 };

    void pushAudioBlock (const juce::AudioBuffer<float>& buffer)
    {
        const int numChannels = buffer.getNumChannels();
        const int numSamples = buffer.getNumSamples();
        if (numSamples <= 0) return;

        const float* left = buffer.getReadPointer (0);
        const float* right = (numChannels > 1) ? buffer.getReadPointer (1) : left;

        // 1. Push mono samples to FFT FIFO
        int curIdx = fifoIndex.load (std::memory_order_relaxed);
        for (int i = 0; i < numSamples; ++i)
        {
            float mono = 0.5f * (left[i] + right[i]);
            fifo[curIdx] = mono;
            curIdx++;
            if (curIdx >= fftSize)
            {
                curIdx = 0;
                if (! nextFftBlockReady.load (std::memory_order_relaxed))
                {
                    std::copy (fifo, fifo + fftSize, fftBlock);
                    nextFftBlockReady.store (true, std::memory_order_release);
                }
            }
        }
        fifoIndex.store (curIdx, std::memory_order_relaxed);

        // 2. Push to Stereo Ring Buffer (subsample if large buffer)
        int sIdx = stereoWriteIndex.load (std::memory_order_relaxed);
        int step = std::max (1, numSamples / 64);
        for (int i = 0; i < numSamples; i += step)
        {
            stereoBufferL[sIdx] = left[i];
            stereoBufferR[sIdx] = right[i];
            sIdx = (sIdx + 1) % stereoBufferSize;
        }
        stereoWriteIndex.store (sIdx, std::memory_order_relaxed);

        // 3. Push to Waveform Envelope Buffer
        int wIdx = waveformWriteIndex.load (std::memory_order_relaxed);
        for (int i = 0; i < numSamples; i += step)
        {
            waveformBuffer[wIdx] = std::max (std::abs (left[i]), std::abs (right[i]));
            wIdx = (wIdx + 1) % waveformBufferSize;
        }
        waveformWriteIndex.store (wIdx, std::memory_order_relaxed);
    }

    void reset()
    {
        inputPeakL.store (0.0f);
        inputPeakR.store (0.0f);
        outputPeakL.store (0.0f);
        outputPeakR.store (0.0f);
        eqGainReduction.store (0.0f);
        compLowGR.store (0.0f);
        compMidGR.store (0.0f);
        compHighGR.store (0.0f);
        saturatorDriveAmount.store (0.0f);
        stereoCorrelation.store (1.0f);
        limiterGR.store (0.0f);

        for (auto& w : wireSignalLevel)
            w.store (0.0f);

        fifoIndex.store (0);
        nextFftBlockReady.store (false);
        stereoWriteIndex.store (0);
        waveformWriteIndex.store (0);
    }
};

class SpectrumProcessor
{
public:
    SpectrumProcessor()
        : forwardFFT (ModuleMeters::fftOrder),
          window (ModuleMeters::fftSize, juce::dsp::WindowingFunction<float>::hann)
    {
        scopeData.fill (0.0f);
    }

    void processNextBlock (ModuleMeters& meters)
    {
        if (meters.nextFftBlockReady.load (std::memory_order_acquire))
        {
            std::array<float, ModuleMeters::fftSize * 2> fftData;
            std::copy (meters.fftBlock, meters.fftBlock + ModuleMeters::fftSize, fftData.begin());
            std::fill (fftData.begin() + ModuleMeters::fftSize, fftData.end(), 0.0f);
            meters.nextFftBlockReady.store (false, std::memory_order_release);

            window.multiplyWithWindowingTable (fftData.data(), ModuleMeters::fftSize);
            forwardFFT.performFrequencyOnlyForwardTransform (fftData.data());

            const float minDb = -68.0f;
            const float maxDb = 6.0f;

            std::array<float, 512> raw;
            for (size_t i = 0; i < raw.size(); ++i)
            {
                float normBin = static_cast<float> (i) / static_cast<float> (raw.size() - 1);
                float freq = 20.0f * std::pow (20000.0f / 20.0f, normBin);
                float sr = meters.currentSampleRate.load (std::memory_order_relaxed); if (sr <= 0.0f) sr = 44100.0f; float binIndex = (freq / sr) * static_cast<float> (ModuleMeters::fftSize);
                int bin = juce::jlimit (0, ModuleMeters::fftSize / 2 - 1, static_cast<int> (binIndex));

                float mag = fftData[static_cast<size_t> (bin)] / static_cast<float> (ModuleMeters::fftSize);
                float levelDb = juce::Decibels::gainToDecibels (mag, minDb);
                float norm = juce::jlimit (0.0f, 1.0f, (levelDb - minDb) / (maxDb - minDb));
                raw[i] = (norm < 0.05f) ? 0.0f : norm;
            }

            // Spatial Gaussian 7-tap smoothing across adjacent frequency bins
            std::array<float, 512> smoothed;
            const float weights[4] = { 0.30f, 0.22f, 0.10f, 0.03f };
            for (int i = 0; i < 512; ++i)
            {
                float sum = raw[static_cast<size_t> (i)] * weights[0];
                float wSum = weights[0];
                for (int k = 1; k <= 3; ++k)
                {
                    int iL = std::max (0, i - k);
                    int iR = std::min (511, i + k);
                    sum += (raw[static_cast<size_t> (iL)] + raw[static_cast<size_t> (iR)]) * weights[k];
                    wSum += 2.0f * weights[k];
                }
                smoothed[static_cast<size_t> (i)] = sum / wSum;
            }

            // Smooth ballistics: punchy attack and graceful analog decay
            for (size_t i = 0; i < scopeData.size(); ++i)
            {
                float target = smoothed[i];
                if (target > scopeData[i])
                    scopeData[i] = scopeData[i] * 0.35f + target * 0.65f;
                else
                    scopeData[i] = scopeData[i] * 0.91f + target * 0.09f;
            }
        }
        else
        {
            // Smooth decay between FFT frames (no strobing)
            for (auto& val : scopeData)
            {
                val *= 0.93f;
                if (val < 0.005f)
                    val = 0.0f;
            }
        }
    }

    const std::array<float, 512>& getSpectrumData() const { return scopeData; }

private:
    juce::dsp::FFT forwardFFT;
    juce::dsp::WindowingFunction<float> window;
    std::array<float, 512> scopeData;
};

```

---

## Source/DSP/MultibandCompressor.cpp
<a id='sourcedspmultibandcompressorcpp'></a>

```cpp
#include "MultibandCompressor.h"
#include <cmath>

// ==============================================================================
// SINGLE BAND COMPRESSOR
//
// Math & Theory:
// 1. Level Detection: Smooth the incoming signal envelope using attack & release time constants:
//    alpha = exp(-1 / (SampleRate * TimeInSeconds))
// 2. Static Gain Curve:
//    When LevelDb > ThresholdDb:
//       OutputDb = ThresholdDb + (LevelDb - ThresholdDb) / Ratio
//       GainReductionDb = OutputDb - LevelDb
//    Otherwise:
//       GainReductionDb = 0
// 3. Application: Multiply incoming audio sample by 10^(GainReductionDb / 20) * MakeupGain
// ==============================================================================

SingleBandCompressor::SingleBandCompressor()
{
}

void SingleBandCompressor::prepare (double sr, int samplesPerBlock)
{
    juce::ignoreUnused (samplesPerBlock);
    sampleRate = sr;
    updateCoefficients();
    reset();
}

void SingleBandCompressor::reset()
{
    envelopeState = 0.0f;
    currentGainReductionDb = 0.0f;
}

void SingleBandCompressor::updateCoefficients()
{
    if (sampleRate <= 0.0) return;

    // Convert milliseconds to one-pole filter smoothing coefficients:
    // alpha = exp(-1 / (fs * (timeMs / 1000)))
    float attackSec = std::max (0.0001f, attackMs * 0.001f);
    float releaseSec = std::max (0.001f, releaseMs * 0.001f);

    attackCoeff  = std::exp (-1.0f / (static_cast<float> (sampleRate) * attackSec));
    releaseCoeff = std::exp (-1.0f / (static_cast<float> (sampleRate) * releaseSec));
}

void SingleBandCompressor::setParameters (float thresh, float rat, float atk, float rel, float makeup)
{
    thresholdDb = thresh;
    ratio = std::max (1.0f, rat);
    attackMs = std::max (0.1f, atk);
    releaseMs = std::max (1.0f, rel);
    makeupDb = makeup;

    updateCoefficients();
}

void SingleBandCompressor::processBlock (juce::AudioBuffer<float>& buffer)
{
    int numSamples = buffer.getNumSamples();
    int numChannels = buffer.getNumChannels();

    if (bypassed)
    {
        currentGainReductionDb = 0.0f;
        return;
    }

    if (muted)
    {
        buffer.clear();
        currentGainReductionDb = 0.0f;
        return;
    }

    float makeupLinear = juce::Decibels::decibelsToGain (makeupDb);
    float maxGrInBlock = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        // 1. Peak Input Level across stereo channels
        float peakSample = 0.0f;
        for (int ch = 0; ch < numChannels; ++ch)
        {
            peakSample = std::max (peakSample, std::abs (buffer.getSample (ch, i)));
        }

        // 2. Envelope Follower (One-Pole Low-Pass Filter with Attack/Release)
        if (peakSample > envelopeState)
            envelopeState = attackCoeff * envelopeState + (1.0f - attackCoeff) * peakSample;
        else
            envelopeState = releaseCoeff * envelopeState + (1.0f - releaseCoeff) * peakSample;

        // Prevent numerical underflow
        envelopeState = std::max (1e-6f, envelopeState);

        // 3. Gain Computer in Decibels
        float envDb = juce::Decibels::gainToDecibels (envelopeState);
        float grDb = 0.0f;

        if (envDb > thresholdDb)
        {
            // Compression above threshold: slope = (1 / ratio - 1)
            grDb = (thresholdDb - envDb) * (1.0f - 1.0f / ratio);
        }

        // Convert gain reduction to linear multiplier
        float grLinear = juce::Decibels::decibelsToGain (grDb);
        float totalGain = grLinear * makeupLinear;

        // 4. Apply compression and makeup to audio channels
        for (int ch = 0; ch < numChannels; ++ch)
        {
            float s = buffer.getSample (ch, i);
            buffer.setSample (ch, i, s * totalGain);
        }

        maxGrInBlock = std::min (maxGrInBlock, grDb);
    }

    currentGainReductionDb = std::abs (maxGrInBlock);
}

// ==============================================================================
// MULTIBAND COMPRESSOR (3-Band Linkwitz-Riley Crossover)
// ==============================================================================

MultibandCompressor::MultibandCompressor()
{
    lowMidLP.setType (juce::dsp::LinkwitzRileyFilterType::lowpass);
    lowMidHP.setType (juce::dsp::LinkwitzRileyFilterType::highpass);
    midHighLP.setType (juce::dsp::LinkwitzRileyFilterType::lowpass);
    midHighHP.setType (juce::dsp::LinkwitzRileyFilterType::highpass);
}

void MultibandCompressor::prepare (const juce::dsp::ProcessSpec& spec)
{
    sampleRate = spec.sampleRate;
    maxBlockSize = static_cast<int> (spec.maximumBlockSize);

    lowBandComp.prepare (sampleRate, maxBlockSize);
    midBandComp.prepare (sampleRate, maxBlockSize);
    highBandComp.prepare (sampleRate, maxBlockSize);

    lowBuffer.setSize (2, maxBlockSize);
    midBuffer.setSize (2, maxBlockSize);
    highBuffer.setSize (2, maxBlockSize);
    midHighBuffer.setSize (2, maxBlockSize);

    lowMidLP.prepare (spec);
    lowMidHP.prepare (spec);
    midHighLP.prepare (spec);
    midHighHP.prepare (spec);

    updateCrossovers();
    reset();
}

void MultibandCompressor::reset()
{
    lowBandComp.reset();
    midBandComp.reset();
    highBandComp.reset();

    lowMidLP.reset();
    lowMidHP.reset();
    midHighLP.reset();
    midHighHP.reset();
}

void MultibandCompressor::updateCrossovers()
{
    if (sampleRate <= 0.0) return;

    float lowCutoff = juce::jlimit (40.0f, 2000.0f, lowMidCrossoverFreq);
    float highCutoff = juce::jlimit (lowCutoff + 50.0f, 18000.0f, midHighCrossoverFreq);

    lowMidLP.setCutoffFrequency (lowCutoff);
    lowMidHP.setCutoffFrequency (lowCutoff);
    midHighLP.setCutoffFrequency (highCutoff);
    midHighHP.setCutoffFrequency (highCutoff);
}

void MultibandCompressor::setCrossoverFrequencies (float lowMidFreqHz, float midHighFreqHz)
{
    lowMidCrossoverFreq = lowMidFreqHz;
    midHighCrossoverFreq = midHighFreqHz;
    updateCrossovers();
}

void MultibandCompressor::setLowBandParams (float thresh, float ratio, float attack, float release, float makeup, bool bypass, bool mute, bool solo)
{
    lowBandComp.setParameters (thresh, ratio, attack, release, makeup);
    lowBandComp.setBypass (bypass);
    lowBandComp.setMute (mute);
    lowBandComp.setSolo (solo);
}

void MultibandCompressor::setMidBandParams (float thresh, float ratio, float attack, float release, float makeup, bool bypass, bool mute, bool solo)
{
    midBandComp.setParameters (thresh, ratio, attack, release, makeup);
    midBandComp.setBypass (bypass);
    midBandComp.setMute (mute);
    midBandComp.setSolo (solo);
}

void MultibandCompressor::setHighBandParams (float thresh, float ratio, float attack, float release, float makeup, bool bypass, bool mute, bool solo)
{
    highBandComp.setParameters (thresh, ratio, attack, release, makeup);
    highBandComp.setBypass (bypass);
    highBandComp.setMute (mute);
    highBandComp.setSolo (solo);
}

void MultibandCompressor::process (juce::AudioBuffer<float>& buffer)
{
    if (masterBypass)
        return;

    int numSamples = buffer.getNumSamples();
    int numChannels = std::min (2, buffer.getNumChannels());

    // Dynamically guarantee working buffers match host block size
    if (lowBuffer.getNumSamples() < numSamples)
    {
        lowBuffer.setSize (2, numSamples, false, false, true);
        midBuffer.setSize (2, numSamples, false, false, true);
        highBuffer.setSize (2, numSamples, false, false, true);
        midHighBuffer.setSize (2, numSamples, false, false, true);
    }

    // 1. Copy input into lowBuffer and midHighBuffer
    for (int ch = 0; ch < numChannels; ++ch)
    {
        lowBuffer.copyFrom (ch, 0, buffer.getReadPointer (ch), numSamples);
        midHighBuffer.copyFrom (ch, 0, buffer.getReadPointer (ch), numSamples);
    }

    // 2. Filter lowBuffer (LP) and midHighBuffer (HP) with lowMid Crossover
    juce::dsp::AudioBlock<float> lowBlock (lowBuffer.getArrayOfWritePointers(), static_cast<size_t> (numChannels), static_cast<size_t> (numSamples));
    juce::dsp::ProcessContextReplacing<float> lowCtx (lowBlock);
    lowMidLP.process (lowCtx);

    juce::dsp::AudioBlock<float> midHighBlock (midHighBuffer.getArrayOfWritePointers(), static_cast<size_t> (numChannels), static_cast<size_t> (numSamples));
    juce::dsp::ProcessContextReplacing<float> midHighCtx (midHighBlock);
    lowMidHP.process (midHighCtx);

    // 3. Copy midHighBuffer into midBuffer and highBuffer
    for (int ch = 0; ch < numChannels; ++ch)
    {
        midBuffer.copyFrom (ch, 0, midHighBuffer.getReadPointer (ch), numSamples);
        highBuffer.copyFrom (ch, 0, midHighBuffer.getReadPointer (ch), numSamples);
    }

    // 4. Filter midBuffer (LP) and highBuffer (HP) with midHigh Crossover
    juce::dsp::AudioBlock<float> midBlock (midBuffer.getArrayOfWritePointers(), static_cast<size_t> (numChannels), static_cast<size_t> (numSamples));
    juce::dsp::ProcessContextReplacing<float> midCtx (midBlock);
    midHighLP.process (midCtx);

    juce::dsp::AudioBlock<float> highBlock (highBuffer.getArrayOfWritePointers(), static_cast<size_t> (numChannels), static_cast<size_t> (numSamples));
    juce::dsp::ProcessContextReplacing<float> highCtx (highBlock);
    midHighHP.process (highCtx);

    // 5. Process each band through its respective compressor
    lowBandComp.processBlock (lowBuffer);
    midBandComp.processBlock (midBuffer);
    highBandComp.processBlock (highBuffer);

    // 6. Handle Solo Logic
    bool anySolo = lowBandComp.isSoloed() || midBandComp.isSoloed() || highBandComp.isSoloed();

    // 7. Sum all bands back together: Out = Low + Mid + High
    buffer.clear();
    for (int ch = 0; ch < numChannels; ++ch)
    {
        if (! anySolo || lowBandComp.isSoloed())
            buffer.addFrom (ch, 0, lowBuffer.getReadPointer (ch), numSamples);

        if (! anySolo || midBandComp.isSoloed())
            buffer.addFrom (ch, 0, midBuffer.getReadPointer (ch), numSamples);

        if (! anySolo || highBandComp.isSoloed())
            buffer.addFrom (ch, 0, highBuffer.getReadPointer (ch), numSamples);
    }
}

```

---

## Source/DSP/MultibandCompressor.h
<a id='sourcedspmultibandcompressorh'></a>

```cpp
#pragma once

#include <juce_dsp/juce_dsp.h>
#include <juce_audio_basics/juce_audio_basics.h>

class SingleBandCompressor
{
public:
    SingleBandCompressor();
    ~SingleBandCompressor() = default;

    void prepare (double sampleRate, int samplesPerBlock);
    void reset();

    void setParameters (float thresholdDb, float ratio, float attackMs, float releaseMs, float makeupDb);
    void setBypass (bool shouldBypass) { bypassed = shouldBypass; }
    void setMute (bool shouldMute)     { muted = shouldMute; }
    void setSolo (bool shouldSolo)     { soloed = shouldSolo; }

    bool isBypassed() const { return bypassed; }
    bool isMuted() const    { return muted; }
    bool isSoloed() const   { return soloed; }

    void processBlock (juce::AudioBuffer<float>& buffer);

    float getCurrentGainReductionDb() const { return currentGainReductionDb; }

private:
    double sampleRate = 44100.0;
    float thresholdDb = 0.0f;
    float ratio = 2.0f;
    float attackMs = 20.0f;
    float releaseMs = 150.0f;
    float makeupDb = 0.0f;

    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;
    float envelopeState = 0.0f;
    float currentGainReductionDb = 0.0f;

    bool bypassed = false;
    bool muted = false;
    bool soloed = false;

    void updateCoefficients();
};

class MultibandCompressor
{
public:
    MultibandCompressor();
    ~MultibandCompressor() = default;

    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    void setCrossoverFrequencies (float lowMidFreqHz, float midHighFreqHz);

    void setLowBandParams (float thresh, float ratio, float attack, float release, float makeup, bool bypass, bool mute, bool solo);
    void setMidBandParams (float thresh, float ratio, float attack, float release, float makeup, bool bypass, bool mute, bool solo);
    void setHighBandParams (float thresh, float ratio, float attack, float release, float makeup, bool bypass, bool mute, bool solo);

    void setBypass (bool shouldBypass) { masterBypass = shouldBypass; }
    bool isBypassed() const { return masterBypass; }

    void process (juce::AudioBuffer<float>& buffer);

    float getLowGainReductionDb()  const { return lowBandComp.getCurrentGainReductionDb(); }
    float getMidGainReductionDb()  const { return midBandComp.getCurrentGainReductionDb(); }
    float getHighGainReductionDb() const { return highBandComp.getCurrentGainReductionDb(); }

private:
    double sampleRate = 44100.0;
    int maxBlockSize = 512;
    bool masterBypass = false;

    float lowMidCrossoverFreq = 250.0f;
    float midHighCrossoverFreq = 3500.0f;

    SingleBandCompressor lowBandComp;
    SingleBandCompressor midBandComp;
    SingleBandCompressor highBandComp;

    // Stereo Linkwitz-Riley 4th-order Crossover Filters
    juce::dsp::LinkwitzRileyFilter<float> lowMidLP;
    juce::dsp::LinkwitzRileyFilter<float> lowMidHP;
    juce::dsp::LinkwitzRileyFilter<float> midHighLP;
    juce::dsp::LinkwitzRileyFilter<float> midHighHP;

    // Working split buffers
    juce::AudioBuffer<float> lowBuffer;
    juce::AudioBuffer<float> midBuffer;
    juce::AudioBuffer<float> highBuffer;
    juce::AudioBuffer<float> midHighBuffer;

    void updateCrossovers();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MultibandCompressor)
};

```

---

## Source/DSP/Saturator.cpp
<a id='sourcedspsaturatorcpp'></a>

```cpp
#include "Saturator.h"
#include <cmath>

// ==============================================================================
// HARMONIC SATURATOR
//
// Math & Theory:
// 1. Tape Saturation:
//    y = tanh(x * drive)
//    Produces smooth, symmetrical compression generating warm 3rd-order harmonics.
//
// 2. Tube Saturation:
//    y = 1 - exp(-(x * drive + bias))
//    Asymmetrical transfer function that introduces musical 2nd-order (even) harmonics.
//
// 3. Soft-Clip Saturation:
//    Cubic polynomial soft saturation: y = in - (in^3) / 3 for |in| < 1.
//
// 4. Warmth Tone Filter:
//    Gentle low-pass filter to smooth harsh distortion frequencies above 5kHz.
//
// 5. Dry/Wet Mix:
//    y_final = (1 - mix) * x_dry + mix * y_wet
// ==============================================================================

Saturator::Saturator()
{
}

void Saturator::prepare (const juce::dsp::ProcessSpec& spec)
{
    sampleRate = spec.sampleRate;
    warmthFilter.prepare (spec);
    wetBuffer.setSize (2, static_cast<int> (spec.maximumBlockSize));
    updateWarmthFilter();
    reset();
}

void Saturator::reset()
{
    warmthFilter.reset();
    driveActivity = 0.0f;
}

void Saturator::setParameters (SaturationMode mode, float drive, float warmth, float m)
{
    float w = juce::jlimit (0.0f, 1.0f, warmth);
    float clampedMix = juce::jlimit (0.0f, 1.0f, m);
    if (currentMode == mode && std::abs (driveDb - drive) < 1e-3f && std::abs (warmthAmount - w) < 1e-3f && std::abs (mix - clampedMix) < 1e-3f)
        return;

    currentMode = mode;
    driveDb = drive;
    warmthAmount = w;
    mix = clampedMix;
    updateWarmthFilter();
}

void Saturator::updateWarmthFilter()
{
    if (sampleRate <= 0.0) return;

    // Map warmth 0..1 to low-pass cutoff between 18kHz (bright) down to 4.5kHz (warm & dark)
    float cutoffHz = juce::jmap (warmthAmount, 0.0f, 1.0f, 18000.0f, 4500.0f);
    cutoffHz = juce::jlimit (2000.0f, static_cast<float> (sampleRate * 0.45), cutoffHz);

    *warmthFilter.state = juce::dsp::IIR::ArrayCoefficients<float>::makeLowPass (sampleRate, cutoffHz, 0.707f);
}
float Saturator::processSampleSaturation (float inputSample, SaturationMode mode, float driveGain)
{
    float x = inputSample * driveGain;
    // Only attenuate when driveGain > 1.0f so negative drive does not boost volume
    float gainComp = (driveGain > 1.0f) ? (1.0f / std::sqrt (driveGain)) : 1.0f;

    switch (mode)
    {
        case SaturationMode::Tape:
        {
            float y = std::tanh (x);
            return y * gainComp;
        }

        case SaturationMode::Tube:
        {
            float biased = x + 0.2f;
            float y = (biased >= 0.0f) ? (1.0f - std::exp (-biased))
                                       : -(1.0f - std::exp (biased));

            float dcOffset = 1.0f - std::exp (-0.2f);
            return (y - dcOffset) * 1.25f * gainComp;
        }

        case SaturationMode::SoftClip:
        default:
        {
            float absX = std::abs (x);
            float y = 0.0f;

            if (absX <= 1.0f)
                y = x - (x * x * x) / 3.0f;
            else
                y = (x > 0.0f ? 2.0f / 3.0f : -2.0f / 3.0f);

            return y * 1.5f * gainComp;
        }
    }
}
void Saturator::process (juce::AudioBuffer<float>& buffer)
{
    if (bypassed)
    {
        driveActivity = 0.0f;
        return;
    }

    int numSamples = buffer.getNumSamples();
    int numChannels = std::min (2, buffer.getNumChannels());

    if (wetBuffer.getNumSamples() < numSamples || wetBuffer.getNumChannels() < numChannels)
        wetBuffer.setSize (numChannels, numSamples, false, false, true);

    // 1. Copy dry input into wet buffer
    for (int ch = 0; ch < numChannels; ++ch)
    {
        wetBuffer.copyFrom (ch, 0, buffer.getReadPointer (ch), numSamples);
    }

    // 2. Compute linear drive gain: G = 10^(driveDb / 20)
    float driveGain = juce::Decibels::decibelsToGain (driveDb);
    float maxDistortion = 0.0f;

    // 3. Process nonlinear saturation per sample
    for (int ch = 0; ch < numChannels; ++ch)
    {
        float* channelData = wetBuffer.getWritePointer (ch);
        for (int i = 0; i < numSamples; ++i)
        {
            float dry = channelData[i];
            float wet = processSampleSaturation (dry, currentMode, driveGain);
            channelData[i] = wet;

            maxDistortion = std::max (maxDistortion, std::abs (wet - dry));
        }
    }

    // 4. Apply Warmth Low-Pass Filter on saturated signal
    juce::dsp::AudioBlock<float> wetBlock (wetBuffer.getArrayOfWritePointers(), static_cast<size_t> (numChannels), static_cast<size_t> (numSamples));
    juce::dsp::ProcessContextReplacing<float> context (wetBlock);
    warmthFilter.process (context);

    // 5. Dry / Wet Blend: Output = (1 - mix) * Dry + mix * Wet
    float wetGain = mix;
    float dryGain = 1.0f - mix;

    for (int ch = 0; ch < numChannels; ++ch)
    {
        const float* dryData = buffer.getReadPointer (ch);
        const float* wetData = wetBuffer.getReadPointer (ch);
        float* outData = buffer.getWritePointer (ch);

        for (int i = 0; i < numSamples; ++i)
        {
            outData[i] = dryData[i] * dryGain + wetData[i] * wetGain;
        }
    }

    // Meter feedback
    driveActivity = juce::jlimit (0.0f, 1.0f, maxDistortion * 2.0f);
}

```

---

## Source/DSP/Saturator.h
<a id='sourcedspsaturatorh'></a>

```cpp
#pragma once

#include <juce_dsp/juce_dsp.h>
#include <juce_audio_basics/juce_audio_basics.h>

class Saturator
{
public:
    enum class SaturationMode
    {
        Tape = 0,
        Tube,
        SoftClip
    };

    Saturator();
    ~Saturator() = default;

    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    void setParameters (SaturationMode mode, float driveDb, float warmth, float mix0to1);
    void setBypass (bool shouldBypass) { bypassed = shouldBypass; }

    bool isBypassed() const { return bypassed; }

    void process (juce::AudioBuffer<float>& buffer);

    float getCurrentDriveActivity() const { return driveActivity; }

private:
    double sampleRate = 44100.0;
    bool bypassed = false;

    SaturationMode currentMode = SaturationMode::Tape;
    float driveDb = 0.0f;
    float warmthAmount = 0.5f;
    float mix = 1.0f;
    float driveActivity = 0.0f;

    // Warmth tone shaping filters
    using Filter = juce::dsp::IIR::Filter<float>;
    using Coeffs = juce::dsp::IIR::Coefficients<float>;

    juce::dsp::ProcessorDuplicator<Filter, Coeffs> warmthFilter;

    juce::AudioBuffer<float> wetBuffer;

    void updateWarmthFilter();
    float processSampleSaturation (float inputSample, SaturationMode mode, float driveGain);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Saturator)
};

```

---

## Source/DSP/StereoImager.cpp
<a id='sourcedspstereoimagercpp'></a>

```cpp
#include "StereoImager.h"
#include <cmath>

// ==============================================================================
// STEREO IMAGING & MONO-MAKER
//
// Math & Theory:
// 1. Mid / Side Encoding:
//    Mid  = 0.5 * (Left + Right)   -> Contains centered, mono audio information
//    Side = 0.5 * (Left - Right)   -> Contains stereo width & spatial information
//
// 2. Mono-Maker:
//    A high-pass filter is applied ONLY to the Side channel.
//    Frequencies below the cutoff are eliminated from the Side channel (Side = 0).
//    When converted back, Low frequencies are purely Mid (100% focused Mono sub-bass!).
//
// 3. Stereo Width Multiplier:
//    Side' = Side * WidthFactor
//    - Width = 0.0 -> 100% Mono
//    - Width = 1.0 -> Original Stereo Width
//    - Width > 1.0 -> Expanded Super-Wide Stereo Field
//
// 4. Mid / Side Decoding:
//    Left'  = Mid + Side'
//    Right' = Mid - Side'
//
// 5. Phase Correlation:
//    Correlation = (Left * Right) / sqrt(Left^2 * Right^2)
//    - +1.0: Perfect in-phase mono
//    -  0.0: Independent stereo channels
//    - -1.0: 180 degrees out-of-phase (phase cancellation risk)
// ==============================================================================

StereoImager::StereoImager()
{
}

void StereoImager::prepare (const juce::dsp::ProcessSpec& spec)
{
    sampleRate = spec.sampleRate;
    sideHighPassFilter.prepare (spec);
    sideChannelBuffer.setSize (1, static_cast<int> (spec.maximumBlockSize));
    updateMonoMakerFilter();
    reset();
}

void StereoImager::reset()
{
    sideHighPassFilter.reset();
    currentCorrelation = 1.0f;
}

void StereoImager::setParameters (float w, float monoFreq, float p)
{
    float newW = juce::jlimit (0.0f, 2.0f, w);
    float newFreq = juce::jlimit (20.0f, 500.0f, monoFreq);
    float newPan = juce::jlimit (-1.0f, 1.0f, p);

    if (std::abs (stereoWidth - newW) < 1e-3f && std::abs (monoMakerCutoff - newFreq) < 1e-3f && std::abs (pan - newPan) < 1e-3f)
        return;

    stereoWidth = newW;
    monoMakerCutoff = newFreq;
    pan = newPan;

    updateMonoMakerFilter();
}

void StereoImager::updateMonoMakerFilter()
{
    if (sampleRate <= 0.0) return;

    float cutoff = juce::jlimit (20.0f, 500.0f, monoMakerCutoff);
    *sideHighPassFilter.coefficients = juce::dsp::IIR::ArrayCoefficients<float>::makeHighPass (sampleRate, cutoff, 0.707f);
}
void StereoImager::process (juce::AudioBuffer<float>& buffer)
{
    if (bypassed || buffer.getNumChannels() < 2)
        return;

    int numSamples = buffer.getNumSamples();
    if (sideChannelBuffer.getNumSamples() < numSamples)
        sideChannelBuffer.setSize (1, numSamples, false, false, true);

    float* leftData = buffer.getWritePointer (0);
    float* rightData = buffer.getWritePointer (1);

    // 1. Separate into Mid and Side signals
    float* sideData = sideChannelBuffer.getWritePointer (0);

    for (int i = 0; i < numSamples; ++i)
    {
        float l = leftData[i];
        float r = rightData[i];

        float mid  = 0.5f * (l + r);
        float side = 0.5f * (l - r);

        leftData[i] = mid;      // Store Mid in left buffer temporarily
        sideData[i] = side;     // Store Side in side buffer
    }

    // 2. Filter ONLY the active numSamples of the Side channel
    juce::dsp::AudioBlock<float> sideBlock (sideChannelBuffer.getArrayOfWritePointers(), 1, static_cast<size_t> (numSamples));
    juce::dsp::ProcessContextReplacing<float> sideContext (sideBlock);
    sideHighPassFilter.process (sideContext);

    // 3. Reconstruct Stereo with Width Multiplier & Panning
    float leftPanGain = (pan <= 0.0f) ? 1.0f : (1.0f - pan);
    float rightPanGain = (pan >= 0.0f) ? 1.0f : (1.0f + pan);

    float sumDot = 0.0f;
    float sumL2 = 0.0f;
    float sumR2 = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        float mid = leftData[i];
        float side = sideData[i] * stereoWidth;

        float outL = (mid + side) * leftPanGain;
        float outR = (mid - side) * rightPanGain;

        leftData[i] = outL;
        rightData[i] = outR;

        // Track correlation sums
        sumDot += outL * outR;
        sumL2  += outL * outL;
        sumR2  += outR * outR;
    }

    // 4. Calculate Phase Correlation Coefficient
    float denom = std::sqrt (sumL2 * sumR2) + 1e-6f;
    float blockCorrelation = juce::jlimit (-1.0f, 1.0f, sumDot / denom);

    // Smooth correlation for UI meter
    currentCorrelation = 0.9f * currentCorrelation + 0.1f * blockCorrelation;
}

```

---

## Source/DSP/StereoImager.h
<a id='sourcedspstereoimagerh'></a>

```cpp
#pragma once

#include <juce_dsp/juce_dsp.h>
#include <juce_audio_basics/juce_audio_basics.h>

class StereoImager
{
public:
    StereoImager();
    ~StereoImager() = default;

    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    void setParameters (float stereoWidth0to2, float monoMakerCutoffHz, float panNeg1to1);
    void setBypass (bool shouldBypass) { bypassed = shouldBypass; }

    bool isBypassed() const { return bypassed; }

    void process (juce::AudioBuffer<float>& buffer);

    float getStereoCorrelation() const { return currentCorrelation; }

private:
    double sampleRate = 44100.0;
    bool bypassed = false;

    float stereoWidth = 1.0f;
    float monoMakerCutoff = 100.0f;
    float pan = 0.0f;
    float currentCorrelation = 1.0f;

    using Filter = juce::dsp::IIR::Filter<float>;
    using Coeffs = juce::dsp::IIR::Coefficients<float>;

    // Mono-maker filter applied on Side channel
    juce::dsp::IIR::Filter<float> sideHighPassFilter;

    juce::AudioBuffer<float> sideChannelBuffer;

    void updateMonoMakerFilter();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StereoImager)
};

```

---

## Source/PluginEditor.cpp
<a id='sourceplugineditorcpp'></a>

```cpp
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

MasteringChainAudioProcessorEditor::MasteringChainAudioProcessorEditor (MasteringChainAudioProcessor& p)
    : AudioProcessorEditor (&p),
      processorRef (p),
      transportBar (p),
      eqView (p.getAPVTS(), p.getEQ(), p.getMeters()),
      multibandCompView (p.getAPVTS(), p.getMeters()),
      saturatorView (p.getAPVTS(), p.getMeters()),
      stereoImagerView (p.getAPVTS(), p.getMeters()),
      limiterView (p.getAPVTS(), p.getMeters()),
      eqCard ("01  PARAMETRIC EQUALIZER", PaperTheme::C::inkTerracotta, false, true),
      multibandCard ("02  3-BAND DYNAMICS PROCESSOR", PaperTheme::C::inkAmber, true, true),
      saturatorCard ("03  HARMONIC EXCITER & SATURATOR", PaperTheme::C::inkTerracotta, true, true),
      imagerCard ("04  STEREO IMAGING & CORRELATION", PaperTheme::C::inkBlueprint, true, true),
      limiterCard ("05  TRUE-PEAK BRICKWALL LIMITER", PaperTheme::C::inkForest, true, false)
{
    setLookAndFeel (&customLookAndFeel);

    moduleCards = { &eqCard, &multibandCard, &saturatorCard, &imagerCard, &limiterCard };

    // Host views inside cards
    eqCard.setContentComponent (&eqView);
    multibandCard.setContentComponent (&multibandCompView);
    saturatorCard.setContentComponent (&saturatorView);
    imagerCard.setContentComponent (&stereoImagerView);
    limiterCard.setContentComponent (&limiterView);

    // 1. Top Transport Bar
    addAndMakeVisible (transportBar);

    // 2. Tab Bar Strip
    addAndMakeVisible (chainTabBar);

    // 3. Module Rack Cards (only active is visible initially)
    for (int i = 0; i < static_cast<int> (moduleCards.size()); ++i)
    {
        addChildComponent (moduleCards[i]);
        moduleCards[i]->setVisible (i == 0);

        // Header Faceplate Navigation Callbacks
        moduleCards[i]->onPrevClicked = [this] { navigatePrev(); };
        moduleCards[i]->onNextClicked = [this] { navigateNext(); };
    }

    // 4. Patch Cables Overlay disabled for clean UI
    patchCables.setVisible (false);

    // Tab Ribbon Navigation Callbacks
    chainTabBar.onPrevClicked = [this] { navigatePrev(); };
    chainTabBar.onNextClicked = [this] { navigateNext(); };

    chainTabBar.onTabSelected = [this] (int newIdx)
    {
        int dir = (newIdx >= currentModuleIndex) ? 1 : -1;
        setActiveModule (newIdx, dir);
    };

    // APVTS Bypass button attachments
    eqBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "eq_bypass", eqCard.getBypassButton());
    mbBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "mb_bypass", multibandCard.getBypassButton());
    satBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "sat_bypass", saturatorCard.getBypassButton());
    imgBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "img_bypass", imagerCard.getBypassButton());
    limBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processorRef.getAPVTS(), "lim_bypass", limiterCard.getBypassButton());

    setSize (1180, 700);
    setResizable (true, true);
    setResizeLimits (960, 580, 1920, 1200);
    setWantsKeyboardFocus (true);

    startTimerHz (30);
}

MasteringChainAudioProcessorEditor::~MasteringChainAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void MasteringChainAudioProcessorEditor::navigatePrev()
{
    int prevIdx = (currentModuleIndex - 1 + 5) % 5;
    setActiveModule (prevIdx, -1);
}

void MasteringChainAudioProcessorEditor::navigateNext()
{
    int nextIdx = (currentModuleIndex + 1) % 5;
    setActiveModule (nextIdx, 1);
}

void MasteringChainAudioProcessorEditor::setActiveModule (int newIndex, int direction)
{
    if (newIndex < 0 || newIndex >= static_cast<int> (moduleCards.size()))
        return;

    if (newIndex == currentModuleIndex && transitionProgress >= 1.0f)
        return;

    targetModuleIndex = newIndex;
    if (direction == 0)
        direction = (targetModuleIndex >= currentModuleIndex) ? 1 : -1;

    transitionDirection = direction;
    transitionProgress = 0.0f;

    // Trigger physical wire spring wobble (disabled)

    // Make both outgoing and incoming cards visible for slide transition
    for (int i = 0; i < static_cast<int> (moduleCards.size()); ++i)
    {
        moduleCards[i]->setVisible (i == currentModuleIndex || i == targetModuleIndex);
    }

    chainTabBar.setActiveTab (targetModuleIndex);
    resized();
}

bool MasteringChainAudioProcessorEditor::keyPressed (const juce::KeyPress& key)
{
    if (key == juce::KeyPress::leftKey)
    {
        navigatePrev();
        return true;
    }
    else if (key == juce::KeyPress::rightKey)
    {
        navigateNext();
        return true;
    }

    return false;
}

juce::Rectangle<int> MasteringChainAudioProcessorEditor::getCenterStageBounds() const
{
    auto bounds = getLocalBounds().reduced (12);
    bounds.removeFromTop (64 + 8 + 44 + 8);
    return bounds;
}

void MasteringChainAudioProcessorEditor::updatePatchCables()
{
    // Disabled for clean UI
}

void MasteringChainAudioProcessorEditor::timerCallback()
{
    auto& meters = processorRef.getMeters();

        // 1. Update Tab Bar signals and sync bypass states from APVTS attachments
    for (int i = 0; i < 5; ++i)
    {
        moduleCards[i]->setBypassed (moduleCards[i]->getBypassButton().getToggleState());
        chainTabBar.setSignalLevel (i, meters.wireSignalLevel[i].load());
        chainTabBar.setModuleBypassed (i, moduleCards[i]->isBypassed());
    }

    // 2. Animate module card transition if in progress
    if (transitionProgress < 1.0f)
    {
        transitionProgress += 0.14f;
        if (transitionProgress >= 1.0f)
        {
            transitionProgress = 1.0f;
            currentModuleIndex = targetModuleIndex;

            for (int i = 0; i < static_cast<int> (moduleCards.size()); ++i)
                moduleCards[i]->setVisible (i == currentModuleIndex);
        }

        resized();
    }

    // 3. Main stage patch cables disabled
}

void MasteringChainAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Warm Studio Sketch Paper Surface
    g.fillAll (PaperTheme::C::paperBg);

    // Notebook grid dots
    g.setColour (PaperTheme::C::inkGrid);
    for (int x = 20; x < getWidth() - 20; x += 32)
    {
        for (int y = 20; y < getHeight() - 20; y += 32)
        {
            g.fillEllipse (static_cast<float> (x), static_cast<float> (y), 1.5f, 1.5f);
        }
    }

    // Divider below top transport bar
    g.setColour (PaperTheme::C::inkBorder.withAlpha (0.4f));
    float sep1Y = static_cast<float> (transportBar.getBottom() + 4);
    g.drawHorizontalLine (static_cast<int> (sep1Y), 12.0f, static_cast<float> (getWidth() - 12));

    // Divider below tab ribbon
    float sep2Y = static_cast<float> (chainTabBar.getBottom() + 4);
    g.drawHorizontalLine (static_cast<int> (sep2Y), 12.0f, static_cast<float> (getWidth() - 12));
}

void MasteringChainAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds().reduced (12);

    // 1. Top Transport Bar (Height 64px)
    transportBar.setBounds (bounds.removeFromTop (64));
    bounds.removeFromTop (8);

    // 2. Mastering Signal Chain Tab Panel Strip (Height 44px)
    chainTabBar.setBounds (bounds.removeFromTop (44));
    bounds.removeFromTop (8);

    // 3. Main Stage: Module Rack Card takes full available area
    auto centerStage = bounds;

    if (transitionProgress >= 1.0f)
    {
        for (int i = 0; i < static_cast<int> (moduleCards.size()); ++i)
        {
            if (i == currentModuleIndex)
            {
                moduleCards[i]->setVisible (true);
                moduleCards[i]->setBounds (centerStage);
            }
            else
            {
                moduleCards[i]->setVisible (false);
            }
        }
    }
    else
    {
        // Smooth cubic ease-out slide animation
        float ease = 1.0f - std::pow (1.0f - transitionProgress, 3.0f);
        int slideDist = centerStage.getWidth() + 24;

        // Outgoing card
        int outX = centerStage.getX() - static_cast<int> (transitionDirection * ease * slideDist);
        moduleCards[currentModuleIndex]->setBounds (outX, centerStage.getY(), centerStage.getWidth(), centerStage.getHeight());
        moduleCards[currentModuleIndex]->setVisible (true);

        // Incoming card
        int inX = centerStage.getX() + static_cast<int> (transitionDirection * (1.0f - ease) * slideDist);
        moduleCards[targetModuleIndex]->setBounds (inX, centerStage.getY(), centerStage.getWidth(), centerStage.getHeight());
        moduleCards[targetModuleIndex]->setVisible (true);
    }

    // 4. Overlay animated patch cables disabled
}

```

---

## Source/PluginEditor.h
<a id='sourceplugineditorh'></a>

```cpp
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

    // 3. Module Views
    EQModuleView eqView;
    MultibandCompView multibandCompView;
    SaturatorView saturatorView;
    StereoImagerView stereoImagerView;
    LimiterView limiterView;

    // 4. Module Rack Cards
    ModuleCardComponent eqCard;
    ModuleCardComponent multibandCard;
    ModuleCardComponent saturatorCard;
    ModuleCardComponent imagerCard;
    ModuleCardComponent limiterCard;

    std::array<ModuleCardComponent*, 5> moduleCards;

    // 5. Animated Patch Cables Overlay
    PatchCableComponent patchCables;

    // Navigation and Transition Animation State
    int currentModuleIndex = 0;
    int targetModuleIndex = 0;
    float transitionProgress = 1.0f;
    int transitionDirection = 0; // -1 for left, +1 for right

    // APVTS Button Attachments for bypass toggles
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> eqBypassAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> mbBypassAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> satBypassAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> imgBypassAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> limBypassAttachment;

    juce::Rectangle<int> getCenterStageBounds() const;
    void updatePatchCables();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MasteringChainAudioProcessorEditor)
};

```

---

## Source/PluginProcessor.cpp
<a id='sourcepluginprocessorcpp'></a>

```cpp
#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout MasteringChainAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Master Gains
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "input_gain", 1 }, "Input Gain",
        juce::NormalisableRange<float> (-24.0f, 24.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "output_gain", 1 }, "Output Gain",
        juce::NormalisableRange<float> (-24.0f, 24.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    // -------------------------------------------------------------
    // EQ Parameters
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "eq_bypass", 1 }, "EQ Bypass", false));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "eq_lowcut_enable", 1 }, "EQ LowCut On", true));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_lowcut_freq", 1 }, "EQ LowCut Freq",
        juce::NormalisableRange<float> (20.0f, 500.0f, 1.0f, 0.35f), 30.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_lowshelf_freq", 1 }, "EQ LowShelf Freq",
        juce::NormalisableRange<float> (30.0f, 800.0f, 1.0f, 0.35f), 100.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_lowshelf_gain", 1 }, "EQ LowShelf Gain",
        juce::NormalisableRange<float> (-18.0f, 18.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_lowshelf_q", 1 }, "EQ LowShelf Q",
        juce::NormalisableRange<float> (0.3f, 3.0f, 0.01f), 0.707f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_midpeak_freq", 1 }, "EQ Mid Freq",
        juce::NormalisableRange<float> (100.0f, 10000.0f, 1.0f, 0.3f), 1200.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_midpeak_gain", 1 }, "EQ Mid Gain",
        juce::NormalisableRange<float> (-18.0f, 18.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_midpeak_q", 1 }, "EQ Mid Q",
        juce::NormalisableRange<float> (0.1f, 10.0f, 0.01f, 0.5f), 1.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_highshelf_freq", 1 }, "EQ HighShelf Freq",
        juce::NormalisableRange<float> (1000.0f, 18000.0f, 1.0f, 0.35f), 8000.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_highshelf_gain", 1 }, "EQ HighShelf Gain",
        juce::NormalisableRange<float> (-18.0f, 18.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_highshelf_q", 1 }, "EQ HighShelf Q",
        juce::NormalisableRange<float> (0.3f, 3.0f, 0.01f), 0.707f));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "eq_highcut_enable", 1 }, "EQ HighCut On", false));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "eq_highcut_freq", 1 }, "EQ HighCut Freq",
        juce::NormalisableRange<float> (5000.0f, 22000.0f, 1.0f, 0.35f), 20000.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));

    // -------------------------------------------------------------
    // Multiband Compressor Parameters
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_bypass", 1 }, "Multiband Bypass", false));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_crossover_lowmid", 1 }, "Low-Mid Crossover",
        juce::NormalisableRange<float> (60.0f, 1000.0f, 1.0f, 0.4f), 250.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_crossover_midhigh", 1 }, "Mid-High Crossover",
        juce::NormalisableRange<float> (1000.0f, 14000.0f, 1.0f, 0.4f), 3500.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));

    // Low Band
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_low_thresh", 1 }, "Low Band Thresh",
        juce::NormalisableRange<float> (-40.0f, 0.0f, 0.1f), -12.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_low_ratio", 1 }, "Low Band Ratio",
        juce::NormalisableRange<float> (1.0f, 20.0f, 0.1f, 0.5f), 2.5f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_low_attack", 1 }, "Low Band Attack",
        juce::NormalisableRange<float> (1.0f, 150.0f, 0.1f, 0.4f), 25.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_low_release", 1 }, "Low Band Release",
        juce::NormalisableRange<float> (20.0f, 1000.0f, 1.0f, 0.4f), 180.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_low_makeup", 1 }, "Low Band Makeup",
        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_low_bypass", 1 }, "Low Band Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_low_mute", 1 }, "Low Band Mute", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_low_solo", 1 }, "Low Band Solo", false));

    // Mid Band
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_mid_thresh", 1 }, "Mid Band Thresh",
        juce::NormalisableRange<float> (-40.0f, 0.0f, 0.1f), -14.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_mid_ratio", 1 }, "Mid Band Ratio",
        juce::NormalisableRange<float> (1.0f, 20.0f, 0.1f, 0.5f), 2.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_mid_attack", 1 }, "Mid Band Attack",
        juce::NormalisableRange<float> (1.0f, 150.0f, 0.1f, 0.4f), 15.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_mid_release", 1 }, "Mid Band Release",
        juce::NormalisableRange<float> (20.0f, 1000.0f, 1.0f, 0.4f), 120.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_mid_makeup", 1 }, "Mid Band Makeup",
        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_mid_bypass", 1 }, "Mid Band Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_mid_mute", 1 }, "Mid Band Mute", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_mid_solo", 1 }, "Mid Band Solo", false));

    // High Band
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_high_thresh", 1 }, "High Band Thresh",
        juce::NormalisableRange<float> (-40.0f, 0.0f, 0.1f), -16.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_high_ratio", 1 }, "High Band Ratio",
        juce::NormalisableRange<float> (1.0f, 20.0f, 0.1f, 0.5f), 1.8f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_high_attack", 1 }, "High Band Attack",
        juce::NormalisableRange<float> (1.0f, 150.0f, 0.1f, 0.4f), 10.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_high_release", 1 }, "High Band Release",
        juce::NormalisableRange<float> (20.0f, 1000.0f, 1.0f, 0.4f), 80.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_high_makeup", 1 }, "High Band Makeup",
        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_high_bypass", 1 }, "High Band Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_high_mute", 1 }, "High Band Mute", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_high_solo", 1 }, "High Band Solo", false));

    // -------------------------------------------------------------
    // Saturator Parameters
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "sat_bypass", 1 }, "Saturator Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "sat_mode", 1 }, "Saturator Mode",
        juce::StringArray { "Tape", "Tube", "Soft Clip" }, 0));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "sat_drive", 1 }, "Saturator Drive",
        juce::NormalisableRange<float> (-12.0f, 24.0f, 0.1f), 2.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "sat_warmth", 1 }, "Saturator Warmth",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.5f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "sat_mix", 1 }, "Saturator Mix",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.85f));

    // -------------------------------------------------------------
    // Stereo Imager Parameters
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "img_bypass", 1 }, "Imager Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "img_width", 1 }, "Stereo Width",
        juce::NormalisableRange<float> (0.0f, 2.0f, 0.01f), 1.15f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "img_monomaker", 1 }, "Mono Maker Freq",
        juce::NormalisableRange<float> (20.0f, 400.0f, 1.0f, 0.4f), 120.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "img_pan", 1 }, "Stereo Pan",
        juce::NormalisableRange<float> (-1.0f, 1.0f, 0.01f), 0.0f));

    // -------------------------------------------------------------
    // Limiter Parameters
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "lim_bypass", 1 }, "Limiter Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "lim_thresh", 1 }, "Limiter Drive/Thresh",
        juce::NormalisableRange<float> (-18.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "lim_ceiling", 1 }, "Limiter Ceiling",
        juce::NormalisableRange<float> (-12.0f, 0.0f, 0.05f), -0.2f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "lim_release", 1 }, "Limiter Release",
        juce::NormalisableRange<float> (10.0f, 600.0f, 1.0f, 0.4f), 50.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "lim_fast", 1 }, "Limiter Fast Lookahead", false));

    return { params.begin(), params.end() };
}

MasteringChainAudioProcessor::MasteringChainAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
       apvts (*this, nullptr, "Parameters", createParameterLayout())
#else
     : apvts (*this, nullptr, "Parameters", createParameterLayout())
#endif
{
}

MasteringChainAudioProcessor::~MasteringChainAudioProcessor()
{
}

const juce::String MasteringChainAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool MasteringChainAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool MasteringChainAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool MasteringChainAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double MasteringChainAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int MasteringChainAudioProcessor::getNumPrograms()
{
    return 1;
}

int MasteringChainAudioProcessor::getCurrentProgram()
{
    return 0;
}

void MasteringChainAudioProcessor::setCurrentProgram (int)
{
}

const juce::String MasteringChainAudioProcessor::getProgramName (int)
{
    return {};
}

void MasteringChainAudioProcessor::changeProgramName (int, const juce::String&)
{
}

void MasteringChainAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    currentBlockSize = samplesPerBlock;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (samplesPerBlock);
    spec.numChannels = 2;

    audioPlayer.prepareToPlay (sampleRate, samplesPerBlock);
    eq.prepare (spec);
    multibandComp.prepare (spec);
    saturator.prepare (spec);
    stereoImager.prepare (spec);
    limiter.prepare (spec);
    setLatencySamples (limiter.getLatencySamples());

    meters.currentSampleRate.store (static_cast<float> (sampleRate));
    meters.reset();
}

void MasteringChainAudioProcessor::releaseResources()
{
    audioPlayer.releaseResources();
}

bool MasteringChainAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}

void MasteringChainAudioProcessor::updateParametersFromAPVTS()
{
    // EQ
    eq.setBypass (apvts.getRawParameterValue ("eq_bypass")->load() > 0.5f);
    eq.setLowCut (apvts.getRawParameterValue ("eq_lowcut_enable")->load() > 0.5f,
                  apvts.getRawParameterValue ("eq_lowcut_freq")->load());
    eq.setLowShelf (apvts.getRawParameterValue ("eq_lowshelf_freq")->load(),
                    apvts.getRawParameterValue ("eq_lowshelf_gain")->load(),
                    apvts.getRawParameterValue ("eq_lowshelf_q")->load());
    eq.setMidPeak (apvts.getRawParameterValue ("eq_midpeak_freq")->load(),
                   apvts.getRawParameterValue ("eq_midpeak_gain")->load(),
                   apvts.getRawParameterValue ("eq_midpeak_q")->load());
    eq.setHighShelf (apvts.getRawParameterValue ("eq_highshelf_freq")->load(),
                     apvts.getRawParameterValue ("eq_highshelf_gain")->load(),
                     apvts.getRawParameterValue ("eq_highshelf_q")->load());
    eq.setHighCut (apvts.getRawParameterValue ("eq_highcut_enable")->load() > 0.5f,
                   apvts.getRawParameterValue ("eq_highcut_freq")->load());

    // Multiband
    multibandComp.setBypass (apvts.getRawParameterValue ("mb_bypass")->load() > 0.5f);
    multibandComp.setCrossoverFrequencies (apvts.getRawParameterValue ("mb_crossover_lowmid")->load(),
                                          apvts.getRawParameterValue ("mb_crossover_midhigh")->load());

    multibandComp.setLowBandParams (
        apvts.getRawParameterValue ("mb_low_thresh")->load(),
        apvts.getRawParameterValue ("mb_low_ratio")->load(),
        apvts.getRawParameterValue ("mb_low_attack")->load(),
        apvts.getRawParameterValue ("mb_low_release")->load(),
        apvts.getRawParameterValue ("mb_low_makeup")->load(),
        apvts.getRawParameterValue ("mb_low_bypass")->load() > 0.5f,
        apvts.getRawParameterValue ("mb_low_mute")->load() > 0.5f,
        apvts.getRawParameterValue ("mb_low_solo")->load() > 0.5f);

    multibandComp.setMidBandParams (
        apvts.getRawParameterValue ("mb_mid_thresh")->load(),
        apvts.getRawParameterValue ("mb_mid_ratio")->load(),
        apvts.getRawParameterValue ("mb_mid_attack")->load(),
        apvts.getRawParameterValue ("mb_mid_release")->load(),
        apvts.getRawParameterValue ("mb_mid_makeup")->load(),
        apvts.getRawParameterValue ("mb_mid_bypass")->load() > 0.5f,
        apvts.getRawParameterValue ("mb_mid_mute")->load() > 0.5f,
        apvts.getRawParameterValue ("mb_mid_solo")->load() > 0.5f);

    multibandComp.setHighBandParams (
        apvts.getRawParameterValue ("mb_high_thresh")->load(),
        apvts.getRawParameterValue ("mb_high_ratio")->load(),
        apvts.getRawParameterValue ("mb_high_attack")->load(),
        apvts.getRawParameterValue ("mb_high_release")->load(),
        apvts.getRawParameterValue ("mb_high_makeup")->load(),
        apvts.getRawParameterValue ("mb_high_bypass")->load() > 0.5f,
        apvts.getRawParameterValue ("mb_high_mute")->load() > 0.5f,
        apvts.getRawParameterValue ("mb_high_solo")->load() > 0.5f);

    // Saturator
    auto satModeIdx = static_cast<int> (apvts.getRawParameterValue ("sat_mode")->load());
    saturator.setBypass (apvts.getRawParameterValue ("sat_bypass")->load() > 0.5f);
    saturator.setParameters (
        static_cast<Saturator::SaturationMode> (satModeIdx),
        apvts.getRawParameterValue ("sat_drive")->load(),
        apvts.getRawParameterValue ("sat_warmth")->load(),
        apvts.getRawParameterValue ("sat_mix")->load());

    // Stereo Imager
    stereoImager.setBypass (apvts.getRawParameterValue ("img_bypass")->load() > 0.5f);
    stereoImager.setParameters (
        apvts.getRawParameterValue ("img_width")->load(),
        apvts.getRawParameterValue ("img_monomaker")->load(),
        apvts.getRawParameterValue ("img_pan")->load());

    // Limiter
    limiter.setBypass (apvts.getRawParameterValue ("lim_bypass")->load() > 0.5f);
    limiter.setParameters (
        apvts.getRawParameterValue ("lim_thresh")->load(),
        apvts.getRawParameterValue ("lim_ceiling")->load(),
        apvts.getRawParameterValue ("lim_release")->load(),
        apvts.getRawParameterValue ("lim_fast")->load() > 0.5f);
    setLatencySamples (limiter.getLatencySamples());
}

void MasteringChainAudioProcessor::processMasteringChain (juce::AudioBuffer<float>& buffer)
{
    updateParametersFromAPVTS();

    const int numSamples = buffer.getNumSamples();
    if (numSamples == 0) return;

    // Apply Input Gain
    float inGainDb = apvts.getRawParameterValue ("input_gain")->load();
    if (std::abs (inGainDb) > 0.001f)
        buffer.applyGain (juce::Decibels::decibelsToGain (inGainDb));

    // Measure input peak & wire 0
    float inMagL = buffer.getMagnitude (0, 0, numSamples);
    float inMagR = (buffer.getNumChannels() > 1) ? buffer.getMagnitude (1, 0, numSamples) : inMagL;
    meters.inputPeakL.store (inMagL);
    meters.inputPeakR.store (inMagR);
    meters.wireSignalLevel[0].store (std::max (inMagL, inMagR));

    // 1. Mastering EQ
    {
        juce::dsp::AudioBlock<float> block (buffer);
        juce::dsp::ProcessContextReplacing<float> context (block);
        eq.process (context);
    }
    float eqMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[1].store (eqMag);
    meters.pushAudioBlock (buffer);

    // 2. Multiband Compressor
    multibandComp.process (buffer);
    meters.compLowGR.store (multibandComp.getLowGainReductionDb());
    meters.compMidGR.store (multibandComp.getMidGainReductionDb());
    meters.compHighGR.store (multibandComp.getHighGainReductionDb());
    float compMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[2].store (compMag);

    // 3. Saturator
    saturator.process (buffer);
    meters.saturatorDriveAmount.store (saturator.getCurrentDriveActivity());
    float satMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[3].store (satMag);

    // 4. Stereo Imager
    stereoImager.process (buffer);
    meters.stereoCorrelation.store (stereoImager.getStereoCorrelation());
    float imgMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[4].store (imgMag);

    // 5. Limiter
    limiter.process (buffer);
    meters.limiterGR.store (limiter.getCurrentGainReductionDb());
    float limMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[5].store (limMag);

    // Apply Output Gain
    float outGainDb = apvts.getRawParameterValue ("output_gain")->load();
    if (std::abs (outGainDb) > 0.001f)
        buffer.applyGain (juce::Decibels::decibelsToGain (outGainDb));

    // Measure output peak
    float outMagL = buffer.getMagnitude (0, 0, numSamples);
    float outMagR = (buffer.getNumChannels() > 1) ? buffer.getMagnitude (1, 0, numSamples) : outMagL;
    meters.outputPeakL.store (outMagL);
    meters.outputPeakR.store (outMagR);
}

void MasteringChainAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // If audioPlayer has a file playing (e.g. standalone/preview mode), fetch audio from it
    if (audioPlayer.isPlaying())
    {
        buffer.clear();
        audioPlayer.getNextAudioBlock (buffer, buffer.getNumSamples());
    }

    processMasteringChain (buffer);
}

bool MasteringChainAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* MasteringChainAudioProcessor::createEditor()
{
    return new MasteringChainAudioProcessorEditor (*this);
}

void MasteringChainAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MasteringChainAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MasteringChainAudioProcessor();
}

```

---

## Source/PluginProcessor.h
<a id='sourcepluginprocessorh'></a>

```cpp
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
    BrickwallLimiter limiter;

    ModuleMeters meters;

    double currentSampleRate = 44100.0;
    int currentBlockSize = 512;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MasteringChainAudioProcessor)
};

```

---

## Source/UI/ChainTabBarComponent.cpp
<a id='sourceuichaintabbarcomponentcpp'></a>

```cpp
#include "ChainTabBarComponent.h"
#include <cmath>

ChainTabBarComponent::ChainTabBarComponent()
{
    tabs.push_back ({ "01", "PARAMETRIC EQ", PaperTheme::C::inkTerracotta, false });
    tabs.push_back ({ "02", "3-BAND DYNAMICS", PaperTheme::C::inkAmber, false });
    tabs.push_back ({ "03", "HARMONIC EXCITER", PaperTheme::C::inkTerracotta, false });
    tabs.push_back ({ "04", "STEREO IMAGING", PaperTheme::C::inkBlueprint, false });
    tabs.push_back ({ "05", "BRICKWALL LIMITER", PaperTheme::C::inkForest, false });

    prevButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    prevButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlack);
    addAndMakeVisible (prevButton);
    prevButton.onClick = [this]
    {
        if (onPrevClicked)
            onPrevClicked();
    };

    nextButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    nextButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlack);
    addAndMakeVisible (nextButton);
    nextButton.onClick = [this]
    {
        if (onNextClicked)
            onNextClicked();
    };

    setMouseCursor (juce::MouseCursor::PointingHandCursor);
    startTimerHz (30);
}

ChainTabBarComponent::~ChainTabBarComponent()
{
    stopTimer();
}

void ChainTabBarComponent::setActiveTab (int index)
{
    if (index >= 0 && index < static_cast<int> (tabs.size()))
    {
        activeTabIndex = index;
        repaint();
    }
}

void ChainTabBarComponent::setModuleBypassed (int index, bool bypassed)
{
    if (index >= 0 && index < static_cast<int> (tabs.size()))
    {
        if (tabs[index].isBypassed != bypassed)
        {
            tabs[index].isBypassed = bypassed;
            repaint();
        }
    }
}

void ChainTabBarComponent::setSignalLevel (int wireIndex, float level)
{
    if (wireIndex >= 0 && wireIndex < 5)
    {
        wireSignals[wireIndex] = level;
    }
}

void ChainTabBarComponent::timerCallback()
{
    animationPhase += 0.04f;
    if (animationPhase > 1.0f)
        animationPhase -= 1.0f;

    repaint();
}

juce::Rectangle<float> ChainTabBarComponent::getTabsArea() const
{
    auto bounds = getLocalBounds().toFloat().reduced (4.0f, 2.0f);
    float navBtnW = 76.0f;
    float pad = 8.0f;
    return juce::Rectangle<float> (bounds.getX() + navBtnW + pad,
                                   bounds.getY(),
                                   bounds.getWidth() - (navBtnW + pad) * 2.0f,
                                   bounds.getHeight());
}

juce::Rectangle<float> ChainTabBarComponent::getTabBounds (int index) const
{
    if (tabs.empty())
        return {};

    auto area = getTabsArea().reduced (4.0f, 2.0f);
    int numTabs = static_cast<int> (tabs.size());
    float gapW = 24.0f;
    float totalGaps = gapW * (numTabs - 1);
    float tabW = (area.getWidth() - totalGaps) / numTabs;

    float tabX = area.getX() + index * (tabW + gapW);
    float tabH = area.getHeight() - 4.0f;

    return juce::Rectangle<float> (tabX, area.getY() + 1.0f, tabW, tabH);
}

juce::Point<float> ChainTabBarComponent::getTabBottomJackPosition (int index) const
{
    auto tb = getTabBounds (index);
    return getBounds().toFloat().getTopLeft() + juce::Point<float> (tb.getCentreX(), tb.getBottom());
}

void ChainTabBarComponent::paint (juce::Graphics& g)
{
    // Container background bar
    auto barBounds = getLocalBounds().toFloat().reduced (2.0f, 1.0f);
    g.setColour (PaperTheme::C::paperCard.withAlpha (0.75f));
    g.fillRoundedRectangle (barBounds, 6.0f);
    CustomLookAndFeel::drawSketchRect (g, barBounds, 6.0f, PaperTheme::C::inkBorder.withAlpha (0.45f), 1.0f);

    int numTabs = static_cast<int> (tabs.size());

    // 1. Draw Connecting Wires between adjacent tabs
    for (int i = 0; i < numTabs - 1; ++i)
    {
        auto leftTab = getTabBounds (i);
        auto rightTab = getTabBounds (i + 1);

        juce::Point<float> p1 (leftTab.getRight(), leftTab.getCentreY());
        juce::Point<float> p2 (rightTab.getX(), rightTab.getCentreY());

        juce::Path wirePath;
        wirePath.startNewSubPath (p1);
        float midX = (p1.x + p2.x) * 0.5f;
        float midY = p1.y + 7.0f; // gentle sag
        wirePath.quadraticTo (midX, midY, p2.x, p2.y);

        // Shadow
        g.setColour (PaperTheme::C::inkMuted.withAlpha (0.15f));
        juce::Path shadow = wirePath;
        shadow.applyTransform (juce::AffineTransform::translation (1.0f, 1.5f));
        g.strokePath (shadow, juce::PathStrokeType (2.0f));

        // Wire Stroke
        juce::Colour wireCol = tabs[i].color;
        g.setColour (wireCol.withAlpha (0.45f));
        g.strokePath (wirePath, juce::PathStrokeType (2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour (wireCol);
        g.strokePath (wirePath, juce::PathStrokeType (1.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Signal Pulse
        float pulseSignal = std::max (wireSignals[i + 1], 0.15f);
        auto pulsePt = wirePath.getPointAlongPath (wirePath.getLength() * animationPhase);

        float pulseR = 2.0f + pulseSignal * 2.2f;
        g.setColour (wireCol.withAlpha (0.55f));
        g.fillEllipse (pulsePt.x - pulseR, pulsePt.y - pulseR, pulseR * 2.0f, pulseR * 2.0f);
        g.setColour (PaperTheme::C::inkBlack);
        g.fillEllipse (pulsePt.x - 1.0f, pulsePt.y - 1.0f, 2.0f, 2.0f);

        // Inter-tab jack ports
        CustomLookAndFeel::drawSketchPort (g, p1.x, p1.y, 6.0f, wireCol);
        CustomLookAndFeel::drawSketchPort (g, p2.x, p2.y, 6.0f, tabs[i + 1].color);
    }

    // 2. Draw Tabs
    for (int i = 0; i < numTabs; ++i)
    {
        auto tabBounds = getTabBounds (i);
        const auto& info = tabs[i];
        bool isActive = (i == activeTabIndex);
        bool isHover = (i == hoveredTabIndex);

        // Tab background
        juce::Colour bgCol = isActive ? PaperTheme::C::paperButtonOn
                                      : (isHover ? PaperTheme::C::paperCardAlt : PaperTheme::C::paperCard);
        g.setColour (bgCol);
        g.fillRoundedRectangle (tabBounds, 4.0f);

        // Tab border
        juce::Colour strokeCol = isActive ? info.color : (isHover ? info.color.withAlpha (0.7f) : PaperTheme::C::inkBorder);
        CustomLookAndFeel::drawSketchRect (g, tabBounds, 4.0f, strokeCol, isActive ? 2.0f : 1.0f);

        // If active, draw downward pointer triangle towards the module below
        if (isActive)
        {
            juce::Path arrow;
            float cx = tabBounds.getCentreX();
            float btm = tabBounds.getBottom();
            arrow.startNewSubPath (cx - 7.0f, btm);
            arrow.lineTo (cx + 7.0f, btm);
            arrow.lineTo (cx, btm + 5.0f);
            arrow.closeSubPath();
            g.setColour (info.color);
            g.fillPath (arrow);
        }

        // Module Badge
        juce::Rectangle<float> badgeArea (tabBounds.getX() + 6.0f, tabBounds.getY() + 4.0f, 20.0f, tabBounds.getHeight() - 8.0f);
        g.setColour (isActive ? info.color : info.color.withAlpha (0.25f));
        g.fillRoundedRectangle (badgeArea, 2.5f);
        g.setColour (isActive ? PaperTheme::C::paperCard : info.color);
        g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
        g.drawText (info.badge, badgeArea, juce::Justification::centred);

        // Title Text
        float textX = badgeArea.getRight() + 6.0f;
        float textW = tabBounds.getRight() - textX - (info.isBypassed ? 36.0f : 6.0f);
        juce::Rectangle<float> textArea (textX, tabBounds.getY(), textW, tabBounds.getHeight());

        g.setColour (isActive ? PaperTheme::C::inkBlack : PaperTheme::C::inkMuted);
        g.setFont (juce::FontOptions (isActive ? 11.0f : 10.0f, isActive ? juce::Font::bold : juce::Font::plain));
        g.drawFittedText (info.name, textArea.toNearestInt(), juce::Justification::centredLeft, 1);

        // Bypass Tag
        if (info.isBypassed)
        {
            juce::Rectangle<float> bypassTag (tabBounds.getRight() - 34.0f, tabBounds.getY() + 5.0f, 28.0f, tabBounds.getHeight() - 10.0f);
            g.setColour (PaperTheme::C::inkTerracotta.withAlpha (0.2f));
            g.fillRoundedRectangle (bypassTag, 2.0f);
            g.setColour (PaperTheme::C::inkTerracotta);
            g.setFont (juce::FontOptions (7.5f, juce::Font::bold));
            g.drawText ("BYP", bypassTag, juce::Justification::centred);
        }
    }
}

void ChainTabBarComponent::resized()
{
    auto bounds = getLocalBounds().reduced (4, 4);
    int navW = 76;
    int navH = bounds.getHeight();

    prevButton.setBounds (bounds.getX(), bounds.getY(), navW, navH);
    nextButton.setBounds (bounds.getRight() - navW, bounds.getY(), navW, navH);
}

void ChainTabBarComponent::mouseMove (const juce::MouseEvent& e)
{
    int newHover = -1;
    for (int i = 0; i < static_cast<int> (tabs.size()); ++i)
    {
        if (getTabBounds (i).contains (e.position))
        {
            newHover = i;
            break;
        }
    }

    if (newHover != hoveredTabIndex)
    {
        hoveredTabIndex = newHover;
        repaint();
    }
}

void ChainTabBarComponent::mouseExit (const juce::MouseEvent&)
{
    if (hoveredTabIndex != -1)
    {
        hoveredTabIndex = -1;
        repaint();
    }
}

void ChainTabBarComponent::mouseDown (const juce::MouseEvent& e)
{
    for (int i = 0; i < static_cast<int> (tabs.size()); ++i)
    {
        if (getTabBounds (i).contains (e.position))
        {
            if (activeTabIndex != i)
            {
                setActiveTab (i);
                if (onTabSelected)
                    onTabSelected (i);
            }
            break;
        }
    }
}

```

---

## Source/UI/ChainTabBarComponent.h
<a id='sourceuichaintabbarcomponenth'></a>

```cpp
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "CustomLookAndFeel.h"
#include <vector>

struct ChainTabInfo
{
    juce::String badge;
    juce::String name;
    juce::Colour color;
    bool isBypassed = false;
};

class ChainTabBarComponent : public juce::Component, public juce::Timer
{
public:
    ChainTabBarComponent();
    ~ChainTabBarComponent() override;

    void setActiveTab (int index);
    int getActiveTab() const { return activeTabIndex; }

    juce::Point<float> getTabBottomJackPosition (int index) const;

    void setModuleBypassed (int index, bool bypassed);
    void setSignalLevel (int wireIndex, float level);

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

    void mouseMove (const juce::MouseEvent& e) override;
    void mouseExit (const juce::MouseEvent& e) override;
    void mouseDown (const juce::MouseEvent& e) override;

    std::function<void(int newIndex)> onTabSelected;
    std::function<void()> onPrevClicked;
    std::function<void()> onNextClicked;

private:
    std::vector<ChainTabInfo> tabs;
    int activeTabIndex = 0;
    int hoveredTabIndex = -1;

    juce::TextButton prevButton { "◀ PREV" };
    juce::TextButton nextButton { "NEXT ▶" };

    float wireSignals[5] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    float animationPhase = 0.0f;

    juce::Rectangle<float> getTabBounds (int index) const;
    juce::Rectangle<float> getTabsArea() const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChainTabBarComponent)
};

```

---

## Source/UI/CustomLookAndFeel.cpp
<a id='sourceuicustomlookandfeelcpp'></a>

```cpp
#include "CustomLookAndFeel.h"
#include <cmath>

CustomLookAndFeel::CustomLookAndFeel()
{
    setColour (juce::Label::textColourId, PaperTheme::C::inkBlack);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Slider::textBoxTextColourId, PaperTheme::C::inkBlack);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);

    setColour (juce::ComboBox::backgroundColourId, PaperTheme::C::paperCard);
    setColour (juce::ComboBox::outlineColourId, PaperTheme::C::inkBorder);
    setColour (juce::ComboBox::focusedOutlineColourId, PaperTheme::C::inkTerracotta);
    setColour (juce::ComboBox::textColourId, PaperTheme::C::inkBlack);
    setColour (juce::ComboBox::arrowColourId, PaperTheme::C::inkBlack);

    setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    setColour (juce::TextButton::buttonOnColourId, PaperTheme::C::paperButtonOn);
    setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
    setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkTerracotta);

    setColour (juce::ToggleButton::textColourId, PaperTheme::C::inkBlack);
    setColour (juce::ToggleButton::tickColourId, PaperTheme::C::inkTerracotta);
}

void CustomLookAndFeel::drawSketchRect (juce::Graphics& g, const juce::Rectangle<float>& bounds, float cornerRadius, juce::Colour strokeColour, float strokeWidth)
{
    g.setColour (strokeColour);
    g.drawRoundedRectangle (bounds, cornerRadius, strokeWidth);

    // Subtle handdrawn secondary sketch line for organic hand-drafted look
    auto secondaryBounds = bounds.translated (0.3f, 0.4f);
    g.setColour (strokeColour.withAlpha (0.25f));
    g.drawRoundedRectangle (secondaryBounds, cornerRadius, 1.0f);
}

void CustomLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                         juce::Slider& slider)
{
    auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().withTrimmedTop (18.0f).withTrimmedBottom (16.0f).reduced (3.0f);
    auto radius = std::min (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    if (radius < 8.0f) return;

    auto toX = bounds.getCentreX();
    auto toY = bounds.getCentreY();
    auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // 1. Paper Dial Disk
    g.setColour (PaperTheme::C::paperCard);
    g.fillEllipse (toX - radius + 2.0f, toY - radius + 2.0f, (radius - 2.0f) * 2.0f, (radius - 2.0f) * 2.0f);

    // Subtle sketch rim
    g.setColour (PaperTheme::C::inkFaint);
    g.drawEllipse (toX - radius + 2.0f, toY - radius + 2.0f, (radius - 2.0f) * 2.0f, (radius - 2.0f) * 2.0f, 1.0f);

    // 2. Hand-drawn Background Track Ring
    juce::Path bgTrack;
    bgTrack.addCentredArc (toX, toY, radius, radius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (PaperTheme::C::inkFaint);
    g.strokePath (bgTrack, juce::PathStrokeType (2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Tick marks around dial
    for (int i = 0; i <= 6; ++i)
    {
        float tickFrac = i / 6.0f;
        float tickAngle = rotaryStartAngle + tickFrac * (rotaryEndAngle - rotaryStartAngle);
        float tStartX = toX + (radius + 2.0f) * std::sin (tickAngle);
        float tStartY = toY - (radius + 2.0f) * std::cos (tickAngle);
        float tEndX = toX + (radius + 4.5f) * std::sin (tickAngle);
        float tEndY = toY - (radius + 4.5f) * std::cos (tickAngle);

        g.setColour (PaperTheme::C::inkMuted.withAlpha (0.6f));
        g.drawLine (tStartX, tStartY, tEndX, tEndY, 1.0f);
    }

    // 3. Hand-drawn Active Ink Arc
    auto activeColor = slider.findColour (juce::Slider::rotarySliderFillColourId);
    if (activeColor.isTransparent())
        activeColor = PaperTheme::C::inkBlack;

    if (sliderPos > 0.005f)
    {
        juce::Path trackPath;
        trackPath.addCentredArc (toX, toY, radius, radius, 0.0f, rotaryStartAngle, angle, true);

        // Pencil stroke shadow
        g.setColour (activeColor.withAlpha (0.25f));
        g.strokePath (trackPath, juce::PathStrokeType (4.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        g.setColour (activeColor);
        g.strokePath (trackPath, juce::PathStrokeType (2.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // 4. Draftsman Pencil Indicator Needle
    float lineLength = radius * 0.5f;
    float lineStartX = toX + (radius - 1.0f) * std::sin (angle);
    float lineStartY = toY - (radius - 1.0f) * std::cos (angle);
    float lineEndX = toX + (radius - 1.0f - lineLength) * std::sin (angle);
    float lineEndY = toY - (radius - 1.0f - lineLength) * std::cos (angle);

    g.setColour (PaperTheme::C::inkBlack);
    g.drawLine (lineStartX, lineStartY, lineEndX, lineEndY, 2.5f);

    // Center pivot point
    g.setColour (PaperTheme::C::inkBorder);
    g.fillEllipse (toX - 2.5f, toY - 2.5f, 5.0f, 5.0f);

    // 5. Handwritten Value Above Dial
    juce::String valText;
    juce::String unitText;
    juce::String labelText = slider.getName().toUpperCase();

    float val = static_cast<float> (slider.getValue());
    if (labelText.containsIgnoreCase ("FREQ") || labelText.containsIgnoreCase ("CUT") || labelText.containsIgnoreCase ("SPLIT") || labelText.containsIgnoreCase ("BASS"))
    {
        if (val >= 1000.0f) valText = juce::String (val / 1000.0f, 1) + "k";
        else valText = juce::String (val, 0);
        unitText = "Hz";
    }
    else if (labelText.containsIgnoreCase ("GAIN") || labelText.containsIgnoreCase ("THR") || labelText.containsIgnoreCase ("DRIVE") || labelText.containsIgnoreCase ("CEIL"))
    {
        valText = (val > 0 ? "+" : "") + juce::String (val, 1);
        unitText = "dB";
    }
    else if (labelText.containsIgnoreCase ("ATK") || labelText.containsIgnoreCase ("REL"))
    {
        valText = juce::String (val, 0);
        unitText = "ms";
    }
    else if (labelText.containsIgnoreCase ("RAT"))
    {
        valText = juce::String (val, 1) + ":1";
        unitText = "";
    }
    else if (labelText.containsIgnoreCase ("WIDTH") || labelText.containsIgnoreCase ("MIX") || labelText.containsIgnoreCase ("WARM"))
    {
        valText = juce::String (static_cast<int> (val * 100.0f));
        unitText = "%";
    }
    else
    {
        valText = juce::String (val, 2);
        unitText = "";
    }

    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    int valW = g.getCurrentFont().getStringWidth (valText);

    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.0f, juce::Font::plain));
    int unitW = unitText.isEmpty() ? 0 : g.getCurrentFont().getStringWidth (unitText) + 2;

    int totalW = valW + unitW;
    int startValX = juce::roundToInt (toX - totalW * 0.5f);

    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText (valText, startValX, juce::roundToInt (toY - radius - 16.0f), valW, 16, juce::Justification::left, false);

    if (unitW > 0)
    {
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (juce::FontOptions (8.0f, juce::Font::plain));
        g.drawText (unitText, startValX + valW + 2, juce::roundToInt (toY - radius - 15.0f), unitW, 16, juce::Justification::left, false);
    }

    // 6. Handwritten Parameter Label Below Dial
    g.setColour (PaperTheme::C::inkMuted.darker (0.2f));
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText (labelText, juce::roundToInt (toX - 25.0f), juce::roundToInt (toY + radius + 1.0f), 50, 14, juce::Justification::centred, false);
}

void CustomLookAndFeel::drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float minSliderPos, float maxSliderPos,
                                         juce::Slider::SliderStyle style, juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style);

    auto trackColour = slider.findColour (juce::Slider::trackColourId);
    if (trackColour.isTransparent())
        trackColour = PaperTheme::C::inkTerracotta;

    if (slider.isHorizontal())
    {
        auto bounds = juce::Rectangle<float> (static_cast<float> (x), static_cast<float> (y),
                                             static_cast<float> (width), static_cast<float> (height));
        float trackH = 4.0f;
        auto track = bounds.withSizeKeepingCentre (bounds.getWidth(), trackH);

        g.setColour (PaperTheme::C::paperScreen);
        g.fillRoundedRectangle (track, 2.0f);
        g.setColour (PaperTheme::C::inkBorder);
        g.drawRoundedRectangle (track, 2.0f, 1.0f);

        auto fillW = juce::jlimit (0.0f, track.getWidth(), sliderPos - track.getX());
        g.setColour (trackColour);
        g.fillRoundedRectangle (track.withWidth (fillW), 2.0f);

        float handleR = 5.0f;
        g.setColour (PaperTheme::C::paperCard);
        g.fillEllipse (sliderPos - handleR, bounds.getCentreY() - handleR, handleR * 2.0f, handleR * 2.0f);
        g.setColour (PaperTheme::C::inkBorder);
        g.drawEllipse (sliderPos - handleR, bounds.getCentreY() - handleR, handleR * 2.0f, handleR * 2.0f, 1.5f);
    }
    else
    {
        float trackX = x + width * 0.5f;
        float trackW = 4.0f;

        g.setColour (PaperTheme::C::paperScreen);
        g.fillRoundedRectangle (trackX - trackW * 0.5f, static_cast<float> (y), trackW, static_cast<float> (height), 2.0f);
        g.setColour (PaperTheme::C::inkBorder);
        g.drawRoundedRectangle (trackX - trackW * 0.5f, static_cast<float> (y), trackW, static_cast<float> (height), 2.0f, 1.0f);

        g.setColour (trackColour);
        g.fillRoundedRectangle (trackX - trackW * 0.5f, sliderPos, trackW, (y + height) - sliderPos, 2.0f);

        float handleR = 5.0f;
        g.setColour (PaperTheme::C::paperCard);
        g.fillEllipse (trackX - handleR, sliderPos - handleR, handleR * 2.0f, handleR * 2.0f);
        g.setColour (PaperTheme::C::inkBorder);
        g.drawEllipse (trackX - handleR, sliderPos - handleR, handleR * 2.0f, handleR * 2.0f, 1.5f);
    }
}

void CustomLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                             const juce::Colour& backgroundColour,
                                             bool isMouseOver, bool isButtonDown)
{
    juce::ignoreUnused (backgroundColour, isButtonDown);
    auto bounds = button.getLocalBounds().toFloat().reduced (0.5f);

    juce::Colour baseColor = button.findColour (juce::TextButton::buttonColourId);
    if (button.getToggleState())
        baseColor = button.findColour (juce::TextButton::buttonOnColourId);

    if (isMouseOver && ! button.getToggleState())
        baseColor = baseColor.darker (0.04f);

    g.setColour (baseColor);
    g.fillRoundedRectangle (bounds, 3.0f);

    // Hand-drawn sketch outline
    drawSketchRect (g, bounds, 3.0f, button.getToggleState() ? PaperTheme::C::inkTerracotta : PaperTheme::C::inkBorder, 1.2f);
}

void CustomLookAndFeel::drawButtonText (juce::Graphics& g, juce::TextButton& button,
                                       bool isMouseOver, bool isButtonDown)
{
    juce::ignoreUnused (isButtonDown);
    g.setFont (juce::FontOptions (10.0f, juce::Font::bold));

    juce::Colour textColor = button.getToggleState()
        ? button.findColour (juce::TextButton::textColourOnId)
        : button.findColour (juce::TextButton::textColourOffId);

    if (isMouseOver && ! button.getToggleState())
        textColor = PaperTheme::C::inkBlack;

    g.setColour (textColor);
    g.drawText (button.getButtonText(), button.getLocalBounds(), juce::Justification::centred, true);
}

void CustomLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                         bool shouldDrawButtonAsHighlighted,
                                         bool shouldDrawButtonAsDown)
{
    juce::ignoreUnused (shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
    auto bounds = button.getLocalBounds().toFloat();
    float boxSize = 13.0f;
    float boxY = (bounds.getHeight() - boxSize) * 0.5f;

    juce::Rectangle<float> boxBounds (2.0f, boxY, boxSize, boxSize);
    bool isOn = button.getToggleState();

    g.setColour (PaperTheme::C::paperCard);
    g.fillRoundedRectangle (boxBounds, 2.0f);

    if (isOn)
    {
        g.setColour (PaperTheme::C::inkTerracotta);
        g.fillRoundedRectangle (boxBounds.reduced (2.5f), 1.5f);
        drawSketchRect (g, boxBounds, 2.0f, PaperTheme::C::inkTerracotta, 1.2f);
    }
    else
    {
        drawSketchRect (g, boxBounds, 2.0f, PaperTheme::C::inkBorder, 1.0f);
    }

    g.setColour (isOn ? PaperTheme::C::inkBlack : PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    g.drawText (button.getButtonText(), 18, 0, button.getWidth() - 18, button.getHeight(), juce::Justification::centredLeft);
}

void CustomLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                                     int buttonX, int buttonY, int buttonW, int buttonH,
                                     juce::ComboBox& box)
{
    juce::ignoreUnused (isButtonDown, buttonX, buttonY, buttonW, buttonH, box);
    auto bounds = juce::Rectangle<float> (0, 0, static_cast<float> (width), static_cast<float> (height)).reduced (0.5f);

    g.setColour (PaperTheme::C::paperCard);
    g.fillRoundedRectangle (bounds, 3.0f);
    drawSketchRect (g, bounds, 3.0f, PaperTheme::C::inkBorder, 1.2f);

    // Hand-drawn arrow
    float arrowX = width - 14.0f;
    float arrowY = height * 0.5f;
    juce::Path p;
    p.startNewSubPath (arrowX - 4.0f, arrowY - 2.0f);
    p.lineTo (arrowX, arrowY + 2.0f);
    p.lineTo (arrowX + 4.0f, arrowY - 2.0f);

    g.setColour (PaperTheme::C::inkBlack);
    g.strokePath (p, juce::PathStrokeType (1.5f, juce::PathStrokeType::mitered, juce::PathStrokeType::rounded));
}

void CustomLookAndFeel::drawSketchPort (juce::Graphics& g, float centerX, float centerY, float diameter, juce::Colour accentColour)
{
    float radius = diameter * 0.5f;
    juce::Rectangle<float> bounds (centerX - radius, centerY - radius, diameter, diameter);

    g.setColour (PaperTheme::C::paperCard);
    g.fillEllipse (bounds);
    g.setColour (PaperTheme::C::inkBorder);
    g.drawEllipse (bounds, 1.5f);

    // Inner pin
    g.setColour (PaperTheme::C::inkBlack);
    g.fillEllipse (bounds.reduced (diameter * 0.32f));

    if (! accentColour.isTransparent())
    {
        g.setColour (accentColour.withAlpha (0.4f));
        g.drawEllipse (bounds.expanded (2.0f), 1.0f);
    }
}

void CustomLookAndFeel::drawSketchMeter (juce::Graphics& g, const juce::Rectangle<float>& bounds, float level0to1, bool isGainReduction, juce::Colour activeColour)
{
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (bounds, 2.0f);
    g.setColour (PaperTheme::C::inkBorder);
    g.drawRoundedRectangle (bounds, 2.0f, 1.0f);

    float val = juce::jlimit (0.0f, 1.0f, level0to1);
    if (val <= 0.001f) return;

    if (isGainReduction)
    {
        float h = bounds.getHeight() * val;
        juce::Rectangle<float> fillArea (bounds.getX() + 0.5f, bounds.getY() + 0.5f, bounds.getWidth() - 1.0f, h);
        g.setColour (PaperTheme::C::inkTerracotta);
        g.fillRoundedRectangle (fillArea, 1.5f);
    }
    else
    {
        float h = bounds.getHeight() * val;
        juce::Rectangle<float> fillArea (bounds.getX() + 0.5f, bounds.getBottom() - h - 0.5f, bounds.getWidth() - 1.0f, h);
        g.setColour (val > 0.85f ? PaperTheme::C::inkTerracotta : (val > 0.65f ? PaperTheme::C::inkAmber : activeColour));
        g.fillRoundedRectangle (fillArea, 1.5f);
    }
}

void CustomLookAndFeel::drawSketchCard (juce::Graphics& g, const juce::Rectangle<float>& bounds, juce::Colour accentColour, const juce::String& title, bool isBypassed)
{
    // 1. Paper Card Surface
    g.setColour (PaperTheme::C::paperCard);
    g.fillRoundedRectangle (bounds, 5.0f);

    // 2. Hand-drawn card borders
    drawSketchRect (g, bounds, 5.0f, isBypassed ? PaperTheme::C::inkBorder.withAlpha (0.4f) : PaperTheme::C::inkBorder, 1.4f);

    // 3. Header bar
    auto b = bounds;
    auto headerBounds = b.removeFromTop (28.0f);
    g.setColour (PaperTheme::C::paperScreen.withAlpha (0.5f));
    g.fillRoundedRectangle (headerBounds.getX() + 1.0f, headerBounds.getY() + 1.0f, headerBounds.getWidth() - 2.0f, headerBounds.getHeight(), 4.0f);

    // Ink divider line below header
    g.setColour (isBypassed ? PaperTheme::C::inkBorder.withAlpha (0.3f) : PaperTheme::C::inkBorder);
    g.drawHorizontalLine (static_cast<int> (headerBounds.getBottom()), bounds.getX() + 2.0f, bounds.getRight() - 2.0f);

    // Accent stamp pill indicator
    if (! isBypassed)
    {
        g.setColour (accentColour);
        g.fillRoundedRectangle (bounds.getX() + 8.0f, headerBounds.getCentreY() - 4.0f, 4.0f, 8.0f, 1.5f);
    }

    // Title Text in Drafting Mono Font
    g.setColour (isBypassed ? PaperTheme::C::inkMuted : PaperTheme::C::inkBlack);
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText (title, headerBounds.reduced (18.0f, 0.0f), juce::Justification::centredLeft);
}

```

---

## Source/UI/CustomLookAndFeel.h
<a id='sourceuicustomlookandfeelh'></a>

```cpp
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace PaperTheme {
    namespace C {
        // Warm Sketch Paper Palette
        static const juce::Colour paperBg       { 0xfff4f0e6 }; // Warm parchment / sketch paper
        static const juce::Colour paperCard     { 0xfffaf8f2 }; // Clean drafting paper card
        static const juce::Colour paperCardAlt  { 0xffeeeadc }; // Inset graph / display screen
        static const juce::Colour paperScreen   { 0xffeae5d6 }; // Graph paper background
        static const juce::Colour inkGrid       { 0xffded8c5 }; // Fine millimeter grid lines
        static const juce::Colour inkGridMajor  { 0xffcbbeaa }; // Major grid lines

        // Hand-drawn Ink & Pencil Strokes
        static const juce::Colour inkBlack      { 0xff252321 }; // Deep charcoal / pencil lead
        static const juce::Colour inkMuted      { 0xff706c64 }; // Secondary pencil graphite
        static const juce::Colour inkFaint      { 0xffa8a294 }; // Light sketch guide lines
        static const juce::Colour inkBorder     { 0xff3b3834 }; // Hand-drawn border stroke

        // Draftsman Accent Inks
        static const juce::Colour inkTerracotta { 0xffd94a38 }; // Red pencil / stamp accent
        static const juce::Colour inkBlueprint  { 0xff2b66b1 }; // Drafting blue ink
        static const juce::Colour inkForest     { 0xff2e7d32 }; // Green pencil
        static const juce::Colour inkAmber      { 0xffd97706 }; // Amber highlighter
        static const juce::Colour inkPurple     { 0xff7c3aed }; // Purple marker

        // Active button ink fill
        static const juce::Colour paperButtonOn { 0xffe4decb };
    }
}

class CustomLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CustomLookAndFeel();
    ~CustomLookAndFeel() override = default;

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float minSliderPos, float maxSliderPos,
                           juce::Slider::SliderStyle style, juce::Slider& slider) override;

    void drawButtonBackground (juce::Graphics& g, juce::Button& button,
                               const juce::Colour& backgroundColour,
                               bool isMouseOver, bool isButtonDown) override;

    void drawButtonText (juce::Graphics& g, juce::TextButton& button,
                         bool isMouseOver, bool isButtonDown) override;

    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted,
                           bool shouldDrawButtonAsDown) override;

    void drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH,
                       juce::ComboBox& box) override;

    // Hand-drawn Paper UI Helpers
    static void drawSketchRect (juce::Graphics& g, const juce::Rectangle<float>& bounds, float cornerRadius, juce::Colour strokeColour, float strokeWidth = 1.5f);
    static void drawSketchCard (juce::Graphics& g, const juce::Rectangle<float>& bounds, juce::Colour accentColour, const juce::String& title, bool isBypassed);
    static void drawSketchPort (juce::Graphics& g, float centerX, float centerY, float diameter, juce::Colour accentColour);
    static void drawSketchMeter (juce::Graphics& g, const juce::Rectangle<float>& bounds, float level0to1, bool isGainReduction, juce::Colour activeColour = PaperTheme::C::inkBlueprint);
};

```

---

## Source/UI/EQModuleView.cpp
<a id='sourceuieqmoduleviewcpp'></a>

```cpp
#include "EQModuleView.h"
#include <cmath>

// ==============================================================================
// InteractiveEQGraph Implementation
// ==============================================================================
InteractiveEQGraph::InteractiveEQGraph (juce::AudioProcessorValueTreeState& state, MasteringEQ& eqProcessor, ModuleMeters& metersRef)
    : apvts (state), eq (eqProcessor), meters (metersRef)
{
    bands.push_back ({ 0, "LOW CUT", PaperTheme::C::inkForest,
                       "eq_lowcut_freq", "", "", "eq_lowcut_enable",
                       20.0f, 500.0f, 0.0f, 0.0f, 0.707f, 0.707f });

    bands.push_back ({ 1, "LOW SHELF", PaperTheme::C::inkAmber,
                       "eq_lowshelf_freq", "eq_lowshelf_gain", "eq_lowshelf_q", "",
                       30.0f, 1000.0f, -18.0f, 18.0f, 0.2f, 5.0f });

    bands.push_back ({ 2, "MID PEAK", PaperTheme::C::inkTerracotta,
                       "eq_midpeak_freq", "eq_midpeak_gain", "eq_midpeak_q", "",
                       100.0f, 10000.0f, -18.0f, 18.0f, 0.1f, 10.0f });

    bands.push_back ({ 3, "HIGH SHELF", PaperTheme::C::inkBlueprint,
                       "eq_highshelf_freq", "eq_highshelf_gain", "eq_highshelf_q", "",
                       1000.0f, 18000.0f, -18.0f, 18.0f, 0.2f, 5.0f });

    bands.push_back ({ 4, "HIGH CUT", PaperTheme::C::inkPurple,
                       "eq_highcut_freq", "", "", "eq_highcut_enable",
                       5000.0f, 20000.0f, 0.0f, 0.0f, 0.707f, 0.707f });

    startTimerHz (30);
}

InteractiveEQGraph::~InteractiveEQGraph()
{
    stopTimer();
}

void InteractiveEQGraph::timerCallback()
{
    if (showFft)
    {
        spectrumProcessor.processNextBlock (meters);
    }

    if (qHighlightEnergy > 0.001f)
    {
        qHighlightEnergy *= 0.88f;
        if (qHighlightEnergy < 0.001f)
            qHighlightEnergy = 0.0f;
    }

    repaint();
}

float InteractiveEQGraph::getParamValue (const juce::String& paramId) const
{
    if (paramId.isEmpty()) return 0.0f;
    if (auto* param = apvts.getParameter (paramId))
    {
        return param->getNormalisableRange().convertFrom0to1 (param->getValue());
    }
    return 0.0f;
}

void InteractiveEQGraph::setParamValue (const juce::String& paramId, float value)
{
    if (paramId.isEmpty()) return;
    if (auto* param = apvts.getParameter (paramId))
    {
        float norm = param->getNormalisableRange().convertTo0to1 (value);
        param->setValueNotifyingHost (norm);
    }
}

float InteractiveEQGraph::freqToX (float freq, const juce::Rectangle<float>& b) const
{
    float minF = 20.0f;
    float maxF = 20000.0f;
    float norm = (std::log10 (std::max (minF, freq)) - std::log10 (minF)) / (std::log10 (maxF) - std::log10 (minF));
    return b.getX() + norm * b.getWidth();
}

float InteractiveEQGraph::xToFreq (float x, const juce::Rectangle<float>& b) const
{
    float minF = 20.0f;
    float maxF = 20000.0f;
    float norm = juce::jlimit (0.0f, 1.0f, (x - b.getX()) / b.getWidth());
    return std::pow (10.0f, std::log10 (minF) + norm * (std::log10 (maxF) - std::log10 (minF)));
}

float InteractiveEQGraph::gainToY (float gainDb, const juce::Rectangle<float>& b) const
{
    float midY = b.getCentreY();
    float maxDb = 18.0f;
    float span = b.getHeight() * 0.44f;
    return midY - (gainDb / maxDb) * span;
}

float InteractiveEQGraph::yToGain (float y, const juce::Rectangle<float>& b) const
{
    float midY = b.getCentreY();
    float span = b.getHeight() * 0.44f;
    if (span <= 0.0f) return 0.0f;
    float norm = (midY - y) / span;
    return juce::jlimit (-18.0f, 18.0f, norm * 18.0f);
}

juce::Point<float> InteractiveEQGraph::getNodePosition (int bandIdx, const juce::Rectangle<float>& b) const
{
    if (bandIdx < 0 || bandIdx >= static_cast<int> (bands.size()))
        return b.getCentre();

    const auto& band = bands[bandIdx];
    float freq = getParamValue (band.freqParamId);
    float gain = band.gainParamId.isNotEmpty() ? getParamValue (band.gainParamId) : 0.0f;

    return { freqToX (freq, b), gainToY (gain, b) };
}

void InteractiveEQGraph::setSelectedBand (int idx)
{
    if (idx >= 0 && idx < static_cast<int> (bands.size()))
    {
        selectedBandIndex = idx;
        notifyBandInfo (selectedBandIndex);
        repaint();
    }
}

void InteractiveEQGraph::toggleBandEnable (int bandIdx)
{
    if (bandIdx >= 0 && bandIdx < static_cast<int> (bands.size()))
    {
        const auto& band = bands[bandIdx];
        if (band.enableParamId.isNotEmpty())
        {
            float cur = getParamValue (band.enableParamId);
            setParamValue (band.enableParamId, cur > 0.5f ? 0.0f : 1.0f);
            notifyBandInfo (bandIdx);
            repaint();
        }
    }
}

void InteractiveEQGraph::resetAllGains()
{
    setParamValue ("eq_lowshelf_gain", 0.0f);
    setParamValue ("eq_midpeak_gain", 0.0f);
    setParamValue ("eq_highshelf_gain", 0.0f);
    setParamValue ("eq_lowshelf_q", 0.707f);
    setParamValue ("eq_midpeak_q", 1.0f);
    setParamValue ("eq_highshelf_q", 0.707f);
    notifyBandInfo (selectedBandIndex);
    repaint();
}

void InteractiveEQGraph::applyPreset (int presetId)
{
    if (presetId == 1) // Bass Warmth
    {
        setParamValue ("eq_lowcut_enable", 1.0f);
        setParamValue ("eq_lowcut_freq", 28.0f);
        setParamValue ("eq_lowshelf_freq", 85.0f);
        setParamValue ("eq_lowshelf_gain", 2.8f);
        setParamValue ("eq_lowshelf_q", 0.8f);
        setParamValue ("eq_midpeak_gain", -0.6f);
    }
    else if (presetId == 2) // Air Shine
    {
        setParamValue ("eq_highshelf_freq", 10500.0f);
        setParamValue ("eq_highshelf_gain", 3.2f);
        setParamValue ("eq_highshelf_q", 0.707f);
        setParamValue ("eq_highcut_enable", 0.0f);
    }
    notifyBandInfo (selectedBandIndex);
    repaint();
}

void InteractiveEQGraph::notifyBandInfo (int bandIdx)
{
    if (bandIdx < 0 || bandIdx >= static_cast<int> (bands.size())) return;
    const auto& band = bands[bandIdx];

    float freq = getParamValue (band.freqParamId);
    juce::String freqStr = (freq >= 1000.0f) ? (juce::String (freq / 1000.0f, 2) + " kHz")
                                             : (juce::String (static_cast<int> (freq)) + " Hz");

    juce::String text = band.name + "  |  FREQ: " + freqStr;

    if (band.gainParamId.isNotEmpty())
    {
        float gain = getParamValue (band.gainParamId);
        text += juce::String ("  |  GAIN: ") + (gain > 0 ? "+" : "") + juce::String (gain, 1) + " dB";
    }

    if (band.qParamId.isNotEmpty())
    {
        float q = getParamValue (band.qParamId);
        text += "  |  Q: " + juce::String (q, 2);
    }

    if (band.enableParamId.isNotEmpty())
    {
        bool en = getParamValue (band.enableParamId) > 0.5f;
        text += en ? "  |  [ACTIVE]" : "  |  [BYPASSED]";
    }

    if (onBandChanged)
        onBandChanged (bandIdx, text);
}

void InteractiveEQGraph::paint (juce::Graphics& g)
{
    auto b = getLocalBounds().toFloat().reduced (4.0f);

    // 1. Parchment Display Paper Screen
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (b, 5.0f);
    CustomLookAndFeel::drawSketchRect (g, b, 5.0f, PaperTheme::C::inkBorder, 1.2f);

    // 2. Frequency Grid Lines & Text Markings
    const float freqGrid[] = { 30.0f, 50.0f, 100.0f, 200.0f, 500.0f, 1000.0f, 2000.0f, 5000.0f, 10000.0f, 20000.0f };
    const char* freqLabels[] = { "30", "50", "100", "200", "500", "1k", "2k", "5k", "10k", "20k" };

    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));

    for (int i = 0; i < 10; ++i)
    {
        float x = freqToX (freqGrid[i], b);
        bool isMajor = (freqGrid[i] == 100.0f || freqGrid[i] == 1000.0f || freqGrid[i] == 10000.0f);

        g.setColour (isMajor ? PaperTheme::C::inkGridMajor : PaperTheme::C::inkGrid);
        g.drawVerticalLine (static_cast<int> (x), b.getY() + 4.0f, b.getBottom() - 16.0f);

        g.setColour (PaperTheme::C::inkMuted.withAlpha (isMajor ? 0.85f : 0.5f));
        g.drawText (freqLabels[i], static_cast<int> (x - 14.0f), static_cast<int> (b.getBottom() - 15.0f), 28, 12, juce::Justification::centred);
    }

    // 3. Decibel Grid Lines & Text Markings
    const float dbLevels[] = { 18.0f, 12.0f, 6.0f, 0.0f, -6.0f, -12.0f, -18.0f };
    for (float db : dbLevels)
    {
        float y = gainToY (db, b);
        bool isZero = (db == 0.0f);

        if (isZero)
        {
            g.setColour (PaperTheme::C::inkBlueprint.withAlpha (0.45f));
            g.drawHorizontalLine (static_cast<int> (y), b.getX() + 4.0f, b.getRight() - 4.0f);
        }
        else
        {
            g.setColour (PaperTheme::C::inkGrid);
            g.drawHorizontalLine (static_cast<int> (y), b.getX() + 4.0f, b.getRight() - 4.0f);
        }

        g.setColour (isZero ? PaperTheme::C::inkBlueprint : PaperTheme::C::inkMuted.withAlpha (0.6f));
        juce::String dbText = (db > 0 ? "+" : "") + juce::String (static_cast<int> (db));
        g.drawText (dbText, static_cast<int> (b.getX() + 4.0f), static_cast<int> (y - 6.0f), 24, 12, juce::Justification::left);
        g.drawText (dbText, static_cast<int> (b.getRight() - 28.0f), static_cast<int> (y - 6.0f), 24, 12, juce::Justification::right);
    }

    // 3.5 Real-time FFT Frequency Spectrum Analyzer
    if (showFft)
    {
        const auto& spec = spectrumProcessor.getSpectrumData();
        const float graphBottom = b.getBottom() - 16.0f;
        const float graphTop = b.getY() + 4.0f;
        const float graphHeight = graphBottom - graphTop;

        float maxVal = 0.0f;
        for (float v : spec)
            if (v > maxVal) maxVal = v;

        if (maxVal > 0.015f)
        {
            juce::Path fftPath;
            bool started = false;

            for (size_t i = 0; i < spec.size(); ++i)
            {
                float normBin = static_cast<float> (i) / static_cast<float> (spec.size() - 1);
                float freq = 20.0f * std::pow (20000.0f / 20.0f, normBin);
                float x = freqToX (freq, b);

                float val = spec[i];
                float y = graphBottom - val * (graphHeight * 0.94f);
                y = juce::jlimit (graphTop, graphBottom, y);

                if (! started)
                {
                    fftPath.startNewSubPath (x, graphBottom);
                    fftPath.lineTo (x, y);
                    started = true;
                }
                else
                {
                    fftPath.lineTo (x, y);
                }
            }

            if (started)
            {
                fftPath.lineTo (b.getRight() - 4.0f, graphBottom);
                juce::Path fillPath = fftPath;
                fillPath.closeSubPath();

                float alphaScale = std::min (1.0f, (maxVal - 0.015f) * 3.0f);

                juce::ColourGradient fftGrad (PaperTheme::C::inkBlueprint.withAlpha (0.22f * alphaScale), b.getCentreX(), graphTop,
                                              PaperTheme::C::inkBlueprint.withAlpha (0.01f), b.getCentreX(), graphBottom, false);
                g.setGradientFill (fftGrad);
                g.fillPath (fillPath);

                g.setColour (PaperTheme::C::inkBlueprint.withAlpha (0.42f * alphaScale));
                g.strokePath (fftPath, juce::PathStrokeType (1.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            }
        }
    }
    // 4. Response Curve with Watercolor Ink Wash Fill
    const int numPoints = static_cast<int> (b.getWidth());
    if (numPoints > 2)
    {
        float midY = b.getCentreY();
        juce::Path curvePath;

        for (int i = 0; i < numPoints; ++i)
        {
            float x = b.getX() + i;
            float freq = xToFreq (x, b);
            double mag = eq.getMagnitudeForFrequency (freq);
            float magDb = static_cast<float> (juce::Decibels::gainToDecibels (mag));

            float y = gainToY (magDb, b);
            y = juce::jlimit (b.getY() + 1.0f, b.getBottom() - 1.0f, y);

            if (i == 0)
                curvePath.startNewSubPath (x, y);
            else
                curvePath.lineTo (x, y);
        }

        // Translucent watercolor wash
        juce::Path fillPath = curvePath;
        fillPath.lineTo (b.getRight(), midY);
        fillPath.lineTo (b.getX(), midY);
        fillPath.closeSubPath();

        juce::ColourGradient fillGrad (PaperTheme::C::inkTerracotta.withAlpha (0.16f), b.getCentreX(), b.getY(),
                                       PaperTheme::C::inkTerracotta.withAlpha (0.01f), b.getCentreX(), midY, false);
        g.setGradientFill (fillGrad);
        g.fillPath (fillPath);

        // Core response curve stroke
        g.setColour (PaperTheme::C::inkTerracotta.withAlpha (0.35f));
        g.strokePath (curvePath, juce::PathStrokeType (3.6f));

        g.setColour (PaperTheme::C::inkTerracotta);
        g.strokePath (curvePath, juce::PathStrokeType (2.0f));
    }

    // 5. Interactive EQ Band Node Points
    int targetNode = (hoveredBandIndex >= 0) ? hoveredBandIndex : selectedBandIndex;

    for (int i = 0; i < static_cast<int> (bands.size()); ++i)
    {
        const auto& band = bands[i];
        auto pt = getNodePosition (i, b);
        bool isHover = (i == hoveredBandIndex);
        bool isSel = (i == selectedBandIndex);
        bool isCut = (i == 0 || i == 4);

        bool isEnabled = true;
        if (band.enableParamId.isNotEmpty())
            isEnabled = (getParamValue (band.enableParamId) > 0.5f);

        // Crosshairs and Guide Lines for the active/hovered node
        if ((isHover || (isSel && isDragging)) && isEnabled)
        {
            g.setColour (band.color.withAlpha (0.3f));
            g.drawVerticalLine (static_cast<int> (pt.x), b.getY() + 4.0f, b.getBottom() - 16.0f);
            if (! isCut)
                g.drawHorizontalLine (static_cast<int> (pt.y), b.getX() + 4.0f, b.getRight() - 4.0f);

            // Q Bandwidth Bell Spread Visualization (for bell & shelves)
            if (band.qParamId.isNotEmpty())
            {
                float q = getParamValue (band.qParamId);
                float f0 = getParamValue (band.freqParamId);
                float deltaF = f0 / std::max (0.1f, q);
                float xL = freqToX (std::max (20.0f, f0 - deltaF * 0.5f), b);
                float xR = freqToX (std::min (20000.0f, f0 + deltaF * 0.5f), b);

                float spreadW = std::max (14.0f, xR - xL);
                float haloAlpha = 0.12f + qHighlightEnergy * 0.25f;
                g.setColour (band.color.withAlpha (haloAlpha));
                g.fillRoundedRectangle (pt.x - spreadW * 0.5f, pt.y - 12.0f, spreadW, 24.0f, 6.0f);

                g.setColour (band.color.withAlpha (0.4f + qHighlightEnergy * 0.5f));
                g.drawRoundedRectangle (pt.x - spreadW * 0.5f, pt.y - 12.0f, spreadW, 24.0f, 6.0f, 1.2f);
            }
        }

        // Outer Glow Ring
        float nodeRadius = (isHover || isSel) ? 10.0f : 8.0f;

        if (isHover || isSel)
        {
            g.setColour (band.color.withAlpha (0.35f));
            g.fillEllipse (pt.x - nodeRadius - 3.0f, pt.y - nodeRadius - 3.0f, (nodeRadius + 3.0f) * 2.0f, (nodeRadius + 3.0f) * 2.0f);
        }

        // Node Paper Disk
        g.setColour (isEnabled ? PaperTheme::C::paperCard : PaperTheme::C::paperScreen);
        g.fillEllipse (pt.x - nodeRadius, pt.y - nodeRadius, nodeRadius * 2.0f, nodeRadius * 2.0f);

        // Node Colored Rim
        g.setColour (isEnabled ? band.color : PaperTheme::C::inkMuted.withAlpha (0.5f));
        g.drawEllipse (pt.x - nodeRadius, pt.y - nodeRadius, nodeRadius * 2.0f, nodeRadius * 2.0f, (isHover || isSel) ? 2.2f : 1.5f);

        // Inner Badge Number (1..5)
        g.setColour (isEnabled ? band.color : PaperTheme::C::inkMuted);
        g.setFont (juce::FontOptions (nodeRadius * 1.1f, juce::Font::bold));
        g.drawText (juce::String (i + 1), static_cast<int> (pt.x - nodeRadius), static_cast<int> (pt.y - nodeRadius),
                    static_cast<int> (nodeRadius * 2.0f), static_cast<int> (nodeRadius * 2.0f), juce::Justification::centred);

        // Disabled slash
        if (! isEnabled)
        {
            g.setColour (PaperTheme::C::inkTerracotta);
            g.drawLine (pt.x - 7.0f, pt.y + 7.0f, pt.x + 7.0f, pt.y - 7.0f, 1.5f);
        }
    }

    // 6. Floating Node Info Tooltip Badge
    if (targetNode >= 0 && targetNode < static_cast<int> (bands.size()))
    {
        const auto& band = bands[targetNode];
        auto pt = getNodePosition (targetNode, b);

        float freq = getParamValue (band.freqParamId);
        juce::String fStr = (freq >= 1000.0f) ? (juce::String (freq / 1000.0f, 2) + "k")
                                              : (juce::String (static_cast<int> (freq)) + "Hz");

        juce::String tip = fStr;
        if (band.gainParamId.isNotEmpty())
        {
            float gDb = getParamValue (band.gainParamId);
            tip += juce::String (" | ") + (gDb > 0 ? "+" : "") + juce::String (gDb, 1) + "dB";
        }
        if (band.qParamId.isNotEmpty())
        {
            float q = getParamValue (band.qParamId);
            tip += " | Q " + juce::String (q, 2);
        }

        g.setFont (juce::FontOptions (9.0f, juce::Font::bold));
        int tipW = g.getCurrentFont().getStringWidth (tip) + 14;
        int tipH = 18;

        float tipX = juce::jlimit (b.getX() + 6.0f, b.getRight() - tipW - 6.0f, pt.x - tipW * 0.5f);
        float tipY = (pt.y > b.getY() + 40.0f) ? (pt.y - 30.0f) : (pt.y + 16.0f);

        juce::Rectangle<float> tipBox (tipX, tipY, static_cast<float> (tipW), static_cast<float> (tipH));
        g.setColour (PaperTheme::C::paperCard);
        g.fillRoundedRectangle (tipBox, 3.0f);
        CustomLookAndFeel::drawSketchRect (g, tipBox, 3.0f, band.color, 1.0f);

        g.setColour (PaperTheme::C::inkBlack);
        g.drawText (tip, tipBox.toNearestInt(), juce::Justification::centred);
    }
}

void InteractiveEQGraph::mouseMove (const juce::MouseEvent& e)
{
    auto b = getLocalBounds().toFloat().reduced (4.0f);
    int newHover = -1;

    for (int i = 0; i < static_cast<int> (bands.size()); ++i)
    {
        auto pt = getNodePosition (i, b);
        if (pt.getDistanceFrom (e.position) <= 15.0f)
        {
            newHover = i;
            break;
        }
    }

    if (newHover != hoveredBandIndex)
    {
        hoveredBandIndex = newHover;
        setMouseCursor (hoveredBandIndex >= 0 ? juce::MouseCursor::DraggingHandCursor : juce::MouseCursor::NormalCursor);
        if (hoveredBandIndex >= 0)
            notifyBandInfo (hoveredBandIndex);
        repaint();
    }
}

void InteractiveEQGraph::mouseExit (const juce::MouseEvent&)
{
    if (hoveredBandIndex != -1)
    {
        hoveredBandIndex = -1;
        setMouseCursor (juce::MouseCursor::NormalCursor);
        repaint();
    }
}

void InteractiveEQGraph::mouseDown (const juce::MouseEvent& e)
{
    auto b = getLocalBounds().toFloat().reduced (4.0f);

    for (int i = 0; i < static_cast<int> (bands.size()); ++i)
    {
        auto pt = getNodePosition (i, b);
        if (pt.getDistanceFrom (e.position) <= 18.0f)
        {
            selectedBandIndex = i;
            hoveredBandIndex = i;
            isDragging = true;
            notifyBandInfo (selectedBandIndex);
            repaint();
            return;
        }
    }
}

void InteractiveEQGraph::mouseDrag (const juce::MouseEvent& e)
{
    if (! isDragging || selectedBandIndex < 0 || selectedBandIndex >= static_cast<int> (bands.size()))
        return;

    auto b = getLocalBounds().toFloat().reduced (4.0f);
    const auto& band = bands[selectedBandIndex];

    // Update Frequency
    float newFreq = juce::jlimit (band.minFreq, band.maxFreq, xToFreq (e.position.x, b));
    setParamValue (band.freqParamId, newFreq);

    // Update Gain (if not Low Cut or High Cut)
    if (band.gainParamId.isNotEmpty())
    {
        float newGain = juce::jlimit (band.minGain, band.maxGain, yToGain (e.position.y, b));
        setParamValue (band.gainParamId, newGain);
    }

    notifyBandInfo (selectedBandIndex);
    repaint();
}

void InteractiveEQGraph::mouseUp (const juce::MouseEvent&)
{
    isDragging = false;
    repaint();
}

void InteractiveEQGraph::mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& wheel)
{
    int target = (hoveredBandIndex >= 0) ? hoveredBandIndex : selectedBandIndex;
    if (target < 0 || target >= static_cast<int> (bands.size())) return;

    const auto& band = bands[target];
    if (band.qParamId.isNotEmpty())
    {
        float curQ = getParamValue (band.qParamId);
        float factor = std::exp (wheel.deltaY * 0.6f);
        float newQ = juce::jlimit (band.minQ, band.maxQ, curQ * factor);

        setParamValue (band.qParamId, newQ);
        qHighlightEnergy = 1.0f;
        notifyBandInfo (target);
        repaint();
    }
}

void InteractiveEQGraph::mouseDoubleClick (const juce::MouseEvent& e)
{
    auto b = getLocalBounds().toFloat().reduced (4.0f);

    for (int i = 0; i < static_cast<int> (bands.size()); ++i)
    {
        auto pt = getNodePosition (i, b);
        if (pt.getDistanceFrom (e.position) <= 18.0f)
        {
            const auto& band = bands[i];
            if (band.gainParamId.isNotEmpty())
            {
                // Reset gain to 0 dB
                setParamValue (band.gainParamId, 0.0f);
            }
            else if (band.enableParamId.isNotEmpty())
            {
                // Toggle enable
                toggleBandEnable (i);
            }
            notifyBandInfo (i);
            repaint();
            return;
        }
    }
}

// ==============================================================================
// EQModuleView Implementation
// ==============================================================================
EQModuleView::EQModuleView (juce::AudioProcessorValueTreeState& apvts, MasteringEQ& eq, ModuleMeters& metersRef)
    : graph (apvts, eq, metersRef)
{
    // FFT Toggle
    fftToggleBtn.setClickingTogglesState (true);
    fftToggleBtn.setToggleState (true, juce::dontSendNotification);
    fftToggleBtn.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    fftToggleBtn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
    fftToggleBtn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkBlueprint);
    addAndMakeVisible (fftToggleBtn);
    fftToggleBtn.onClick = [this]
    {
        bool on = fftToggleBtn.getToggleState();
        graph.setFftEnabled (on);
        fftToggleBtn.setButtonText (on ? "FFT: ON" : "FFT: OFF");
    };

    addAndMakeVisible (graph);

    // 1. Filter Toggles
    lowCutBtn.setClickingTogglesState (true);
    lowCutBtn.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    lowCutBtn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
    lowCutBtn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkForest);
    addAndMakeVisible (lowCutBtn);
    lowCutBtn.onClick = [this]
    {
        graph.toggleBandEnable (0);
        updateToggles();
    };

    highCutBtn.setClickingTogglesState (true);
    highCutBtn.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    highCutBtn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
    highCutBtn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkPurple);
    addAndMakeVisible (highCutBtn);
    highCutBtn.onClick = [this]
    {
        graph.toggleBandEnable (4);
        updateToggles();
    };

    // 2. Preset / Reset Action Buttons
    flatBtn.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    flatBtn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkTerracotta);
    addAndMakeVisible (flatBtn);
    flatBtn.onClick = [this]
    {
        graph.resetAllGains();
    };

    bassBoostBtn.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    bassBoostBtn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkAmber);
    addAndMakeVisible (bassBoostBtn);
    bassBoostBtn.onClick = [this]
    {
        graph.applyPreset (1);
    };

    airShineBtn.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    airShineBtn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlueprint);
    addAndMakeVisible (airShineBtn);
    airShineBtn.onClick = [this]
    {
        graph.applyPreset (2);
    };

    // 3. Readout Label Banner
    readoutLabel.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    readoutLabel.setColour (juce::Label::textColourId, PaperTheme::C::inkBlack);
    readoutLabel.setJustificationType (juce::Justification::centred);
    readoutLabel.setText ("DRAG NODES TO SHAPE EQ  •  SCROLL WHEEL TO ADJUST Q  •  DOUBLE-CLICK TO ZERO", juce::dontSendNotification);
    addAndMakeVisible (readoutLabel);

    graph.onBandChanged = [this] (int, const juce::String& text)
    {
        readoutLabel.setText (text, juce::dontSendNotification);
    };

    updateToggles();
}

void EQModuleView::updateToggles()
{
    bool lcOn = graph.getParamValue ("eq_lowcut_enable") > 0.5f;
    lowCutBtn.setToggleState (lcOn, juce::dontSendNotification);
    lowCutBtn.setButtonText (lcOn ? "HPF: ON" : "HPF: OFF");

    bool hcOn = graph.getParamValue ("eq_highcut_enable") > 0.5f;
    highCutBtn.setToggleState (hcOn, juce::dontSendNotification);
    highCutBtn.setButtonText (hcOn ? "LPF: ON" : "LPF: OFF");
}

void EQModuleView::paint (juce::Graphics& g)
{
    juce::ignoreUnused (g);
}

void EQModuleView::resized()
{
    auto bounds = getLocalBounds().reduced (6);

    // Graph occupies almost the entire card area
    int optH = 34;
    graph.setBounds (bounds.removeFromTop (bounds.getHeight() - optH));
    bounds.removeFromTop (6);

    // Bottom options bar
    auto bar = bounds;

    int btnW = 68;
    lowCutBtn.setBounds (bar.removeFromLeft (btnW));
    bar.removeFromLeft (6);
    highCutBtn.setBounds (bar.removeFromLeft (btnW));
    bar.removeFromLeft (6);
    fftToggleBtn.setBounds (bar.removeFromLeft (btnW));
    bar.removeFromLeft (10);

    airShineBtn.setBounds (bar.removeFromRight (56));
    bar.removeFromRight (6);
    bassBoostBtn.setBounds (bar.removeFromRight (64));
    bar.removeFromRight (6);
    flatBtn.setBounds (bar.removeFromRight (76));
    bar.removeFromRight (10);

    // Central readout chip
    readoutLabel.setBounds (bar);
}

```

---

## Source/UI/EQModuleView.h
<a id='sourceuieqmoduleviewh'></a>

```cpp
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/MasteringEQ.h"
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"
#include <vector>

struct EQBandDefinition
{
    int index;
    juce::String name;
    juce::Colour color;
    juce::String freqParamId;
    juce::String gainParamId;
    juce::String qParamId;
    juce::String enableParamId;
    float minFreq;
    float maxFreq;
    float minGain;
    float maxGain;
    float minQ;
    float maxQ;
};

class InteractiveEQGraph : public juce::Component, public juce::Timer
{
public:
    InteractiveEQGraph (juce::AudioProcessorValueTreeState& state, MasteringEQ& eqProcessor, ModuleMeters& metersRef);
    ~InteractiveEQGraph() override;

    void paint (juce::Graphics& g) override;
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

    std::function<void(int bandIndex, const juce::String& text)> onBandChanged;

    void resetAllGains();
    void applyPreset (int presetId);
    void toggleBandEnable (int bandIdx);

    void setFftEnabled (bool enabled) { showFft = enabled; repaint(); }
    bool isFftEnabled() const { return showFft; }

    float getParamValue (const juce::String& paramId) const;
    void setParamValue (const juce::String& paramId, float value);

private:
    juce::AudioProcessorValueTreeState& apvts;
    MasteringEQ& eq;
    ModuleMeters& meters;

    SpectrumProcessor spectrumProcessor;
    bool showFft = true;

    std::vector<EQBandDefinition> bands;
    int hoveredBandIndex = -1;
    int selectedBandIndex = 2; // Mid peak selected by default
    bool isDragging = false;
    float qHighlightEnergy = 0.0f;

    float freqToX (float freq, const juce::Rectangle<float>& bounds) const;
    float xToFreq (float x, const juce::Rectangle<float>& bounds) const;
    float gainToY (float gainDb, const juce::Rectangle<float>& bounds) const;
    float yToGain (float y, const juce::Rectangle<float>& bounds) const;

    juce::Point<float> getNodePosition (int bandIdx, const juce::Rectangle<float>& bounds) const;

    void notifyBandInfo (int bandIdx);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InteractiveEQGraph)
};

class EQModuleView : public juce::Component
{
public:
    EQModuleView (juce::AudioProcessorValueTreeState& apvts, MasteringEQ& eq, ModuleMeters& metersRef);
    ~EQModuleView() override = default;

    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    InteractiveEQGraph graph;

    // Bottom options bar controls
    juce::TextButton lowCutBtn    { "HPF: ON" };
    juce::TextButton highCutBtn   { "LPF: OFF" };
    juce::TextButton fftToggleBtn { "FFT: ON" };
    juce::TextButton flatBtn      { "RESET FLAT" };
    juce::TextButton bassBoostBtn { "BASS +" };
    juce::TextButton airShineBtn  { "AIR +" };
    juce::Label readoutLabel;

    void updateToggles();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EQModuleView)
};

```

---

## Source/UI/LimiterView.cpp
<a id='sourceuilimiterviewcpp'></a>

```cpp
#include "LimiterView.h"
#include <cmath>

// -----------------------------------------------------------------------------
// ScrollingLimiterScope
// -----------------------------------------------------------------------------
ScrollingLimiterScope::ScrollingLimiterScope()
    : peakHistory (bufferSize, -60.0f),
      grHistory (bufferSize, 0.0f)
{
}

void ScrollingLimiterScope::pushSample (float peakDb, float grDb, float ceilingDb)
{
    peakHistory[static_cast<size_t> (writeIndex)] = peakDb;
    grHistory[static_cast<size_t> (writeIndex)] = grDb;
    currentCeiling = ceilingDb;

    writeIndex = (writeIndex + 1) % bufferSize;
    repaint();
}

void ScrollingLimiterScope::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (4.0f);

    // Dark screen
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (bounds, 4.0f);
    CustomLookAndFeel::drawSketchRect (g, bounds, 4.0f, PaperTheme::C::inkBorder, 1.2f);

    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText ("REAL-TIME PEAK & GAIN REDUCTION TIMELINE", bounds.getX() + 8.0f, bounds.getY() + 4.0f, bounds.getWidth() - 16.0f, 14.0f, juce::Justification::centredLeft);

    float topY = bounds.getY() + 20.0f;
    float botY = bounds.getBottom() - 10.0f;
    float heightSpan = botY - topY;

    // dB grid mapping: 0 dB at topY, -24 dB at botY
    auto dbToY = [&] (float db) -> float
    {
        float norm = (db - (-24.0f)) / 24.0f;
        norm = juce::jlimit (0.0f, 1.0f, norm);
        return botY - norm * heightSpan;
    };

    // Horizontal grid lines: 0 dB, -3 dB, -6 dB, -12 dB, -18 dB
    const float gridDbs[] = { 0.0f, -3.0f, -6.0f, -12.0f, -18.0f, -24.0f };
    for (float db : gridDbs)
    {
        float y = dbToY (db);
        g.setColour (PaperTheme::C::inkGridMajor);
        g.drawHorizontalLine (static_cast<int> (y), bounds.getX() + 28.0f, bounds.getRight() - 6.0f);

        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (juce::FontOptions (7.5f, juce::Font::plain));
        g.drawText (juce::String (static_cast<int> (db)), bounds.getX() + 4.0f, y - 5.0f, 22.0f, 10.0f, juce::Justification::centredRight);
    }

    // Ceiling reference line (Dotted Blueprint line)
    float ceilY = dbToY (currentCeiling);
    g.setColour (PaperTheme::C::inkBlueprint);
    float ceilDashes[] = { 4.0f, 3.0f };
    juce::Line<float> ceilLine (bounds.getX() + 28.0f, ceilY, bounds.getRight() - 6.0f, ceilY);
    g.drawDashedLine (ceilLine, ceilDashes, 2, 1.2f);

    float scopeX = bounds.getX() + 30.0f;
    float scopeW = bounds.getRight() - scopeX - 6.0f;
    float dx = scopeW / static_cast<float> (bufferSize - 1);

    // 1. Draw Downward Gain Reduction Shading
    juce::Path grPath;
    bool hasGr = false;

    for (int i = 0; i < bufferSize; ++i)
    {
        int readIdx = (writeIndex + i) % bufferSize;
        float gr = grHistory[static_cast<size_t> (readIdx)];
        float x = scopeX + i * dx;
        float y = dbToY (currentCeiling - gr);

        if (gr > 0.05f) hasGr = true;

        if (i == 0)
        {
            grPath.startNewSubPath (x, ceilY);
            grPath.lineTo (x, y);
        }
        else
        {
            grPath.lineTo (x, y);
        }
    }
    grPath.lineTo (scopeX + (bufferSize - 1) * dx, ceilY);
    grPath.closeSubPath();

    if (hasGr)
    {
        g.setColour (PaperTheme::C::inkTerracotta.withAlpha (0.35f));
        g.fillPath (grPath);
        g.setColour (PaperTheme::C::inkTerracotta);
        g.strokePath (grPath, juce::PathStrokeType (1.2f));
    }

    // 2. Draw Peak Waveform Silhouette
    juce::Path peakPath;
    for (int i = 0; i < bufferSize; ++i)
    {
        int readIdx = (writeIndex + i) % bufferSize;
        float peak = peakHistory[static_cast<size_t> (readIdx)];
        float x = scopeX + i * dx;
        float y = dbToY (peak);

        if (i == 0)
            peakPath.startNewSubPath (x, y);
        else
            peakPath.lineTo (x, y);
    }

    g.setColour (PaperTheme::C::inkForest.withAlpha (0.4f));
    g.strokePath (peakPath, juce::PathStrokeType (2.5f));
    g.setColour (PaperTheme::C::inkForest);
    g.strokePath (peakPath, juce::PathStrokeType (1.2f));
}

// -----------------------------------------------------------------------------
// LimiterView
// -----------------------------------------------------------------------------
LimiterView::LimiterView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef)
    : meters (metersRef)
{
    addAndMakeVisible (scope);

    threshSlider.setName ("Drive");
    threshSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    threshSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    threshSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkTerracotta);
    addAndMakeVisible (threshSlider);
    threshAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "lim_thresh", threshSlider);

    ceilingSlider.setName ("Ceil");
    ceilingSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    ceilingSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    ceilingSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkBlueprint);
    addAndMakeVisible (ceilingSlider);
    ceilingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "lim_ceiling", ceilingSlider);

    releaseSlider.setName ("Rel");
    releaseSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    releaseSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    releaseSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkAmber);
    addAndMakeVisible (releaseSlider);
    releaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "lim_release", releaseSlider);

    fastLookaheadToggle.setColour (juce::ToggleButton::textColourId, PaperTheme::C::inkBlack);
    addAndMakeVisible (fastLookaheadToggle);
    fastAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        apvts, "lim_fast", fastLookaheadToggle);

    startTimerHz (30);
}

LimiterView::~LimiterView()
{
    stopTimer();
}

void LimiterView::timerCallback()
{
    currentGrDb = meters.limiterGR.load();
    if (currentGrDb > maxGrDb)
        maxGrDb = currentGrDb;
    else
        maxGrDb *= 0.96f; // slow decay

    currentOutPeak = std::max (meters.outputPeakL.load(), meters.outputPeakR.load());
    float peakDb = (currentOutPeak > 0.0001f) ? juce::Decibels::gainToDecibels (currentOutPeak) : -60.0f;
    float ceilingDb = static_cast<float> (ceilingSlider.getValue());

    scope.pushSample (peakDb, currentGrDb, ceilingDb);
    repaint();
}

juce::Rectangle<float> LimiterView::getScopeBounds() const
{
    auto b = getLocalBounds().toFloat().reduced (12.0f, 6.0f);
    float scopeH = std::min (b.getHeight() * 0.54f, 210.0f);
    float scopeW = b.getWidth() - 160.0f;
    return juce::Rectangle<float> (b.getX(), b.getY(), scopeW, scopeH);
}

juce::Rectangle<float> LimiterView::getMetersBounds() const
{
    auto sc = getScopeBounds();
    auto b = getLocalBounds().toFloat().reduced (12.0f, 6.0f);
    float meterX = sc.getRight() + 12.0f;
    float meterW = b.getRight() - meterX;
    return juce::Rectangle<float> (meterX, b.getY(), meterW, sc.getHeight());
}

void LimiterView::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (12.0f, 6.0f);

    // Precision Metering Column on Right
    auto mArea = getMetersBounds();
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (mArea, 4.0f);
    CustomLookAndFeel::drawSketchRect (g, mArea, 4.0f, PaperTheme::C::inkBorder, 1.2f);

    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText ("LEVELS", mArea.getX() + 6.0f, mArea.getY() + 4.0f, mArea.getWidth() - 12.0f, 12.0f, juce::Justification::centred);

    // Dual vertical bars: Output Peak (Left) & Gain Reduction (Right)
    float barTop = mArea.getY() + 20.0f;
    float barH = mArea.getHeight() - 52.0f;
    float barW = 10.0f;
    float bar1X = mArea.getX() + mArea.getWidth() * 0.28f - barW * 0.5f;
    float bar2X = mArea.getX() + mArea.getWidth() * 0.72f - barW * 0.5f;

    juce::Rectangle<float> outBar (bar1X, barTop, barW, barH);
    juce::Rectangle<float> grBar (bar2X, barTop, barW, barH);

    float peakNorm = juce::jlimit (0.0f, 1.0f, (juce::Decibels::gainToDecibels (currentOutPeak) + 40.0f) / 40.0f);
    CustomLookAndFeel::drawSketchMeter (g, outBar, peakNorm, false, PaperTheme::C::inkForest);

    float grNorm = juce::jlimit (0.0f, 1.0f, currentGrDb / 14.0f);
    CustomLookAndFeel::drawSketchMeter (g, grBar, grNorm, true, PaperTheme::C::inkTerracotta);

    // Labels under bars
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (7.5f, juce::Font::bold));
    g.drawText ("OUT", bar1X - 6.0f, barTop + barH + 2.0f, barW + 12.0f, 10.0f, juce::Justification::centred);
    g.drawText ("GR", bar2X - 6.0f, barTop + barH + 2.0f, barW + 12.0f, 10.0f, juce::Justification::centred);

    // Numerical readout box at bottom of meter column
    juce::Rectangle<float> readBox (mArea.getX() + 6.0f, mArea.getBottom() - 18.0f, mArea.getWidth() - 12.0f, 14.0f);
    g.setColour (PaperTheme::C::paperCard);
    g.fillRoundedRectangle (readBox, 2.0f);
    g.setColour (PaperTheme::C::inkTerracotta);
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    juce::String grText = "-" + juce::String (maxGrDb, 1) + " dB GR";
    g.drawText (grText, readBox, juce::Justification::centred);

    // Bottom Console Bay Frame
    auto botArea = bounds;
    botArea.removeFromTop (getScopeBounds().getHeight() + 10.0f);

    g.setColour (PaperTheme::C::paperCard.withAlpha (0.85f));
    g.fillRoundedRectangle (botArea, 5.0f);
    CustomLookAndFeel::drawSketchRect (g, botArea, 5.0f, PaperTheme::C::inkBorder.withAlpha (0.6f), 1.0f);
}

void LimiterView::resized()
{
    auto bounds = getLocalBounds().reduced (12, 6);

    auto sc = getScopeBounds().toNearestInt();
    scope.setBounds (sc);

    bounds.removeFromTop (sc.getHeight() + 10);

    // Bottom Controls Bay
    auto botArea = bounds.reduced (8, 4);

    // Right side of bottom bay for toggle
    int toggleW = 160;
    fastLookaheadToggle.setBounds (botArea.getRight() - toggleW, botArea.getCentreY() - 12, toggleW, 24);

    auto knobArea = botArea.withTrimmedRight (toggleW + 12);
    int knobW = knobArea.getWidth() / 3;
    int knobH = knobArea.getHeight();

    threshSlider.setBounds (knobArea.getX(), knobArea.getY(), knobW, knobH);
    ceilingSlider.setBounds (knobArea.getX() + knobW, knobArea.getY(), knobW, knobH);
    releaseSlider.setBounds (knobArea.getX() + knobW * 2, knobArea.getY(), knobW, knobH);
}

```

---

## Source/UI/LimiterView.h
<a id='sourceuilimiterviewh'></a>

```cpp
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"
#include <vector>

class ScrollingLimiterScope : public juce::Component
{
public:
    ScrollingLimiterScope();
    ~ScrollingLimiterScope() override = default;

    void pushSample (float peakDb, float grDb, float ceilingDb);
    void paint (juce::Graphics& g) override;

private:
    static constexpr int bufferSize = 180;
    std::vector<float> peakHistory;
    std::vector<float> grHistory;
    float currentCeiling = -0.2f;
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

    juce::Slider threshSlider;
    juce::Slider ceilingSlider;
    juce::Slider releaseSlider;
    juce::ToggleButton fastLookaheadToggle { "Fast Lookahead Mode" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> threshAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ceilingAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> releaseAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> fastAttachment;

    float currentGrDb = 0.0f;
    float maxGrDb = 0.0f;
    float currentOutPeak = 0.0f;

    juce::Rectangle<float> getScopeBounds() const;
    juce::Rectangle<float> getMetersBounds() const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LimiterView)
};

```

---

## Source/UI/ModuleCardComponent.cpp
<a id='sourceuimodulecardcomponentcpp'></a>

```cpp
#include "ModuleCardComponent.h"

ModuleCardComponent::ModuleCardComponent (const juce::String& moduleTitle,
                                          juce::Colour moduleAccentColour,
                                          bool hasIn,
                                          bool hasOut)
    : title (moduleTitle),
      accentColour (moduleAccentColour),
      hasInput (hasIn),
      hasOutput (hasOut)
{
    prevButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    prevButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlack);
    addAndMakeVisible (prevButton);
    prevButton.onClick = [this]
    {
        if (onPrevClicked)
            onPrevClicked();
    };

    nextButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    nextButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlack);
    addAndMakeVisible (nextButton);
    nextButton.onClick = [this]
    {
        if (onNextClicked)
            onNextClicked();
    };

        bypassButton.setButtonText ("ON");
    bypassButton.setClickingTogglesState (true);
    bypassButton.setToggleState (false, juce::dontSendNotification); // false = not bypassed (ON)
    bypassButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    bypassButton.setColour (juce::TextButton::buttonOnColourId, PaperTheme::C::paperButtonOn);
    bypassButton.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkTerracotta);
    bypassButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkForest);
    addAndMakeVisible (bypassButton);

    bypassButton.onClick = [this]
    {
        // Toggle state true == parameter is bypassed
        setBypassed (bypassButton.getToggleState());
    };
}

void ModuleCardComponent::setBypassed (bool isBypassed)
{
    bypassed = isBypassed;
    bypassButton.setToggleState (bypassed, juce::dontSendNotification);
    bypassButton.setButtonText (bypassed ? "BYPASS" : "ON");
    repaint();
}

void ModuleCardComponent::setContentComponent (juce::Component* content)
{
    if (contentComponent != nullptr)
        removeChildComponent (contentComponent);

    contentComponent = content;
    if (contentComponent != nullptr)
    {
        addAndMakeVisible (contentComponent);
        resized();
    }
}

juce::Point<float> ModuleCardComponent::getInputJackPosition() const
{
    return getBounds().toFloat().getTopLeft() + inJackPos;
}

juce::Point<float> ModuleCardComponent::getOutputJackPosition() const
{
    return getBounds().toFloat().getTopLeft() + outJackPos;
}

void ModuleCardComponent::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Hand-drawn Paper Card
    CustomLookAndFeel::drawSketchCard (g, bounds, accentColour, title, bypassed);

    // Ports omitted for clean UI border
}

void ModuleCardComponent::resized()
{
    auto bounds = getLocalBounds();
    auto headerH = 28;

    // Header controls:
    // Left: [ ◀ ]
    // Right: [ ON ] [ ▶ ]
    prevButton.setBounds (6, 4, 26, 20);
    nextButton.setBounds (bounds.getWidth() - 32, 4, 26, 20);
    bypassButton.setBounds (nextButton.getX() - 56, 4, 50, 20);

    inJackPos = juce::Point<float> (0.0f, static_cast<float> (bounds.getHeight() * 0.5f));
    outJackPos = juce::Point<float> (static_cast<float> (bounds.getWidth()), static_cast<float> (bounds.getHeight() * 0.5f));

    if (contentComponent != nullptr)
    {
        contentComponent->setBounds (8, headerH + 4, bounds.getWidth() - 16, bounds.getHeight() - headerH - 8);
    }
}

```

---

## Source/UI/ModuleCardComponent.h
<a id='sourceuimodulecardcomponenth'></a>

```cpp
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "CustomLookAndFeel.h"
#include <functional>

class ModuleCardComponent : public juce::Component
{
public:
    ModuleCardComponent (const juce::String& moduleTitle,
                         juce::Colour moduleAccentColour,
                         bool hasInputJack = true,
                         bool hasOutputJack = true);
    ~ModuleCardComponent() override = default;

    void paint (juce::Graphics& g) override;
    void resized() override;

    void setBypassed (bool isBypassed);
    bool isBypassed() const { return bypassed; }

    juce::Point<float> getInputJackPosition() const;
    juce::Point<float> getOutputJackPosition() const;

    juce::Button& getBypassButton() { return bypassButton; }

    const juce::String& getTitle() const { return title; }
    juce::Colour getAccentColour() const { return accentColour; }

    void setContentComponent (juce::Component* content);

    std::function<void()> onPrevClicked;
    std::function<void()> onNextClicked;

private:
    juce::String title;
    juce::Colour accentColour;
    bool hasInput = true;
    bool hasOutput = true;
    bool bypassed = false;

    juce::TextButton prevButton { "◀" };
    juce::TextButton nextButton { "▶" };
    juce::TextButton bypassButton;
    juce::Component* contentComponent = nullptr;

    juce::Point<float> inJackPos;
    juce::Point<float> outJackPos;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ModuleCardComponent)
};

```

---

## Source/UI/MultibandCompView.cpp
<a id='sourceuimultibandcompviewcpp'></a>

```cpp
#include "MultibandCompView.h"
#include "CustomLookAndFeel.h"
#include <cmath>

// -----------------------------------------------------------------------------
// CrossoverSpectrumComponent
// -----------------------------------------------------------------------------
float CrossoverSpectrumComponent::freqToX (float freq, const juce::Rectangle<float>& bounds) const
{
    float minF = 20.0f;
    float maxF = 20000.0f;
    float norm = std::log10 (juce::jlimit (minF, maxF, freq) / minF) / std::log10 (maxF / minF);
    return bounds.getX() + norm * bounds.getWidth();
}

void CrossoverSpectrumComponent::updateData (float lowMidFreq, float midHighFreq, float lowGr, float midGr, float highGr)
{
    xover1 = lowMidFreq;
    xover2 = midHighFreq;
    grLow = lowGr;
    grMid = midGr;
    grHigh = highGr;
    repaint();
}

void CrossoverSpectrumComponent::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (4.0f);

    // Dark paper screen container
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (bounds, 4.0f);
    CustomLookAndFeel::drawSketchRect (g, bounds, 4.0f, PaperTheme::C::inkBorder, 1.2f);

    float split1X = freqToX (xover1, bounds);
    float split2X = freqToX (xover2, bounds);

    // 1. Shaded Band Regions
    // Low Band
    juce::Rectangle<float> lowRect (bounds.getX(), bounds.getY(), split1X - bounds.getX(), bounds.getHeight());
    g.setColour (PaperTheme::C::inkAmber.withAlpha (0.16f));
    g.fillRoundedRectangle (lowRect, 3.0f);

    // Mid Band
    juce::Rectangle<float> midRect (split1X, bounds.getY(), split2X - split1X, bounds.getHeight());
    g.setColour (PaperTheme::C::inkBlueprint.withAlpha (0.14f));
    g.fillRoundedRectangle (midRect, 3.0f);

    // High Band
    juce::Rectangle<float> highRect (split2X, bounds.getY(), bounds.getRight() - split2X, bounds.getHeight());
    g.setColour (PaperTheme::C::inkTerracotta.withAlpha (0.16f));
    g.fillRoundedRectangle (highRect, 3.0f);

    // 2. Frequency Grid Lines & Labels
    const float freqs[] = { 50.0f, 100.0f, 200.0f, 500.0f, 1000.0f, 2000.0f, 5000.0f, 10000.0f };
    const char* freqNames[] = { "50", "100", "200", "500", "1k", "2k", "5k", "10k" };

    g.setFont (juce::FontOptions (7.5f, juce::Font::plain));
    for (int i = 0; i < 8; ++i)
    {
        float fx = freqToX (freqs[i], bounds);
        g.setColour (PaperTheme::C::inkGridMajor);
        g.drawVerticalLine (static_cast<int> (fx), bounds.getY() + 14.0f, bounds.getBottom() - 14.0f);

        g.setColour (PaperTheme::C::inkMuted.withAlpha (0.7f));
        g.drawText (freqNames[i], fx - 14.0f, bounds.getBottom() - 14.0f, 28.0f, 12.0f, juce::Justification::centred);
    }

    // 3. Crossover Split Lines & Frequency Tags
    auto drawSplitLine = [&] (float sx, float freq, juce::Colour col)
    {
        g.setColour (col);
        g.drawLine (sx, bounds.getY() + 4.0f, sx, bounds.getBottom() - 4.0f, 1.8f);

        // Flag pill
        juce::String tag = (freq >= 1000.0f) ? (juce::String (freq / 1000.0f, 1) + "k") : juce::String (static_cast<int> (freq));
        tag += " Hz";
        juce::Rectangle<float> flag (sx - 26.0f, bounds.getY() + 3.0f, 52.0f, 13.0f);
        g.setColour (PaperTheme::C::paperCard);
        g.fillRoundedRectangle (flag, 2.0f);
        g.setColour (col);
        g.drawRoundedRectangle (flag, 2.0f, 1.0f);
        g.setFont (juce::FontOptions (7.5f, juce::Font::bold));
        g.drawText (tag, flag, juce::Justification::centred);
    };

    drawSplitLine (split1X, xover1, PaperTheme::C::inkAmber);
    drawSplitLine (split2X, xover2, PaperTheme::C::inkTerracotta);

    // 4. Band Name & Dynamic GR readout in each zone
    auto drawBandStatus = [&] (const juce::Rectangle<float>& zone, const juce::String& name, float gr, juce::Colour col)
    {
        g.setColour (col);
        g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
        g.drawText (name, zone.getX() + 6.0f, zone.getCentreY() - 12.0f, zone.getWidth() - 12.0f, 14.0f, juce::Justification::centred);

        if (gr > 0.1f)
        {
            g.setColour (PaperTheme::C::inkTerracotta);
            g.setFont (juce::FontOptions (8.0f, juce::Font::bold));
            g.drawText ("-" + juce::String (gr, 1) + " dB", zone.getX() + 6.0f, zone.getCentreY() + 3.0f, zone.getWidth() - 12.0f, 12.0f, juce::Justification::centred);
        }
    };

    drawBandStatus (lowRect, "LOW BAND", grLow, PaperTheme::C::inkAmber);
    drawBandStatus (midRect, "MID BAND", grMid, PaperTheme::C::inkBlueprint);
    drawBandStatus (highRect, "HIGH BAND", grHigh, PaperTheme::C::inkTerracotta);
}

// -----------------------------------------------------------------------------
// BandStripComponent
// -----------------------------------------------------------------------------
BandStripComponent::BandStripComponent (const juce::String& bandName,
                                        const juce::String& prefix,
                                        juce::Colour bandColor,
                                        juce::AudioProcessorValueTreeState& apvts)
    : name (bandName), color (bandColor)
{
    setupKnob (threshSlider, prefix + "_thresh", "THR", apvts);
    setupKnob (ratioSlider, prefix + "_ratio", "RAT", apvts);
    setupKnob (attackSlider, prefix + "_attack", "ATK", apvts);
    setupKnob (releaseSlider, prefix + "_release", "REL", apvts);
    setupKnob (makeupSlider, prefix + "_makeup", "GAIN", apvts);

    soloBtn.setClickingTogglesState (true);
    soloBtn.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    soloBtn.setColour (juce::TextButton::buttonOnColourId, PaperTheme::C::paperButtonOn);
    soloBtn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkAmber);
    soloBtn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
    addAndMakeVisible (soloBtn);
    buttonAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        apvts, prefix + "_solo", soloBtn));

    muteBtn.setClickingTogglesState (true);
    muteBtn.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    muteBtn.setColour (juce::TextButton::buttonOnColourId, PaperTheme::C::paperButtonOn);
    muteBtn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkTerracotta);
    muteBtn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
    addAndMakeVisible (muteBtn);
    buttonAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        apvts, prefix + "_mute", muteBtn));

    bypassBtn.setClickingTogglesState (true);
    bypassBtn.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    bypassBtn.setColour (juce::TextButton::buttonOnColourId, PaperTheme::C::paperButtonOn);
    bypassBtn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkBlack);
    bypassBtn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
    addAndMakeVisible (bypassBtn);
    buttonAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        apvts, prefix + "_bypass", bypassBtn));
}

void BandStripComponent::setupKnob (juce::Slider& slider, const juce::String& paramId, const juce::String& knobName, juce::AudioProcessorValueTreeState& apvts)
{
    slider.setName (knobName);
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    slider.setColour (juce::Slider::rotarySliderFillColourId, color);
    addAndMakeVisible (slider);

    sliderAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, paramId, slider));
}

void BandStripComponent::setGainReduction (float grDb)
{
    currentGrDb = grDb;
    repaint();
}

void BandStripComponent::setFreqRangeText (const juce::String& text)
{
    if (freqRange != text)
    {
        freqRange = text;
        repaint();
    }
}

void BandStripComponent::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Strip background
    g.setColour (PaperTheme::C::paperCard);
    g.fillRoundedRectangle (bounds, 5.0f);
    CustomLookAndFeel::drawSketchRect (g, bounds, 5.0f, PaperTheme::C::inkBorder, 1.2f);

    // Header stamp
    auto header = bounds.removeFromTop (24.0f);
    g.setColour (color.withAlpha (0.18f));
    g.fillRoundedRectangle (header.reduced (1.0f), 4.0f);
    g.setColour (color);
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText (name, header.getX() + 8.0f, header.getY(), 50.0f, header.getHeight(), juce::Justification::centredLeft);

    // Frequency bounds in header
    if (freqRange.isNotEmpty())
    {
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (juce::FontOptions (8.0f, juce::Font::bold));
        g.drawText (freqRange, header.getX() + 55.0f, header.getY(), header.getWidth() - 60.0f, header.getHeight(), juce::Justification::centredLeft);
    }

    // Gain Reduction Meter on the far left edge of the strip body
    float meterX = bounds.getX() + 8.0f;
    float meterY = bounds.getY() + 30.0f;
    float meterW = 7.0f;
    float meterH = bounds.getHeight() - 40.0f;
    juce::Rectangle<float> meterBar (meterX, meterY, meterW, meterH);

    float grNorm = juce::jlimit (0.0f, 1.0f, currentGrDb / 18.0f);
    CustomLookAndFeel::drawSketchMeter (g, meterBar, grNorm, true, PaperTheme::C::inkTerracotta);

    // GR Label
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (7.5f, juce::Font::bold));
    g.drawText ("GR", meterX - 4.0f, meterY - 12.0f, meterW + 8.0f, 10.0f, juce::Justification::centred);
}

void BandStripComponent::resized()
{
    auto bounds = getLocalBounds().reduced (6);
    bounds.removeFromTop (26); // header

    // Top action buttons: Solo, Mute, Bypass
    auto btnArea = bounds.removeFromTop (20);
    btnArea.removeFromLeft (20); // space for GR meter
    int btnW = (btnArea.getWidth() - 8) / 3;
    soloBtn.setBounds (btnArea.getX(), btnArea.getY(), btnW, 20);
    muteBtn.setBounds (btnArea.getX() + btnW + 4, btnArea.getY(), btnW, 20);
    bypassBtn.setBounds (btnArea.getX() + (btnW + 4) * 2, btnArea.getY(), btnW, 20);

    bounds.removeFromTop (6);
    bounds.removeFromLeft (20); // space for GR meter

    // 2x3 Grid layout for knobs:
    // Row 1: THR, RAT
    // Row 2: ATK, REL
    // Row 3: GAIN (Makeup, centered)
    int rowH = bounds.getHeight() / 3;
    int colW = bounds.getWidth() / 2;

    threshSlider.setBounds (bounds.getX(), bounds.getY(), colW, rowH);
    ratioSlider.setBounds (bounds.getX() + colW, bounds.getY(), colW, rowH);

    attackSlider.setBounds (bounds.getX(), bounds.getY() + rowH, colW, rowH);
    releaseSlider.setBounds (bounds.getX() + colW, bounds.getY() + rowH, colW, rowH);

    makeupSlider.setBounds (bounds.getX() + colW / 2, bounds.getY() + rowH * 2, colW, rowH);
}

// -----------------------------------------------------------------------------
// MultibandCompView
// -----------------------------------------------------------------------------
MultibandCompView::MultibandCompView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef)
    : meters (metersRef),
      lowStrip ("LOW", "mb_low", PaperTheme::C::inkAmber, apvts),
      midStrip ("MID", "mb_mid", PaperTheme::C::inkBlueprint, apvts),
      highStrip ("HIGH", "mb_high", PaperTheme::C::inkTerracotta, apvts)
{
    addAndMakeVisible (spectrumVisualizer);
    addAndMakeVisible (lowStrip);
    addAndMakeVisible (midStrip);
    addAndMakeVisible (highStrip);

    xoverLowMidSlider.setName ("Low Split");
    xoverLowMidSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    xoverLowMidSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    xoverLowMidSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkAmber);
    addAndMakeVisible (xoverLowMidSlider);
    xover1Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "mb_crossover_lowmid", xoverLowMidSlider);

    xoverMidHighSlider.setName ("High Split");
    xoverMidHighSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    xoverMidHighSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    xoverMidHighSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkTerracotta);
    addAndMakeVisible (xoverMidHighSlider);
    xover2Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "mb_crossover_midhigh", xoverMidHighSlider);

    startTimerHz (30);
}

MultibandCompView::~MultibandCompView()
{
    stopTimer();
}

void MultibandCompView::timerCallback()
{
    float lowGr = meters.compLowGR.load();
    float midGr = meters.compMidGR.load();
    float highGr = meters.compHighGR.load();

    float f1 = static_cast<float> (xoverLowMidSlider.getValue());
    float f2 = static_cast<float> (xoverMidHighSlider.getValue());

    spectrumVisualizer.updateData (f1, f2, lowGr, midGr, highGr);

    lowStrip.setGainReduction (lowGr);
    midStrip.setGainReduction (midGr);
    highStrip.setGainReduction (highGr);

    // Update frequency bounds strings
    lowStrip.setFreqRangeText ("20 - " + juce::String (static_cast<int> (f1)) + " Hz");
    midStrip.setFreqRangeText (juce::String (static_cast<int> (f1)) + " - " + juce::String (static_cast<int> (f2)) + " Hz");
    highStrip.setFreqRangeText (juce::String (static_cast<int> (f2)) + " - 20k Hz");
}

void MultibandCompView::paint (juce::Graphics& g)
{
    juce::ignoreUnused (g);
}

void MultibandCompView::resized()
{
    auto bounds = getLocalBounds().reduced (8, 4);

    // Top Section: Crossover Spectrum Visualizer + Split Knobs
    int topH = juce::jlimit (76, 96, static_cast<int> (bounds.getHeight() * 0.24f));
    auto topArea = bounds.removeFromTop (topH);

    int knobAreaW = 140;
    int specW = topArea.getWidth() - knobAreaW - 10;

    spectrumVisualizer.setBounds (topArea.getX(), topArea.getY(), specW, topArea.getHeight());

    int kX = topArea.getX() + specW + 10;
    int kHalfW = knobAreaW / 2;
    xoverLowMidSlider.setBounds (kX, topArea.getY(), kHalfW, topArea.getHeight());
    xoverMidHighSlider.setBounds (kX + kHalfW, topArea.getY(), kHalfW, topArea.getHeight());

    bounds.removeFromTop (8);

    // Bottom Section: 3 Balanced Channel Strips
    int stripW = (bounds.getWidth() - 16) / 3;
    lowStrip.setBounds (bounds.getX(), bounds.getY(), stripW, bounds.getHeight());
    midStrip.setBounds (bounds.getX() + stripW + 8, bounds.getY(), stripW, bounds.getHeight());
    highStrip.setBounds (bounds.getX() + (stripW + 8) * 2, bounds.getY(), stripW, bounds.getHeight());
}

```

---

## Source/UI/MultibandCompView.h
<a id='sourceuimultibandcompviewh'></a>

```cpp
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"
#include <vector>

class CrossoverSpectrumComponent : public juce::Component
{
public:
    CrossoverSpectrumComponent() = default;
    ~CrossoverSpectrumComponent() override = default;

    void updateData (float lowMidFreq, float midHighFreq, float lowGr, float midGr, float highGr);
    void paint (juce::Graphics& g) override;

private:
    float xover1 = 160.0f;
    float xover2 = 2500.0f;
    float grLow = 0.0f;
    float grMid = 0.0f;
    float grHigh = 0.0f;

    float freqToX (float freq, const juce::Rectangle<float>& bounds) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CrossoverSpectrumComponent)
};

class BandStripComponent : public juce::Component
{
public:
    BandStripComponent (const juce::String& bandName,
                        const juce::String& prefix,
                        juce::Colour bandColor,
                        juce::AudioProcessorValueTreeState& apvts);
    ~BandStripComponent() override = default;

    void setGainReduction (float grDb);
    void setFreqRangeText (const juce::String& text);

    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    juce::String name;
    juce::Colour color;
    float currentGrDb = 0.0f;
    juce::String freqRange = "";

    juce::Slider threshSlider;
    juce::Slider ratioSlider;
    juce::Slider attackSlider;
    juce::Slider releaseSlider;
    juce::Slider makeupSlider;

    juce::TextButton soloBtn { "S" };
    juce::TextButton muteBtn { "M" };
    juce::TextButton bypassBtn { "BP" };

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAttachments;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAttachments;

    void setupKnob (juce::Slider& slider, const juce::String& paramId, const juce::String& knobName, juce::AudioProcessorValueTreeState& apvts);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BandStripComponent)
};

class MultibandCompView : public juce::Component, public juce::Timer
{
public:
    MultibandCompView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef);
    ~MultibandCompView() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

private:
    ModuleMeters& meters;

    CrossoverSpectrumComponent spectrumVisualizer;

    juce::Slider xoverLowMidSlider;
    juce::Slider xoverMidHighSlider;

    BandStripComponent lowStrip;
    BandStripComponent midStrip;
    BandStripComponent highStrip;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> xover1Attachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> xover2Attachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MultibandCompView)
};

```

---

## Source/UI/NavWingButton.cpp
<a id='sourceuinavwingbuttoncpp'></a>

```cpp
#include "NavWingButton.h"

NavWingButton::NavWingButton (Direction dir)
    : direction (dir)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void NavWingButton::setTargetModule (int moduleIndex, const juce::String& name, juce::Colour color)
{
    targetIndex = moduleIndex;
    moduleName = name;
    moduleColor = color;
    repaint();
}

void NavWingButton::mouseEnter (const juce::MouseEvent&)
{
    isHovered = true;
    repaint();
}

void NavWingButton::mouseExit (const juce::MouseEvent&)
{
    isHovered = false;
    isDown = false;
    repaint();
}

void NavWingButton::mouseDown (const juce::MouseEvent&)
{
    isDown = true;
    repaint();
}

void NavWingButton::mouseUp (const juce::MouseEvent&)
{
    if (isDown)
    {
        isDown = false;
        repaint();
        if (onClick)
            onClick();
    }
}

juce::Point<float> NavWingButton::getJackPosition() const
{
    auto bounds = getBounds().toFloat();
    if (direction == Left)
    {
        return juce::Point<float> (bounds.getRight(), bounds.getY() + bounds.getHeight() * 0.5f);
    }
    else
    {
        return juce::Point<float> (bounds.getX(), bounds.getY() + bounds.getHeight() * 0.5f);
    }
}

void NavWingButton::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (2.0f);

    // Slim, elegant rounded capsule
    juce::Colour bgCol = isDown ? PaperTheme::C::paperButtonOn
                                : (isHovered ? PaperTheme::C::paperCardAlt : PaperTheme::C::paperCard);
    g.setColour (bgCol);
    g.fillRoundedRectangle (bounds, 8.0f);

    // Fine sketch border
    juce::Colour borderCol = isHovered ? moduleColor : PaperTheme::C::inkBorder.withAlpha (0.7f);
    CustomLookAndFeel::drawSketchRect (g, bounds, 8.0f, borderCol, isHovered ? 1.5f : 1.0f);

    float cx = bounds.getCentreX();

    // 1. Subtle Chevron Arrow
    g.setColour (isHovered ? moduleColor : PaperTheme::C::inkBlack);
    juce::Path chevron;
    float arrowY = bounds.getY() + 18.0f;
    float arrowShift = isHovered ? (direction == Left ? -2.0f : 2.0f) : 0.0f;

    if (direction == Left)
    {
        chevron.startNewSubPath (cx + 4.0f + arrowShift, arrowY - 7.0f);
        chevron.lineTo (cx - 4.0f + arrowShift, arrowY);
        chevron.lineTo (cx + 4.0f + arrowShift, arrowY + 7.0f);
    }
    else
    {
        chevron.startNewSubPath (cx - 4.0f + arrowShift, arrowY - 7.0f);
        chevron.lineTo (cx + 4.0f + arrowShift, arrowY);
        chevron.lineTo (cx - 4.0f + arrowShift, arrowY + 7.0f);
    }
    g.strokePath (chevron, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 2. Direction Label (PREV / NEXT)
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.0f, juce::Font::bold));
    juce::Rectangle<float> lblArea (bounds.getX() + 1.0f, arrowY + 9.0f, bounds.getWidth() - 2.0f, 13.0f);
    g.drawText (direction == Left ? "PREV" : "NEXT", lblArea, juce::Justification::centred);

    // 3. Compact Target Module Stamp (Badge number e.g. "01", "02")
    juce::String badge = moduleName.upToFirstOccurrenceOf (" ", false, false);
    if (badge.isEmpty()) badge = juce::String (targetIndex + 1);

    juce::Rectangle<float> badgeArea (cx - 11.0f, lblArea.getBottom() + 4.0f, 22.0f, 16.0f);
    g.setColour (moduleColor.withAlpha (isHovered ? 0.25f : 0.14f));
    g.fillRoundedRectangle (badgeArea, 3.0f);
    CustomLookAndFeel::drawSketchRect (g, badgeArea, 3.0f, moduleColor.withAlpha (0.6f), 1.0f);

    g.setColour (moduleColor);
    g.setFont (juce::FontOptions (9.0f, juce::Font::bold));
    g.drawText (badge, badgeArea, juce::Justification::centred);

    // 4. Jack Port on the facing edge (where the patch cable plugs in)
    float portY = bounds.getY() + bounds.getHeight() * 0.5f;
    if (direction == Left)
    {
        float portX = getLocalBounds().toFloat().getRight() - 1.0f;
        CustomLookAndFeel::drawSketchPort (g, portX, portY, 8.0f, moduleColor);
    }
    else
    {
        float portX = getLocalBounds().toFloat().getX() + 1.0f;
        CustomLookAndFeel::drawSketchPort (g, portX, portY, 8.0f, moduleColor);
    }
}

```

---

## Source/UI/NavWingButton.h
<a id='sourceuinavwingbuttonh'></a>

```cpp
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "CustomLookAndFeel.h"

class NavWingButton : public juce::Component
{
public:
    enum Direction { Left, Right };

    NavWingButton (Direction dir);
    ~NavWingButton() override = default;

    void setTargetModule (int moduleIndex, const juce::String& name, juce::Colour color);
    
    void paint (juce::Graphics& g) override;
    void mouseEnter (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;

    juce::Point<float> getJackPosition() const;

    std::function<void()> onClick;

private:
    Direction direction;
    int targetIndex = 0;
    juce::String moduleName { "01 EQ" };
    juce::Colour moduleColor { PaperTheme::C::inkTerracotta };
    bool isHovered = false;
    bool isDown = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NavWingButton)
};

```

---

## Source/UI/PatchCableComponent.cpp
<a id='sourceuipatchcablecomponentcpp'></a>

```cpp
#include "PatchCableComponent.h"
#include "CustomLookAndFeel.h"
#include <cmath>

PatchCableComponent::PatchCableComponent()
{
    setInterceptsMouseClicks (false, false);
    startTimerHz (30);
}

PatchCableComponent::~PatchCableComponent()
{
    stopTimer();
}

void PatchCableComponent::clearConnections()
{
    connections.clear();
}

void PatchCableComponent::addConnection (const juce::Point<float>& start, const juce::Point<float>& end, juce::Colour color, float signalLevel, float sag)
{
    CableConnection c;
    c.startPoint = start;
    c.endPoint = end;
    c.cableColour = color;
    c.signalLevel = signalLevel;
    c.sagFactor = sag;

    connections.push_back (c);
}

void PatchCableComponent::setConnection (int index, const juce::Point<float>& start, const juce::Point<float>& end, juce::Colour color, float signalLevel, float sag)
{
    if (index >= 0 && index < static_cast<int> (connections.size()))
    {
        connections[index].startPoint = start;
        connections[index].endPoint = end;
        connections[index].cableColour = color;
        connections[index].signalLevel = signalLevel;
        connections[index].sagFactor = sag;
    }
    else if (index == static_cast<int> (connections.size()))
    {
        addConnection (start, end, color, signalLevel, sag);
    }
}

void PatchCableComponent::setConnectionSignal (int index, float signalLevel)
{
    if (index >= 0 && index < static_cast<int> (connections.size()))
    {
        connections[index].signalLevel = signalLevel;
    }
}

void PatchCableComponent::triggerWobble()
{
    wobbleEnergy = 1.0f;
}

void PatchCableComponent::timerCallback()
{
    animationPhase += 0.035f;
    if (animationPhase > 1.0f)
        animationPhase -= 1.0f;

    if (wobbleEnergy > 0.001f)
    {
        wobblePhase += 0.35f;
        wobbleEnergy *= 0.91f;
    }
    else
    {
        wobbleEnergy = 0.0f;
    }

    repaint();
}

void PatchCableComponent::drawStudioJackPlug (juce::Graphics& g, float x, float y, bool facingRight, juce::Colour col)
{
    float barrelW = 12.0f;
    float barrelH = 8.0f;
    float startX = facingRight ? x : x - barrelW;

    juce::Rectangle<float> barrel (startX, y - barrelH * 0.5f, barrelW, barrelH);

    // Metallic barrel body
    g.setColour (PaperTheme::C::paperCardAlt);
    g.fillRect (barrel);

    // Hand-drawn pencil outline
    g.setColour (PaperTheme::C::inkBorder);
    g.drawRect (barrel, 1.2f);

    // Knurled rings
    g.setColour (PaperTheme::C::inkMuted.withAlpha (0.6f));
    float step = barrelW / 3.0f;
    for (int i = 1; i <= 2; ++i)
    {
        float rx = barrel.getX() + i * step;
        g.drawVerticalLine (static_cast<int> (rx), barrel.getY(), barrel.getBottom());
    }

    // Color ID ring on the boot
    float bootW = 4.0f;
    float bootX = facingRight ? barrel.getX() : barrel.getRight() - bootW;
    juce::Rectangle<float> boot (bootX, barrel.getY(), bootW, barrelH);
    g.setColour (col);
    g.fillRect (boot);
}

void PatchCableComponent::drawSingleCable (juce::Graphics& g, const CableConnection& conn)
{
    auto p1 = conn.startPoint;
    auto p2 = conn.endPoint;

    // Calculate wobble dynamic sag
    float wobbleOffset = 0.0f;
    if (wobbleEnergy > 0.001f)
    {
        wobbleOffset = 22.0f * wobbleEnergy * std::sin (wobblePhase);
    }
    float effectiveSag = conn.sagFactor + wobbleOffset;

    juce::Path cablePath;
    cablePath.startNewSubPath (p1);

    float dx = p2.x - p1.x;
    float dy = p2.y - p1.y;

    if (std::abs (dx) < 1.0f && std::abs (dy) < 1.0f)
        return;

    // Physics catenary droop
    float midX = (p1.x + p2.x) * 0.5f;
    float midY = std::max (p1.y, p2.y) + effectiveSag;
    cablePath.quadraticTo (midX, midY, p2.x, p2.y);

    // 1. Soft Graphite Shadow
    g.setColour (PaperTheme::C::inkMuted.withAlpha (0.16f));
    juce::Path shadowPath = cablePath;
    shadowPath.applyTransform (juce::AffineTransform::translation (2.0f, 3.0f));
    g.strokePath (shadowPath, juce::PathStrokeType (3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 2. Hand-drawn Thread Ink Stroke Outer
    g.setColour (conn.cableColour.withAlpha (0.45f));
    g.strokePath (cablePath, juce::PathStrokeType (3.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 3. Core Cable Wire
    g.setColour (conn.cableColour);
    g.strokePath (cablePath, juce::PathStrokeType (2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 4. Fine Top Specular Highlight
    g.setColour (PaperTheme::C::paperCard.withAlpha (0.35f));
    juce::Path highlightPath = cablePath;
    highlightPath.applyTransform (juce::AffineTransform::translation (0.0f, -0.6f));
    g.strokePath (highlightPath, juce::PathStrokeType (1.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 5. Flowing Signal Ink Pulse (audio reactive)
    float pathLen = cablePath.getLength();
    if (pathLen > 4.0f)
    {
        // Primary Pulse
        float normPhase = animationPhase;
        auto pulsePoint = cablePath.getPointAlongPath (pathLen * normPhase);

        float sig = std::max (conn.signalLevel, 0.2f);
        float pulseR = 3.5f + sig * 3.5f;

        // Glowing Ink Halo
        g.setColour (conn.cableColour.withAlpha (0.45f));
        g.fillEllipse (pulsePoint.x - pulseR, pulsePoint.y - pulseR, pulseR * 2.0f, pulseR * 2.0f);

        // Core Ink Dot
        g.setColour (PaperTheme::C::inkBlack);
        g.fillEllipse (pulsePoint.x - 1.8f, pulsePoint.y - 1.8f, 3.6f, 3.6f);

        // Secondary offset pulse for long cables
        if (pathLen > 80.0f)
        {
            float secondPhase = std::fmod (animationPhase + 0.5f, 1.0f);
            auto p2pt = cablePath.getPointAlongPath (pathLen * secondPhase);
            float r2 = 2.5f + sig * 2.0f;
            g.setColour (conn.cableColour.withAlpha (0.3f));
            g.fillEllipse (p2pt.x - r2, p2pt.y - r2, r2 * 2.0f, r2 * 2.0f);
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.8f));
            g.fillEllipse (p2pt.x - 1.2f, p2pt.y - 1.2f, 2.4f, 2.4f);
        }
    }

    // 6. Plugs and Ports at both ends
    bool isLeftToRight = (p1.x < p2.x);
    drawStudioJackPlug (g, p1.x, p1.y, isLeftToRight, conn.cableColour);
    drawStudioJackPlug (g, p2.x, p2.y, ! isLeftToRight, conn.cableColour);

    CustomLookAndFeel::drawSketchPort (g, p1.x, p1.y, 8.0f, conn.cableColour);
    CustomLookAndFeel::drawSketchPort (g, p2.x, p2.y, 8.0f, conn.cableColour);
}

void PatchCableComponent::paint (juce::Graphics& g)
{
    for (const auto& conn : connections)
    {
        drawSingleCable (g, conn);
    }
}

```

---

## Source/UI/PatchCableComponent.h
<a id='sourceuipatchcablecomponenth'></a>

```cpp
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <vector>

struct CableConnection
{
    juce::Point<float> startPoint;
    juce::Point<float> endPoint;
    juce::Colour cableColour;
    float signalLevel = 0.0f; // 0.0 to 1.0 for dynamic pulse animation
    float sagFactor = 40.0f;
};

class PatchCableComponent : public juce::Component, public juce::Timer
{
public:
    PatchCableComponent();
    ~PatchCableComponent() override;

    void clearConnections();
    void addConnection (const juce::Point<float>& start, const juce::Point<float>& end, juce::Colour color, float signalLevel = 0.0f, float sag = 40.0f);
    void setConnection (int index, const juce::Point<float>& start, const juce::Point<float>& end, juce::Colour color, float signalLevel = 0.0f, float sag = 40.0f);

    void setConnectionSignal (int index, float signalLevel);
    int getConnectionCount() const { return static_cast<int> (connections.size()); }

    void triggerWobble();

    void paint (juce::Graphics& g) override;
    void timerCallback() override;

private:
    std::vector<CableConnection> connections;
    float animationPhase = 0.0f;
    float wobbleEnergy = 0.0f;
    float wobblePhase = 0.0f;

    void drawSingleCable (juce::Graphics& g, const CableConnection& conn);
    void drawStudioJackPlug (juce::Graphics& g, float x, float y, bool facingRight, juce::Colour col);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PatchCableComponent)
};

```

---

## Source/UI/SaturatorView.cpp
<a id='sourceuisaturatorviewcpp'></a>

```cpp
#include "SaturatorView.h"
#include <cmath>

SaturatorView::SaturatorView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef)
    : meters (metersRef),
      state (apvts)
{
    // Mode Proxy ComboBox
    modeSelector.addItem ("Tape", 1);
    modeSelector.addItem ("Tube", 2);
    modeSelector.addItem ("Soft Clip", 3);
    modeSelector.setVisible (false);
    addChildComponent (modeSelector);
    modeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
        apvts, "sat_mode", modeSelector);

    // Segmented Mode Buttons
    auto setupModeBtn = [this] (juce::TextButton& btn, int modeId)
    {
        btn.setClickingTogglesState (false);
        btn.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
        btn.setColour (juce::TextButton::buttonOnColourId, PaperTheme::C::paperButtonOn);
        btn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
        btn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkTerracotta);
        addAndMakeVisible (btn);
        btn.onClick = [this, modeId] { setMode (modeId); };
    };

    setupModeBtn (tapeModeBtn, 1);
    setupModeBtn (tubeModeBtn, 2);
    setupModeBtn (softClipModeBtn, 3);

    // Drive Slider
    driveSlider.setName ("Drive");
    driveSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    driveSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    driveSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkTerracotta);
    addAndMakeVisible (driveSlider);
    driveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "sat_drive", driveSlider);

    // Warmth Slider
    warmthSlider.setName ("Warmth");
    warmthSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    warmthSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    warmthSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkAmber);
    addAndMakeVisible (warmthSlider);
    warmthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "sat_warmth", warmthSlider);

    // Mix Slider
    mixSlider.setName ("Mix");
    mixSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    mixSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    mixSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkBlueprint);
    addAndMakeVisible (mixSlider);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "sat_mix", mixSlider);

    updateModeButtons (modeSelector.getSelectedId());

    modeSelector.onChange = [this]
    {
        updateModeButtons (modeSelector.getSelectedId());
    };

    startTimerHz (30);
}

SaturatorView::~SaturatorView()
{
    stopTimer();
}

void SaturatorView::setMode (int modeId)
{
    modeSelector.setSelectedId (modeId, juce::sendNotificationSync);
    updateModeButtons (modeId);
}

void SaturatorView::updateModeButtons (int selectedId)
{
    tapeModeBtn.setToggleState (selectedId == 1, juce::dontSendNotification);
    tubeModeBtn.setToggleState (selectedId == 2, juce::dontSendNotification);
    softClipModeBtn.setToggleState (selectedId == 3, juce::dontSendNotification);
    repaint();
}

void SaturatorView::timerCallback()
{
    currentDriveActivity = meters.saturatorDriveAmount.load();
    animPhase += 0.08f;
    if (animPhase > juce::MathConstants<float>::twoPi)
        animPhase -= juce::MathConstants<float>::twoPi;

    // Check if mode changed externally
    int currId = modeSelector.getSelectedId();
    if ((currId == 1 && ! tapeModeBtn.getToggleState()) ||
        (currId == 2 && ! tubeModeBtn.getToggleState()) ||
        (currId == 3 && ! softClipModeBtn.getToggleState()))
    {
        updateModeButtons (currId);
    }

    repaint();
}

juce::Rectangle<float> SaturatorView::getTransferScopeBounds() const
{
    auto b = getLocalBounds().toFloat().reduced (12.0f, 6.0f);
    b.removeFromTop (34.0f); // Top mode bar
    float scopeH = std::min (b.getHeight() * 0.52f, 210.0f);
    float scopeW = (b.getWidth() - 14.0f) * 0.55f;
    return juce::Rectangle<float> (b.getX(), b.getY(), scopeW, scopeH);
}

juce::Rectangle<float> SaturatorView::getHarmonicsScopeBounds() const
{
    auto b = getLocalBounds().toFloat().reduced (12.0f, 6.0f);
    b.removeFromTop (34.0f);
    float scopeH = std::min (b.getHeight() * 0.52f, 210.0f);
    float scopeW = (b.getWidth() - 14.0f) * 0.45f;
    float scopeX = b.getX() + (b.getWidth() - 14.0f) * 0.55f + 14.0f;
    return juce::Rectangle<float> (scopeX, b.getY(), scopeW, scopeH);
}

void SaturatorView::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (10.0f, 6.0f);

    // 1. Mode Header Bar Label
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
    g.drawText ("ANALOG HARMONIC TOPOLOGY", bounds.getX() + 4.0f, bounds.getY() + 4.0f, 180.0f, 20.0f, juce::Justification::centredLeft);

    // 2. Transfer Curve Scope
    auto trans = getTransferScopeBounds();
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (trans, 4.0f);
    CustomLookAndFeel::drawSketchRect (g, trans, 4.0f, PaperTheme::C::inkBorder, 1.2f);

    // Header stamp for Scope
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText ("TRANSFER CHARACTERISTIC (S-CURVE)", trans.getX() + 8.0f, trans.getY() + 4.0f, trans.getWidth() - 16.0f, 14.0f, juce::Justification::centredLeft);

    // Grid lines
    g.setColour (PaperTheme::C::inkGridMajor);
    float midX = trans.getCentreX();
    float midY = trans.getCentreY();
    g.drawHorizontalLine (static_cast<int> (midY), trans.getX(), trans.getRight());
    g.drawVerticalLine (static_cast<int> (midX), trans.getY(), trans.getBottom());

    // Linear diagonal reference line
    g.setColour (PaperTheme::C::inkGrid.withAlpha (0.4f));
    g.drawLine (trans.getX() + 10.0f, trans.getBottom() - 10.0f, trans.getRight() - 10.0f, trans.getY() + 10.0f, 1.0f);

    // Transfer curve
    int mode = modeSelector.getSelectedId();
    float driveVal = static_cast<float> (driveSlider.getValue()); // 0 to 12 dB
    float driveGain = 1.0f + (driveVal / 12.0f) * 3.5f + currentDriveActivity * 1.5f;
    float warmthVal = static_cast<float> (warmthSlider.getValue());

    juce::Path curve;
    const int steps = static_cast<int> (trans.getWidth() - 20.0f);
    float startX = trans.getX() + 10.0f;
    float curveSpanY = (trans.getHeight() - 36.0f) * 0.46f;

    for (int i = 0; i <= steps; ++i)
    {
        float normX = (static_cast<float> (i) / static_cast<float> (steps)) * 2.0f - 1.0f;
        float xIn = normX * driveGain;
        float ySat = 0.0f;

        if (mode == 1) // Tape: tanh with mild asymmetry
        {
            float asym = normX * warmthVal * 0.25f;
            ySat = std::tanh (xIn + asym);
        }
        else if (mode == 2) // Tube: second-harmonic warm curve
        {
            float tubeIn = xIn + 0.2f * warmthVal * (xIn * xIn - 1.0f);
            ySat = tubeIn / (1.0f + std::abs (tubeIn));
        }
        else // Soft Clip: cubic soft knee
        {
            if (xIn > 1.5f) ySat = 1.0f;
            else if (xIn < -1.5f) ySat = -1.0f;
            else ySat = (xIn - (xIn * xIn * xIn) / 6.75f) * 0.85f;
            ySat = juce::jlimit (-1.0f, 1.0f, ySat);
        }

        float yOut = midY - ySat * curveSpanY;
        if (i == 0) curve.startNewSubPath (startX + i, yOut);
        else        curve.lineTo (startX + i, yOut);
    }

    g.setColour (PaperTheme::C::inkTerracotta.withAlpha (0.28f));
    g.strokePath (curve, juce::PathStrokeType (3.6f));
    g.setColour (PaperTheme::C::inkTerracotta);
    g.strokePath (curve, juce::PathStrokeType (1.8f));

    // Animated signal point traveling on transfer curve
    float probeInput = std::sin (animPhase) * (0.3f + currentDriveActivity * 0.65f);
    float probeNorm = probeInput * driveGain;
    float probeSat = std::tanh (probeNorm);
    float probePxX = midX + probeInput * (trans.getWidth() - 20.0f) * 0.45f;
    float probePxY = midY - probeSat * curveSpanY;

    g.setColour (PaperTheme::C::inkTerracotta.withAlpha (0.4f));
    g.fillEllipse (probePxX - 6.0f, probePxY - 6.0f, 12.0f, 12.0f);
    g.setColour (PaperTheme::C::inkBlack);
    g.fillEllipse (probePxX - 3.0f, probePxY - 3.0f, 6.0f, 6.0f);

    // 3. Harmonics Spectrum Scope
    auto harm = getHarmonicsScopeBounds();
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (harm, 4.0f);
    CustomLookAndFeel::drawSketchRect (g, harm, 4.0f, PaperTheme::C::inkBorder, 1.2f);

    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText ("THD HARMONIC SPECTRUM GENERATOR", harm.getX() + 8.0f, harm.getY() + 4.0f, harm.getWidth() - 16.0f, 14.0f, juce::Justification::centredLeft);

    // Harmonic Bars: f0, 2f, 3f, 4f, 5f
    const char* harmLabels[] = { "f0 (Fund)", "2f (Tube)", "3f (Tape)", "4f", "5f" };
    float barWeights[5] = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

    float driveFactor = juce::jlimit (0.05f, 1.0f, (driveVal / 12.0f) * 0.8f + currentDriveActivity * 0.5f);
    if (mode == 1) // Tape
    {
        barWeights[1] = driveFactor * 0.18f * (1.0f + warmthVal);
        barWeights[2] = driveFactor * 0.72f;
        barWeights[3] = driveFactor * 0.12f;
        barWeights[4] = driveFactor * 0.38f;
    }
    else if (mode == 2) // Tube
    {
        barWeights[1] = driveFactor * 0.78f * (1.0f + warmthVal * 0.5f);
        barWeights[2] = driveFactor * 0.32f;
        barWeights[3] = driveFactor * 0.40f;
        barWeights[4] = driveFactor * 0.15f;
    }
    else // Soft Clip
    {
        barWeights[1] = driveFactor * 0.45f;
        barWeights[2] = driveFactor * 0.65f;
        barWeights[3] = driveFactor * 0.35f;
        barWeights[4] = driveFactor * 0.50f;
    }

    float barAreaY = harm.getY() + 24.0f;
    float barAreaH = harm.getHeight() - 44.0f;
    float barAreaW = harm.getWidth() - 20.0f;
    float singleBarW = barAreaW / 5.0f;

    for (int bIdx = 0; bIdx < 5; ++bIdx)
    {
        float barX = harm.getX() + 10.0f + bIdx * singleBarW;
        float hFrac = juce::jlimit (0.03f, 0.95f, barWeights[bIdx]);
        float barH = hFrac * barAreaH;
        float barY = barAreaY + barAreaH - barH;

        juce::Rectangle<float> barRect (barX + 4.0f, barY, singleBarW - 8.0f, barH);
        juce::Colour bCol = (bIdx == 0) ? PaperTheme::C::inkForest :
                            (bIdx == 1) ? PaperTheme::C::inkAmber :
                            (bIdx == 2) ? PaperTheme::C::inkTerracotta : PaperTheme::C::inkBlueprint;

        g.setColour (bCol.withAlpha (0.25f));
        g.fillRoundedRectangle (barRect, 2.0f);
        g.setColour (bCol);
        g.drawRoundedRectangle (barRect, 2.0f, 1.2f);
        g.fillRoundedRectangle (barRect.withHeight (juce::jmin (4.0f, barH)), 1.5f);

        // Label below
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (juce::FontOptions (7.5f, juce::Font::bold));
        g.drawText (harmLabels[bIdx], barX, barAreaY + barAreaH + 2.0f, singleBarW, 14.0f, juce::Justification::centred);
    }

    // 4. Console Bottom Bay Frame for Controls
    auto botArea = bounds;
    botArea.removeFromTop (34.0f + trans.getHeight() + 8.0f);

    g.setColour (PaperTheme::C::paperCard.withAlpha (0.85f));
    g.fillRoundedRectangle (botArea, 5.0f);
    CustomLookAndFeel::drawSketchRect (g, botArea, 5.0f, PaperTheme::C::inkBorder.withAlpha (0.6f), 1.0f);
}

void SaturatorView::resized()
{
    auto bounds = getLocalBounds().reduced (12, 6);

    // Top Mode Bar: [ TAPE ] [ TUBE ] [ SOFT CLIP ]
    auto modeBar = bounds.removeFromTop (26);
    int modeBtnW = 100;
    int modeStartX = modeBar.getRight() - (modeBtnW * 3 + 8);
    tapeModeBtn.setBounds (modeStartX, modeBar.getY(), modeBtnW, 24);
    tubeModeBtn.setBounds (modeStartX + modeBtnW + 4, modeBar.getY(), modeBtnW, 24);
    softClipModeBtn.setBounds (modeStartX + (modeBtnW + 4) * 2, modeBar.getY(), modeBtnW, 24);

    bounds.removeFromTop (8);

    // Skip Visualizer Area
    auto trans = getTransferScopeBounds();
    bounds.removeFromTop (static_cast<int> (trans.getHeight()) + 10);

    // Bottom Controls Bay
    auto botArea = bounds.reduced (8, 4);
    int knobW = botArea.getWidth() / 3;
    int knobH = botArea.getHeight();

    driveSlider.setBounds (botArea.getX(), botArea.getY(), knobW, knobH);
    warmthSlider.setBounds (botArea.getX() + knobW, botArea.getY(), knobW, knobH);
    mixSlider.setBounds (botArea.getX() + knobW * 2, botArea.getY(), knobW, knobH);
}

```

---

## Source/UI/SaturatorView.h
<a id='sourceuisaturatorviewh'></a>

```cpp
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"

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

    // Mode Selector Segmented Buttons
    juce::TextButton tapeModeBtn     { "TAPE" };
    juce::TextButton tubeModeBtn     { "TUBE" };
    juce::TextButton softClipModeBtn { "SOFT CLIP" };
    juce::ComboBox modeSelector; // Hidden proxy for APVTS attachment

    // Sliders
    juce::Slider driveSlider;
    juce::Slider warmthSlider;
    juce::Slider mixSlider;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> driveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> warmthAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;

    float currentDriveActivity = 0.0f;
    float animPhase = 0.0f;

    void updateModeButtons (int selectedId);
    void setMode (int modeId);

    juce::Rectangle<float> getTransferScopeBounds() const;
    juce::Rectangle<float> getHarmonicsScopeBounds() const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SaturatorView)
};

```

---

## Source/UI/StereoImagerView.cpp
<a id='sourceuistereoimagerviewcpp'></a>

```cpp
#include "StereoImagerView.h"
#include <cmath>

// -----------------------------------------------------------------------------
// PolarGoniometerComponent
// -----------------------------------------------------------------------------
void PolarGoniometerComponent::updateData (const ModuleMeters& meters, float correlation, float widthRatio, float signalLevel)
{
    correlationVal = correlation;
    widthVal = widthRatio;
    levelVal = signalLevel;
    animPhase += 0.09f;
    if (animPhase > juce::MathConstants<float>::twoPi)
        animPhase -= juce::MathConstants<float>::twoPi;

    particles.clear();
    int writeIdx = meters.stereoWriteIndex.load (std::memory_order_relaxed);
    const int numPoints = 96;

    for (int i = 0; i < numPoints; ++i)
    {
        int idx = (writeIdx - 1 - i * 4 + ModuleMeters::stereoBufferSize * 4) % ModuleMeters::stereoBufferSize;
        float l = meters.stereoBufferL[idx];
        float r = meters.stereoBufferR[idx];

        // Convert L/R to Mid/Side and scale by widthVal
        float mid  = (l + r) * 0.7071f;
        float side = (l - r) * 0.7071f * widthVal;

        float ageAlpha = 1.0f - (static_cast<float> (i) / static_cast<float> (numPoints));
        particles.push_back ({ juce::jlimit (-1.2f, 1.2f, side),
                               juce::jlimit (-1.2f, 1.2f, mid),
                               ageAlpha });
    }

    repaint();
}
void PolarGoniometerComponent::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (6.0f);

    // Dark paper screen container
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (bounds, 5.0f);
    CustomLookAndFeel::drawSketchRect (g, bounds, 5.0f, PaperTheme::C::inkBorder, 1.2f);

    float cx = bounds.getCentreX();
    float cy = bounds.getCentreY();
    float maxR = std::min (bounds.getWidth(), bounds.getHeight()) * 0.5f - 14.0f;

    // Circular Radar Rings
    g.setColour (PaperTheme::C::inkGridMajor);
    g.drawEllipse (cx - maxR, cy - maxR, maxR * 2.0f, maxR * 2.0f, 1.0f);
    g.drawEllipse (cx - maxR * 0.66f, cy - maxR * 0.66f, maxR * 1.32f, maxR * 1.32f, 0.8f);
    g.drawEllipse (cx - maxR * 0.33f, cy - maxR * 0.33f, maxR * 0.66f, maxR * 0.66f, 0.8f);

    // Crosshairs: Mid (vertical), Side (horizontal)
    g.drawHorizontalLine (static_cast<int> (cy), cx - maxR, cx + maxR);
    g.drawVerticalLine (static_cast<int> (cx), cy - maxR, cy + maxR);

    // 45-degree L and R diagonal axes
    float diagSpan = maxR * 0.7071f;
    g.setColour (PaperTheme::C::inkGrid.withAlpha (0.45f));
    g.drawLine (cx - diagSpan, cy + diagSpan, cx + diagSpan, cy - diagSpan, 1.0f); // Left axis
    g.drawLine (cx - diagSpan, cy - diagSpan, cx + diagSpan, cy + diagSpan, 1.0f); // Right axis

    // Axis Labels: M, S, +L, +R
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText ("M", cx - 8.0f, cy - maxR - 12.0f, 16.0f, 12.0f, juce::Justification::centred);
    g.drawText ("S", cx + maxR + 2.0f, cy - 6.0f, 12.0f, 12.0f, juce::Justification::centredLeft);
    g.drawText ("+L", cx - diagSpan - 16.0f, cy - diagSpan - 8.0f, 16.0f, 12.0f, juce::Justification::centred);
    g.drawText ("+R", cx + diagSpan + 2.0f, cy - diagSpan - 8.0f, 16.0f, 12.0f, juce::Justification::centred);

    // Stereo Width Aperture Ellipse
    float ellipseW = juce::jlimit (4.0f, maxR * 1.8f, maxR * (0.3f + widthVal * 0.7f));
    float ellipseH = maxR * 1.4f * (0.4f + levelVal * 0.6f);
    juce::Rectangle<float> aperture (cx - ellipseW * 0.5f, cy - ellipseH * 0.5f, ellipseW, ellipseH);

    g.setColour (PaperTheme::C::inkBlueprint.withAlpha (0.12f));
    g.fillEllipse (aperture);
    g.setColour (PaperTheme::C::inkBlueprint.withAlpha (0.45f));
    g.drawEllipse (aperture, 1.2f);

    // Dynamic Lissajous Orbit Curve
    juce::Path lissPath;
    const int orbPoints = 48;
    float orbR = maxR * (0.25f + levelVal * 0.65f);
    for (int i = 0; i <= orbPoints; ++i)
    {
        float t = (static_cast<float> (i) / static_cast<float> (orbPoints)) * juce::MathConstants<float>::twoPi;
        float x = cx + std::sin (t * 2.0f + animPhase) * orbR * widthVal * 0.8f;
        float y = cy - std::cos (t * 3.0f + animPhase * 0.7f) * orbR * 0.85f;

        if (i == 0) lissPath.startNewSubPath (x, y);
        else        lissPath.lineTo (x, y);
    }
    lissPath.closeSubPath();

    g.setColour (PaperTheme::C::inkBlueprint.withAlpha (0.20f));
    g.strokePath (lissPath, juce::PathStrokeType (3.0f));
    g.setColour (PaperTheme::C::inkBlueprint);
    g.strokePath (lissPath, juce::PathStrokeType (1.2f));

    // Phase Cloud Particles
    for (const auto& p : particles)
    {
        float px = cx + p.x * maxR * 0.8f;
        float py = cy - p.y * maxR * 0.8f;

        g.setColour (PaperTheme::C::inkTerracotta.withAlpha (p.alpha * 0.65f));
        g.fillEllipse (px - 2.5f, py - 2.5f, 5.0f, 5.0f);
        g.setColour (PaperTheme::C::inkBlack);
        g.fillEllipse (px - 1.0f, py - 1.0f, 2.0f, 2.0f);
    }
}

// -----------------------------------------------------------------------------
// StereoImagerView
// -----------------------------------------------------------------------------
StereoImagerView::StereoImagerView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef)
    : meters (metersRef)
{
    addAndMakeVisible (goniometer);

    widthSlider.setName ("Width");
    widthSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    widthSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    widthSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkBlueprint);
    addAndMakeVisible (widthSlider);
    widthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "img_width", widthSlider);

    monoMakerSlider.setName ("Mono Cut");
    monoMakerSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    monoMakerSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    monoMakerSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkForest);
    addAndMakeVisible (monoMakerSlider);
    monoMakerAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "img_monomaker", monoMakerSlider);

    panSlider.setName ("Pan");
    panSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    panSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    panSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkAmber);
    addAndMakeVisible (panSlider);
    panAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "img_pan", panSlider);

    startTimerHz (30);
}

StereoImagerView::~StereoImagerView()
{
    stopTimer();
}

void StereoImagerView::timerCallback()
{
    currentCorrelation = meters.stereoCorrelation.load();
    currentSignal = std::max (meters.wireSignalLevel[4].load(), 0.05f);

    float widthVal = static_cast<float> (widthSlider.getValue());
    goniometer.updateData (meters, currentCorrelation, widthVal, currentSignal);

    repaint();
}

juce::Rectangle<float> StereoImagerView::getGoniometerBounds() const
{
    auto b = getLocalBounds().toFloat().reduced (12.0f, 6.0f);
    float scopeH = std::min (b.getHeight() * 0.52f, 210.0f);
    float scopeW = std::min (b.getWidth() * 0.48f, 320.0f);
    return juce::Rectangle<float> (b.getX(), b.getY(), scopeW, scopeH);
}

juce::Rectangle<float> StereoImagerView::getCorrelationMeterBounds() const
{
    auto goni = getGoniometerBounds();
    auto b = getLocalBounds().toFloat().reduced (12.0f, 6.0f);
    float rightW = b.getRight() - (goni.getRight() + 14.0f);
    float rightX = goni.getRight() + 14.0f;
    return juce::Rectangle<float> (rightX, b.getY(), rightW, 76.0f);
}

juce::Rectangle<float> StereoImagerView::getMonoMakerVisualBounds() const
{
    auto corr = getCorrelationMeterBounds();
    auto goni = getGoniometerBounds();
    float rightW = corr.getWidth();
    float rightX = corr.getX();
    float topY = corr.getBottom() + 10.0f;
    float h = goni.getBottom() - topY;
    return juce::Rectangle<float> (rightX, topY, rightW, h);
}

void StereoImagerView::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (12.0f, 6.0f);

    // 1. Correlation Meter Panel (Upper Right)
    auto corr = getCorrelationMeterBounds();
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (corr, 4.0f);
    CustomLookAndFeel::drawSketchRect (g, corr, 4.0f, PaperTheme::C::inkBorder, 1.2f);

    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText ("PHASE CORRELATION ANALYZER", corr.getX() + 8.0f, corr.getY() + 4.0f, corr.getWidth() - 16.0f, 14.0f, juce::Justification::centredLeft);

    // Correlation scale track
    float trackY = corr.getY() + 24.0f;
    float trackH = 16.0f;
    float trackX = corr.getX() + 14.0f;
    float trackW = corr.getWidth() - 28.0f;
    juce::Rectangle<float> trackRect (trackX, trackY, trackW, trackH);

    g.setColour (PaperTheme::C::paperCard);
    g.fillRoundedRectangle (trackRect, 3.0f);
    CustomLookAndFeel::drawSketchRect (g, trackRect, 3.0f, PaperTheme::C::inkBorder, 1.0f);

    float midTrackX = trackX + trackW * 0.5f;
    g.setColour (PaperTheme::C::inkGridMajor);
    g.drawVerticalLine (static_cast<int> (midTrackX), trackY, trackY + trackH);

    // Scale markings: -1, 0, +1
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (7.5f, juce::Font::bold));
    g.drawText ("-1.0 (OUT)", trackX - 2.0f, trackY + trackH + 3.0f, 60.0f, 10.0f, juce::Justification::centredLeft);
    g.drawText ("0 (WIDE)", midTrackX - 25.0f, trackY + trackH + 3.0f, 50.0f, 10.0f, juce::Justification::centred);
    g.drawText ("+1.0 (MONO)", trackRect.getRight() - 60.0f, trackY + trackH + 3.0f, 60.0f, 10.0f, juce::Justification::centredRight);

    // Correlation Needle
    float needleNorm = juce::jlimit (-1.0f, 1.0f, currentCorrelation);
    float needleX = midTrackX + needleNorm * (trackW * 0.46f);
    juce::Colour corrColour = (needleNorm < 0.0f) ? PaperTheme::C::inkTerracotta : PaperTheme::C::inkBlueprint;

    g.setColour (corrColour.withAlpha (0.35f));
    g.fillRoundedRectangle (needleX - 4.0f, trackY + 1.0f, 8.0f, trackH - 2.0f, 2.0f);
    g.setColour (corrColour);
    g.fillRoundedRectangle (needleX - 2.0f, trackY + 1.0f, 4.0f, trackH - 2.0f, 1.5f);

    // Status text
    juce::String status = (needleNorm > 0.6f) ? "COHERENT / MONO-SAFE" :
                          (needleNorm > 0.0f) ? "GOOD STEREO SPREAD" : "CAUTION: PHASE CANCELLATION";
    g.setColour (corrColour);
    g.setFont (juce::FontOptions (8.0f, juce::Font::bold));
    g.drawText (status, corr.getX() + 8.0f, corr.getBottom() - 18.0f, corr.getWidth() - 16.0f, 14.0f, juce::Justification::centred);

    // 2. Mono-Maker Bass Cut Scope (Lower Right)
    auto mono = getMonoMakerVisualBounds();
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (mono, 4.0f);
    CustomLookAndFeel::drawSketchRect (g, mono, 4.0f, PaperTheme::C::inkBorder, 1.2f);

    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText ("BASS MONO-MAKER CROSSOVER", mono.getX() + 8.0f, mono.getY() + 4.0f, mono.getWidth() - 16.0f, 14.0f, juce::Justification::centredLeft);

    float monoFreq = static_cast<float> (monoMakerSlider.getValue());
    float monoNorm = (monoFreq - 20.0f) / (400.0f - 20.0f);

    float barX = mono.getX() + 14.0f;
    float barY = mono.getY() + 24.0f;
    float barW = mono.getWidth() - 28.0f;
    float barH = mono.getHeight() - 44.0f;
    juce::Rectangle<float> monoTrack (barX, barY, barW, barH);

    g.setColour (PaperTheme::C::paperCard);
    g.fillRoundedRectangle (monoTrack, 3.0f);
    CustomLookAndFeel::drawSketchRect (g, monoTrack, 3.0f, PaperTheme::C::inkBorder, 1.0f);

    // Collapsed Mono Bass Region
    float splitX = barX + monoNorm * barW;
    juce::Rectangle<float> monoRegion (barX, barY, splitX - barX, barH);
    g.setColour (PaperTheme::C::inkForest.withAlpha (0.28f));
    g.fillRoundedRectangle (monoRegion, 2.0f);

    // Stereo Region
    juce::Rectangle<float> stereoRegion (splitX, barY, monoTrack.getRight() - splitX, barH);
    g.setColour (PaperTheme::C::inkBlueprint.withAlpha (0.15f));
    g.fillRoundedRectangle (stereoRegion, 2.0f);

    // Split Line & Label
    g.setColour (PaperTheme::C::inkForest);
    g.drawLine (splitX, barY, splitX, barY + barH, 2.0f);
    g.setFont (juce::FontOptions (8.0f, juce::Font::bold));
    g.drawText ("STRICT MONO", barX + 6.0f, barY + barH * 0.5f - 6.0f, 70.0f, 12.0f, juce::Justification::centredLeft);
    g.setColour (PaperTheme::C::inkBlueprint);
    g.drawText ("STEREO", monoTrack.getRight() - 60.0f, barY + barH * 0.5f - 6.0f, 54.0f, 12.0f, juce::Justification::centredRight);

    g.setColour (PaperTheme::C::inkBlack);
    g.drawText (juce::String (static_cast<int> (monoFreq)) + " Hz CUTOFF", mono.getX() + 8.0f, mono.getBottom() - 16.0f, mono.getWidth() - 16.0f, 12.0f, juce::Justification::centred);

    // 3. Console Bottom Bay Frame for Controls
    auto botArea = bounds;
    botArea.removeFromTop (getGoniometerBounds().getHeight() + 10.0f);

    g.setColour (PaperTheme::C::paperCard.withAlpha (0.85f));
    g.fillRoundedRectangle (botArea, 5.0f);
    CustomLookAndFeel::drawSketchRect (g, botArea, 5.0f, PaperTheme::C::inkBorder.withAlpha (0.6f), 1.0f);
}

void StereoImagerView::resized()
{
    auto bounds = getLocalBounds().reduced (12, 6);

    auto goni = getGoniometerBounds().toNearestInt();
    goniometer.setBounds (goni);

    bounds.removeFromTop (goni.getHeight() + 10);

    // Bottom Controls Bay
    auto botArea = bounds.reduced (8, 4);
    int knobW = botArea.getWidth() / 3;
    int knobH = botArea.getHeight();

    widthSlider.setBounds (botArea.getX(), botArea.getY(), knobW, knobH);
    monoMakerSlider.setBounds (botArea.getX() + knobW, botArea.getY(), knobW, knobH);
    panSlider.setBounds (botArea.getX() + knobW * 2, botArea.getY(), knobW, knobH);
}

```

---

## Source/UI/StereoImagerView.h
<a id='sourceuistereoimagerviewh'></a>

```cpp
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/MasterMeters.h"
#include "CustomLookAndFeel.h"
#include <vector>

class PolarGoniometerComponent : public juce::Component
{
public:
    PolarGoniometerComponent() = default;
    ~PolarGoniometerComponent() override = default;

    void updateData (const ModuleMeters& meters, float correlation, float widthRatio, float signalLevel);
    void paint (juce::Graphics& g) override;

private:
    float correlationVal = 1.0f;
    float widthVal = 1.0f;
    float levelVal = 0.0f;
    float animPhase = 0.0f;

    struct Particle
    {
        float x = 0.0f;
        float y = 0.0f;
        float alpha = 0.0f;
    };
    std::vector<Particle> particles;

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

    juce::Slider widthSlider;
    juce::Slider monoMakerSlider;
    juce::Slider panSlider;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> widthAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> monoMakerAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> panAttachment;

    float currentCorrelation = 1.0f;
    float currentSignal = 0.0f;

    juce::Rectangle<float> getGoniometerBounds() const;
    juce::Rectangle<float> getCorrelationMeterBounds() const;
    juce::Rectangle<float> getMonoMakerVisualBounds() const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StereoImagerView)
};

```

---

## Source/UI/TransportBarView.cpp
<a id='sourceuitransportbarviewcpp'></a>

```cpp
#include "TransportBarView.h"
#include "CustomLookAndFeel.h"

void WaveformProgressBar::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Paper Screen
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (bounds, 3.0f);
    CustomLookAndFeel::drawSketchRect (g, bounds, 3.0f, PaperTheme::C::inkBorder, 1.0f);

    // Draftsman Ruler markings at top
    g.setColour (PaperTheme::C::inkGridMajor);
    for (float x = bounds.getX() + 6.0f; x < bounds.getRight(); x += 8.0f)
    {
        g.drawVerticalLine (static_cast<int> (x), bounds.getY(), bounds.getY() + 3.5f);
    }

    // Waveform ink bars
    const int numBars = static_cast<int> (bounds.getWidth() / 3.5f);
    for (int i = 0; i < numBars; ++i)
    {
        float barX = bounds.getX() + i * 3.5f + 1.0f;
        float normX = static_cast<float> (i) / static_cast<float> (numBars);

        float val = 0.25f + 0.45f * std::sin (normX * 12.0f) * std::cos (normX * 24.0f)
                          + 0.2f * std::sin (normX * 48.0f);
        val = std::abs (val);

        float barH = val * (bounds.getHeight() - 8.0f);
        float barY = bounds.getY() + 4.0f + (bounds.getHeight() - 8.0f - barH) * 0.5f;

        bool isPassed = (normX <= progress);
        g.setColour (isPassed ? PaperTheme::C::inkTerracotta : PaperTheme::C::inkGridMajor);
        g.fillRect (barX, barY, 1.8f, barH);
    }

    // Pencil Playhead
    float playheadX = bounds.getX() + static_cast<float> (progress) * bounds.getWidth();
    g.setColour (PaperTheme::C::inkTerracotta.withAlpha (0.4f));
    g.drawLine (playheadX, bounds.getY(), playheadX, bounds.getBottom(), 3.0f);

    g.setColour (PaperTheme::C::inkBlack);
    g.drawLine (playheadX, bounds.getY(), playheadX, bounds.getBottom(), 1.5f);
}

void WaveformProgressBar::mouseDown (const juce::MouseEvent& event)
{
    float ratio = static_cast<float> (event.x) / static_cast<float> (getWidth());
    if (onSeek)
        onSeek (juce::jlimit (0.0, 1.0, static_cast<double> (ratio)));
}

// -----------------------------------------------------------------------------
// TransportBarView
// -----------------------------------------------------------------------------
TransportBarView::TransportBarView (MasteringChainAudioProcessor& p)
    : processor (p)
{
    loadWavButton.setButtonText ("LOAD WAV");
    loadWavButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    loadWavButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkTerracotta);
    addAndMakeVisible (loadWavButton);
    loadWavButton.onClick = [this] { chooseWavFile(); };

    fileInfoLabel.setText ("NO FILE LOADED (DAW INPUT)", juce::dontSendNotification);
    fileInfoLabel.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    fileInfoLabel.setColour (juce::Label::textColourId, PaperTheme::C::inkMuted);
    addAndMakeVisible (fileInfoLabel);

    // Preset Selector
    presetSelector.setTextWhenNothingSelected ("Select Preset...");
    presetSelector.addItem ("1. Modern Pop & EDM Punch", 1);
    presetSelector.addItem ("2. Warm Analog & Vinyl Master", 2);
    presetSelector.addItem ("3. Hip-Hop & Trap Heavyweight", 3);
    presetSelector.addItem ("4. Acoustic & Indie Clarity", 4);
    presetSelector.addItem ("5. Rock & Metal Wall of Sound", 5);
    presetSelector.addItem ("Default Flat Starting Point", 6);
    addAndMakeVisible (presetSelector);

    presetSelector.onChange = [this]
    {
        int selectedId = presetSelector.getSelectedId();
        if (selectedId > 0)
        {
            loadPreset (selectedId);
        }
    };

    playButton.setButtonText ("PLAY");
    playButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    playButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkForest);
    addAndMakeVisible (playButton);
    playButton.onClick = [this] { processor.getAudioPlayer().play(); };

    pauseButton.setButtonText ("PAUSE");
    pauseButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    pauseButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkAmber);
    addAndMakeVisible (pauseButton);
    pauseButton.onClick = [this] { processor.getAudioPlayer().pause(); };

    stopButton.setButtonText ("STOP");
    stopButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    stopButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkTerracotta);
    addAndMakeVisible (stopButton);
    stopButton.onClick = [this] { processor.getAudioPlayer().stop(); };

    loopToggle.setButtonText ("Loop");
    loopToggle.setToggleState (false, juce::dontSendNotification);
    addAndMakeVisible (loopToggle);
    loopToggle.onClick = [this] { processor.getAudioPlayer().setLooping (loopToggle.getToggleState()); };

    addAndMakeVisible (progressBar);
    progressBar.onSeek = [this] (double ratio)
    {
        processor.getAudioPlayer().setPositionRatio (ratio);
    };

    exportButton.setButtonText ("BOUNCE MASTER");
    exportButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    exportButton.setColour (juce::TextButton::buttonOnColourId, PaperTheme::C::paperButtonOn);
    exportButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkTerracotta);
    addAndMakeVisible (exportButton);
    exportButton.onClick = [this] { exportMasterWav(); };

    // In / Out Gains
    inputGainSlider.setName ("In Gain");
    inputGainSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    inputGainSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    inputGainSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkBlueprint);
    addAndMakeVisible (inputGainSlider);
    inGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processor.getAPVTS(), "input_gain", inputGainSlider);

    outputGainSlider.setName ("Out Gain");
    outputGainSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    outputGainSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    outputGainSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkForest);
    addAndMakeVisible (outputGainSlider);
    outGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processor.getAPVTS(), "output_gain", outputGainSlider);

    startTimerHz (30);
}

TransportBarView::~TransportBarView()
{
    stopTimer();
}

void TransportBarView::timerCallback()
{
    auto& player = processor.getAudioPlayer();
    if (player.hasFileLoaded())
    {
        progressBar.setProgress (player.getProgressRatio());
    }
    repaint();
}

void TransportBarView::setParamValue (const juce::String& paramId, float value)
{
    if (auto* param = processor.getAPVTS().getParameter (paramId))
    {
        float normalized = param->getValueForText (juce::String (value));
        juce::ignoreUnused (normalized);
        param->setValueNotifyingHost (param->getNormalisableRange().convertTo0to1 (value));
    }
}

void TransportBarView::loadPreset (int presetIndex)
{
    switch (presetIndex)
    {
        case 1: // Modern Pop & EDM Punch
        {
            // EQ
            setParamValue ("eq_bypass", 0.0f);
            setParamValue ("eq_lowcut_enable", 1.0f);
            setParamValue ("eq_lowcut_freq", 30.0f);
            setParamValue ("eq_lowshelf_freq", 80.0f);
            setParamValue ("eq_lowshelf_gain", 1.5f);
            setParamValue ("eq_midpeak_freq", 350.0f);
            setParamValue ("eq_midpeak_gain", -1.0f);
            setParamValue ("eq_midpeak_q", 1.2f);
            setParamValue ("eq_highshelf_freq", 12000.0f);
            setParamValue ("eq_highshelf_gain", 2.0f);
            setParamValue ("eq_highcut_enable", 0.0f);

            // Multiband
            setParamValue ("mb_bypass", 0.0f);
            setParamValue ("mb_crossover_lowmid", 200.0f);
            setParamValue ("mb_crossover_midhigh", 4000.0f);
            setParamValue ("mb_low_thresh", -14.0f);
            setParamValue ("mb_low_ratio", 2.5f);
            setParamValue ("mb_low_attack", 30.0f);
            setParamValue ("mb_low_release", 120.0f);
            setParamValue ("mb_low_makeup", 0.5f);
            setParamValue ("mb_mid_thresh", -16.0f);
            setParamValue ("mb_mid_ratio", 1.8f);
            setParamValue ("mb_mid_attack", 20.0f);
            setParamValue ("mb_mid_release", 90.0f);
            setParamValue ("mb_high_thresh", -18.0f);
            setParamValue ("mb_high_ratio", 2.0f);
            setParamValue ("mb_high_attack", 10.0f);
            setParamValue ("mb_high_release", 60.0f);

            // Saturator
            setParamValue ("sat_bypass", 0.0f);
            setParamValue ("sat_mode", 0.0f); // Tape
            setParamValue ("sat_drive", 3.0f);
            setParamValue ("sat_warmth", 0.6f);
            setParamValue ("sat_mix", 0.45f);

            // Imager
            setParamValue ("img_bypass", 0.0f);
            setParamValue ("img_width", 1.25f);
            setParamValue ("img_monomaker", 120.0f);
            setParamValue ("img_pan", 0.0f);

            // Limiter
            setParamValue ("lim_bypass", 0.0f);
            setParamValue ("lim_thresh", 4.0f);
            setParamValue ("lim_ceiling", -0.3f);
            setParamValue ("lim_release", 50.0f);
            setParamValue ("lim_fast", 1.0f);
            break;
        }
        case 2: // Warm Analog & Vinyl Master
        {
            // EQ
            setParamValue ("eq_bypass", 0.0f);
            setParamValue ("eq_lowcut_enable", 1.0f);
            setParamValue ("eq_lowcut_freq", 24.0f);
            setParamValue ("eq_lowshelf_freq", 100.0f);
            setParamValue ("eq_lowshelf_gain", 2.0f);
            setParamValue ("eq_midpeak_freq", 2500.0f);
            setParamValue ("eq_midpeak_gain", 1.2f);
            setParamValue ("eq_midpeak_q", 0.8f);
            setParamValue ("eq_highshelf_freq", 8500.0f);
            setParamValue ("eq_highshelf_gain", 1.0f);
            setParamValue ("eq_highcut_enable", 1.0f);
            setParamValue ("eq_highcut_freq", 18500.0f);

            // Multiband
            setParamValue ("mb_bypass", 0.0f);
            setParamValue ("mb_crossover_lowmid", 250.0f);
            setParamValue ("mb_crossover_midhigh", 3500.0f);
            setParamValue ("mb_low_thresh", -10.0f);
            setParamValue ("mb_low_ratio", 1.6f);
            setParamValue ("mb_low_attack", 50.0f);
            setParamValue ("mb_low_release", 200.0f);
            setParamValue ("mb_mid_thresh", -12.0f);
            setParamValue ("mb_mid_ratio", 1.4f);
            setParamValue ("mb_mid_attack", 35.0f);
            setParamValue ("mb_mid_release", 150.0f);
            setParamValue ("mb_high_thresh", -14.0f);
            setParamValue ("mb_high_ratio", 1.5f);
            setParamValue ("mb_high_attack", 25.0f);
            setParamValue ("mb_high_release", 100.0f);

            // Saturator
            setParamValue ("sat_bypass", 0.0f);
            setParamValue ("sat_mode", 1.0f); // Tube
            setParamValue ("sat_drive", 5.0f);
            setParamValue ("sat_warmth", 0.85f);
            setParamValue ("sat_mix", 0.65f);

            // Imager
            setParamValue ("img_bypass", 0.0f);
            setParamValue ("img_width", 1.05f);
            setParamValue ("img_monomaker", 150.0f);
            setParamValue ("img_pan", 0.0f);

            // Limiter
            setParamValue ("lim_bypass", 0.0f);
            setParamValue ("lim_thresh", 2.0f);
            setParamValue ("lim_ceiling", -0.5f);
            setParamValue ("lim_release", 90.0f);
            setParamValue ("lim_fast", 0.0f);
            break;
        }
        case 3: // Hip-Hop & Trap Heavyweight
        {
            // EQ
            setParamValue ("eq_bypass", 0.0f);
            setParamValue ("eq_lowcut_enable", 1.0f);
            setParamValue ("eq_lowcut_freq", 25.0f);
            setParamValue ("eq_lowshelf_freq", 55.0f);
            setParamValue ("eq_lowshelf_gain", 3.0f);
            setParamValue ("eq_midpeak_freq", 450.0f);
            setParamValue ("eq_midpeak_gain", -2.0f);
            setParamValue ("eq_midpeak_q", 1.5f);
            setParamValue ("eq_highshelf_freq", 10000.0f);
            setParamValue ("eq_highshelf_gain", 2.5f);
            setParamValue ("eq_highcut_enable", 0.0f);

            // Multiband
            setParamValue ("mb_bypass", 0.0f);
            setParamValue ("mb_crossover_lowmid", 160.0f);
            setParamValue ("mb_crossover_midhigh", 3000.0f);
            setParamValue ("mb_low_thresh", -18.0f);
            setParamValue ("mb_low_ratio", 4.0f);
            setParamValue ("mb_low_attack", 15.0f);
            setParamValue ("mb_low_release", 60.0f);
            setParamValue ("mb_low_makeup", 1.5f);
            setParamValue ("mb_mid_thresh", -15.0f);
            setParamValue ("mb_mid_ratio", 2.0f);
            setParamValue ("mb_mid_attack", 20.0f);
            setParamValue ("mb_mid_release", 80.0f);
            setParamValue ("mb_high_thresh", -16.0f);
            setParamValue ("mb_high_ratio", 2.2f);
            setParamValue ("mb_high_attack", 10.0f);
            setParamValue ("mb_high_release", 50.0f);

            // Saturator
            setParamValue ("sat_bypass", 0.0f);
            setParamValue ("sat_mode", 2.0f); // Soft Clip
            setParamValue ("sat_drive", 6.0f);
            setParamValue ("sat_warmth", 0.5f);
            setParamValue ("sat_mix", 0.50f);

            // Imager
            setParamValue ("img_bypass", 0.0f);
            setParamValue ("img_width", 1.35f);
            setParamValue ("img_monomaker", 130.0f);
            setParamValue ("img_pan", 0.0f);

            // Limiter
            setParamValue ("lim_bypass", 0.0f);
            setParamValue ("lim_thresh", 5.5f);
            setParamValue ("lim_ceiling", -0.1f);
            setParamValue ("lim_release", 40.0f);
            setParamValue ("lim_fast", 1.0f);
            break;
        }
        case 4: // Acoustic & Indie Clarity
        {
            // EQ
            setParamValue ("eq_bypass", 0.0f);
            setParamValue ("eq_lowcut_enable", 1.0f);
            setParamValue ("eq_lowcut_freq", 35.0f);
            setParamValue ("eq_lowshelf_freq", 120.0f);
            setParamValue ("eq_lowshelf_gain", 0.8f);
            setParamValue ("eq_midpeak_freq", 3500.0f);
            setParamValue ("eq_midpeak_gain", 1.5f);
            setParamValue ("eq_midpeak_q", 0.9f);
            setParamValue ("eq_highshelf_freq", 14000.0f);
            setParamValue ("eq_highshelf_gain", 2.2f);
            setParamValue ("eq_highcut_enable", 0.0f);

            // Multiband
            setParamValue ("mb_bypass", 0.0f);
            setParamValue ("mb_crossover_lowmid", 220.0f);
            setParamValue ("mb_crossover_midhigh", 4500.0f);
            setParamValue ("mb_low_thresh", -8.0f);
            setParamValue ("mb_low_ratio", 1.4f);
            setParamValue ("mb_low_attack", 60.0f);
            setParamValue ("mb_low_release", 250.0f);
            setParamValue ("mb_mid_thresh", -10.0f);
            setParamValue ("mb_mid_ratio", 1.3f);
            setParamValue ("mb_mid_attack", 45.0f);
            setParamValue ("mb_mid_release", 180.0f);
            setParamValue ("mb_high_thresh", -12.0f);
            setParamValue ("mb_high_ratio", 1.4f);
            setParamValue ("mb_high_attack", 30.0f);
            setParamValue ("mb_high_release", 120.0f);

            // Saturator
            setParamValue ("sat_bypass", 0.0f);
            setParamValue ("sat_mode", 0.0f); // Tape
            setParamValue ("sat_drive", 1.5f);
            setParamValue ("sat_warmth", 0.4f);
            setParamValue ("sat_mix", 0.30f);

            // Imager
            setParamValue ("img_bypass", 0.0f);
            setParamValue ("img_width", 1.15f);
            setParamValue ("img_monomaker", 90.0f);
            setParamValue ("img_pan", 0.0f);

            // Limiter
            setParamValue ("lim_bypass", 0.0f);
            setParamValue ("lim_thresh", 1.5f);
            setParamValue ("lim_ceiling", -0.8f);
            setParamValue ("lim_release", 120.0f);
            setParamValue ("lim_fast", 0.0f);
            break;
        }
        case 5: // Rock & Metal Wall of Sound
        {
            // EQ
            setParamValue ("eq_bypass", 0.0f);
            setParamValue ("eq_lowcut_enable", 1.0f);
            setParamValue ("eq_lowcut_freq", 32.0f);
            setParamValue ("eq_lowshelf_freq", 70.0f);
            setParamValue ("eq_lowshelf_gain", 2.2f);
            setParamValue ("eq_midpeak_freq", 4200.0f);
            setParamValue ("eq_midpeak_gain", 2.0f);
            setParamValue ("eq_midpeak_q", 1.1f);
            setParamValue ("eq_highshelf_freq", 9000.0f);
            setParamValue ("eq_highshelf_gain", 1.4f);
            setParamValue ("eq_highcut_enable", 0.0f);

            // Multiband
            setParamValue ("mb_bypass", 0.0f);
            setParamValue ("mb_crossover_lowmid", 180.0f);
            setParamValue ("mb_crossover_midhigh", 3200.0f);
            setParamValue ("mb_low_thresh", -16.0f);
            setParamValue ("mb_low_ratio", 3.0f);
            setParamValue ("mb_low_attack", 20.0f);
            setParamValue ("mb_low_release", 90.0f);
            setParamValue ("mb_mid_thresh", -18.0f);
            setParamValue ("mb_mid_ratio", 2.5f);
            setParamValue ("mb_mid_attack", 25.0f);
            setParamValue ("mb_mid_release", 100.0f);
            setParamValue ("mb_high_thresh", -16.0f);
            setParamValue ("mb_high_ratio", 2.0f);
            setParamValue ("mb_high_attack", 15.0f);
            setParamValue ("mb_high_release", 70.0f);

            // Saturator
            setParamValue ("sat_bypass", 0.0f);
            setParamValue ("sat_mode", 1.0f); // Tube
            setParamValue ("sat_drive", 4.5f);
            setParamValue ("sat_warmth", 0.70f);
            setParamValue ("sat_mix", 0.55f);

            // Imager
            setParamValue ("img_bypass", 0.0f);
            setParamValue ("img_width", 1.30f);
            setParamValue ("img_monomaker", 110.0f);
            setParamValue ("img_pan", 0.0f);

            // Limiter
            setParamValue ("lim_bypass", 0.0f);
            setParamValue ("lim_thresh", 4.5f);
            setParamValue ("lim_ceiling", -0.2f);
            setParamValue ("lim_release", 45.0f);
            setParamValue ("lim_fast", 1.0f);
            break;
        }
        case 6: // Default Flat
        default:
        {
            setParamValue ("eq_bypass", 0.0f);
            setParamValue ("eq_lowcut_enable", 1.0f);
            setParamValue ("eq_lowcut_freq", 30.0f);
            setParamValue ("eq_lowshelf_freq", 100.0f);
            setParamValue ("eq_lowshelf_gain", 0.0f);
            setParamValue ("eq_midpeak_freq", 1200.0f);
            setParamValue ("eq_midpeak_gain", 0.0f);
            setParamValue ("eq_midpeak_q", 1.0f);
            setParamValue ("eq_highshelf_freq", 8000.0f);
            setParamValue ("eq_highshelf_gain", 0.0f);
            setParamValue ("eq_highcut_enable", 0.0f);

            setParamValue ("mb_bypass", 0.0f);
            setParamValue ("mb_crossover_lowmid", 250.0f);
            setParamValue ("mb_crossover_midhigh", 3500.0f);
            setParamValue ("mb_low_thresh", -12.0f);
            setParamValue ("mb_low_ratio", 2.5f);
            setParamValue ("mb_mid_thresh", -14.0f);
            setParamValue ("mb_mid_ratio", 2.0f);
            setParamValue ("mb_high_thresh", -16.0f);
            setParamValue ("mb_high_ratio", 1.8f);

            setParamValue ("sat_bypass", 0.0f);
            setParamValue ("sat_mode", 0.0f);
            setParamValue ("sat_drive", 2.0f);
            setParamValue ("sat_warmth", 0.5f);
            setParamValue ("sat_mix", 0.85f);

            setParamValue ("img_bypass", 0.0f);
            setParamValue ("img_width", 1.15f);
            setParamValue ("img_monomaker", 120.0f);
            setParamValue ("img_pan", 0.0f);

            setParamValue ("lim_bypass", 0.0f);
            setParamValue ("lim_thresh", 0.0f);
            setParamValue ("lim_ceiling", -0.2f);
            setParamValue ("lim_release", 50.0f);
            setParamValue ("lim_fast", 0.0f);
            break;
        }
    }
}

void TransportBarView::chooseWavFile()
{
    fileChooser = std::make_unique<juce::FileChooser> (
        "Select Audio Track to Master (WAV, AIFF, FLAC)...",
        juce::File::getSpecialLocation (juce::File::userMusicDirectory),
        "*.wav;*.aif;*.aiff;*.flac;*.mp3;*.ogg");

    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;
    fileChooser->launchAsync (chooserFlags, [this] (const juce::FileChooser& fc)
    {
        auto result = fc.getResult();
        if (result.existsAsFile())
        {
            if (processor.getAudioPlayer().loadFile (result))
            {
                fileInfoLabel.setText (result.getFileName().toUpperCase(), juce::dontSendNotification);
            }
        }
    });
}

void TransportBarView::exportMasterWav()
{
    auto& player = processor.getAudioPlayer();
    if (! player.hasFileLoaded())
    {
        juce::AlertWindow::showMessageBoxAsync (
            juce::AlertWindow::WarningIcon,
            "No File Loaded",
            "Please click 'LOAD WAV' to load an audio file before exporting a master.");
        return;
    }

    fileChooser = std::make_unique<juce::FileChooser> (
        "Save Mastered 24-Bit WAV As...",
        juce::File::getSpecialLocation (juce::File::userMusicDirectory).getChildFile ("Mastered_Track.wav"),
        "*.wav");

    auto saveFlags = juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::warnAboutOverwriting;
    fileChooser->launchAsync (saveFlags, [this] (const juce::FileChooser& fc)
    {
        auto result = fc.getResult();
        if (result != juce::File())
        {
            auto& player = processor.getAudioPlayer();
            bool wasPlaying = player.isPlaying();
            player.pause();

            // Suspend real-time audio thread to prevent data races on DSP state
            processor.suspendProcessing (true);

            double prevSr = processor.getSampleRate() > 0.0 ? processor.getSampleRate() : 44100.0;
            int prevBlock = processor.getBlockSize() > 0 ? processor.getBlockSize() : 512;
            double renderSr = player.getLoadedSampleRate() > 0 ? static_cast<double> (player.getLoadedSampleRate()) : prevSr;

            processor.prepareToPlay (renderSr, 1024);

            bool success = player.renderMasterToFile (
                result,
                [this] (juce::AudioBuffer<float>& buf)
                {
                    processor.processMasteringChain (buf);
                },
                nullptr);

            // Restore real-time DSP spec and resume processing
            processor.prepareToPlay (prevSr, prevBlock);
            processor.suspendProcessing (false);

            if (wasPlaying)
                player.play();
            if (success)
            {
                juce::AlertWindow::showMessageBoxAsync (
                    juce::AlertWindow::InfoIcon,
                    "Mastering Export Complete",
                    "The mastered audio track has been saved successfully to:\n" + result.getFullPathName());
            }
            else
            {
                juce::AlertWindow::showMessageBoxAsync (
                    juce::AlertWindow::WarningIcon,
                    "Export Failed",
                    "Could not write the mastered file to destination.");
            }
        }
    });
}

void TransportBarView::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    g.setColour (PaperTheme::C::paperCard);
    g.fillRoundedRectangle (bounds, 5.0f);
    CustomLookAndFeel::drawSketchRect (g, bounds, 5.0f, PaperTheme::C::inkBorder, 1.4f);

    // Input / Output Meters
    auto& meters = processor.getMeters();
    float inPeakL = meters.inputPeakL.load();
    float inPeakR = meters.inputPeakR.load();
    float outPeakL = meters.outputPeakL.load();
    float outPeakR = meters.outputPeakR.load();

    juce::Rectangle<float> inMeterL (static_cast<float> (inputGainSlider.getRight() + 2), bounds.getY() + 8.0f, 3.0f, bounds.getHeight() - 16.0f);
    juce::Rectangle<float> inMeterR (static_cast<float> (inputGainSlider.getRight() + 7), bounds.getY() + 8.0f, 3.0f, bounds.getHeight() - 16.0f);
    CustomLookAndFeel::drawSketchMeter (g, inMeterL, inPeakL, false, PaperTheme::C::inkBlueprint);
    CustomLookAndFeel::drawSketchMeter (g, inMeterR, inPeakR, false, PaperTheme::C::inkBlueprint);

    juce::Rectangle<float> outMeterL (static_cast<float> (outputGainSlider.getX() - 10), bounds.getY() + 8.0f, 3.0f, bounds.getHeight() - 16.0f);
    juce::Rectangle<float> outMeterR (static_cast<float> (outputGainSlider.getX() - 5), bounds.getY() + 8.0f, 3.0f, bounds.getHeight() - 16.0f);
    CustomLookAndFeel::drawSketchMeter (g, outMeterL, outPeakL, false, PaperTheme::C::inkForest);
    CustomLookAndFeel::drawSketchMeter (g, outMeterR, outPeakR, false, PaperTheme::C::inkForest);
}

void TransportBarView::resized()
{
    auto bounds = getLocalBounds().reduced (6);

    inputGainSlider.setBounds (bounds.getX(), bounds.getY(), 46, bounds.getHeight());

    exportButton.setBounds (bounds.getRight() - 116, bounds.getY() + 6, 112, 24);
    outputGainSlider.setBounds (exportButton.getX() - 52, bounds.getY(), 46, bounds.getHeight());

    int midLeft = inputGainSlider.getRight() + 18;
    int midRight = outputGainSlider.getX() - 18;
    int midW = midRight - midLeft;

    auto midArea = juce::Rectangle<int> (midLeft, bounds.getY(), midW, bounds.getHeight());

    loadWavButton.setBounds (midArea.getX(), midArea.getY() + 2, 78, 22);
    presetSelector.setBounds (loadWavButton.getRight() + 6, midArea.getY() + 2, 175, 22);

    int fileInfoX = presetSelector.getRight() + 6;
    int btnX = midArea.getRight() - 180;
    int fileInfoW = std::max (50, btnX - fileInfoX - 6);
    fileInfoLabel.setBounds (fileInfoX, midArea.getY() + 2, fileInfoW, 22);

    playButton.setBounds (btnX, midArea.getY() + 2, 40, 22);
    pauseButton.setBounds (btnX + 44, midArea.getY() + 2, 40, 22);
    stopButton.setBounds (btnX + 88, midArea.getY() + 2, 40, 22);
    loopToggle.setBounds (btnX + 132, midArea.getY() + 2, 48, 22);

    progressBar.setBounds (midArea.getX(), midArea.getY() + 28, midArea.getWidth(), midArea.getHeight() - 30);
}

```

---

## Source/UI/TransportBarView.h
<a id='sourceuitransportbarviewh'></a>

```cpp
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

class TransportBarView : public juce::Component, public juce::Timer
{
public:
    TransportBarView (MasteringChainAudioProcessor& processorRef);
    ~TransportBarView() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

    void loadPreset (int presetIndex);

private:
    MasteringChainAudioProcessor& processor;

    juce::TextButton loadWavButton { "LOAD WAV" };
    juce::Label fileInfoLabel;

    juce::ComboBox presetSelector;

    juce::TextButton playButton { "PLAY" };
    juce::TextButton pauseButton { "PAUSE" };
    juce::TextButton stopButton { "STOP" };
    juce::ToggleButton loopToggle { "Loop" };

    WaveformProgressBar progressBar;

    juce::TextButton exportButton { "BOUNCE MASTER" };

    juce::Slider inputGainSlider;
    juce::Slider outputGainSlider;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inGainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outGainAttachment;

    std::unique_ptr<juce::FileChooser> fileChooser;

    void chooseWavFile();
    void exportMasterWav();

    void setParamValue (const juce::String& paramId, float value);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TransportBarView)
};

```

---

