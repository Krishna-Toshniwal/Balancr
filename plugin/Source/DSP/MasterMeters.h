#pragma once
#include <array>
#include <atomic>
#include <cmath>
#include <algorithm>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class MasterMeters {
public:
    MasterMeters() = default;

    // UI-facing telemetry atomics & stereo scope ring
    std::atomic<float> currentSampleRate{44100.0f};
    std::atomic<uint64_t> audioActivityCounter{0};
    std::atomic<float> inputPeakL{0.0f}, inputPeakR{0.0f};
    std::atomic<float> outputPeakL{0.0f}, outputPeakR{0.0f};
    std::atomic<float> compLowGR{0.0f}, compMidGR{0.0f}, compHighGR{0.0f};
    std::atomic<float> saturatorDriveAmount{0.0f};
    std::atomic<float> stereoCorrelation{1.0f};
    std::atomic<float> imgEffectiveWidth{1.0f};
    std::atomic<bool> imgMonoMakerEnabled{false};
    std::atomic<float> imgMonoMakerFreq{100.0f};
    std::atomic<int> imgMonoMakerSlope{0};
    std::atomic<bool> imgSafeWidthActive{false};
    std::atomic<float> limiterGR{0.0f};
    std::atomic<float> limTruePeakDb{-100.0f};
    std::atomic<int> limLookaheadIdx{1};
    std::atomic<bool> limHighQuality{false};
    std::array<std::atomic<float>, 7> wireSignalLevel{};

    static constexpr int kStereoScopeSize = 512;
    static constexpr int stereoBufferSize = kStereoScopeSize;
    std::array<float, kStereoScopeSize> stereoBufferL{};
    std::array<float, kStereoScopeSize> stereoBufferR{};
    std::atomic<int> stereoWriteIndex{0};

    static constexpr int kFftRingSize = 4096;
    std::array<float, kFftRingSize> fftRing{};
    std::atomic<int> fftWriteIndex{0};

    std::array<float, kFftRingSize> exciterPreRing{};
    std::atomic<int> exciterPreWriteIndex{0};
    std::array<float, kFftRingSize> exciterPostRing{};
    std::atomic<int> exciterPostWriteIndex{0};

    // Time-domain snapshots for the Signal Map overlay. Stages are Input,
    // EQ, Dynamics, Exciter, Imager and Limiter respectively.
    static constexpr int kSignalMapStages = 6;
    static constexpr int kSignalMapScopeSize = 512;
    std::array<std::array<float, kSignalMapScopeSize>, kSignalMapStages> signalMapRings {};
    std::array<std::atomic<int>, kSignalMapStages> signalMapWriteIndices {};

    static void pushMonoToRing(const juce::AudioBuffer<float>& buffer,
                               std::array<float, kFftRingSize>& ring,
                               std::atomic<int>& writeIdxAtomic) {
        const int numCh = buffer.getNumChannels();
        const int numSamples = buffer.getNumSamples();
        if (numCh == 0 || numSamples == 0) return;
        const float* l = buffer.getReadPointer(0);
        const float* r = (numCh > 1) ? buffer.getReadPointer(1) : l;
        int idx = writeIdxAtomic.load(std::memory_order_relaxed);
        for (int i = 0; i < numSamples; ++i) {
            ring[static_cast<size_t>(idx)] = 0.5f * (l[i] + r[i]);
            idx = (idx + 1) % kFftRingSize;
        }
        writeIdxAtomic.store(idx, std::memory_order_relaxed);
    }

    void pushExciterPreBlock(const juce::AudioBuffer<float>& buffer) {
        pushMonoToRing(buffer, exciterPreRing, exciterPreWriteIndex);
    }

    void pushExciterPostBlock(const juce::AudioBuffer<float>& buffer) {
        pushMonoToRing(buffer, exciterPostRing, exciterPostWriteIndex);
    }

    void pushSignalMapStage(int stage, const juce::AudioBuffer<float>& buffer) {
        if (stage < 0 || stage >= kSignalMapStages)
            return;

        const int numCh = buffer.getNumChannels();
        const int numSamples = buffer.getNumSamples();
        if (numCh == 0 || numSamples == 0)
            return;

        const float* l = buffer.getReadPointer(0);
        const float* r = (numCh > 1) ? buffer.getReadPointer(1) : l;
        auto& ring = signalMapRings[static_cast<size_t> (stage)];
        auto& writeIdx = signalMapWriteIndices[static_cast<size_t> (stage)];
        int idx = writeIdx.load(std::memory_order_relaxed);
        for (int i = 0; i < numSamples; ++i) {
            ring[static_cast<size_t> (idx)] = 0.5f * (l[i] + r[i]);
            idx = (idx + 1) % kSignalMapScopeSize;
        }
        writeIdx.store(idx, std::memory_order_release);
    }

    void pushAudioBlock(const juce::AudioBuffer<float>& buffer) {
        const int numCh = buffer.getNumChannels();
        const int numSamples = buffer.getNumSamples();
        if (numCh == 0 || numSamples == 0) return;

        const float* l = buffer.getReadPointer(0);
        const float* r = (numCh > 1) ? buffer.getReadPointer(1) : l;

        // Full-rate consecutive samples for 4096-point FFT analyzer
        int fIdx = fftWriteIndex.load(std::memory_order_relaxed);
        for (int i = 0; i < numSamples; ++i) {
            fftRing[static_cast<size_t>(fIdx)] = 0.5f * (l[i] + r[i]);
            fIdx = (fIdx + 1) % kFftRingSize;
        }
        fftWriteIndex.store(fIdx, std::memory_order_relaxed);
    }

    void pushImagerPostBlock(const juce::AudioBuffer<float>& buffer) {
        const int numCh = buffer.getNumChannels();
        const int numSamples = buffer.getNumSamples();
        if (numCh == 0 || numSamples == 0) return;

        const float* l = buffer.getReadPointer(0);
        const float* r = (numCh > 1) ? buffer.getReadPointer(1) : l;
        int idx = stereoWriteIndex.load(std::memory_order_relaxed);
        // Push consecutive full-rate samples so the vectorscope traces true phase trajectories
        for (int i = 0; i < numSamples; ++i) {
            stereoBufferL[static_cast<size_t>(idx)] = l[i];
            stereoBufferR[static_cast<size_t>(idx)] = r[i];
            idx = (idx + 1) % kStereoScopeSize;
        }
        stereoWriteIndex.store(idx, std::memory_order_relaxed);
    }

    void prepare(double sampleRate) {
        sr = std::max(8000.0, sampleRate);
        peakDecayCoeff = static_cast<float>(std::exp(-1.0 / (0.300 * sr)));
        rmsCoeff = static_cast<float>(std::exp(-1.0 / (0.100 * sr)));
        corrCoeff = std::exp(-1.0 / (0.100 * sr));

        computeKWeightingCoeffs(sr);

        // 3.0s short-term LUFS sliding ring of 100 ms blocks (30 blocks)
        blockSize100ms = std::max(64, static_cast<int>(std::lround(sr * 0.100)));
        reset();
    }

    void reset() {
        inPeakL = inPeakR = 0.0f;
        inTruePeakL = inTruePeakR = 0.0f;
        outPeakL = outPeakR = 0.0f;
        outTruePeakL = outTruePeakR = 0.0f;
        outRmsSqL = outRmsSqR = 0.0f;
        corrLR = 0.0;
        corrLL = 1e-9;
        corrRR = 1e-9;

        for (auto& s : kStage1In) s.reset();
        for (auto& s : kStage2In) s.reset();
        for (auto& s : kStage1Out) s.reset();
        for (auto& s : kStage2Out) s.reset();
        for (auto& h : prevIn) h.fill(0.0f);
        for (auto& h : prevOut) h.fill(0.0f);

        shortTermBlocks.fill(0.0);
        shortTermIdx = 0;
        shortTermCount = 0;
        blockSampleCount = 0;
        blockEnergySum = 0.0;

        integratedEnergySum = 0.0;
        integratedBlockCount = 0;

        inPeakDb.store(-100.0f, std::memory_order_relaxed);
        inTruePeakDb.store(-100.0f, std::memory_order_relaxed);
        outPeakLDb.store(-100.0f, std::memory_order_relaxed);
        outPeakRDb.store(-100.0f, std::memory_order_relaxed);
        outTruePeakDb.store(-100.0f, std::memory_order_relaxed);
        outRmsLDb.store(-100.0f, std::memory_order_relaxed);
        outRmsRDb.store(-100.0f, std::memory_order_relaxed);
        lufsShortTerm.store(-100.0f, std::memory_order_relaxed);
        lufsIntegrated.store(-100.0f, std::memory_order_relaxed);
        stereoCorrelation.store(1.0f, std::memory_order_relaxed);
        inputPeakL.store(0.0f, std::memory_order_relaxed);
        inputPeakR.store(0.0f, std::memory_order_relaxed);
        outputPeakL.store(0.0f, std::memory_order_relaxed);
        outputPeakR.store(0.0f, std::memory_order_relaxed);
        compLowGR.store(0.0f, std::memory_order_relaxed);
        compMidGR.store(0.0f, std::memory_order_relaxed);
        compHighGR.store(0.0f, std::memory_order_relaxed);
        saturatorDriveAmount.store(0.0f, std::memory_order_relaxed);
        limiterGR.store(0.0f, std::memory_order_relaxed);
        for (auto& w : wireSignalLevel) w.store(0.0f, std::memory_order_relaxed);
        stereoBufferL.fill(0.0f);
        stereoBufferR.fill(0.0f);
        stereoWriteIndex.store(0, std::memory_order_relaxed);
        fftRing.fill(0.0f);
        fftWriteIndex.store(0, std::memory_order_relaxed);
        exciterPreRing.fill(0.0f);
        exciterPreWriteIndex.store(0, std::memory_order_relaxed);
        exciterPostRing.fill(0.0f);
        exciterPostWriteIndex.store(0, std::memory_order_relaxed);
        for (auto& ring : signalMapRings) ring.fill(0.0f);
        for (auto& idx : signalMapWriteIndices) idx.store(0, std::memory_order_relaxed);
    }

    void processInput(const juce::AudioBuffer<float>& buffer) {
        const int numCh = buffer.getNumChannels();
        const int numSamples = buffer.getNumSamples();
        if (numCh == 0 || numSamples == 0)
            return;

        const float* l = buffer.getReadPointer(0);
        const float* r = (numCh > 1) ? buffer.getReadPointer(1) : l;

        for (int i = 0; i < numSamples; ++i) {
            float absL = std::abs(l[i]);
            float absR = std::abs(r[i]);
            inPeakL = std::max(absL, inPeakL * peakDecayCoeff);
            inPeakR = std::max(absR, inPeakR * peakDecayCoeff);

            float tpL = estimateTruePeak4x(l[i], prevIn[0]);
            float tpR = estimateTruePeak4x(r[i], prevIn[1]);
            inTruePeakL = std::max(tpL, inTruePeakL * peakDecayCoeff);
            inTruePeakR = std::max(tpR, inTruePeakR * peakDecayCoeff);
        }

        float peakLin = std::max(inPeakL, inPeakR);
        float tpLin = std::max(inTruePeakL, inTruePeakR);
        inPeakDb.store((peakLin > 1e-5f) ? 20.0f * std::log10(peakLin) : -100.0f, std::memory_order_relaxed);
        inTruePeakDb.store((tpLin > 1e-5f) ? 20.0f * std::log10(tpLin) : -100.0f, std::memory_order_relaxed);
    }

    void processOutput(const juce::AudioBuffer<float>& buffer) {
        const int numCh = buffer.getNumChannels();
        const int numSamples = buffer.getNumSamples();
        if (numCh == 0 || numSamples == 0)
            return;

        const float* l = buffer.getReadPointer(0);
        const float* r = (numCh > 1) ? buffer.getReadPointer(1) : l;

        float blockMaxAbs = 0.0f;
        for (int i = 0; i < numSamples; ++i) {
            float sl = l[i];
            float srSample = r[i];

            float absL = std::abs(sl);
            float absR = std::abs(srSample);
            blockMaxAbs = std::max(blockMaxAbs, std::max(absL, absR));
            outPeakL = std::max(absL, outPeakL * peakDecayCoeff);
            outPeakR = std::max(absR, outPeakR * peakDecayCoeff);

            float tpL = estimateTruePeak4x(sl, prevOut[0]);
            float tpR = estimateTruePeak4x(srSample, prevOut[1]);
            outTruePeakL = std::max(tpL, outTruePeakL * peakDecayCoeff);
            outTruePeakR = std::max(tpR, outTruePeakR * peakDecayCoeff);

            outRmsSqL = rmsCoeff * outRmsSqL + (1.0f - rmsCoeff) * (sl * sl);
            outRmsSqR = rmsCoeff * outRmsSqR + (1.0f - rmsCoeff) * (srSample * srSample);

            double dl = static_cast<double>(sl);
            double dr = static_cast<double>(srSample);
            corrLR = corrCoeff * corrLR + (1.0 - corrCoeff) * (dl * dr);
            corrLL = corrCoeff * corrLL + (1.0 - corrCoeff) * (dl * dl);
            corrRR = corrCoeff * corrRR + (1.0 - corrCoeff) * (dr * dr);

            // BS.1770-4 K-weighted LUFS accumulation
            double kl = runBiquad(runBiquad(dl, kB1, kA1, kStage1Out[0]), kB2, kA2, kStage2Out[0]);
            double kr = runBiquad(runBiquad(dr, kB1, kA1, kStage1Out[1]), kB2, kA2, kStage2Out[1]);
            blockEnergySum += (kl * kl + kr * kr);
            ++blockSampleCount;

            if (blockSampleCount >= blockSize100ms) {
                double meanSq = blockEnergySum / static_cast<double>(blockSampleCount);
                shortTermBlocks[static_cast<size_t>(shortTermIdx)] = meanSq;
                shortTermIdx = (shortTermIdx + 1) % 30;
                shortTermCount = std::min(30, shortTermCount + 1);

                double stSum = 0.0;
                for (int b = 0; b < shortTermCount; ++b)
                    stSum += shortTermBlocks[static_cast<size_t>(b)];
                double stMean = stSum / static_cast<double>(std::max(1, shortTermCount));
                float stLufs = (stMean > 1e-10) ? static_cast<float>(-0.691 + 10.0 * std::log10(stMean)) : -100.0f;
                lufsShortTerm.store(stLufs, std::memory_order_relaxed);

                // Absolute gate at -70 LUFS for integrated loudness
                if (stLufs > -70.0f) {
                    integratedEnergySum += meanSq;
                    ++integratedBlockCount;
                    double intMean = integratedEnergySum / static_cast<double>(integratedBlockCount);
                    float intLufs = (intMean > 1e-10) ? static_cast<float>(-0.691 + 10.0 * std::log10(intMean)) : -100.0f;
                    lufsIntegrated.store(intLufs, std::memory_order_relaxed);
                }

                blockEnergySum = 0.0;
                blockSampleCount = 0;
            }
        }

        auto toDb = [](float v) { return (v > 1e-5f) ? 20.0f * std::log10(v) : -100.0f; };
        outPeakLDb.store(toDb(outPeakL), std::memory_order_relaxed);
        outPeakRDb.store(toDb(outPeakR), std::memory_order_relaxed);
        outTruePeakDb.store(toDb(std::max(outTruePeakL, outTruePeakR)), std::memory_order_relaxed);
        outRmsLDb.store(toDb(std::sqrt(std::max(0.0f, outRmsSqL))), std::memory_order_relaxed);
        outRmsRDb.store(toDb(std::sqrt(std::max(0.0f, outRmsSqR))), std::memory_order_relaxed);

        double denom = std::sqrt(std::max(1e-18, corrLL * corrRR));
        float corr = static_cast<float>(std::clamp(corrLR / denom, -1.0, 1.0));
        stereoCorrelation.store(corr, std::memory_order_relaxed);
        if (blockMaxAbs > 1e-5f)
            audioActivityCounter.fetch_add(1, std::memory_order_relaxed);
    }

    float getInputPeakDb() const { return inPeakDb.load(std::memory_order_relaxed); }
    float getInputTruePeakDb() const { return inTruePeakDb.load(std::memory_order_relaxed); }
    float getOutputPeakLDb() const { return outPeakLDb.load(std::memory_order_relaxed); }
    float getOutputPeakRDb() const { return outPeakRDb.load(std::memory_order_relaxed); }
    float getOutputTruePeakDb() const { return outTruePeakDb.load(std::memory_order_relaxed); }
    float getOutputRmsLDb() const { return outRmsLDb.load(std::memory_order_relaxed); }
    float getOutputRmsRDb() const { return outRmsRDb.load(std::memory_order_relaxed); }
    float getShortTermLufs() const { return lufsShortTerm.load(std::memory_order_relaxed); }
    float getIntegratedLufs() const { return lufsIntegrated.load(std::memory_order_relaxed); }
    float getStereoCorrelation() const { return stereoCorrelation.load(std::memory_order_relaxed); }

private:
    struct BiquadState {
        double z1 = 0.0, z2 = 0.0;
        void reset() noexcept { z1 = z2 = 0.0; }
    };

    double sr = 44100.0;
    float peakDecayCoeff = 0.9999f;
    float rmsCoeff = 0.9997f;
    double corrCoeff = 0.9997;

    float inPeakL = 0.0f, inPeakR = 0.0f;
    float inTruePeakL = 0.0f, inTruePeakR = 0.0f;
    float outPeakL = 0.0f, outPeakR = 0.0f;
    float outTruePeakL = 0.0f, outTruePeakR = 0.0f;
    float outRmsSqL = 0.0f, outRmsSqR = 0.0f;

    double corrLR = 0.0, corrLL = 1e-9, corrRR = 1e-9;

    // 4-point Catmull-Rom history per channel for 4x inter-sample true-peak estimation
    std::array<std::array<float, 4>, 2> prevIn{};
    std::array<std::array<float, 4>, 2> prevOut{};

    // BS.1770-4 K-weighting coefficients (pre-filter high-shelf + RLB high-pass)
    std::array<double, 3> kB1{1.0, 0.0, 0.0};
    std::array<double, 2> kA1{0.0, 0.0};
    std::array<double, 3> kB2{1.0, 0.0, 0.0};
    std::array<double, 2> kA2{0.0, 0.0};
    std::array<BiquadState, 2> kStage1In, kStage2In, kStage1Out, kStage2Out;

    int blockSize100ms = 4410;
    int blockSampleCount = 0;
    double blockEnergySum = 0.0;
    std::array<double, 30> shortTermBlocks{};
    int shortTermIdx = 0;
    int shortTermCount = 0;
    double integratedEnergySum = 0.0;
    int integratedBlockCount = 0;

    std::atomic<float> inPeakDb{-100.0f};
    std::atomic<float> inTruePeakDb{-100.0f};
    std::atomic<float> outPeakLDb{-100.0f};
    std::atomic<float> outPeakRDb{-100.0f};
    std::atomic<float> outTruePeakDb{-100.0f};
    std::atomic<float> outRmsLDb{-100.0f};
    std::atomic<float> outRmsRDb{-100.0f};
    std::atomic<float> lufsShortTerm{-100.0f};
    std::atomic<float> lufsIntegrated{-100.0f};

    static float estimateTruePeak4x(float x, std::array<float, 4>& h) noexcept {
        h[0] = h[1];
        h[1] = h[2];
        h[2] = h[3];
        h[3] = x;

        float peak = std::abs(h[1]);
        // Evaluate Catmull-Rom cubic at t = 0.25, 0.50, 0.75 between h[1] and h[2]
        const float p0 = h[0], p1 = h[1], p2 = h[2], p3 = h[3];
        const float a = -0.5f * p0 + 1.5f * p1 - 1.5f * p2 + 0.5f * p3;
        const float b = p0 - 2.5f * p1 + 2.0f * p2 - 0.5f * p3;
        const float c = -0.5f * p0 + 0.5f * p2;
        const float d = p1;

        for (float t : {0.25f, 0.50f, 0.75f}) {
            float y = ((a * t + b) * t + c) * t + d;
            peak = std::max(peak, std::abs(y));
        }
        return peak;
    }

    static double runBiquad(double x, const std::array<double, 3>& b,
                            const std::array<double, 2>& a, BiquadState& s) noexcept {
        double y = b[0] * x + s.z1;
        s.z1 = b[1] * x - a[0] * y + s.z2;
        s.z2 = b[2] * x - a[1] * y;
        return y;
    }

    void computeKWeightingCoeffs(double sampleRate) {
        // Stage 1: +4 dB high-shelf at 1681.97 Hz, Q = 0.707175
        constexpr double kPi = 3.14159265358979323846;
        double f0 = 1681.974450955533;
        double G = 3.999843853973347;
        double Q1 = 0.7071752369554196;
        double K1 = std::tan(kPi * f0 / sampleRate);
        double Vh = std::pow(10.0, G / 20.0);
        double Vb = std::pow(Vh, 0.4996667741545416);
        double a0_1 = 1.0 + K1 / Q1 + K1 * K1;
        kB1[0] = (Vh + Vb * K1 / Q1 + K1 * K1) / a0_1;
        kB1[1] = 2.0 * (K1 * K1 - Vh) / a0_1;
        kB1[2] = (Vh - Vb * K1 / Q1 + K1 * K1) / a0_1;
        kA1[0] = 2.0 * (K1 * K1 - 1.0) / a0_1;
        kA1[1] = (1.0 - K1 / Q1 + K1 * K1) / a0_1;

        // Stage 2: RLB 2nd-order high-pass at 38.135 Hz, Q = 0.500327
        double f2 = 38.13547087602444;
        double Q2 = 0.5003270373238773;
        double K2 = std::tan(kPi * f2 / sampleRate);
        double a0_2 = 1.0 + K2 / Q2 + K2 * K2;
        kB2[0] = 1.0 / a0_2;
        kB2[1] = -2.0 / a0_2;
        kB2[2] = 1.0 / a0_2;
        kA2[0] = 2.0 * (K2 * K2 - 1.0) / a0_2;
        kA2[1] = (1.0 - K2 / Q2 + K2 * K2) / a0_2;
    }
};

using ModuleMeters = MasterMeters;

class SpectrumProcessor {
public:
    static constexpr int fftOrder = 12;
    static constexpr int fftSize = 1 << fftOrder; // 4096
    static constexpr int numBins = 256;

    SpectrumProcessor() : forwardFFT(fftOrder), window(fftSize, juce::dsp::WindowingFunction<float>::hann) {
        spectrumData.fill(0.0f);
        rawBins.fill(0.0f);
        fftData.fill(0.0f);
    }

    void processNextBlock(const ModuleMeters& meters) {
        const int wIdx = meters.fftWriteIndex.load(std::memory_order_relaxed);
        const int ringSz = ModuleMeters::kFftRingSize;
        for (int i = 0; i < fftSize; ++i) {
            int sIdx = (wIdx - fftSize + i + ringSz) % ringSz;
            fftData[static_cast<size_t>(i)] = meters.fftRing[static_cast<size_t>(sIdx)];
        }
        std::fill(fftData.begin() + fftSize, fftData.end(), 0.0f);
        window.multiplyWithWindowingTable(fftData.data(), fftSize);
        forwardFFT.performFrequencyOnlyForwardTransform(fftData.data());

        const float sr = std::max(8000.0f, meters.currentSampleRate.load(std::memory_order_relaxed));
        const float hannScale = 4.0f / static_cast<float>(fftSize);

        for (int i = 0; i < numBins; ++i) {
            float normBin = static_cast<float>(i) / static_cast<float>(numBins - 1);
            float freq = 20.0f * std::pow(20000.0f / 20.0f, normBin);

            // Fractional bin with linear interpolation (eliminates low-freq stair-stepping)
            float exactBin = freq * static_cast<float>(fftSize) / sr;
            int bin0 = std::clamp(static_cast<int>(std::floor(exactBin)), 1, fftSize / 2 - 2);
            int bin1 = bin0 + 1;
            float frac = std::clamp(exactBin - static_cast<float>(bin0), 0.0f, 1.0f);

            float mag = (fftData[static_cast<size_t>(bin0)] * (1.0f - frac) +
                         fftData[static_cast<size_t>(bin1)] * frac) * hannScale;

            // Gentle +3 dB/oct tilt so music spectrum reads naturally across 20Hz..20kHz
            float tiltDb = 3.0f * std::log2(std::max(1.0f, freq / 1000.0f));
            float db = ((mag > 1e-6f) ? 20.0f * std::log10(mag) : -100.0f) + tiltDb;
            rawBins[static_cast<size_t>(i)] = std::clamp((db + 84.0f) / 84.0f, 0.0f, 1.0f);
        }

        // Smooth spatial 3-tap filter + temporal ballistics
        for (int i = 0; i < numBins; ++i) {
            float prev = rawBins[static_cast<size_t>(std::max(0, i - 1))];
            float curr = rawBins[static_cast<size_t>(i)];
            float next = rawBins[static_cast<size_t>(std::min(numBins - 1, i + 1))];
            float smoothed = 0.25f * prev + 0.50f * curr + 0.25f * next;
            spectrumData[static_cast<size_t>(i)] = 0.72f * spectrumData[static_cast<size_t>(i)] + 0.28f * smoothed;
        }
    }

    const std::array<float, numBins>& getSpectrumData() const { return spectrumData; }

    static void computeRingSpectrum(const std::array<float, ModuleMeters::kFftRingSize>& ring,
                                    int wIdx,
                                    float sr,
                                    juce::dsp::FFT& fft,
                                    juce::dsp::WindowingFunction<float>& win,
                                    std::array<float, fftSize * 2>& workFft,
                                    float* outBins,
                                    int outNumBins) {
        const int ringSz = ModuleMeters::kFftRingSize;
        for (int i = 0; i < fftSize; ++i) {
            int sIdx = (wIdx - fftSize + i + ringSz) % ringSz;
            workFft[static_cast<size_t>(i)] = ring[static_cast<size_t>(sIdx)];
        }
        std::fill(workFft.begin() + fftSize, workFft.end(), 0.0f);
        win.multiplyWithWindowingTable(workFft.data(), fftSize);
        fft.performFrequencyOnlyForwardTransform(workFft.data());

        const float hannScale = 4.0f / static_cast<float>(fftSize);
        for (int i = 0; i < outNumBins; ++i) {
            float normBin = static_cast<float>(i) / static_cast<float>(std::max(1, outNumBins - 1));
            float freq = 20.0f * std::pow(20000.0f / 20.0f, normBin);
            float exactBin = freq * static_cast<float>(fftSize) / sr;
            int bin0 = std::clamp(static_cast<int>(std::floor(exactBin)), 1, fftSize / 2 - 2);
            int bin1 = bin0 + 1;
            float frac = std::clamp(exactBin - static_cast<float>(bin0), 0.0f, 1.0f);
            float mag = (workFft[static_cast<size_t>(bin0)] * (1.0f - frac) +
                         workFft[static_cast<size_t>(bin1)] * frac) * hannScale;
            float tiltDb = 3.0f * std::log2(std::max(1.0f, freq / 1000.0f));
            float db = ((mag > 1e-6f) ? 20.0f * std::log10(mag) : -100.0f) + tiltDb;
            float val = std::clamp((db + 60.0f) / 60.0f, 0.0f, 1.0f);
            outBins[i] = 0.72f * outBins[i] + 0.28f * val;
        }
    }

private:
    juce::dsp::FFT forwardFFT;
    juce::dsp::WindowingFunction<float> window;
    std::array<float, fftSize * 2> fftData;
    std::array<float, numBins> rawBins;
    std::array<float, numBins> spectrumData;
};
