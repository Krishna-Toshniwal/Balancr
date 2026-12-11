#include "MultibandCompressor.h"
#include <algorithm>
#include <cmath>

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kMaxLookaheadMs = 5.0;
constexpr double kBypassFadeSec = 0.012;
constexpr double kCrossoverSmoothSec = 0.025;
}

MultibandCompressor::MultibandCompressor() {
    lowMidLP.setType(juce::dsp::LinkwitzRileyFilterType::lowpass);
    lowMidHP.setType(juce::dsp::LinkwitzRileyFilterType::highpass);
    lowPhaseAllpass.setType(juce::dsp::LinkwitzRileyFilterType::allpass);
    midHighLP.setType(juce::dsp::LinkwitzRileyFilterType::lowpass);
    midHighHP.setType(juce::dsp::LinkwitzRileyFilterType::highpass);
}

void MultibandCompressor::prepare(double sampleRate, int maxBlockSize) {
    currentSampleRate = std::max(8000.0, sampleRate);
    allocatedBlockSize = std::max(64, maxBlockSize);

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = currentSampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(allocatedBlockSize);
    spec.numChannels = 2;

    lowMidLP.prepare(spec);
    lowMidHP.prepare(spec);
    lowPhaseAllpass.prepare(spec);
    midHighLP.prepare(spec);
    midHighHP.prepare(spec);

    lowMidSmooth.reset(currentSampleRate, kCrossoverSmoothSec);
    midHighSmooth.reset(currentSampleRate, kCrossoverSmoothSec);
    lowMidSmooth.setCurrentAndTargetValue(targetLowMidFreq);
    midHighSmooth.setCurrentAndTargetValue(targetMidHighFreq);
    applyCrossoverFrequencies(targetLowMidFreq, targetMidHighFreq);

    masterWetSmooth.reset(currentSampleRate, kBypassFadeSec);
    masterWetSmooth.setCurrentAndTargetValue(bypassed.load(std::memory_order_relaxed) ? 0.0f : 1.0f);

    dryBuffer.setSize(2, allocatedBlockSize, false, true, false);
    lowBuffer.setSize(2, allocatedBlockSize, false, true, false);
    midHighBuffer.setSize(2, allocatedBlockSize, false, true, false);
    midBuffer.setSize(2, allocatedBlockSize, false, true, false);
    highBuffer.setSize(2, allocatedBlockSize, false, true, false);

    int maxDelaySamples = static_cast<int>(std::ceil(currentSampleRate * (kMaxLookaheadMs * 0.001))) + 8;
    fixedLatencySamples = static_cast<int>(std::lround(currentSampleRate * (kMaxLookaheadMs * 0.001)));
    pdcCapacity = maxDelaySamples + 8;
    dryDelayBuffer.setSize(2, pdcCapacity, false, true, false);
    postDelayBuffer.setSize(2, pdcCapacity, false, true, false);
    pdcWritePos = 0;

    for (auto* comp : {&lowComp, &midComp, &highComp}) {
        comp->delayCapacity = maxDelaySamples;
        comp->delayBuffer.setSize(2, maxDelaySamples, false, true, false);
        comp->reset(currentSampleRate);
    }

    reset();
}

void MultibandCompressor::reset() {
    lowMidLP.reset();
    lowMidHP.reset();
    lowPhaseAllpass.reset();
    midHighLP.reset();
    midHighHP.reset();

    lowComp.reset(currentSampleRate);
    midComp.reset(currentSampleRate);
    highComp.reset(currentSampleRate);

    dryDelayBuffer.clear();
    postDelayBuffer.clear();
    pdcWritePos = 0;

    lowGrDb.store(0.0f, std::memory_order_relaxed);
    midGrDb.store(0.0f, std::memory_order_relaxed);
    highGrDb.store(0.0f, std::memory_order_relaxed);
}

void MultibandCompressor::setCrossoverFrequencies(float lowMidHz, float midHighHz) {
    float nyquistSafe = static_cast<float>(currentSampleRate * 0.45);
    float safeLowMid = std::clamp(lowMidHz, 30.0f, std::min(1500.0f, nyquistSafe * 0.5f));
    float safeMidHigh = std::clamp(midHighHz, safeLowMid + 80.0f, std::min(16000.0f, nyquistSafe));

    if (std::abs(safeLowMid - targetLowMidFreq) < 1e-3f &&
        std::abs(safeMidHigh - targetMidHighFreq) < 1e-3f) {
        return;
    }

    targetLowMidFreq = safeLowMid;
    targetMidHighFreq = safeMidHigh;
    lowMidSmooth.setTargetValue(safeLowMid);
    midHighSmooth.setTargetValue(safeMidHigh);
}

void MultibandCompressor::applyCrossoverFrequencies(float lowMid, float midHigh) {
    if (std::abs(lowMid - appliedLowMidFreq) > 1e-3f) {
        lowMidLP.setCutoffFrequency(lowMid);
        lowMidHP.setCutoffFrequency(lowMid);
        appliedLowMidFreq = lowMid;
    }
    if (std::abs(midHigh - appliedMidHighFreq) > 1e-3f) {
        lowPhaseAllpass.setCutoffFrequency(midHigh);
        midHighLP.setCutoffFrequency(midHigh);
        midHighHP.setCutoffFrequency(midHigh);
        appliedMidHighFreq = midHigh;
    }
}

void MultibandCompressor::setBypass(bool shouldBypass) {
    bool prev = bypassed.exchange(shouldBypass, std::memory_order_relaxed);
    if (prev != shouldBypass) {
        masterWetSmooth.setTargetValue(shouldBypass ? 0.0f : 1.0f);
    }
}

float MultibandCompressor::getMaxGainReductionDb() const {
    return std::max({getLowGainReductionDb(), getMidGainReductionDb(), getHighGainReductionDb()});
}

void MultibandCompressor::CompressorBand::reset(double sr) {
    envelopeDb = 0.0f;
    rmsSq = 0.0f;
    lastGrDb = 0.0f;
    delayWritePos = 0;
    delayBuffer.clear();
    scHpfState[0].reset();
    scHpfState[1].reset();
    lastScHpfHz = -1.0f;
    makeupLinear.reset(sr, 0.015);
    makeupLinear.setCurrentAndTargetValue(1.0f);
}

void MultibandCompressor::CompressorBand::updateSidechainHpf(float hpfHz, double sr) {
    if (std::abs(hpfHz - lastScHpfHz) < 0.1f)
        return;

    lastScHpfHz = hpfHz;
    if (hpfHz < 20.0f) {
        scB0 = 1.0; scB1 = 0.0; scB2 = 0.0; scA1 = 0.0; scA2 = 0.0;
        return;
    }

    double fc = std::clamp(static_cast<double>(hpfHz), 20.0, sr * 0.4);
    double w0 = 2.0 * kPi * fc / sr;
    double cosw0 = std::cos(w0);
    double sinw0 = std::sin(w0);
    double alpha = sinw0 / std::sqrt(2.0); // Q = 0.7071
    double a0 = 1.0 + alpha;

    scB0 = ((1.0 + cosw0) * 0.5) / a0;
    scB1 = (-(1.0 + cosw0)) / a0;
    scB2 = ((1.0 + cosw0) * 0.5) / a0;
    scA1 = (-2.0 * cosw0) / a0;
    scA2 = (1.0 - alpha) / a0;
}

void MultibandCompressor::CompressorBand::process(juce::AudioBuffer<float>& buffer, int numSamples,
                                                  const BandParams& params, double sr) {
    const int numChannels = std::min(2, buffer.getNumChannels());
    if (numChannels == 0 || numSamples == 0)
        return;

    if (params.bypass) {
        lastGrDb = 0.0f;
        return;
    }

    updateSidechainHpf(params.sidechainHpfHz, sr);
    const bool useScHpf = (params.sidechainHpfHz >= 20.0f);

    float targetMakeup = juce::Decibels::decibelsToGain(params.makeupGainDb);
    makeupLinear.setTargetValue(targetMakeup);

    const float attackCoeff = std::exp(-1.0f / (std::max(0.1f, params.attackMs) * 0.001f * static_cast<float>(sr)));
    const float releaseCoeff = std::exp(-1.0f / (std::max(5.0f, params.releaseMs) * 0.001f * static_cast<float>(sr)));
    const float rmsCoeff = std::exp(-1.0f / (0.010f * static_cast<float>(sr))); // 10 ms RMS window

    const float ratio = std::max(1.0f, params.ratio);
    const float kneeDb = std::max(0.0f, params.kneeDb);
    const float blend = std::clamp(params.detectorBlend, 0.0f, 1.0f);
    const int lookaheadSamples = std::clamp(
        static_cast<int>(std::lround(params.lookaheadMs * 0.001 * sr)),
        0, std::max(0, delayCapacity - 1));

    float* ch0 = buffer.getWritePointer(0);
    float* ch1 = (numChannels > 1) ? buffer.getWritePointer(1) : nullptr;
    float* d0 = delayBuffer.getWritePointer(0);
    float* d1 = delayBuffer.getWritePointer(1);

    float maxGrThisBlock = 0.0f;

    for (int i = 0; i < numSamples; ++i) {
        float inL = ch0[i];
        float inR = ch1 ? ch1[i] : inL;

        // Sidechain detection (with optional HPF)
        float scL = inL;
        float scR = inR;
        if (useScHpf) {
            auto runHpf = [&](float x, BiquadState& s) -> float {
                double y = scB0 * x + s.z1;
                s.z1 = scB1 * x - scA1 * y + s.z2;
                s.z2 = scB2 * x - scA2 * y;
                return static_cast<float>(y);
            };
            scL = runHpf(scL, scHpfState[0]);
            if (ch1)
                scR = runHpf(scR, scHpfState[1]);
            else
                scR = scL;
        }

        // Stereo-linked peak & RMS detector
        float peakDet = std::max(std::abs(scL), std::abs(scR));
        float instPow = 0.5f * (scL * scL + scR * scR);
        rmsSq = rmsCoeff * rmsSq + (1.0f - rmsCoeff) * instPow;
        float rmsDet = std::sqrt(std::max(0.0f, rmsSq));

        float detAmp = (1.0f - blend) * peakDet + blend * rmsDet;
        float detDb = (detAmp > 1e-6f) ? 20.0f * std::log10(detAmp) : -120.0f;

        // Soft-knee gain computer
        float grTargetDb = 0.0f;
        if (ratio > 1.0001f) {
            float overDb = detDb - params.thresholdDb;
            float slope = 1.0f - (1.0f / ratio);
            if (kneeDb > 0.01f) {
                float halfKnee = 0.5f * kneeDb;
                if (overDb <= -halfKnee) {
                    grTargetDb = 0.0f;
                } else if (overDb >= halfKnee) {
                    grTargetDb = overDb * slope;
                } else {
                    float diff = overDb + halfKnee;
                    grTargetDb = slope * (diff * diff) / (2.0f * kneeDb);
                }
            } else if (overDb > 0.0f) {
                grTargetDb = overDb * slope;
            }
        }

        if (grTargetDb > envelopeDb)
            envelopeDb = attackCoeff * envelopeDb + (1.0f - attackCoeff) * grTargetDb;
        else
            envelopeDb = releaseCoeff * envelopeDb + (1.0f - releaseCoeff) * grTargetDb;

        // Apply optional lookahead delay to audio path
        float outL = inL;
        float outR = inR;
        if (lookaheadSamples > 0) {
            d0[delayWritePos] = inL;
            d1[delayWritePos] = inR;
            int readPos = delayWritePos - lookaheadSamples;
            if (readPos < 0)
                readPos += delayCapacity;
            outL = d0[readPos];
            outR = d1[readPos];
            delayWritePos = (delayWritePos + 1) % delayCapacity;
        }

        float makeup = makeupLinear.getNextValue();
        float gain = juce::Decibels::decibelsToGain(-envelopeDb) * makeup;

        ch0[i] = outL * gain;
        if (ch1)
            ch1[i] = outR * gain;

        if (envelopeDb > maxGrThisBlock)
            maxGrThisBlock = envelopeDb;
    }

    lastGrDb = maxGrThisBlock;
}

void MultibandCompressor::process(juce::AudioBuffer<float>& buffer) {
    const int totalSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();
    if (totalSamples == 0 || numChannels == 0)
        return;

    // Process in chunks <= allocatedBlockSize so we never allocate on the audio thread
    // (Even when bypassed, we run through processChunk so dry audio maintains exact fixedLatencySamples PDC!)
    int offset = 0;
    while (offset < totalSamples) {
        int chunkLen = std::min(allocatedBlockSize, totalSamples - offset);
        juce::AudioBuffer<float> subBuffer(buffer.getArrayOfWritePointers(), numChannels, offset, chunkLen);
        processChunk(subBuffer, chunkLen);
        offset += chunkLen;
    }
}

void MultibandCompressor::processChunk(juce::AudioBuffer<float>& chunk, int numSamples) {
    const int numChannels = std::min(2, chunk.getNumChannels());

    // Step crossover smoothing if needed (only recalculates coeffs when changed)
    if (lowMidSmooth.isSmoothing() || midHighSmooth.isSmoothing()) {
        float lm = lowMidSmooth.skip(numSamples);
        float mh = midHighSmooth.skip(numSamples);
        applyCrossoverFrequencies(lm, mh);
    }

    // Save dry for click-free bypass crossfade
    for (int ch = 0; ch < numChannels; ++ch) {
        dryBuffer.copyFrom(ch, 0, chunk, ch, 0, numSamples);
        lowBuffer.copyFrom(ch, 0, chunk, ch, 0, numSamples);
        midHighBuffer.copyFrom(ch, 0, chunk, ch, 0, numSamples);
    }
    if (numChannels == 1) {
        dryBuffer.copyFrom(1, 0, dryBuffer, 0, 0, numSamples);
        lowBuffer.copyFrom(1, 0, lowBuffer, 0, 0, numSamples);
        midHighBuffer.copyFrom(1, 0, midHighBuffer, 0, 0, numSamples);
    }

    // 1. Split Low vs Mid+High
    {
        juce::dsp::AudioBlock<float> lowBlock(lowBuffer.getArrayOfWritePointers(), 2, static_cast<size_t>(numSamples));
        juce::dsp::ProcessContextReplacing<float> ctxLow(lowBlock);
        lowMidLP.process(ctxLow);
        // Matched LR4 all-pass phase compensation at midHighCutoff
        lowPhaseAllpass.process(ctxLow);

        juce::dsp::AudioBlock<float> mhBlock(midHighBuffer.getArrayOfWritePointers(), 2, static_cast<size_t>(numSamples));
        juce::dsp::ProcessContextReplacing<float> ctxMH(mhBlock);
        lowMidHP.process(ctxMH);
    }

    // 2. Split Mid+High into Mid and High
    for (int ch = 0; ch < 2; ++ch) {
        midBuffer.copyFrom(ch, 0, midHighBuffer, ch, 0, numSamples);
        highBuffer.copyFrom(ch, 0, midHighBuffer, ch, 0, numSamples);
    }
    {
        juce::dsp::AudioBlock<float> midBlock(midBuffer.getArrayOfWritePointers(), 2, static_cast<size_t>(numSamples));
        midHighLP.process(juce::dsp::ProcessContextReplacing<float>(midBlock));

        juce::dsp::AudioBlock<float> highBlock(highBuffer.getArrayOfWritePointers(), 2, static_cast<size_t>(numSamples));
        midHighHP.process(juce::dsp::ProcessContextReplacing<float>(highBlock));
    }

    // 3. Compress each band independently
    lowComp.process(lowBuffer, numSamples, lowParams, currentSampleRate);
    midComp.process(midBuffer, numSamples, midParams, currentSampleRate);
    highComp.process(highBuffer, numSamples, highParams, currentSampleRate);

    lowGrDb.store(lowComp.lastGrDb, std::memory_order_relaxed);
    midGrDb.store(midComp.lastGrDb, std::memory_order_relaxed);
    highGrDb.store(highComp.lastGrDb, std::memory_order_relaxed);

    // 4. Recombine bands with Solo/Mute logic
    const bool anySolo = lowParams.solo || midParams.solo || highParams.solo;
    const bool includeLow = anySolo ? lowParams.solo : !lowParams.mute;
    const bool includeMid = anySolo ? midParams.solo : !midParams.mute;
    const bool includeHigh = anySolo ? highParams.solo : !highParams.mute;

    for (int ch = 0; ch < numChannels; ++ch) {
        float* out = chunk.getWritePointer(ch);
        const float* lPtr = lowBuffer.getReadPointer(ch);
        const float* mPtr = midBuffer.getReadPointer(ch);
        const float* hPtr = highBuffer.getReadPointer(ch);

        for (int i = 0; i < numSamples; ++i) {
            float sum = 0.0f;
            if (includeLow) sum += lPtr[i];
            if (includeMid) sum += mPtr[i];
            if (includeHigh) sum += hPtr[i];
            out[i] = sum;
        }
    }

    // 5. Fixed-PDC alignment:
    //    - Delay dryBuffer by fixedLatencySamples so bypass transitions & bypassed state match exact PDC.
    //    - Delay wet sum by (fixedLatencySamples - activeLookaheadSamples) so changing lookahead never shifts timing.
    const int activeLookahead = std::clamp(
        static_cast<int>(std::lround(lowParams.lookaheadMs * 0.001 * currentSampleRate)),
        0, fixedLatencySamples);
    const int postPadSamples = std::max(0, fixedLatencySamples - activeLookahead);

    float* ddL = dryDelayBuffer.getWritePointer(0);
    float* ddR = dryDelayBuffer.getWritePointer(1);
    float* pdL = postDelayBuffer.getWritePointer(0);
    float* pdR = postDelayBuffer.getWritePointer(1);
    float* outL = chunk.getWritePointer(0);
    float* outR = (numChannels > 1) ? chunk.getWritePointer(1) : nullptr;

    const bool isBypassed = bypassed.load(std::memory_order_relaxed);
    if (!masterWetSmooth.isSmoothing() && isBypassed) {
        lowGrDb.store(0.0f, std::memory_order_relaxed);
        midGrDb.store(0.0f, std::memory_order_relaxed);
        highGrDb.store(0.0f, std::memory_order_relaxed);
    }

    for (int i = 0; i < numSamples; ++i) {
        ddL[pdcWritePos] = dryBuffer.getSample(0, i);
        ddR[pdcWritePos] = dryBuffer.getSample(1, i);
        int dryRead = (pdcWritePos - fixedLatencySamples + pdcCapacity) % pdcCapacity;
        float alignedDryL = ddL[dryRead];
        float alignedDryR = ddR[dryRead];

        pdL[pdcWritePos] = outL[i];
        pdR[pdcWritePos] = outR ? outR[i] : outL[i];
        int wetRead = (pdcWritePos - postPadSamples + pdcCapacity) % pdcCapacity;
        float alignedWetL = pdL[wetRead];
        float alignedWetR = pdR[wetRead];

        pdcWritePos = (pdcWritePos + 1) % pdcCapacity;

        float wet = masterWetSmooth.getNextValue();
        float dry = 1.0f - wet;
        outL[i] = alignedDryL * dry + alignedWetL * wet;
        if (outR)
            outR[i] = alignedDryR * dry + alignedWetR * wet;
    }
}
