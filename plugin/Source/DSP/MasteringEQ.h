#pragma once
#include <array>
#include <atomic>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class MasteringEQ {
public:
    enum class FilterType {
        Peak = 0,
        Bell = 0,
        LowShelf,
        HighShelf,
        LowCut,
        HighCut,
        BandPass,
        Notch
    };

    enum class Routing {
        Stereo = 0,
        Mid,
        Side,
        Left,
        Right
    };

    struct BandParams {
        bool enabled = false;
        bool bypassed = false;
        FilterType type = FilterType::Peak;
        Routing routing = Routing::Stereo;
        int slope = 0; // 0 = 12 dB/oct, 1 = 24 dB/oct
        float freqHz = 1000.0f;
        float gainDb = 0.0f;
        float q = 0.707f;
    };

    static constexpr int kNumBands = 8;
    static constexpr int numBands = 8;

    MasteringEQ();
    ~MasteringEQ() = default;

    void prepare(double sampleRate, int maxBlockSize);
    void prepare(const juce::dsp::ProcessSpec& spec) {
        prepare(spec.sampleRate, static_cast<int>(spec.maximumBlockSize));
    }
    void reset();

    void setBand(int bandIndex, const BandParams& params) { setBandParams(bandIndex, params); }
    void setBandParams(int bandIndex, const BandParams& params);
    BandParams getBand(int bandIndex) const { return getBandParams(bandIndex); }
    BandParams getBandParams(int bandIndex) const;

    void setSoloedBand(int bandIndex); // -1 for none
    void setListenBand(int bandIndex) { setSoloedBand(bandIndex); }
    int getSoloedBand() const { return soloedBand.load(std::memory_order_relaxed); }

    void setBypass(bool shouldBypass);
    bool getBypass() const { return bypassed.load(std::memory_order_relaxed); }

    void process(juce::AudioBuffer<float>& buffer);
    template <typename ProcessContext>
    void process(const ProcessContext& context) {
        auto& outBlock = context.getOutputBlock();
        if (context.isBypassed) return;
        float* ptrs[2] = {
            outBlock.getChannelPointer(0),
            outBlock.getNumChannels() > 1 ? outBlock.getChannelPointer(1) : outBlock.getChannelPointer(0)
        };
        juce::AudioBuffer<float> wrapper(ptrs, static_cast<int>(outBlock.getNumChannels()),
                                         static_cast<int>(outBlock.getNumSamples()));
        process(wrapper);
    }

    // Returns combined magnitude response in linear gain (for UI curve drawing)
    double getMagnitudeForFrequency(double freq) const;
    double getBandMagnitudeForFrequency(int bandIndex, double freq) const;

private:
    struct SVFCoeffs {
        double g = 0.0;
        double k = 1.4142135623730951;
        double a1 = 0.0;
        double a2 = 0.0;
        double a3 = 0.0;
        double m0 = 1.0;
        double m1 = 0.0;
        double m2 = 0.0;
    };

    struct SVFState {
        double ic1eq = 0.0;
        double ic2eq = 0.0;

        void reset() noexcept {
            ic1eq = 0.0;
            ic2eq = 0.0;
        }
    };

    struct BandDSP {
        BandParams params;
        bool active = false;
        bool cascaded24dB = false;

        SVFCoeffs curr;
        SVFCoeffs start;
        SVFCoeffs target;

        // Smoothing counters (fixed duration in ms, sample-rate independent)
        int smoothSamplesLeft = 0;
        int smoothTotalSamples = 512;

        // Discrete switch crossfade (topology / routing / slope / enable / bypass)
        int xfadeSamplesLeft = 0;
        int xfadeTotalSamples = 512;
        bool prevActive = false;
        bool prevCascaded24dB = false;
        Routing prevRouting = Routing::Stereo;
        SVFCoeffs prevCoeffs;
        SVFState prevStateL1, prevStateR1;
        SVFState prevStateL2, prevStateR2;

        // Current filter states (up to 2 cascaded 12 dB/oct stages for 24 dB/oct)
        SVFState stateL1, stateR1;
        SVFState stateL2, stateR2;
    };

    double currentSampleRate = 44100.0;
    int smoothDurationSamples = 529; // ~12 ms at 44.1 kHz
    std::array<BandDSP, numBands> bands;
    std::atomic<int> soloedBand{-1};
    std::atomic<bool> bypassed{false};

    // Click-free master bypass crossfade
    float masterWetGain = 1.0f;
    float masterWetStep = 0.0f;
    int masterBypassSamplesLeft = 0;

    // Band-pass listen filter state (when soloing a band)
    SVFCoeffs listenCoeffs;
    SVFState listenStateL, listenStateR;

    void computeSVFCoeffs(const BandParams& p, SVFCoeffs& c) const;
    static void snapBandToTarget(BandDSP& b) noexcept;
    static double processSVFSample(double x, const SVFCoeffs& c, SVFState& s) noexcept;
    static double processBandSample(double x, bool active, bool cascaded24dB,
                                    const SVFCoeffs& c, SVFState& s1, SVFState& s2) noexcept;
    static void stepBandSmoothing(BandDSP& b) noexcept;

    double getSVFMagnitude(const BandParams& p, double freq) const;
};
