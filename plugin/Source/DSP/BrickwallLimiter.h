#pragma once
#include <atomic>
#include <memory>
#include <vector>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class BrickwallLimiter {
public:
    enum class LookaheadMode {
        Ms1 = 0,
        Ms3,
        Ms5
    };

    BrickwallLimiter();
    ~BrickwallLimiter() = default;

    void prepare(double sampleRate, int maxBlockSize);
    void prepare(const juce::dsp::ProcessSpec& spec) {
        prepare(spec.sampleRate, static_cast<int>(spec.maximumBlockSize));
    }
    void reset();

    void setInputDriveDb(float driveDb);
    // Backward-compatible alias for setInputDriveDb
    void setThresholdDb(float driveDb) { setInputDriveDb(driveDb); }
    void setCeilingDb(float ceilingDb);
    void setReleaseMs(float releaseMs);
    void setLookaheadMode(LookaheadMode mode);
    void setHighQuality(bool enable8x);
    void setBypass(bool shouldBypass);

    // Backward-compatible helper for legacy bool toggle
    void setFastLookahead(bool fast) {
        setLookaheadMode(fast ? LookaheadMode::Ms1 : LookaheadMode::Ms3);
    }

    void setParameters(float driveDb, float newCeilingDb, float newReleaseMs, bool fast) {
        setInputDriveDb(driveDb);
        setCeilingDb(newCeilingDb);
        setReleaseMs(newReleaseMs);
        setFastLookahead(fast);
    }

    int getLatencySamples() const;

    void process(juce::AudioBuffer<float>& buffer);

    float getGainReductionDb() const { return currentGrDb.load(std::memory_order_relaxed); }
    float getCurrentGainReductionDb() const { return getGainReductionDb(); }
    float getOutputPeakDb() const { return currentOutPeakDb.load(std::memory_order_relaxed); }

private:
    double currentSampleRate = 44100.0;
    int allocatedBlockSize = 512;

    float inputDriveDb = 0.0f;
    float ceilingDb = -1.0f;
    float releaseMs = 80.0f;
    LookaheadMode lookaheadMode = LookaheadMode::Ms3;
    bool highQuality8x = false;
    std::atomic<bool> bypassed{false};

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> driveLinearSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> ceilingLinearSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> wetSmooth;

    // 4x (factor 2) and 8x (factor 3) oversamplers for true-peak detection
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampler4x;
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampler8x;

    // Preallocated work buffers (zero allocations in process)
    juce::AudioBuffer<float> dryBuffer;
    juce::AudioBuffer<float> drivenBuffer;
    juce::AudioBuffer<float> delayBuffer;
    juce::AudioBuffer<float> dryDelayBuffer;
    juce::AudioBuffer<float> postDelayBuffer;

    // Lookahead & gain scheduling ring buffers
    int delayCapacity = 1;
    int delayWritePos = 0;
    int pdcWritePos = 0;
    int lookaheadSamples = 132;
    int fixedLatencySamples = 221;

    std::vector<float> reqGainRing;
    std::vector<int> minDeque; // Monotone deque indices for O(1) sliding window min
    int dequeHead = 0;
    int dequeTail = 0;
    int sampleCounter = 0;

    // Moving average smoothing ring over lookaheadSamples
    std::vector<float> avgRing;
    int avgRingPos = 0;
    double avgSum = 0.0;

    // Hold + adaptive release state
    float heldGain = 1.0f;
    int holdSamplesLeft = 0;
    float adaptiveReleaseState = 0.0f; // Tracks sustained limiting intensity

    std::atomic<float> currentGrDb{0.0f};
    std::atomic<float> currentOutPeakDb{-100.0f};

    int computeLookaheadSamples() const;
    void processChunk(juce::AudioBuffer<float>& chunk, int numSamples);
};
