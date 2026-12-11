#include "Saturator.h"
#include <algorithm>
#include <cmath>

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr float kHalfPi = 1.5707963267948966f;
constexpr double kSmoothSec = 0.020; // 20 ms parameter smoothing
constexpr double kBypassFadeSec = 0.015;
}

Saturator::Saturator() {
    oversampler4x = std::make_unique<juce::dsp::Oversampling<float>>(
        2, 2, juce::dsp::Oversampling<float>::filterHalfBandFIREquiripple, true);
    prevOversampler4x = std::make_unique<juce::dsp::Oversampling<float>>(
        2, 2, juce::dsp::Oversampling<float>::filterHalfBandFIREquiripple, true);
}

void Saturator::prepare(double sampleRate, int maxBlockSize) {
    currentSampleRate = std::max(8000.0, sampleRate);
    allocatedBlockSize = std::max(64, maxBlockSize);

    oversampler4x->initProcessing(static_cast<size_t>(allocatedBlockSize));
    prevOversampler4x->initProcessing(static_cast<size_t>(allocatedBlockSize));

    dryDelaySamples = std::floor(oversampler4x->getLatencyInSamples());
    dryDelayCapacity = std::max(128, static_cast<int>(std::ceil(dryDelaySamples)) + 32);

    dryBuffer.setSize(2, allocatedBlockSize, false, true, false);
    dryDelayBuffer.setSize(2, dryDelayCapacity, false, true, false);
    wetBuffer.setSize(2, allocatedBlockSize, false, true, false);
    prevWetBuffer.setSize(2, allocatedBlockSize, false, true, false);
    driveGainPerSample.assign(static_cast<size_t>(allocatedBlockSize), 1.0f);

    modeXfadeTotalSamples = std::max(16, static_cast<int>(std::lround(currentSampleRate * 0.015)));

    driveGainSmooth.reset(currentSampleRate, kSmoothSec);
    warmthSmooth.reset(currentSampleRate, kSmoothSec);
    mixSmooth.reset(currentSampleRate, kSmoothSec);
    inTrimSmooth.reset(currentSampleRate, kSmoothSec);
    outTrimSmooth.reset(currentSampleRate, kSmoothSec);
    masterWetSmooth.reset(currentSampleRate, kBypassFadeSec);

    driveGainSmooth.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(driveDb));
    warmthSmooth.setCurrentAndTargetValue(warmth);
    mixSmooth.setCurrentAndTargetValue(mix);
    inTrimSmooth.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(inputTrimDb));
    outTrimSmooth.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(outputTrimDb));
    masterWetSmooth.setCurrentAndTargetValue(bypassed.load(std::memory_order_relaxed) ? 0.0f : 1.0f);

    for (auto& dc : dcBlockerCurr) dc.prepare(currentSampleRate * 4.0);
    for (auto& dc : dcBlockerPrev) dc.prepare(currentSampleRate * 4.0);

    reset();
}

void Saturator::reset() {
    oversampler4x->reset();
    prevOversampler4x->reset();
    dryDelayBuffer.clear();
    dryDelayWritePos = 0;
    modeXfadeSamplesLeft = 0;
    lpState.fill(0.0f);
    for (auto& dc : dcBlockerCurr) dc.reset();
    for (auto& dc : dcBlockerPrev) dc.reset();
}

void Saturator::setMode(Mode newMode) {
    if (targetMode != newMode) {
        prevMode = targetMode;
        targetMode = newMode;
        modeXfadeSamplesLeft = modeXfadeTotalSamples;
    }
}

void Saturator::setDriveDb(float newDriveDb) {
    driveDb = std::clamp(newDriveDb, 0.0f, 24.0f);
    driveGainSmooth.setTargetValue(juce::Decibels::decibelsToGain(driveDb));
}

void Saturator::setWarmth(float newWarmth) {
    warmth = std::clamp(newWarmth, 0.0f, 1.0f);
    warmthSmooth.setTargetValue(warmth);
}

void Saturator::setMix(float newMix) {
    mix = std::clamp(newMix, 0.0f, 1.0f);
    mixSmooth.setTargetValue(mix);
}

void Saturator::setInputTrimDb(float trimDb) {
    inputTrimDb = std::clamp(trimDb, -18.0f, 18.0f);
    inTrimSmooth.setTargetValue(juce::Decibels::decibelsToGain(inputTrimDb));
}

void Saturator::setOutputTrimDb(float trimDb) {
    outputTrimDb = std::clamp(trimDb, -18.0f, 18.0f);
    outTrimSmooth.setTargetValue(juce::Decibels::decibelsToGain(outputTrimDb));
}

void Saturator::setAutoGain(bool enableAutoGain) {
    autoGainEnabled = enableAutoGain;
}

void Saturator::setBypass(bool shouldBypass) {
    bool prev = bypassed.exchange(shouldBypass, std::memory_order_relaxed);
    if (prev != shouldBypass) {
        masterWetSmooth.setTargetValue(shouldBypass ? 0.0f : 1.0f);
    }
}

float Saturator::applyShaper(Mode m, float x, float driveGain, bool autoGain) noexcept {
    // Calibrated so small-signal gain is 1.0 at 0 dB drive and modes match loudness fairly
    float g = std::max(1.0f, driveGain);
    float comp = autoGain ? (1.0f / (1.0f + 0.32f * (g - 1.0f))) : 1.0f;

    switch (m) {
        case Mode::Tape: {
            float y = std::tanh(g * x);
            return (y / std::tanh(1.0f)) * 0.761594f * comp; // Exact 1.0 small-signal at g=1
        }
        case Mode::Tube: {
            // Asymmetric triode curve; DC offset removed cleanly by subsequent DC blocker
            float v = g * x + 0.18f * (g * x) * (g * x);
            float y = std::tanh(v) - 0.14f * std::tanh(0.5f * g * x * g * x);
            return y * comp;
        }
        case Mode::SoftClip: {
            float y = (2.0f / static_cast<float>(kPi)) * std::atan(static_cast<float>(kPi * 0.5) * g * x);
            return y * comp;
        }
    }
    return x;
}

void Saturator::processModeBlock(juce::dsp::Oversampling<float>& os,
                                 std::array<DCBlocker, 2>& dc,
                                 Mode m,
                                 juce::AudioBuffer<float>& buf,
                                 int numSamples) {
    juce::dsp::AudioBlock<float> block(buf.getArrayOfWritePointers(), 2, static_cast<size_t>(numSamples));
    auto osBlock = os.processSamplesUp(block);
    const size_t osSamples = osBlock.getNumSamples();

    for (size_t ch = 0; ch < 2; ++ch) {
        float* data = osBlock.getChannelPointer(ch);
        for (size_t i = 0; i < osSamples; ++i) {
            int baseIdx = std::min(numSamples - 1, static_cast<int>(i >> 2));
            float dg = driveGainPerSample[static_cast<size_t>(baseIdx)];
            float y = applyShaper(m, data[i], dg, autoGainEnabled);
            if (m == Mode::Tube) {
                y = dc[ch].process(y);
            }
            data[i] = y;
        }
    }

    os.processSamplesDown(block);
}

void Saturator::process(juce::AudioBuffer<float>& buffer) {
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

void Saturator::processChunk(juce::AudioBuffer<float>& chunk, int numSamples) {
    const int numChannels = std::min(2, chunk.getNumChannels());

    for (int ch = 0; ch < numChannels; ++ch) {
        dryBuffer.copyFrom(ch, 0, chunk, ch, 0, numSamples);
        wetBuffer.copyFrom(ch, 0, chunk, ch, 0, numSamples);
    }
    if (numChannels == 1) {
        dryBuffer.copyFrom(1, 0, dryBuffer, 0, 0, numSamples);
        wetBuffer.copyFrom(1, 0, wetBuffer, 0, 0, numSamples);
    }

    // Apply smoothed input trim before nonlinearity
    for (int i = 0; i < numSamples; ++i) {
        float inGain = inTrimSmooth.getNextValue();
        wetBuffer.setSample(0, i, wetBuffer.getSample(0, i) * inGain);
        wetBuffer.setSample(1, i, wetBuffer.getSample(1, i) * inGain);
    }

    const bool isModeXfading = (modeXfadeSamplesLeft > 0);
    if (isModeXfading) {
        prevWetBuffer.copyFrom(0, 0, wetBuffer, 0, 0, numSamples);
        prevWetBuffer.copyFrom(1, 0, wetBuffer, 1, 0, numSamples);
    }

    // Sample-by-sample smoothed drive gain (never steps on large host blocks)
    for (int i = 0; i < numSamples; ++i) {
        driveGainPerSample[static_cast<size_t>(i)] = driveGainSmooth.getNextValue();
    }

    processModeBlock(*oversampler4x, dcBlockerCurr, targetMode, wetBuffer, numSamples);
    if (isModeXfading) {
        processModeBlock(*prevOversampler4x, dcBlockerPrev, prevMode, prevWetBuffer, numSamples);
    }

    // Latency-compensated dry delay + mode xfade + warmth LP + equal-power wet/dry + output trim + bypass xfade
    const int dInt = static_cast<int>(std::floor(dryDelaySamples));
    const float dFrac = dryDelaySamples - static_cast<float>(dInt);

    float* ddL = dryDelayBuffer.getWritePointer(0);
    float* ddR = dryDelayBuffer.getWritePointer(1);

    for (int i = 0; i < numSamples; ++i) {
        float rawDryL = dryBuffer.getSample(0, i);
        float rawDryR = dryBuffer.getSample(1, i);

        ddL[dryDelayWritePos] = rawDryL;
        ddR[dryDelayWritePos] = rawDryR;

        int r0 = (dryDelayWritePos - dInt + dryDelayCapacity) % dryDelayCapacity;
        int r1 = (dryDelayWritePos - dInt - 1 + dryDelayCapacity) % dryDelayCapacity;
        float alignedDryL = ddL[r0] + dFrac * (ddL[r1] - ddL[r0]);
        float alignedDryR = ddR[r0] + dFrac * (ddR[r1] - ddR[r0]);
        dryDelayWritePos = (dryDelayWritePos + 1) % dryDelayCapacity;

        float wL = wetBuffer.getSample(0, i);
        float wR = wetBuffer.getSample(1, i);

        if (modeXfadeSamplesLeft > 0) {
            float pL = prevWetBuffer.getSample(0, i);
            float pR = prevWetBuffer.getSample(1, i);
            --modeXfadeSamplesLeft;
            float alpha = 1.0f - static_cast<float>(modeXfadeSamplesLeft) / static_cast<float>(modeXfadeTotalSamples);
            wL = pL + alpha * (wL - pL);
            wR = pR + alpha * (wR - pR);
        }

        // Gentle post-saturation Warmth LP (0.0 = flat/bypassed, 1.0 = ~6.5 kHz gentle rolloff)
        float wAmt = warmthSmooth.getNextValue();
        if (wAmt > 0.005f) {
            float cutoff = 20000.0f - wAmt * 13500.0f; // 20 kHz -> 6.5 kHz
            float g = 1.0f - std::exp(-2.0f * static_cast<float>(kPi) * cutoff / static_cast<float>(currentSampleRate));
            lpState[0] += g * (wL - lpState[0]);
            lpState[1] += g * (wR - lpState[1]);
            wL = lpState[0];
            wR = lpState[1];
        } else {
            lpState[0] = wL;
            lpState[1] = wR;
        }

        float outTrim = outTrimSmooth.getNextValue();
        wL *= outTrim;
        wR *= outTrim;

        // Equal-power wet/dry blend (with latency-aligned dry signal)
        float m = mixSmooth.getNextValue();
        float dryG = std::cos(m * kHalfPi);
        float wetG = std::sin(m * kHalfPi);
        float mixedL = alignedDryL * dryG + wL * wetG;
        float mixedR = alignedDryR * dryG + wR * wetG;

        // Master bypass crossfade
        float masterWet = masterWetSmooth.getNextValue();
        float masterDry = 1.0f - masterWet;
        float finalL = alignedDryL * masterDry + mixedL * masterWet;
        float finalR = alignedDryR * masterDry + mixedR * masterWet;

        chunk.setSample(0, i, finalL);
        if (numChannels > 1)
            chunk.setSample(1, i, finalR);
    }
}
