#include "ColorBassResonator.h"
#include <algorithm>

ColorBassResonator::ColorBassResonator()
{
    for (auto& v : voices)
    {
        v.buffer.resize (8192, 0.0f);
        v.reset();
    }
    updateVoicesFromChord();
}

void ColorBassResonator::prepare (double sr, int maxBlockSize)
{
    sampleRate = sr > 0.0 ? sr : 44100.0;
    juce::ignoreUnused (maxBlockSize);

    int bufferSize = static_cast<int> (sampleRate / 20.0) + 128; // down to 20Hz
    for (auto& v : voices)
    {
        v.buffer.assign (static_cast<size_t> (bufferSize), 0.0f);
        v.reset();
    }

    fastEnv = 0.0f;
    slowEnv = 0.0f;
    currentTransient.store (0.0f);

    if (midiControlActive.load())
        updateVoicesFromMidi();
    else
        updateVoicesFromChord();
}

void ColorBassResonator::reset()
{
    for (auto& v : voices)
        v.reset();

    heldMidiNotes.clear();
    midiControlActive.store (false);
    fastEnv = 0.0f;
    slowEnv = 0.0f;
    currentTransient.store (0.0f);
}

void ColorBassResonator::setBypass (bool bypassed)
{
    bypass = bypassed;
}

float ColorBassResonator::noteToFrequency (float note) const
{
    return 440.0f * std::pow (2.0f, (note - 69.0f) / 12.0f);
}

juce::String ColorBassResonator::getNoteName (int rootNote)
{
    static const char* noteNames[] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    int idx = (rootNote % 12 + 12) % 12;
    return noteNames[idx];
}

juce::String ColorBassResonator::getChordName (ChordType chord)
{
    switch (chord)
    {
        case Chord_Unison:      return "UNISON";
        case Chord_Octaves:     return "OCTAVES";
        case Chord_PowerFifth:  return "POWER 5th";
        case Chord_Minor:       return "MINOR TRIAD";
        case Chord_Major:       return "MAJOR TRIAD";
        case Chord_Minor7th:    return "MINOR 7th";
        case Chord_Major7th:    return "MAJOR 7th";
        case Chord_Minor9th:    return "MINOR 9th";
        case Chord_Sus4:        return "SUS4";
        default:                return "CUSTOM";
    }
}

void ColorBassResonator::updateVoicesFromChord()
{
    int baseMidi = (oct + 1) * 12 + root; // e.g. Oct 3 C = 48 (C3)
    std::vector<int> intervals;

    switch (chordMode)
    {
        case Chord_Unison:
            intervals = { 0, 0, 12, 12 };
            break;
        case Chord_Octaves:
            intervals = { 0, 12, 24, 36 };
            break;
        case Chord_PowerFifth:
            intervals = { 0, 7, 12, 19 };
            break;
        case Chord_Minor:
            intervals = { 0, 3, 7, 12, 15 };
            break;
        case Chord_Major:
            intervals = { 0, 4, 7, 12, 16 };
            break;
        case Chord_Minor7th:
            intervals = { 0, 3, 7, 10, 15, 19 };
            break;
        case Chord_Major7th:
            intervals = { 0, 4, 7, 11, 16, 19 };
            break;
        case Chord_Minor9th:
            intervals = { 0, 3, 7, 10, 14, 15 };
            break;
        case Chord_Sus4:
            intervals = { 0, 5, 7, 12, 17 };
            break;
        default:
            intervals = { 0, 12 };
            break;
    }

    int numActive = std::min (static_cast<int> (intervals.size()), maxVoices);
    for (int i = 0; i < maxVoices; ++i)
    {
        if (i < numActive)
        {
            voices[i].active = true;
            voices[i].midiNote = baseMidi + intervals[static_cast<size_t> (i)];

            // Subtle detune spread across voices for lush chorusing
            float detuneCents = (i % 2 == 1 ? 1.0f : -1.0f) * (i * 1.5f) * spread;
            float freq = noteToFrequency (static_cast<float> (voices[i].midiNote) + detuneCents * 0.01f);
            voices[i].targetFreq = freq;

            float panSign = (i % 2 == 0) ? -1.0f : 1.0f;
            voices[i].pan = (numActive > 1) ? panSign * spread * std::min (1.0f, (i + 1) * 0.35f) : 0.0f;
        }
        else
        {
            voices[i].active = false;
        }
    }
}

void ColorBassResonator::updateVoicesFromMidi()
{
    if (heldMidiNotes.empty())
    {
        updateVoicesFromChord();
        return;
    }

    int numActive = std::min (static_cast<int> (heldMidiNotes.size()), maxVoices);
    for (int i = 0; i < maxVoices; ++i)
    {
        if (i < numActive)
        {
            voices[i].active = true;
            voices[i].midiNote = heldMidiNotes[static_cast<size_t> (i)];
            float freq = noteToFrequency (static_cast<float> (voices[i].midiNote));
            voices[i].targetFreq = freq;

            float panSign = (i % 2 == 0) ? -1.0f : 1.0f;
            voices[i].pan = (numActive > 1) ? panSign * spread * 0.75f : 0.0f;
        }
        else
        {
            voices[i].active = false;
        }
    }
}

void ColorBassResonator::setParameters (int rootNote, int octave, ChordType chord,
                                        float decayTimeSec, float dampingFreqHz,
                                        float stereoSpread, float transientDuck, float wetMix)
{
    bool chordChanged = (root != rootNote || oct != octave || chordMode != chord || spread != stereoSpread);

    root = rootNote;
    oct = octave;
    chordMode = chord;
    decaySeconds = juce::jlimit (0.05f, 4.0f, decayTimeSec);
    dampFreq = juce::jlimit (500.0f, 20000.0f, dampingFreqHz);
    spread = juce::jlimit (0.0f, 1.0f, stereoSpread);
    transDuck = juce::jlimit (0.0f, 1.0f, transientDuck);
    mix = juce::jlimit (0.0f, 1.0f, wetMix);

    if (chordChanged && ! midiControlActive.load())
    {
        updateVoicesFromChord();
    }
}

void ColorBassResonator::processMidi (const juce::MidiBuffer& midiMessages)
{
    for (const auto metadata : midiMessages)
    {
        auto msg = metadata.getMessage();
        if (msg.isNoteOn())
        {
            int note = msg.getNoteNumber();
            if (std::find (heldMidiNotes.begin(), heldMidiNotes.end(), note) == heldMidiNotes.end())
            {
                heldMidiNotes.push_back (note);
                std::sort (heldMidiNotes.begin(), heldMidiNotes.end());
            }
            midiControlActive.store (true);
            midiTimeoutCounter = 0;
            updateVoicesFromMidi();
        }
        else if (msg.isNoteOff())
        {
            int note = msg.getNoteNumber();
            heldMidiNotes.erase (std::remove (heldMidiNotes.begin(), heldMidiNotes.end(), note), heldMidiNotes.end());
            if (heldMidiNotes.empty())
            {
                midiControlActive.store (false);
                updateVoicesFromChord();
            }
            else
            {
                updateVoicesFromMidi();
            }
        }
    }
}

int ColorBassResonator::getNumActiveVoices() const
{
    int count = 0;
    for (const auto& v : voices)
        if (v.active) ++count;
    return count;
}

ColorBassResonator::ActiveVoiceInfo ColorBassResonator::getVoiceInfo (int index) const
{
    if (index >= 0 && index < maxVoices)
    {
        return { voices[index].targetFreq, voices[index].currentFreq,
                 voices[index].energy, voices[index].midiNote, voices[index].pan };
    }
    return {};
}

void ColorBassResonator::process (juce::AudioBuffer<float>& buffer)
{
    if (bypass)
        return;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();
    if (numSamples == 0 || numChannels == 0)
        return;

    float* left = buffer.getWritePointer (0);
    float* right = (numChannels > 1) ? buffer.getWritePointer (1) : left;

    // Damping one-pole filter coeff: alpha = exp(-2pi * fc / fs)
    float dampCoeff = std::exp (-juce::MathConstants<float>::twoPi * dampFreq / static_cast<float> (sampleRate));
    // Highpass filter at 35Hz in feedback to prevent DC/sub buildup
    float hpfCoeff = std::exp (-juce::MathConstants<float>::twoPi * 35.0f / static_cast<float> (sampleRate));

    // Transient follower smoothing factors
    const float fastAttack = 0.08f;
    const float fastRelease = 0.015f;
    const float slowRate = 0.002f;

    float peakTransEnergy = 0.0f;

    for (int n = 0; n < numSamples; ++n)
    {
        float inL = left[n];
        float inR = right[n];
        float inMono = 0.5f * (inL + inR);
        float inAbs = std::abs (inMono);

        // 1. Transient Envelope Follower
        if (inAbs > fastEnv)
            fastEnv += fastAttack * (inAbs - fastEnv);
        else
            fastEnv += fastRelease * (inAbs - fastEnv);

        slowEnv += slowRate * (inAbs - slowEnv);
        float transDelta = std::max (0.0f, fastEnv - slowEnv * 1.5f);
        float transFactor = juce::jlimit (0.0f, 1.0f, transDelta * 3.5f);
        if (transFactor > peakTransEnergy)
            peakTransEnergy = transFactor;

        // Comb excitation ducking: suppress resonator feed during sharp attack
        // so the punchy raw dubstep transient snaps clean through!
        float excitationGain = 1.0f - transDuck * transFactor * 0.85f;
        float exciter = inMono * excitationGain;

        float wetL = 0.0f;
        float wetR = 0.0f;
        int activeVoiceCount = 0;

        // 2. Process Resonator Voices
        for (auto& v : voices)
        {
            if (! v.active)
                continue;

            ++activeVoiceCount;

            // Frequency smoothing
            v.currentFreq += 0.01f * (v.targetFreq - v.currentFreq);
            float targetDelay = static_cast<float> (sampleRate) / std::max (20.0f, v.currentFreq);
            v.delaySamples += 0.05f * (targetDelay - v.delaySamples);

            // T60 Decay to feedback gain: g = 10^(-3 / (f0 * T60))
            float fbGain = std::pow (10.0f, -3.0f / (std::max (20.0f, v.currentFreq) * decaySeconds));
            fbGain = juce::jlimit (0.1f, 0.995f, fbGain);

            // Read interpolated delay sample
            float delayed = v.readFractional (v.delaySamples);

            // LPF Damping
            v.lpfState = v.lpfState * dampCoeff + delayed * (1.0f - dampCoeff);

            // HPF Sub Cleanup
            float hpOut = v.lpfState - v.hpfState;
            v.hpfState = v.hpfState * hpfCoeff + v.lpfState * (1.0f - hpfCoeff);

            // Soft saturation inside feedback loop: analog warmth & prevents blowup
            float saturated = std::tanh (hpOut * 0.85f) * 1.15f;

            // Resonator output & write to feedback delay line
            float nodeOut = delayed;
            float toDelay = exciter + saturated * fbGain;

            v.buffer[static_cast<size_t> (v.writePos)] = toDelay;
            v.writePos = (v.writePos + 1) % static_cast<int> (v.buffer.size());

            // Track voice energy for visualizer
            v.energy = v.energy * 0.99f + std::abs (nodeOut) * 0.01f;

            // Stereo Pan distribution
            float pL = 0.5f * (1.0f - v.pan);
            float pR = 0.5f * (1.0f + v.pan);

            wetL += nodeOut * pL;
            wetR += nodeOut * pR;
        }

        // Voice count gain normalization
        if (activeVoiceCount > 0)
        {
            float norm = 1.0f / std::sqrt (static_cast<float> (activeVoiceCount));
            wetL *= norm;
            wetR *= norm;
        }

        // 3. Dry / Wet Blend with Transient Punch Preservation
        // Dry transient punch snaps through prominently
        float dryL = inL;
        float dryR = inR;

        left[n]  = dryL * (1.0f - mix) + wetL * mix;
        right[n] = dryR * (1.0f - mix) + wetR * mix;
    }

    currentTransient.store (peakTransEnergy);
}
