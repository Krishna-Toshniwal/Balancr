#include "StereoImager.h"
#include <algorithm>
#include <cmath>

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kSmoothSec = 0.015;
}

StereoImager::StereoImager() = default;

void StereoImager::prepare(double sampleRate, int /*maxBlockSize*/) {
    currentSampleRate = std::max(8000.0, sampleRate);

    widthSmooth.reset(currentSampleRate, kSmoothSec);
    balanceSmooth.reset(currentSampleRate, kSmoothSec);
    monoMakerMixSmooth.reset(currentSampleRate, kSmoothSec);
    masterWetSmooth.reset(currentSampleRate, kSmoothSec);

    widthSmooth.setCurrentAndTargetValue(targetWidth);
    balanceSmooth.setCurrentAndTargetValue(targetBalance);
    monoMakerMixSmooth.setCurrentAndTargetValue(monoMakerEnabled ? 1.0f : 0.0f);
    masterWetSmooth.setCurrentAndTargetValue(bypassed.load(std::memory_order_relaxed) ? 0.0f : 1.0f);

    lastAppliedMonoFreq = -1.0f;
    updateMonoMakerCoeffs();
    reset();
}

void StereoImager::reset() {
    hpfState1.reset();
    hpfState2.reset();
    corrLR = 0.0;
    corrLL = 1e-9;
    corrRR = 1e-9;
    safeWidthCapGain = 1.0f;
    correlation.store(1.0f, std::memory_order_relaxed);
    correlationWarning.store(false, std::memory_order_relaxed);
    effectiveWidthMeter.store(targetWidth, std::memory_order_relaxed);
}

void StereoImager::setWidth(float newWidth) {
    targetWidth = std::clamp(newWidth, 0.0f, 2.0f);
    widthSmooth.setTargetValue(targetWidth);
}

void StereoImager::setMonoMakerEnabled(bool enabled) {
    monoMakerEnabled = enabled;
    monoMakerMixSmooth.setTargetValue(enabled ? 1.0f : 0.0f);
}

void StereoImager::setMonoMakerFreq(float freqHz) {
    float safe = std::clamp(freqHz, 20.0f, 300.0f);
    if (std::abs(safe - monoMakerFreq) > 0.05f) {
        monoMakerFreq = safe;
        updateMonoMakerCoeffs();
    }
}

void StereoImager::setMonoMakerSlope(MonoMakerSlope slope) {
    monoMakerSlope = slope;
}

void StereoImager::setBalance(float newBalance) {
    targetBalance = std::clamp(newBalance, -1.0f, 1.0f);
    balanceSmooth.setTargetValue(targetBalance);
}

void StereoImager::setMonoSafeProtection(bool enableSafeCap) {
    monoSafeEnabled = enableSafeCap;
}

void StereoImager::setBypass(bool shouldBypass) {
    bool prev = bypassed.exchange(shouldBypass, std::memory_order_relaxed);
    if (prev != shouldBypass) {
        masterWetSmooth.setTargetValue(shouldBypass ? 0.0f : 1.0f);
    }
}

void StereoImager::updateMonoMakerCoeffs() {
    if (std::abs(monoMakerFreq - lastAppliedMonoFreq) < 0.05f)
        return;

    lastAppliedMonoFreq = monoMakerFreq;
    double fc = std::clamp(static_cast<double>(monoMakerFreq), 20.0, currentSampleRate * 0.4);
    double w0 = 2.0 * kPi * fc / currentSampleRate;
    double cosw0 = std::cos(w0);
    double sinw0 = std::sin(w0);
    double alpha = sinw0 / std::sqrt(2.0);
    double a0 = 1.0 + alpha;

    hpfB0 = ((1.0 + cosw0) * 0.5) / a0;
    hpfB1 = (-(1.0 + cosw0)) / a0;
    hpfB2 = ((1.0 + cosw0) * 0.5) / a0;
    hpfA1 = (-2.0 * cosw0) / a0;
    hpfA2 = (1.0 - alpha) / a0;
}

void StereoImager::process(juce::AudioBuffer<float>& buffer) {
    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();
    if (numChannels == 0 || numSamples == 0)
        return;

    if (numChannels < 2) {
        correlation.store(1.0f, std::memory_order_relaxed);
        correlationWarning.store(false, std::memory_order_relaxed);
        effectiveWidthMeter.store(1.0f, std::memory_order_relaxed);
        return;
    }

    // True transparent pass-through when bypassed OR when Width==1.0, MonoMaker==Off, Balance==0.0 (and settled)
    const bool allNeutral =
        !widthSmooth.isSmoothing() && std::abs(widthSmooth.getCurrentValue() - 1.0f) < 1e-5f &&
        !balanceSmooth.isSmoothing() && std::abs(balanceSmooth.getCurrentValue()) < 1e-5f &&
        !monoMakerMixSmooth.isSmoothing() && monoMakerMixSmooth.getCurrentValue() < 1e-5f;

    const bool fullyBypassed = !masterWetSmooth.isSmoothing() && bypassed.load(std::memory_order_relaxed);

    float* left = buffer.getWritePointer(0);
    float* right = buffer.getWritePointer(1);

    const double corrAlpha = std::exp(-1.0 / (0.100 * currentSampleRate)); // 100 ms correlation window
    const float safeAdaptAlpha = std::exp(-1.0f / (0.040f * static_cast<float>(currentSampleRate)));

    if (fullyBypassed || allNeutral) {
        // Still update correlation meter without touching audio samples (bit-transparent!)
        for (int i = 0; i < numSamples; ++i) {
            double l = static_cast<double>(left[i]);
            double r = static_cast<double>(right[i]);
            corrLR = corrAlpha * corrLR + (1.0 - corrAlpha) * (l * r);
            corrLL = corrAlpha * corrLL + (1.0 - corrAlpha) * (l * l);
            corrRR = corrAlpha * corrRR + (1.0 - corrAlpha) * (r * r);
        }
        double denom = std::sqrt(std::max(1e-18, corrLL * corrRR));
        float c = static_cast<float>(std::clamp(corrLR / denom, -1.0, 1.0));
        correlation.store(c, std::memory_order_relaxed);
        correlationWarning.store(c < 0.0f, std::memory_order_relaxed);
        effectiveWidthMeter.store(1.0f, std::memory_order_relaxed);
        return;
    }

    const bool use24dB = (monoMakerSlope == MonoMakerSlope::Slope24dB);
    float lastEffWidth = targetWidth;

    for (int i = 0; i < numSamples; ++i) {
        const float dryL = left[i];
        const float dryR = right[i];

        float w = widthSmooth.getNextValue();
        float bal = balanceSmooth.getNextValue();
        float mmMix = monoMakerMixSmooth.getNextValue();
        float masterWet = masterWetSmooth.getNextValue();

        // Optional mono-safe width cap when correlation drops low/negative
        if (monoSafeEnabled && w > 1.0f) {
            double denom = std::sqrt(std::max(1e-18, corrLL * corrRR));
            float instantCorr = static_cast<float>(std::clamp(corrLR / denom, -1.0, 1.0));
            float targetCap = (instantCorr < 0.15f) ? std::clamp((instantCorr + 0.25f) / 0.40f, 0.0f, 1.0f) : 1.0f;
            safeWidthCapGain = safeAdaptAlpha * safeWidthCapGain + (1.0f - safeAdaptAlpha) * targetCap;
            w = 1.0f + (w - 1.0f) * safeWidthCapGain;
        }
        lastEffWidth = w;

        // M/S encode
        float mid = 0.5f * (dryL + dryR);
        float side = 0.5f * (dryL - dryR);

        // Apply Mono Maker HPF to Side channel when enabled or crossfading
        if (mmMix > 1e-5f) {
            double s1 = hpfB0 * side + hpfState1.z1;
            hpfState1.z1 = hpfB1 * side - hpfA1 * s1 + hpfState1.z2;
            hpfState1.z2 = hpfB2 * side - hpfA2 * s1;

            double sOut = s1;
            if (use24dB) {
                double s2 = hpfB0 * s1 + hpfState2.z1;
                hpfState2.z1 = hpfB1 * s1 - hpfA1 * s2 + hpfState2.z2;
                hpfState2.z2 = hpfB2 * s1 - hpfA2 * s2;
                sOut = s2;
            }
            side = side + mmMix * (static_cast<float>(sOut) - side);
        }

        // Apply stereo width
        side *= w;

        // M/S decode
        float wetL = mid + side;
        float wetR = mid - side;

        // Balance control (attenuate opposite channel cleanly)
        if (bal > 0.0f)
            wetL *= (1.0f - bal);
        else if (bal < 0.0f)
            wetR *= (1.0f + bal);

        // Master bypass crossfade
        float outL = dryL + masterWet * (wetL - dryL);
        float outR = dryR + masterWet * (wetR - dryR);

        left[i] = outL;
        right[i] = outR;

        // Update post-imager stereo correlation meter
        double dl = static_cast<double>(outL);
        double dr = static_cast<double>(outR);
        corrLR = corrAlpha * corrLR + (1.0 - corrAlpha) * (dl * dr);
        corrLL = corrAlpha * corrLL + (1.0 - corrAlpha) * (dl * dl);
        corrRR = corrAlpha * corrRR + (1.0 - corrAlpha) * (dr * dr);
    }

    double denom = std::sqrt(std::max(1e-18, corrLL * corrRR));
    float c = static_cast<float>(std::clamp(corrLR / denom, -1.0, 1.0));
    correlation.store(c, std::memory_order_relaxed);
    correlationWarning.store(c < 0.0f, std::memory_order_relaxed);
    effectiveWidthMeter.store(lastEffWidth, std::memory_order_relaxed);
}
