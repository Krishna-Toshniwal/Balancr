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
    int getEstimatedBpm() const { return estimatedBpm; }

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
    int estimatedBpm = 0;
    bool loop = false;

    int estimateBpmFromReader (juce::AudioFormatReader* reader, const juce::File& file);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPlayer)
};
