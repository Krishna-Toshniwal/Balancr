#include "BrickwallLimiter.h"
#include <algorithm>
#include <cmath>

namespace {
constexpr double kMaxLookaheadMs = 5.5;
constexpr double kHoldMs = 2.0;
constexpr double kBypassFadeSec = 0.012;
}

BrickwallLimiter::BrickwallLimiter() {
    oversampler4x = std::make_unique<juce::dsp::Oversampling<float>>(
        2, 2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true);
    oversampler8x = std::make_unique<juce::dsp::Oversampling<float>>(
        2, 3, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true);
}

void BrickwallLimiter::prepare(double sampleRate, int maxBlockSize) {
    currentSampleRate = std::max(8000.0, sampleRate);
    allocatedBlockSize = std::max(64, maxBlockSize);

    oversampler4x->initProcessing(static_cast<size_t>(allocatedBlockSize));
    oversampler8x->initProcessing(static_cast<size_t>(allocatedBlockSize));

    dryBuffer.setSize(2, allocatedBlockSize, false, true, false);
    drivenBuffer.setSize(2, allocatedBlockSize, false, true, false);

    int maxDelay = static_cast<int>(std::ceil(currentSampleRate * (kMaxLookaheadMs * 0.001))) + 16;
    delayCapacity = std::max(64, maxDelay);
    delayBuffer.setSize(2, delayCapacity, false, true, false);
    dryDelayBuffer.setSize(2, delayCapacity, false, true, false);
    postDelayBuffer.setSize(2, delayCapacity, false, true, false);
    fixedLatencySamples = static_cast<int>(std::lround(currentSampleRate * 0.005));

    reqGainRing.assign(static_cast<size_t>(delayCapacity), 1.0f);
    minDeque.assign(static_cast<size_t>(delayCapacity + 4), 0);
    avgRing.assign(static_cast<size_t>(delayCapacity), 1.0f);

    driveLinearSmooth.reset(currentSampleRate, 0.015);
    driveLinearSmooth.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(inputDriveDb));

    ceilingLinearSmooth.reset(currentSampleRate, 0.015);
    ceilingLinearSmooth.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(ceilingDb));

    wetSmooth.reset(currentSampleRate, kBypassFadeSec);
    wetSmooth.setCurrentAndTargetValue(bypassed.load(std::memory_order_relaxed) ? 0.0f : 1.0f);

    lookaheadSamples = computeLookaheadSamples();
    reset();
}

void BrickwallLimiter::reset() {
    oversampler4x->reset();
    oversampler8x->reset();
    delayBuffer.clear();
    dryDelayBuffer.clear();
    postDelayBuffer.clear();
    std::fill(reqGainRing.begin(), reqGainRing.end(), 1.0f);
    std::fill(avgRing.begin(), avgRing.end(), 1.0f);
    delayWritePos = 0;
    pdcWritePos = 0;
    dequeHead = 0;
    dequeTail = 0;
    sampleCounter = 0;
    avgRingPos = 0;
    avgSum = static_cast<double>(std::max(1, lookaheadSamples));
    heldGain = 1.0f;
    holdSamplesLeft = 0;
    adaptiveReleaseState = 0.0f;
    currentGrDb.store(0.0f, std::memory_order_relaxed);
    currentOutPeakDb.store(-100.0f, std::memory_order_relaxed);
}

int BrickwallLimiter::computeLookaheadSamples() const {
    double ms = 3.0;
    switch (lookaheadMode) {
        case LookaheadMode::Ms1: ms = 1.0; break;
        case LookaheadMode::Ms3: ms = 3.0; break;
        case LookaheadMode::Ms5: ms = 5.0; break;
    }
    return std::clamp(static_cast<int>(std::lround(currentSampleRate * (ms * 0.001))),
                      8, std::max(8, delayCapacity - 4));
}

void BrickwallLimiter::setInputDriveDb(float driveDb) {
    inputDriveDb = std::clamp(driveDb, 0.0f, 24.0f);
    driveLinearSmooth.setTargetValue(juce::Decibels::decibelsToGain(inputDriveDb));
}

void BrickwallLimiter::setCeilingDb(float newCeilingDb) {
    ceilingDb = std::clamp(newCeilingDb, -12.0f, 0.0f);
    ceilingLinearSmooth.setTargetValue(juce::Decibels::decibelsToGain(ceilingDb));
}

void BrickwallLimiter::setReleaseMs(float newReleaseMs) {
    releaseMs = std::clamp(newReleaseMs, 10.0f, 1000.0f);
}

void BrickwallLimiter::setLookaheadMode(LookaheadMode mode) {
    if (lookaheadMode != mode) {
        lookaheadMode = mode;
        int newLookahead = computeLookaheadSamples();
        if (newLookahead != lookaheadSamples) {
            lookaheadSamples = newLookahead;
            std::fill(avgRing.begin(), avgRing.end(), 1.0f);
            avgRingPos = 0;
            avgSum = static_cast<double>(lookaheadSamples);
        }
    }
}

void BrickwallLimiter::setHighQuality(bool enable8x) {
    highQuality8x = enable8x;
}

void BrickwallLimiter::setBypass(bool shouldBypass) {
    bool prev = bypassed.exchange(shouldBypass, std::memory_order_relaxed);
    if (prev != shouldBypass) {
        wetSmooth.setTargetValue(shouldBypass ? 0.0f : 1.0f);
    }
}

int BrickwallLimiter::getLatencySamples() const {
    return fixedLatencySamples;
}

void BrickwallLimiter::process(juce::AudioBuffer<float>& buffer) {
    const int totalSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();
    if (totalSamples == 0 || numChannels == 0)
        return;

    int offset = 0;
    while (offset < totalSamples) {
        int chunkLen = std::min(allocatedBlockSize, totalSamples - offset);
        juce::AudioBuffer<float> subBuffer(buffer.getArrayOfWritePointers(), numChannels, offset, chunkLen);
        processChunk(subBuffer, chunkLen);
        offset += chunkLen;
    }
}

void BrickwallLimiter::processChunk(juce::AudioBuffer<float>& chunk, int numSamples) {
    const int numChannels = std::min(2, chunk.getNumChannels());

    // Copy dry for bypass crossfade & prepare drivenBuffer for oversampled true-peak detection
    for (int ch = 0; ch < numChannels; ++ch) {
        dryBuffer.copyFrom(ch, 0, chunk, ch, 0, numSamples);
        drivenBuffer.copyFrom(ch, 0, chunk, ch, 0, numSamples);
    }
    if (numChannels == 1) {
        dryBuffer.copyFrom(1, 0, dryBuffer, 0, 0, numSamples);
        drivenBuffer.copyFrom(1, 0, drivenBuffer, 0, 0, numSamples);
    }

    // Apply smoothed input drive to drivenBuffer
    float* drvL = drivenBuffer.getWritePointer(0);
    float* drvR = drivenBuffer.getWritePointer(1);
    for (int i = 0; i < numSamples; ++i) {
        float drv = driveLinearSmooth.getNextValue();
        drvL[i] *= drv;
        drvR[i] *= drv;
    }

    // Upsample drivenBuffer to 4x or 8x for true-peak measurement
    auto* os = highQuality8x ? oversampler8x.get() : oversampler4x.get();
    const int osFactor = highQuality8x ? 8 : 4;
    juce::dsp::AudioBlock<float> drivenBlock(drivenBuffer.getArrayOfWritePointers(), 2, static_cast<size_t>(numSamples));
    auto osBlock = os->processSamplesUp(drivenBlock);
    const float* osL = osBlock.getChannelPointer(0);
    const float* osR = osBlock.getChannelPointer(1);

    float* delL = delayBuffer.getWritePointer(0);
    float* delR = delayBuffer.getWritePointer(1);

    const int holdSamplesTotal = std::max(1, static_cast<int>(std::lround(currentSampleRate * (kHoldMs * 0.001))));
    const float baseRelCoeff = std::exp(-1.0f / (std::max(10.0f, releaseMs) * 0.001f * static_cast<float>(currentSampleRate)));
    const float slowRelCoeff = std::exp(-1.0f / (std::max(50.0f, releaseMs * 3.0f) * 0.001f * static_cast<float>(currentSampleRate)));
    const float adaptCoeff = std::exp(-1.0f / (0.050f * static_cast<float>(currentSampleRate)));

    float maxGrDb = 0.0f;
    float maxOutPeak = 0.0f;
    const int dequeCap = static_cast<int>(minDeque.size());
    const int postPadSamples = std::max(0, fixedLatencySamples - lookaheadSamples);

    float* ddL = dryDelayBuffer.getWritePointer(0);
    float* ddR = dryDelayBuffer.getWritePointer(1);
    float* pdL = postDelayBuffer.getWritePointer(0);
    float* pdR = postDelayBuffer.getWritePointer(1);

    const bool isBypassed = bypassed.load(std::memory_order_relaxed);

    for (int i = 0; i < numSamples; ++i) {
        const float ceilLin = ceilingLinearSmooth.getNextValue();

        // Delay dry path by exact fixedLatencySamples so bypass never shifts timing
        ddL[pdcWritePos] = dryBuffer.getSample(0, i);
        ddR[pdcWritePos] = dryBuffer.getSample(1, i);
        int dryRead = (pdcWritePos - fixedLatencySamples + delayCapacity) % delayCapacity;
        float alignedDryL = ddL[dryRead];
        float alignedDryR = ddR[dryRead];

        // Measure inter-sample true peak across all oversampled sub-samples for sample i
        float tp = std::max(std::abs(drvL[i]), std::abs(drvR[i]));
        const int osStart = i * osFactor;
        for (int k = 0; k < osFactor; ++k) {
            float absL = std::abs(osL[osStart + k]);
            float absR = std::abs(osR[osStart + k]);
            tp = std::max(tp, std::max(absL, absR));
        }

        // Write delayed audio
        delL[delayWritePos] = drvL[i];
        delR[delayWritePos] = drvR[i];

        // Compute required gain for this sample
        float reqGain = (tp > ceilLin && tp > 1e-8f) ? (ceilLin / tp) : 1.0f;
        reqGainRing[static_cast<size_t>(delayWritePos)] = reqGain;

        // Push (sampleCounter, reqGain) to monotone increasing deque for O(1) sliding min
        while (dequeHead != dequeTail) {
            int backIdx = (dequeTail - 1 + dequeCap) % dequeCap;
            int backSample = minDeque[static_cast<size_t>(backIdx)];
            int backRingPos = backSample % delayCapacity;
            if (reqGainRing[static_cast<size_t>(backRingPos)] >= reqGain)
                dequeTail = backIdx;
            else
                break;
        }
        minDeque[static_cast<size_t>(dequeTail)] = sampleCounter;
        dequeTail = (dequeTail + 1) % dequeCap;

        // Pop expired entries older than lookaheadSamples
        while (dequeHead != dequeTail) {
            int frontSample = minDeque[static_cast<size_t>(dequeHead)];
            if (sampleCounter - frontSample >= lookaheadSamples)
                dequeHead = (dequeHead + 1) % dequeCap;
            else
                break;
        }

        float windowMinGain = 1.0f;
        if (dequeHead != dequeTail) {
            int frontSample = minDeque[static_cast<size_t>(dequeHead)];
            windowMinGain = reqGainRing[static_cast<size_t>(frontSample % delayCapacity)];
        }

        // Hold + adaptive program-dependent release
        if (windowMinGain < heldGain) {
            heldGain = windowMinGain;
            holdSamplesLeft = holdSamplesTotal;
        } else if (holdSamplesLeft > 0) {
            --holdSamplesLeft;
        } else {
            // Blend fast/slow release based on sustained GR intensity
            float currentGrLin = 1.0f - heldGain;
            adaptiveReleaseState = adaptCoeff * adaptiveReleaseState + (1.0f - adaptCoeff) * currentGrLin;
            float adaptMix = std::clamp(adaptiveReleaseState * 2.5f, 0.0f, 1.0f);
            float relCoeff = baseRelCoeff + adaptMix * (slowRelCoeff - baseRelCoeff);
            heldGain = relCoeff * heldGain + (1.0f - relCoeff) * windowMinGain;
        }

        // Exact-arrival moving-average ramp over lookaheadSamples
        avgSum -= static_cast<double>(avgRing[static_cast<size_t>(avgRingPos)]);
        avgRing[static_cast<size_t>(avgRingPos)] = heldGain;
        avgSum += static_cast<double>(heldGain);
        avgRingPos = (avgRingPos + 1) % lookaheadSamples;

        float smoothedGain = static_cast<float>(avgSum / static_cast<double>(lookaheadSamples));
        smoothedGain = std::clamp(smoothedGain, 0.0f, 1.0f);

        // Read delayed audio sample
        int readPos = delayWritePos - lookaheadSamples;
        if (readPos < 0)
            readPos += delayCapacity;

        float outL = delL[readPos] * smoothedGain;
        float outR = delR[readPos] * smoothedGain;

        // Emergency brickwall clamp guard only (normal limiting handled by lookahead + true-peak)
        outL = std::clamp(outL, -ceilLin, ceilLin);
        outR = std::clamp(outR, -ceilLin, ceilLin);

        // Pad remaining (fixedLatencySamples - lookaheadSamples) so changing lookahead never shifts PDC
        pdL[pdcWritePos] = outL;
        pdR[pdcWritePos] = outR;
        int wetRead = (pdcWritePos - postPadSamples + delayCapacity) % delayCapacity;
        float alignedWetL = pdL[wetRead];
        float alignedWetR = pdR[wetRead];
        pdcWritePos = (pdcWritePos + 1) % delayCapacity;

        // Bypass crossfade
        float wet = wetSmooth.getNextValue();
        float dry = 1.0f - wet;
        float finalL = alignedDryL * dry + alignedWetL * wet;
        float finalR = alignedDryR * dry + alignedWetR * wet;

        chunk.setSample(0, i, finalL);
        if (numChannels > 1)
            chunk.setSample(1, i, finalR);

        float grDb = (!isBypassed && smoothedGain < 0.9999f)
                         ? -juce::Decibels::gainToDecibels(std::max(1e-6f, smoothedGain))
                         : 0.0f;
        maxGrDb = std::max(maxGrDb, grDb);
        maxOutPeak = std::max(maxOutPeak, std::max(std::abs(finalL), std::abs(finalR)));

        delayWritePos = (delayWritePos + 1) % delayCapacity;
        ++sampleCounter;
    }

    currentGrDb.store(maxGrDb, std::memory_order_relaxed);
    float peakDb = (maxOutPeak > 1e-6f) ? juce::Decibels::gainToDecibels(maxOutPeak) : -100.0f;
    currentOutPeakDb.store(peakDb, std::memory_order_relaxed);
}
