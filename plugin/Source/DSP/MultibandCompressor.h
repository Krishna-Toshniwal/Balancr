#pragma once
#include <array>
#include <atomic>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class MultibandCompressor {
public:
    struct BandParams {
        float thresholdDb = -16.0f;
        float ratio = 1.0f;
        float attackMs = 20.0f;
        float releaseMs = 150.0f;
        float makeupGainDb = 0.0f;
        float kneeDb = 4.0f;          // Soft knee width in dB (0 = hard knee)
        float detectorBlend = 0.25f;  // 0.0 = Peak, 1.0 = RMS
        float lookaheadMs = 0.0f;     // 0.0 .. 5.0 ms
        float sidechainHpfHz = 0.0f;  // 0 = off, else 20..250 Hz 2nd-order HPF on detector
        bool bypass = false;
        bool solo = false;
        bool mute = false;
    };

    MultibandCompressor();
    ~MultibandCompressor() = default;

    void prepare(double sampleRate, int maxBlockSize);
    void prepare(const juce::dsp::ProcessSpec& spec) {
        prepare(spec.sampleRate, static_cast<int>(spec.maximumBlockSize));
    }
    void reset();

    void setCrossoverFrequencies(float lowMidHz, float midHighHz);
    void setLowBandParams(const BandParams& p) { lowParams = p; }
    void setMidBandParams(const BandParams& p) { midParams = p; }
    void setHighBandParams(const BandParams& p) { highParams = p; }
    void setLowBandParams(float thresh, float ratio, float attack, float release,
                          float makeup, bool bypass, bool mute, bool solo) {
        lowParams.thresholdDb = thresh; lowParams.ratio = ratio;
        lowParams.attackMs = attack; lowParams.releaseMs = release;
        lowParams.makeupGainDb = makeup; lowParams.bypass = bypass;
        lowParams.mute = mute; lowParams.solo = solo;
    }
    void setMidBandParams(float thresh, float ratio, float attack, float release,
                          float makeup, bool bypass, bool mute, bool solo) {
        midParams.thresholdDb = thresh; midParams.ratio = ratio;
        midParams.attackMs = attack; midParams.releaseMs = release;
        midParams.makeupGainDb = makeup; midParams.bypass = bypass;
        midParams.mute = mute; midParams.solo = solo;
    }
    void setHighBandParams(float thresh, float ratio, float attack, float release,
                           float makeup, bool bypass, bool mute, bool solo) {
        highParams.thresholdDb = thresh; highParams.ratio = ratio;
        highParams.attackMs = attack; highParams.releaseMs = release;
        highParams.makeupGainDb = makeup; highParams.bypass = bypass;
        highParams.mute = mute; highParams.solo = solo;
    }
    void setBypass(bool shouldBypass);
    int getLatencySamples() const { return fixedLatencySamples; }

    void process(juce::AudioBuffer<float>& buffer);

    float getLowGainReductionDb() const { return lowGrDb.load(std::memory_order_relaxed); }
    float getMidGainReductionDb() const { return midGrDb.load(std::memory_order_relaxed); }
    float getHighGainReductionDb() const { return highGrDb.load(std::memory_order_relaxed); }
    float getMaxGainReductionDb() const;

private:
    struct CompressorBand {
        float envelopeDb = 0.0f;
        float rmsSq = 0.0f;
        float lastGrDb = 0.0f;

        // 2nd-order sidechain HPF state per channel (up to 2 channels)
        struct BiquadState {
            double z1 = 0.0;
            double z2 = 0.0;
            void reset() noexcept { z1 = z2 = 0.0; }
        };
        std::array<BiquadState, 2> scHpfState;
        double scB0 = 1.0, scB1 = 0.0, scB2 = 0.0, scA1 = 0.0, scA2 = 0.0;
        float lastScHpfHz = -1.0f;

        // Preallocated lookahead delay line (stereo)
        juce::AudioBuffer<float> delayBuffer;
        int delayWritePos = 0;
        int delayCapacity = 1;

        juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> makeupLinear;

        void reset(double sr);
        void updateSidechainHpf(float hpfHz, double sr);
        void process(juce::AudioBuffer<float>& buffer, int numSamples,
                     const BandParams& params, double sr);
    };

    double currentSampleRate = 44100.0;
    int allocatedBlockSize = 512;

    float targetLowMidFreq = 250.0f;
    float targetMidHighFreq = 3500.0f;
    float appliedLowMidFreq = 250.0f;
    float appliedMidHighFreq = 3500.0f;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Multiplicative> lowMidSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Multiplicative> midHighSmooth;

    // 3-way phase-matched LR4 crossover:
    // Low path:  lowMidLP  -> lowPhaseAllpass(midHigh)
    // High/Mid:  lowMidHP  -> midHighLP (Mid) & midHighHP (High)
    juce::dsp::LinkwitzRileyFilter<float> lowMidLP;
    juce::dsp::LinkwitzRileyFilter<float> lowMidHP;
    juce::dsp::LinkwitzRileyFilter<float> lowPhaseAllpass;
    juce::dsp::LinkwitzRileyFilter<float> midHighLP;
    juce::dsp::LinkwitzRileyFilter<float> midHighHP;

    BandParams lowParams, midParams, highParams;
    CompressorBand lowComp, midComp, highComp;

    std::atomic<bool> bypassed{false};
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> masterWetSmooth;

    std::atomic<float> lowGrDb{0.0f};
    std::atomic<float> midGrDb{0.0f};
    std::atomic<float> highGrDb{0.0f};

    // Preallocated work buffers (zero allocations in process())
    juce::AudioBuffer<float> dryBuffer;
    juce::AudioBuffer<float> lowBuffer;
    juce::AudioBuffer<float> midHighBuffer;
    juce::AudioBuffer<float> midBuffer;
    juce::AudioBuffer<float> highBuffer;

    // Fixed PDC delay lines (5 ms total) so toggling bypass or lookahead never shifts timing
    int fixedLatencySamples = 240;
    juce::AudioBuffer<float> dryDelayBuffer;
    juce::AudioBuffer<float> postDelayBuffer;
    int pdcWritePos = 0;
    int pdcCapacity = 256;

    void applyCrossoverFrequencies(float lowMid, float midHigh);
    void processChunk(juce::AudioBuffer<float>& chunk, int numSamples);
};
