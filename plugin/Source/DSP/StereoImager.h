#pragma once
#include <atomic>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class StereoImager {
public:
    enum class MonoMakerSlope {
        Slope12dB = 0,
        Slope24dB
    };

    StereoImager();
    ~StereoImager() = default;

    void prepare(double sampleRate, int maxBlockSize);
    void prepare(const juce::dsp::ProcessSpec& spec) {
        prepare(spec.sampleRate, static_cast<int>(spec.maximumBlockSize));
    }
    void reset();

    void setWidth(float newWidth); // 0.0 (mono) to 2.0 (wide), 1.0 = neutral
    void setMonoMakerEnabled(bool enabled);
    void setMonoMakerFreq(float freqHz); // 20 Hz to 300 Hz
    void setMonoMakerSlope(MonoMakerSlope slope);
    void setBalance(float newBalance); // -1.0 (L) to +1.0 (R), 0.0 = center
    // Backward-compatible alias
    void setPan(float newBalance) { setBalance(newBalance); }
    void setMonoSafeProtection(bool enableSafeCap);
    void setBypass(bool shouldBypass);

    void setParameters(float newWidth, float newMonoMakerFreq, float newBalance) {
        setWidth(newWidth);
        setMonoMakerFreq(newMonoMakerFreq);
        setBalance(newBalance);
    }

    void process(juce::AudioBuffer<float>& buffer);

    float getCorrelation() const { return correlation.load(std::memory_order_relaxed); }
    float getStereoCorrelation() const { return getCorrelation(); }
    bool isCorrelationWarning() const { return correlationWarning.load(std::memory_order_relaxed); }
    float getEffectiveWidth() const { return effectiveWidthMeter.load(std::memory_order_relaxed); }

private:
    double currentSampleRate = 44100.0;

    float targetWidth = 1.0f;
    bool monoMakerEnabled = false;
    float monoMakerFreq = 100.0f;
    MonoMakerSlope monoMakerSlope = MonoMakerSlope::Slope12dB;
    float targetBalance = 0.0f;
    bool monoSafeEnabled = false;
    std::atomic<bool> bypassed{false};

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> widthSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> balanceSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> monoMakerMixSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> masterWetSmooth;

    // Cascaded 2nd-order Butterworth HPF states on Side channel (1 stage = 12 dB/oct, 2 stages = 24 dB/oct)
    struct BiquadState {
        double z1 = 0.0;
        double z2 = 0.0;
        void reset() noexcept { z1 = z2 = 0.0; }
    };
    BiquadState hpfState1, hpfState2;
    double hpfB0 = 1.0, hpfB1 = 0.0, hpfB2 = 0.0, hpfA1 = 0.0, hpfA2 = 0.0;
    float lastAppliedMonoFreq = -1.0f;

    // Correlation & mono-safe protection state
    double corrLR = 0.0;
    double corrLL = 1e-9;
    double corrRR = 1e-9;
    float safeWidthCapGain = 1.0f;

    std::atomic<float> correlation{1.0f};
    std::atomic<bool> correlationWarning{false};
    std::atomic<float> effectiveWidthMeter{1.0f};

    void updateMonoMakerCoeffs();
};
