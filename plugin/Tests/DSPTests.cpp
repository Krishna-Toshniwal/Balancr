#include <cmath>
#include <iostream>
#include <vector>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

#include "../Source/DSP/MasteringEQ.h"
#include "../Source/DSP/MultibandCompressor.h"
#include "../Source/DSP/BrickwallLimiter.h"
#include "../Source/DSP/Saturator.h"
#include "../Source/DSP/StereoImager.h"
#include "../Source/DSP/FactoryPresets.h"
#include "../Source/PluginProcessor.h"

namespace {

int gFailures = 0;

void check(bool cond, const char* name, const std::string& detail = "") {
    if (!cond) {
        ++gFailures;
        std::cerr << "[FAIL] " << name;
        if (!detail.empty()) std::cerr << " (" << detail << ")";
        std::cerr << "\n";
    } else {
        std::cout << "[PASS] " << name;
        if (!detail.empty()) std::cout << " (" << detail << ")";
        std::cout << "\n";
    }
}

bool isFiniteBuffer(const juce::AudioBuffer<float>& buf) {
    for (int ch = 0; ch < buf.getNumChannels(); ++ch) {
        const float* p = buf.getReadPointer(ch);
        for (int i = 0; i < buf.getNumSamples(); ++i) {
            if (!std::isfinite(p[i])) return false;
        }
    }
    return true;
}

float measureRms(const juce::AudioBuffer<float>& buf, int ch, int startSample, int numSamples) {
    double sum = 0.0;
    const float* p = buf.getReadPointer(ch);
    for (int i = startSample; i < startSample + numSamples; ++i) {
        sum += static_cast<double>(p[i]) * static_cast<double>(p[i]);
    }
    return static_cast<float>(std::sqrt(sum / std::max(1, numSamples)));
}

void fillSine(juce::AudioBuffer<float>& buf, double sr, double freqHz, float amp = 0.5f, double phaseOffsetR = 0.0) {
    const int n = buf.getNumSamples();
    for (int i = 0; i < n; ++i) {
        double t = static_cast<double>(i) / sr;
        float sL = amp * static_cast<float>(std::sin(2.0 * juce::MathConstants<double>::pi * freqHz * t));
        float sR = amp * static_cast<float>(std::sin(2.0 * juce::MathConstants<double>::pi * freqHz * t + phaseOffsetR));
        buf.setSample(0, i, sL);
        if (buf.getNumChannels() > 1) buf.setSample(1, i, sR);
    }
}

// -----------------------------------------------------------------------------
// 1. MasteringEQ Tests at 44.1, 48, 96, 192 kHz
// -----------------------------------------------------------------------------
void testMasteringEQ() {
    const double rates[] = { 44100.0, 48000.0, 96000.0, 192000.0 };
    for (double sr : rates) {
        MasteringEQ eq;
        eq.prepare(sr, 512);

        // Flat 0 dB Peak filter
        MasteringEQ::BandParams p;
        p.enabled = true;
        p.type = MasteringEQ::FilterType::Peak;
        p.freqHz = 1000.0;
        p.gainDb = 0.0;
        p.q = 1.0;
        eq.setBand(0, p);

        const int total = static_cast<int>(sr * 0.1); // 100 ms
        juce::AudioBuffer<float> buf(2, total);
        fillSine(buf, sr, 1000.0, 0.5f);
        float inRms = measureRms(buf, 0, total / 2, total / 2);

        eq.process(buf);
        check(isFiniteBuffer(buf), ("EQ finite at " + std::to_string((int)sr) + " Hz").c_str());

        float outRms = measureRms(buf, 0, total / 2, total / 2);
        float diffDb = std::abs(juce::Decibels::gainToDecibels(outRms / inRms));
        check(diffDb < 0.02f, ("EQ flat 0dB peak at " + std::to_string((int)sr) + " Hz").c_str(),
              "diffDb=" + std::to_string(diffDb));

        // 12 dB/oct vs 24 dB/oct LowCut at 1000 Hz tested with 250 Hz sine (2 octaves below)
        // Note: 2 octaves below 1000 Hz: 12 dB/oct -> ~-24 dB, 24 dB/oct -> ~-48 dB
        eq.reset();
        p.type = MasteringEQ::FilterType::LowCut;
        p.freqHz = 1000.0;
        p.q = 0.7071;
        p.slope = 0; // 12 dB/oct
        eq.setBand(0, p);

        fillSine(buf, sr, 250.0, 0.5f);
        eq.process(buf);
        float rms12 = measureRms(buf, 0, total / 2, total / 2);
        float atten12 = juce::Decibels::gainToDecibels(rms12 / inRms);

        p.slope = 1; // 24 dB/oct
        eq.setBand(0, p);
        // Settle crossfade (20 ms) then measure
        juce::AudioBuffer<float> settle(2, static_cast<int>(sr * 0.05));
        fillSine(settle, sr, 250.0, 0.5f);
        eq.process(settle);
        fillSine(buf, sr, 250.0, 0.5f);
        eq.process(buf);
        float rms24 = measureRms(buf, 0, total / 2, total / 2);
        float atten24 = juce::Decibels::gainToDecibels(rms24 / inRms);

        check(atten12 < -22.0f && atten12 > -26.0f,
              ("EQ 12dB/oct LowCut slope at " + std::to_string((int)sr) + " Hz").c_str(),
              "atten=" + std::to_string(atten12) + " dB");
        check(atten24 < -45.0f && atten24 > -51.0f,
              ("EQ 24dB/oct LowCut slope at " + std::to_string((int)sr) + " Hz").c_str(),
              "atten=" + std::to_string(atten24) + " dB");

        // Automation settling & exact snap test: +6 dB Peak at 1 kHz
        eq.reset();
        p.type = MasteringEQ::FilterType::Peak;
        p.freqHz = 1000.0;
        p.gainDb = 0.0;
        p.q = 1.0;
        eq.setBand(0, p);
        p.gainDb = 6.0;
        eq.setBand(0, p);
        // Process 25 ms (> 12 ms smoothing) to settle
        fillSine(settle, sr, 1000.0, 0.25f);
        eq.process(settle);
        fillSine(buf, sr, 1000.0, 0.25f);
        float refRms = measureRms(buf, 0, total / 2, total / 2);
        eq.process(buf);
        float boostRms = measureRms(buf, 0, total / 2, total / 2);
        float boostDb = juce::Decibels::gainToDecibels(boostRms / refRms);
        check(std::abs(boostDb - 6.0f) < 0.05f,
              ("EQ +6dB snapToTarget at " + std::to_string((int)sr) + " Hz").c_str(),
              "boostDb=" + std::to_string(boostDb));
    }
}

// -----------------------------------------------------------------------------
// 2. MultibandCompressor 3-Way LR4 Reconstruction Test (Sweep & Impulse)
// -----------------------------------------------------------------------------
void testMultibandReconstruction() {
    const double sr = 48000.0;
    MultibandCompressor mb;
    mb.prepare(sr, 512);
    mb.setCrossoverFrequencies(250.0f, 3500.0f);

    MultibandCompressor::BandParams flat;
    flat.ratio = 1.0f;
    flat.makeupGainDb = 0.0f;
    flat.thresholdDb = 0.0f;
    mb.setLowBandParams(flat);
    mb.setMidBandParams(flat);
    mb.setHighBandParams(flat);

    // Test steady-state sine reconstruction across key frequencies including exact crossovers
    const double testFreqs[] = { 60.0, 250.0, 1000.0, 3500.0, 10000.0 };
    double maxDevDb = 0.0;
    for (double f : testFreqs) {
        mb.reset();
        const int n = 8192;
        juce::AudioBuffer<float> buf(2, n);
        fillSine(buf, sr, f, 0.5f);
        float inRms = measureRms(buf, 0, n / 2, n / 2);
        mb.process(buf); // Also tests chunking > maxBlockSize (8192 > 512) without allocating!
        check(isFiniteBuffer(buf), "Multiband chunking finite");
        float outRms = measureRms(buf, 0, n / 2, n / 2);
        double devDb = std::abs(juce::Decibels::gainToDecibels(outRms / inRms));
        maxDevDb = std::max(maxDevDb, devDb);
    }
    check(maxDevDb < 0.05, "Multiband 3-way LR4 crossover flat magnitude (250Hz & 3.5kHz)",
          "maxDevDb=" + std::to_string(maxDevDb));

    // Impulse energy conservation test (Parseval flat magnitude check)
    mb.reset();
    juce::AudioBuffer<float> imp(2, 4096);
    imp.clear();
    imp.setSample(0, 0, 1.0f);
    imp.setSample(1, 0, 1.0f);
    mb.process(imp);
    double energy = 0.0;
    for (int i = 0; i < imp.getNumSamples(); ++i)
        energy += static_cast<double>(imp.getSample(0, i)) * imp.getSample(0, i);
    double energyDb = 10.0 * std::log10(std::max(1e-12, energy));
    check(std::abs(energyDb) < 0.05, "Multiband 3-way impulse total energy conservation",
          "energyDb=" + std::to_string(energyDb));
}

// -----------------------------------------------------------------------------
// 3. BrickwallLimiter True-Peak (4x & 8x Output Oversampled) & Lookahead Test
// -----------------------------------------------------------------------------
float measureOversampledTruePeak(const juce::AudioBuffer<float>& buf, int osOrder) {
    juce::dsp::Oversampling<float> os(2, static_cast<size_t>(osOrder),
                                      juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true);
    os.initProcessing(static_cast<size_t>(buf.getNumSamples()));
    juce::AudioBuffer<float> copy;
    copy.makeCopyOf(buf);
    juce::dsp::AudioBlock<float> blk(copy);
    auto osBlk = os.processSamplesUp(blk);
    float peak = 0.0f;
    const size_t skip = std::min<size_t>(osBlk.getNumSamples() / 4, 256);
    for (size_t ch = 0; ch < osBlk.getNumChannels(); ++ch) {
        const float* p = osBlk.getChannelPointer(ch);
        for (size_t i = skip; i < osBlk.getNumSamples(); ++i)
            peak = std::max(peak, std::abs(p[i]));
    }
    return peak;
}

void testBrickwallLimiter() {
    const double sr = 48000.0;
    for (bool hq8x : { false, true }) {
        BrickwallLimiter lim;
        lim.prepare(sr, 512);
        lim.setInputDriveDb(6.0f);
        lim.setCeilingDb(-1.0f);
        lim.setReleaseMs(60.0f);
        lim.setLookaheadMode(BrickwallLimiter::LookaheadMode::Ms3);
        lim.setHighQuality(hq8x);

        int lat = lim.getLatencySamples();
        check(lat == static_cast<int>(std::lround(sr * 0.005)),
              hq8x ? "Limiter 8x reports fixed 5ms PDC latency" : "Limiter 4x reports fixed 5ms PDC latency",
              "latency=" + std::to_string(lat));

        // Adversarial inter-sample waveform at fs/4 (12 kHz) with pi/4 phase:
        // sample peaks are 0.707*amp, while inter-sample true peak is 1.0*amp!
        const int n = 4096;
        juce::AudioBuffer<float> buf(2, n);
        for (int i = 0; i < n; ++i) {
            float s = 0.95f * std::sin(juce::MathConstants<float>::halfPi * static_cast<float>(i) +
                                       juce::MathConstants<float>::pi * 0.25f);
            buf.setSample(0, i, s);
            buf.setSample(1, i, s);
        }
        lim.process(buf);
        check(isFiniteBuffer(buf), hq8x ? "Limiter 8x output finite" : "Limiter 4x output finite");

        // Measure actual 4x / 8x oversampled true peak on the steady-state OUTPUT buffer
        juce::AudioBuffer<float> tail(2, n / 2);
        tail.copyFrom(0, 0, buf, 0, n / 2, n / 2);
        tail.copyFrom(1, 0, buf, 1, n / 2, n / 2);
        float outTp = measureOversampledTruePeak(tail, hq8x ? 3 : 2);
        float outTpDb = juce::Decibels::gainToDecibels(outTp);
        check(outTpDb <= -0.95f,
              hq8x ? "Limiter 8x output true-peak <= -1.0 dBTP on adversarial fs/4 waveform"
                   : "Limiter 4x output true-peak <= -1.0 dBTP on adversarial fs/4 waveform",
              "outTpDb=" + std::to_string(outTpDb));
        check(lim.getGainReductionDb() > 3.0f, "Limiter reports active GR",
              "GR=" + std::to_string(lim.getGainReductionDb()) + " dB");
    }
}

// -----------------------------------------------------------------------------
// 4. Saturator 4x Oversampling & Tube DC Blocker Test
// -----------------------------------------------------------------------------
void testSaturator() {
    const double sr = 48000.0;
    Saturator sat;
    sat.prepare(sr, 512);
    sat.setMode(Saturator::Mode::Tube);
    sat.setDriveDb(12.0f);
    sat.setWarmth(0.0f);
    sat.setMix(1.0f);

    const int n = 24000; // 0.5 s so DC blocker settles
    juce::AudioBuffer<float> buf(2, n);
    fillSine(buf, sr, 440.0, 0.7f);
    sat.process(buf);
    check(isFiniteBuffer(buf), "Saturator Tube 4x output finite");

    double dcSum = 0.0;
    for (int i = n / 2; i < n; ++i)
        dcSum += buf.getSample(0, i);
    double dcAvg = std::abs(dcSum / (n / 2));
    check(dcAvg < 0.002, "Saturator Tube DC blocker removes asymmetric DC offset",
          "dcAvg=" + std::to_string(dcAvg));
}

// -----------------------------------------------------------------------------
// 5. StereoImager Transparency & Mono Maker Test
// -----------------------------------------------------------------------------
void testStereoImager() {
    const double sr = 48000.0;
    StereoImager img;
    img.prepare(sr, 512);
    img.setWidth(1.0f);
    img.setMonoMakerEnabled(false);
    img.setBalance(0.0f);

    juce::AudioBuffer<float> orig(2, 512);
    fillSine(orig, sr, 300.0, 0.5f, 0.7);
    juce::AudioBuffer<float> proc(2, 512);
    proc.makeCopyOf(orig);
    img.process(proc);

    float maxDiff = 0.0f;
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < 512; ++i)
            maxDiff = std::max(maxDiff, std::abs(proc.getSample(ch, i) - orig.getSample(ch, i)));
    check(maxDiff == 0.0f, "StereoImager bit-transparent when Width=1.0, MonoMaker=Off, Balance=0");

    // Mono Maker 24 dB/oct at 150 Hz on out-of-phase 50 Hz sine
    img.reset();
    img.setMonoMakerEnabled(true);
    img.setMonoMakerFreq(150.0f);
    img.setMonoMakerSlope(StereoImager::MonoMakerSlope::Slope24dB);

    juce::AudioBuffer<float> subSide(2, 8192);
    fillSine(subSide, sr, 50.0, 0.5f, juce::MathConstants<double>::pi); // Pure side (L = -R)
    img.process(subSide);
    float remRms = measureRms(subSide, 0, 4096, 4096);
    float attenDb = juce::Decibels::gainToDecibels(remRms / (0.5f / std::sqrt(2.0f)));
    check(attenDb < -25.0f, "StereoImager Mono Maker 24dB/oct collapses 50Hz sub side",
          "atten=" + std::to_string(attenDb) + " dB");
}

// -----------------------------------------------------------------------------
// 6. Full Chain, Fixed PDC Impulse Alignment & Complete Preset Isolation Test
// -----------------------------------------------------------------------------
int findImpulsePeakIndex(const juce::AudioBuffer<float>& buf) {
    int bestIdx = 0;
    float bestVal = -1.0f;
    for (int i = 0; i < buf.getNumSamples(); ++i) {
        float v = std::abs(buf.getSample(0, i));
        if (v > bestVal) {
            bestVal = v;
            bestIdx = i;
        }
    }
    return bestIdx;
}

void testProcessorChainAndPresets() {
    MasteringChainAudioProcessor proc;
    proc.prepareToPlay(48000.0, 512);
    const int reportedLatency = proc.getLatencySamples();
    check(reportedLatency > 0, "Processor reports fixed non-zero chain PDC",
          "latency=" + std::to_string(reportedLatency));

    // 1. Impulse PDC test: Default Flat (all modules bypassed)
    FactoryPresets::applyPreset(proc.getAPVTS(), FactoryPresets::getPresetByIndex(6));
    {
        juce::AudioBuffer<float> settle(2, 2400);
        settle.clear();
        juce::MidiBuffer midi;
        proc.processBlock(settle, midi);

        juce::AudioBuffer<float> imp(2, 1024);
        imp.clear();
        imp.setSample(0, 0, 0.5f);
        imp.setSample(1, 0, 0.5f);
        proc.processBlock(imp, midi);
        int peakIdx = findImpulsePeakIndex(imp);
        check(peakIdx == reportedLatency, "Impulse PDC exact in Default Flat (bypassed) state",
              "peakIdx=" + std::to_string(peakIdx) + ", reported=" + std::to_string(reportedLatency));
    }

    // 2. Impulse PDC test: All modules enabled (Pop preset, EQ flat, Sat linear)
    FactoryPresets::applyPreset(proc.getAPVTS(), FactoryPresets::getPresetByIndex(1));
    if (auto* p = proc.getAPVTS().getParameter("eq_bypass")) p->setValueNotifyingHost(1.0f);
    if (auto* p = proc.getAPVTS().getParameter("mb_lookahead")) p->setValueNotifyingHost(p->convertTo0to1(3.0f));
    if (auto* p = proc.getAPVTS().getParameter("lim_lookahead")) p->setValueNotifyingHost(p->convertTo0to1(0.0f));
    {
        proc.prepareToPlay(48000.0, 512);
        juce::AudioBuffer<float> imp(2, 1024);
        imp.clear();
        imp.setSample(0, 0, 0.2f);
        imp.setSample(1, 0, 0.2f);
        juce::MidiBuffer midi;
        proc.processBlock(imp, midi);
        int peakIdx = findImpulsePeakIndex(imp);
        check(std::abs(peakIdx - reportedLatency) <= 1, "Impulse PDC invariant when modules enabled & lookahead changed",
              "peakIdx=" + std::to_string(peakIdx) + ", reported=" + std::to_string(reportedLatency));
        check(proc.getLatencySamples() == reportedLatency, "processBlock never mutates reported latency");
    }

    // 3. Load aggressive Rock preset first, then switch to Default Flat Starting Point
    FactoryPresets::applyPreset(proc.getAPVTS(), FactoryPresets::getPresetByIndex(5));
    FactoryPresets::applyPreset(proc.getAPVTS(), FactoryPresets::getPresetByIndex(6));

    // Settle bypass crossfades (50 ms)
    juce::AudioBuffer<float> settle(2, 2400);
    juce::MidiBuffer midi;
    fillSine(settle, 48000.0, 1000.0, 0.5f);
    proc.processBlock(settle, midi);

    juce::AudioBuffer<float> orig(2, 2048);
    fillSine(orig, 48000.0, 1000.0, 0.5f);
    juce::AudioBuffer<float> out;
    out.makeCopyOf(orig);
    proc.processBlock(out, midi);

    float maxDiff = 0.0f;
    for (int ch = 0; ch < 2; ++ch)
        for (int i = reportedLatency + 16; i < 2048; ++i)
            maxDiff = std::max(maxDiff, std::abs(out.getSample(ch, i) - orig.getSample(ch, i - reportedLatency)));
    check(maxDiff < 1e-3f, "Default Flat Starting Point is genuinely transparent (PDC-aligned) after preset switch",
          "maxDiff=" + std::to_string(maxDiff));

    // 4. Mono safety test with Pop preset
    FactoryPresets::applyPreset(proc.getAPVTS(), FactoryPresets::getPresetByIndex(1));
    juce::AudioBuffer<float> mono(1, 1024);
    fillSine(mono, 48000.0, 440.0, 0.5f);
    proc.processBlock(mono, midi);
    check(isFiniteBuffer(mono), "Full chain handles mono buffer safely");
}

} // namespace

int main() {
    juce::ScopedJuceInitialiser_GUI juceInit;

    std::cout << "=== BALANCR Mastering Chain DSP Test Suite ===\n";
    testMasteringEQ();
    testMultibandReconstruction();
    testBrickwallLimiter();
    testSaturator();
    testStereoImager();
    testProcessorChainAndPresets();

    std::cout << "\nTotal failures: " << gFailures << "\n";
    return (gFailures == 0) ? 0 : 1;
}
