#pragma once
#include <array>
#include <atomic>
#include <memory>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class Saturator {
public:
    enum class Mode {
        Tape = 0,
        Tube,
        SoftClip
    };
    using SaturationMode = Mode;

    Saturator();
    ~Saturator() = default;

    void prepare(double sampleRate, int maxBlockSize);
    void prepare(const juce::dsp::ProcessSpec& spec) {
        prepare(spec.sampleRate, static_cast<int>(spec.maximumBlockSize));
    }
    void reset();

    void setMode(Mode newMode);
    void setDriveDb(float newDriveDb);
    void setWarmth(float newWarmth);        // 0.0 (bright/flat) .. 1.0 (warm)
    void setMix(float newMix);              // 0.0 .. 1.0 (equal-power wet/dry blend)
    void setInputTrimDb(float trimDb);
    void setOutputTrimDb(float trimDb);
    void setAutoGain(bool enableAutoGain);
    void setBypass(bool shouldBypass);

    int getLatencySamples() const { return static_cast<int>(std::lround(dryDelaySamples)); }

    void setParameters(Mode newMode, float newDriveDb, float newWarmth, float newMix) {
        setMode(newMode);
        setDriveDb(newDriveDb);
        setWarmth(newWarmth);
        setMix(newMix);
    }

    float getCurrentDriveActivity() const {
        return bypassed.load(std::memory_order_relaxed) ? 0.0f : std::clamp(driveDb / 24.0f, 0.0f, 1.0f);
    }

    void process(juce::AudioBuffer<float>& buffer);

private:
    double currentSampleRate = 44100.0;
    int allocatedBlockSize = 512;

    Mode targetMode = Mode::Tape;
    Mode prevMode = Mode::Tape;
    int modeXfadeSamplesLeft = 0;
    int modeXfadeTotalSamples = 661; // ~15 ms

    float driveDb = 0.0f;
    float warmth = 0.25f;
    float mix = 1.0f;
    float inputTrimDb = 0.0f;
    float outputTrimDb = 0.0f;
    bool autoGainEnabled = true;
    std::atomic<bool> bypassed{false};

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> driveGainSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> warmthSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> mixSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> inTrimSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> outTrimSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> masterWetSmooth;

    // 4x oversampling (factor 2) for all nonlinear transfer functions
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampler4x;
    std::unique_ptr<juce::dsp::Oversampling<float>> prevOversampler4x;

    // 1st-order DC blocker state (at oversampled rate, 8 Hz)
    struct DCBlocker {
        double x1 = 0.0;
        double y1 = 0.0;
        double r = 0.9997;
        void prepare(double sr) noexcept {
            r = std::exp(-2.0 * 3.14159265358979323846 * 8.0 / std::max(8000.0, sr));
            reset();
        }
        void reset() noexcept { x1 = y1 = 0.0; }
        float process(float x) noexcept {
            double xd = static_cast<double>(x);
            double y = xd - x1 + r * y1;
            x1 = xd;
            y1 = y;
            return static_cast<float>(y);
        }
    };
    std::array<DCBlocker, 2> dcBlockerCurr;
    std::array<DCBlocker, 2> dcBlockerPrev;

    // Gentle 1-pole post-saturation warmth LP filter per channel
    std::array<float, 2> lpState{0.0f, 0.0f};

    // Preallocated work buffers & latency-matched dry delay line
    juce::AudioBuffer<float> dryBuffer;
    juce::AudioBuffer<float> dryDelayBuffer;
    juce::AudioBuffer<float> wetBuffer;
    juce::AudioBuffer<float> prevWetBuffer;
    std::vector<float> driveGainPerSample;
    int dryDelayWritePos = 0;
    int dryDelayCapacity = 128;
    float dryDelaySamples = 0.0f;

    static float applyShaper(Mode m, float x, float driveGain, bool autoGain) noexcept;
    void processModeBlock(juce::dsp::Oversampling<float>& os,
                          std::array<DCBlocker, 2>& dc,
                          Mode m,
                          juce::AudioBuffer<float>& buf,
                          int numSamples);
    void processChunk(juce::AudioBuffer<float>& chunk, int numSamples);
};
