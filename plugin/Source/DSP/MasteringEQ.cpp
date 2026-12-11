#include "MasteringEQ.h"
#include <algorithm>
#include <cmath>

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kSmoothTimeMs = 12.0; // Fixed 12 ms smoothing/crossfade independent of sample rate
}

MasteringEQ::MasteringEQ() {
    for (int i = 0; i < numBands; ++i) {
        bands[i].params.enabled = false;
        bands[i].params.bypassed = false;
        bands[i].params.type = FilterType::Peak;
        bands[i].params.routing = Routing::Stereo;
        bands[i].params.slope = 0;
        bands[i].params.freqHz = 1000.0;
        bands[i].params.gainDb = 0.0;
        bands[i].params.q = 0.707;
        computeSVFCoeffs(bands[i].params, bands[i].curr);
        bands[i].start = bands[i].curr;
        bands[i].target = bands[i].curr;
    }
}

void MasteringEQ::prepare(double sampleRate, int /*maxBlockSize*/) {
    currentSampleRate = std::max(8000.0, sampleRate);
    smoothDurationSamples = std::max(16, static_cast<int>(std::lround(currentSampleRate * (kSmoothTimeMs * 0.001))));

    for (auto& b : bands) {
        b.smoothTotalSamples = smoothDurationSamples;
        b.xfadeTotalSamples = smoothDurationSamples;
        computeSVFCoeffs(b.params, b.target);
        snapBandToTarget(b);
    }

    masterWetGain = bypassed.load(std::memory_order_relaxed) ? 0.0f : 1.0f;
    masterBypassSamplesLeft = 0;
    reset();
}

void MasteringEQ::reset() {
    for (auto& b : bands) {
        b.stateL1.reset();
        b.stateR1.reset();
        b.stateL2.reset();
        b.stateR2.reset();
        b.prevStateL1.reset();
        b.prevStateR1.reset();
        b.prevStateL2.reset();
        b.prevStateR2.reset();
        b.xfadeSamplesLeft = 0;
        b.smoothSamplesLeft = 0;
        snapBandToTarget(b);
    }
    listenStateL.reset();
    listenStateR.reset();
}

void MasteringEQ::setBandParams(int bandIndex, const BandParams& params) {
    if (bandIndex < 0 || bandIndex >= numBands)
        return;

    auto& b = bands[bandIndex];
    const BandParams& prev = b.params;

    const bool discreteSwitch =
        (prev.enabled != params.enabled) ||
        (prev.bypassed != params.bypassed) ||
        (prev.type != params.type) ||
        (prev.routing != params.routing) ||
        (prev.slope != params.slope);

    const bool continuousChanged =
        (std::abs(prev.freqHz - params.freqHz) > 1e-6) ||
        (std::abs(prev.gainDb - params.gainDb) > 1e-6) ||
        (std::abs(prev.q - params.q) > 1e-6);

    if (!discreteSwitch && !continuousChanged)
        return;

    if (discreteSwitch) {
        // Snapshot current active topology/state for click-free crossfade
        b.prevActive = b.active;
        b.prevCascaded24dB = b.cascaded24dB;
        b.prevRouting = prev.routing;
        b.prevCoeffs = b.curr;
        b.prevStateL1 = b.stateL1;
        b.prevStateR1 = b.stateR1;
        b.prevStateL2 = b.stateL2;
        b.prevStateR2 = b.stateR2;

        // If enabling from inactive or changing filter topology/routing, reset new path states
        if (!b.active || prev.type != params.type || prev.routing != params.routing || prev.slope != params.slope) {
            b.stateL1.reset();
            b.stateR1.reset();
            b.stateL2.reset();
            b.stateR2.reset();
        }

        b.xfadeTotalSamples = smoothDurationSamples;
        b.xfadeSamplesLeft = smoothDurationSamples;
    }

    b.params = params;
    b.active = params.enabled && !params.bypassed;
    b.cascaded24dB = (params.type == FilterType::LowCut || params.type == FilterType::HighCut) &&
                     (params.slope >= 1);

    computeSVFCoeffs(b.params, b.target);

    if (discreteSwitch && !b.prevActive) {
        // Turning on from off: jump coefficients straight to target and let crossfade ramp cleanly
        b.curr = b.target;
        b.start = b.target;
        b.smoothSamplesLeft = 0;
    } else {
        b.start = b.curr;
        b.smoothTotalSamples = smoothDurationSamples;
        b.smoothSamplesLeft = smoothDurationSamples;
    }
}

MasteringEQ::BandParams MasteringEQ::getBandParams(int bandIndex) const {
    if (bandIndex < 0 || bandIndex >= numBands)
        return {};
    return bands[bandIndex].params;
}

void MasteringEQ::setSoloedBand(int bandIndex) {
    soloedBand.store(bandIndex, std::memory_order_relaxed);
    if (bandIndex >= 0 && bandIndex < numBands) {
        BandParams listenP;
        listenP.enabled = true;
        listenP.bypassed = false;
        listenP.type = FilterType::BandPass;
        listenP.freqHz = bands[bandIndex].params.freqHz;
        listenP.q = std::max(0.707f, bands[bandIndex].params.q);
        computeSVFCoeffs(listenP, listenCoeffs);
    }
}

void MasteringEQ::setBypass(bool shouldBypass) {
    bool prev = bypassed.exchange(shouldBypass, std::memory_order_relaxed);
    if (prev != shouldBypass) {
        float targetGain = shouldBypass ? 0.0f : 1.0f;
        masterBypassSamplesLeft = smoothDurationSamples;
        masterWetStep = (targetGain - masterWetGain) / static_cast<float>(smoothDurationSamples);
    }
}

void MasteringEQ::computeSVFCoeffs(const BandParams& p, SVFCoeffs& c) const {
    double safeFreq = std::clamp(static_cast<double>(p.freqHz), 10.0, currentSampleRate * 0.45);
    double safeQ = std::clamp(static_cast<double>(p.q), 0.1, 20.0);

    double g = std::tan(kPi * safeFreq / currentSampleRate);
    double k = 1.0 / safeQ;
    double A = std::pow(10.0, p.gainDb / 40.0);

    c.g = g;
    c.k = k;
    c.m0 = 1.0;
    c.m1 = 0.0;
    c.m2 = 0.0;

    switch (p.type) {
        case FilterType::Peak: {
            double kBell = 1.0 / (safeQ * A);
            c.k = kBell;
            c.m0 = 1.0;
            c.m1 = kBell * (A * A - 1.0);
            c.m2 = 0.0;
            break;
        }
        case FilterType::LowShelf: {
            c.g = g / std::sqrt(A);
            c.k = 1.0 / safeQ;
            c.m0 = 1.0;
            c.m1 = c.k * (A - 1.0);
            c.m2 = (A * A - 1.0);
            break;
        }
        case FilterType::HighShelf: {
            c.g = g * std::sqrt(A);
            c.k = 1.0 / safeQ;
            c.m0 = A * A;
            c.m1 = c.k * (1.0 - A) * A;
            c.m2 = (1.0 - A * A);
            break;
        }
        case FilterType::LowCut: {
            c.m0 = 1.0;
            c.m1 = -c.k;
            c.m2 = -1.0;
            break;
        }
        case FilterType::HighCut: {
            c.m0 = 0.0;
            c.m1 = 0.0;
            c.m2 = 1.0;
            break;
        }
        case FilterType::Notch: {
            c.m0 = 1.0;
            c.m1 = -c.k;
            c.m2 = 0.0;
            break;
        }
        case FilterType::BandPass: {
            c.m0 = 0.0;
            c.m1 = 1.0;
            c.m2 = 0.0;
            break;
        }
    }

    c.a1 = 1.0 / (1.0 + c.g * (c.g + c.k));
    c.a2 = c.g * c.a1;
    c.a3 = c.g * c.a2;
}

void MasteringEQ::snapBandToTarget(BandDSP& b) noexcept {
    b.curr = b.target;
    b.start = b.target;
    b.smoothSamplesLeft = 0;
}

void MasteringEQ::stepBandSmoothing(BandDSP& b) noexcept {
    if (b.smoothSamplesLeft <= 0)
        return;

    --b.smoothSamplesLeft;
    if (b.smoothSamplesLeft == 0) {
        snapBandToTarget(b);
        return;
    }

    double t = 1.0 - static_cast<double>(b.smoothSamplesLeft) / static_cast<double>(b.smoothTotalSamples);
    b.curr.g = b.start.g + t * (b.target.g - b.start.g);
    b.curr.k = b.start.k + t * (b.target.k - b.start.k);
    b.curr.m0 = b.start.m0 + t * (b.target.m0 - b.start.m0);
    b.curr.m1 = b.start.m1 + t * (b.target.m1 - b.start.m1);
    b.curr.m2 = b.start.m2 + t * (b.target.m2 - b.start.m2);
    b.curr.a1 = 1.0 / (1.0 + b.curr.g * (b.curr.g + b.curr.k));
    b.curr.a2 = b.curr.g * b.curr.a1;
    b.curr.a3 = b.curr.g * b.curr.a2;
}

double MasteringEQ::processSVFSample(double x, const SVFCoeffs& c, SVFState& s) noexcept {
    double v3 = x - s.ic2eq;
    double v1 = c.a1 * s.ic1eq + c.a2 * v3;
    double v2 = s.ic2eq + c.a2 * s.ic1eq + c.a3 * v3;
    s.ic1eq = 2.0 * v1 - s.ic1eq;
    s.ic2eq = 2.0 * v2 - s.ic2eq;
    return c.m0 * x + c.m1 * v1 + c.m2 * v2;
}

double MasteringEQ::processBandSample(double x, bool active, bool cascaded24dB,
                                      const SVFCoeffs& c, SVFState& s1, SVFState& s2) noexcept {
    if (!active)
        return x;

    double y = processSVFSample(x, c, s1);
    if (cascaded24dB)
        y = processSVFSample(y, c, s2);
    return y;
}

void MasteringEQ::process(juce::AudioBuffer<float>& buffer) {
    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();
    if (numChannels == 0 || numSamples == 0)
        return;

    // Fast path only if bypassed AND no bypass crossfade in progress AND no band crossfades/smoothing active
    bool anyTransition = (masterBypassSamplesLeft > 0);
    if (!anyTransition && bypassed.load(std::memory_order_relaxed)) {
        return;
    }

    float* left = buffer.getWritePointer(0);
    float* right = (numChannels > 1) ? buffer.getWritePointer(1) : nullptr;
    const int solo = soloedBand.load(std::memory_order_relaxed);

    for (int i = 0; i < numSamples; ++i) {
        if (masterBypassSamplesLeft > 0) {
            masterWetGain += masterWetStep;
            --masterBypassSamplesLeft;
            if (masterBypassSamplesLeft == 0)
                masterWetGain = bypassed.load(std::memory_order_relaxed) ? 0.0f : 1.0f;
        }

        const double dryL = static_cast<double>(left[i]);
        const double dryR = right ? static_cast<double>(right[i]) : dryL;

        double l = dryL;
        double r = dryR;

        if (solo >= 0 && solo < numBands) {
            l = processSVFSample(l, listenCoeffs, listenStateL);
            if (right)
                r = processSVFSample(r, listenCoeffs, listenStateR);
        } else {
            for (int bIdx = 0; bIdx < numBands; ++bIdx) {
                auto& b = bands[bIdx];
                stepBandSmoothing(b);

                const bool isCrossfading = (b.xfadeSamplesLeft > 0);
                if (!b.active && !isCrossfading)
                    continue;

                auto applyWithRouting = [&](Routing rt, bool isActive, bool casc24,
                                            const SVFCoeffs& c, SVFState& sL1, SVFState& sR1,
                                            SVFState& sL2, SVFState& sR2,
                                            double inL, double inR,
                                            double& outL, double& outR) {
                    if (!isActive) {
                        outL = inL;
                        outR = inR;
                        return;
                    }
                    if (!right) {
                        outL = processBandSample(inL, true, casc24, c, sL1, sL2);
                        outR = outL;
                        return;
                    }
                    switch (rt) {
                        case Routing::Stereo:
                            outL = processBandSample(inL, true, casc24, c, sL1, sL2);
                            outR = processBandSample(inR, true, casc24, c, sR1, sR2);
                            break;
                        case Routing::Mid: {
                            double mid = 0.5 * (inL + inR);
                            double side = 0.5 * (inL - inR);
                            mid = processBandSample(mid, true, casc24, c, sL1, sL2);
                            outL = mid + side;
                            outR = mid - side;
                            break;
                        }
                        case Routing::Side: {
                            double mid = 0.5 * (inL + inR);
                            double side = 0.5 * (inL - inR);
                            side = processBandSample(side, true, casc24, c, sR1, sR2);
                            outL = mid + side;
                            outR = mid - side;
                            break;
                        }
                        case Routing::Left:
                            outL = processBandSample(inL, true, casc24, c, sL1, sL2);
                            outR = inR;
                            break;
                        case Routing::Right:
                            outL = inL;
                            outR = processBandSample(inR, true, casc24, c, sR1, sR2);
                            break;
                    }
                };

                double newL = l, newR = r;
                applyWithRouting(b.params.routing, b.active, b.cascaded24dB,
                                 b.curr, b.stateL1, b.stateR1, b.stateL2, b.stateR2,
                                 l, r, newL, newR);

                if (isCrossfading) {
                    double oldL = l, oldR = r;
                    applyWithRouting(b.prevRouting, b.prevActive, b.prevCascaded24dB,
                                     b.prevCoeffs, b.prevStateL1, b.prevStateR1, b.prevStateL2, b.prevStateR2,
                                     l, r, oldL, oldR);

                    --b.xfadeSamplesLeft;
                    double alpha = 1.0 - static_cast<double>(b.xfadeSamplesLeft) / static_cast<double>(b.xfadeTotalSamples);
                    l = oldL + alpha * (newL - oldL);
                    r = oldR + alpha * (newR - oldR);
                } else {
                    l = newL;
                    r = newR;
                }
            }
        }

        const double wet = static_cast<double>(masterWetGain);
        left[i] = static_cast<float>(dryL + wet * (l - dryL));
        if (right)
            right[i] = static_cast<float>(dryR + wet * (r - dryR));
    }
}

double MasteringEQ::getSVFMagnitude(const BandParams& p, double freq) const {
    if (!p.enabled || p.bypassed)
        return 1.0;

    SVFCoeffs c;
    computeSVFCoeffs(p, c);

    // Evaluate z = e^{j * 2*pi*f / fs} on the exact SVF transfer function:
    // H(z) = m0 + m1 * H_bp(z) + m2 * H_lp(z)
    // Wait: using exact digital bilinear substitution s_a = tan(pi*f/fs) is exact for TPT SVF!
    // Because TPT SVF is an exact trapezoidal discretization of the analog SVF with pre-warped g:
    // H(j*omega) = (m0*(s^2 + k*s + 1) + m1*s + m2) / (s^2 + k*s + 1) where s = j * tan(pi*f/fs) / g!
    double safeFreq = std::clamp(freq, 1.0, currentSampleRate * 0.499);
    double w = std::tan(kPi * safeFreq / currentSampleRate) / std::max(1e-12, c.g);
    // s = j*w -> s^2 = -w^2
    double denomRe = 1.0 - w * w;
    double denomIm = c.k * w;

    double numRe = c.m0 * denomRe + c.m2;
    double numIm = c.m0 * denomIm + c.m1 * w;

    double numMagSq = numRe * numRe + numIm * numIm;
    double denomMagSq = denomRe * denomRe + denomIm * denomIm;
    double mag = std::sqrt(numMagSq / std::max(1e-24, denomMagSq));

    if ((p.type == FilterType::LowCut || p.type == FilterType::HighCut) && p.slope >= 1)
        mag *= mag;

    return mag;
}

double MasteringEQ::getBandMagnitudeForFrequency(int bandIndex, double freq) const {
    if (bandIndex < 0 || bandIndex >= numBands)
        return 1.0;
    return getSVFMagnitude(bands[bandIndex].params, freq);
}

double MasteringEQ::getMagnitudeForFrequency(double freq) const {
    double mag = 1.0;
    for (int i = 0; i < numBands; ++i)
        mag *= getSVFMagnitude(bands[i].params, freq);
    return mag;
}
