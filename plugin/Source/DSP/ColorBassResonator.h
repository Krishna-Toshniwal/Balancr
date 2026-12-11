#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_core/juce_core.h>
#include <vector>
#include <array>
#include <atomic>
#include <cmath>

class ColorBassResonator
{
public:
    enum ChordType
    {
        Chord_Unison = 0,
        Chord_Octaves,
        Chord_PowerFifth,
        Chord_Minor,
        Chord_Major,
        Chord_Minor7th,
        Chord_Major7th,
        Chord_Minor9th,
        Chord_Sus4,
        Chord_Count
    };

    ColorBassResonator();
    ~ColorBassResonator() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void reset();

    void setBypass (bool bypassed);
    bool isBypassed() const { return bypass; }

    void setParameters (int rootNote, int octave, ChordType chord,
                        float decayTimeSec, float dampingFreqHz,
                        float stereoSpread, float transientDuck, float wetMix);

    void processMidi (const juce::MidiBuffer& midiMessages);
    void process (juce::AudioBuffer<float>& buffer);

    // Readouts for visualizer
    struct ActiveVoiceInfo
    {
        float targetFreq = 440.0f;
        float currentFreq = 440.0f;
        float amplitude = 0.0f;
        int midiNote = 69;
        float pan = 0.0f; // -1 to +1
    };

    int getNumActiveVoices() const;
    ActiveVoiceInfo getVoiceInfo (int index) const;
    bool isMidiActive() const { return midiControlActive.load(); }
    float getCurrentTransientEnergy() const { return currentTransient.load(); }

    static juce::String getChordName (ChordType chord);
    static juce::String getNoteName (int rootNote);

private:
    struct ResonatorVoice
    {
        std::vector<float> buffer;
        int writePos = 0;
        float delaySamples = 100.0f;
        float targetDelaySamples = 100.0f;

        // Feedback filter states
        float lpfState = 0.0f;
        float hpfState = 0.0f;
        float prevInput = 0.0f;

        float targetFreq = 440.0f;
        float currentFreq = 440.0f;
        int midiNote = 60;
        float pan = 0.0f;
        float energy = 0.0f;
        bool active = false;

        void reset()
        {
            std::fill (buffer.begin(), buffer.end(), 0.0f);
            writePos = 0;
            lpfState = 0.0f;
            hpfState = 0.0f;
            prevInput = 0.0f;
            energy = 0.0f;
        }

        inline float readFractional (float delay) const
        {
            float readPos = static_cast<float> (writePos) - delay;
            while (readPos < 0.0f)
                readPos += static_cast<float> (buffer.size());

            int idx0 = static_cast<int> (readPos);
            float frac = readPos - static_cast<float> (idx0);
            int idx1 = (idx0 + 1) % static_cast<int> (buffer.size());

            return buffer[static_cast<size_t> (idx0)] * (1.0f - frac) +
                   buffer[static_cast<size_t> (idx1)] * frac;
        }
    };

    static constexpr int maxVoices = 8;
    std::array<ResonatorVoice, maxVoices> voices;

    double sampleRate = 44100.0;
    bool bypass = true;

    int root = 0; // 0 = C
    int oct = 3;
    ChordType chordMode = Chord_Minor7th;
    float decaySeconds = 0.8f;
    float dampFreq = 8000.0f;
    float spread = 0.7f;
    float transDuck = 0.4f;
    float mix = 0.75f;

    // MIDI tracking state
    std::atomic<bool> midiControlActive { false };
    std::vector<int> heldMidiNotes;
    int midiTimeoutCounter = 0;

    // Transient detector
    float fastEnv = 0.0f;
    float slowEnv = 0.0f;
    std::atomic<float> currentTransient { 0.0f };

    void updateVoicesFromChord();
    void updateVoicesFromMidi();
    float noteToFrequency (float note) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ColorBassResonator)
};
