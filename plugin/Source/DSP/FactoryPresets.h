#pragma once
#include <array>
#include <juce_audio_processors/juce_audio_processors.h>

namespace FactoryPresets {

struct EQBandPreset {
    bool enable = false;
    bool bypass = false;
    int type = 0;    // 0: Bell, 1: LowShelf, 2: HighShelf, 3: LowCut, 4: HighCut, 5: BandPass, 6: Notch
    int slope = 0;   // 0: 12 dB/oct, 1: 24 dB/oct
    int routing = 0; // 0: Stereo, 1: Mid, 2: Side, 3: Left, 4: Right
    float freq = 1000.0f;
    float gain = 0.0f;
    float q = 1.0f;
};

struct MBBandPreset {
    float thresh = 0.0f;
    float ratio = 1.0f;
    float attack = 20.0f;
    float release = 150.0f;
    float gain = 0.0f;
    bool bypass = false;
    bool solo = false;
    bool mute = false;
};

struct PresetState {
    const char* name;

    float inputGain = 0.0f;
    float outputGain = 0.0f;

    // EQ
    bool eqBypass = true;
    std::array<EQBandPreset, 8> eqBands {{
        { true, false, 0, 0, 0, 60.0f, 0.0f, 1.0f },
        { true, false, 0, 0, 0, 200.0f, 0.0f, 1.0f },
        { true, false, 0, 0, 0, 650.0f, 0.0f, 1.0f },
        { true, false, 0, 0, 0, 2500.0f, 0.0f, 1.0f },
        { true, false, 0, 0, 0, 8000.0f, 0.0f, 1.0f },
        { false, false, 0, 0, 0, 1000.0f, 0.0f, 1.0f },
        { false, false, 0, 0, 0, 3500.0f, 0.0f, 1.0f },
        { false, false, 0, 0, 0, 12000.0f, 0.0f, 1.0f }
    }};

    // Multiband Compressor
    bool mbBypass = true;
    float mbXoverLow = 250.0f;
    float mbXoverHigh = 3500.0f;
    float mbKnee = 4.0f;
    float mbDetectorBlend = 0.25f;
    float mbLookahead = 0.0f;
    float mbScHpf = 0.0f;
    MBBandPreset mbLow;
    MBBandPreset mbMid;
    MBBandPreset mbHigh;

    // Saturator
    bool satBypass = true;
    int satMode = 0; // 0: Tape, 1: Tube, 2: SoftClip
    float satDrive = 0.0f;
    float satWarmth = 0.25f;
    float satMix = 0.0f;
    float satInTrim = 0.0f;
    float satOutTrim = 0.0f;
    bool satAutoGain = true;

    // Color Bass (explicitly bypassed by default in all mastering presets)
    bool cbBypass = true;
    int cbRoot = 0;
    int cbOctave = 2;
    int cbChord = 0;
    float cbDecay = 0.45f;
    float cbDamp = 4500.0f;
    float cbSpread = 0.4f;
    float cbDuck = 0.7f;
    float cbMix = 0.0f;

    // Stereo Imager
    bool imgBypass = true;
    float imgWidth = 1.0f;
    bool imgMonoMakerEnable = false;
    float imgMonoMaker = 100.0f;
    int imgMonoMakerSlope = 0; // 0: 12dB, 1: 24dB
    float imgPan = 0.0f;       // Balance
    bool imgSafeWidth = true;

    // Limiter
    bool limBypass = true;
    float limThresh = 0.0f;    // Input Drive
    float limCeiling = -1.0f;  // -1.0 dBTP default streaming ceiling
    float limRelease = 80.0f;
    bool limFast = false;
    int limLookahead = 1;      // 0: 1ms, 1: 3ms, 2: 5ms
    bool limHq = false;        // false: 4x, true: 8x
};

inline void applyPreset(juce::AudioProcessorValueTreeState& apvts, const PresetState& p) {
    auto setVal = [&](const juce::String& id, float rawValue) {
        if (auto* param = apvts.getParameter(id)) {
            param->setValueNotifyingHost(param->convertTo0to1(rawValue));
        }
    };

    setVal("input_gain", p.inputGain);
    setVal("output_gain", p.outputGain);

    // EQ
    setVal("eq_bypass", p.eqBypass ? 1.0f : 0.0f);
    for (int i = 0; i < 8; ++i) {
        auto prefix = "eq_b" + juce::String(i) + "_";
        const auto& b = p.eqBands[static_cast<size_t>(i)];
        setVal(prefix + "enable", b.enable ? 1.0f : 0.0f);
        setVal(prefix + "bypass", b.bypass ? 1.0f : 0.0f);
        setVal(prefix + "type", static_cast<float>(b.type));
        setVal(prefix + "slope", static_cast<float>(b.slope));
        setVal(prefix + "routing", static_cast<float>(b.routing));
        setVal(prefix + "freq", b.freq);
        setVal(prefix + "gain", b.gain);
        setVal(prefix + "q", b.q);
    }

    // Multiband Compressor
    setVal("mb_bypass", p.mbBypass ? 1.0f : 0.0f);
    setVal("mb_crossover_lowmid", p.mbXoverLow);
    setVal("mb_crossover_midhigh", p.mbXoverHigh);
    setVal("mb_knee", p.mbKnee);
    setVal("mb_detector_blend", p.mbDetectorBlend);
    setVal("mb_lookahead", p.mbLookahead);
    setVal("mb_sc_hpf", p.mbScHpf);

    auto applyMbBand = [&](const juce::String& prefix, const MBBandPreset& b) {
        setVal(prefix + "_thresh", b.thresh);
        setVal(prefix + "_ratio", b.ratio);
        setVal(prefix + "_attack", b.attack);
        setVal(prefix + "_release", b.release);
        setVal(prefix + "_makeup", b.gain);
        setVal(prefix + "_bypass", b.bypass ? 1.0f : 0.0f);
        setVal(prefix + "_solo", b.solo ? 1.0f : 0.0f);
        setVal(prefix + "_mute", b.mute ? 1.0f : 0.0f);
    };
    applyMbBand("mb_low", p.mbLow);
    applyMbBand("mb_mid", p.mbMid);
    applyMbBand("mb_high", p.mbHigh);

    // Saturator
    setVal("sat_bypass", p.satBypass ? 1.0f : 0.0f);
    setVal("sat_mode", static_cast<float>(p.satMode));
    setVal("sat_drive", p.satDrive);
    setVal("sat_warmth", p.satWarmth);
    setVal("sat_mix", p.satMix);
    setVal("sat_in_trim", p.satInTrim);
    setVal("sat_out_trim", p.satOutTrim);
    setVal("sat_autogain", p.satAutoGain ? 1.0f : 0.0f);

    // Color Bass
    setVal("cb_bypass", p.cbBypass ? 1.0f : 0.0f);
    setVal("cb_root", static_cast<float>(p.cbRoot));
    setVal("cb_octave", static_cast<float>(p.cbOctave));
    setVal("cb_chord", static_cast<float>(p.cbChord));
    setVal("cb_decay", p.cbDecay);
    setVal("cb_damp", p.cbDamp);
    setVal("cb_spread", p.cbSpread);
    setVal("cb_transient_duck", p.cbDuck);
    setVal("cb_mix", p.cbMix);

    // Stereo Imager
    setVal("img_bypass", p.imgBypass ? 1.0f : 0.0f);
    setVal("img_width", p.imgWidth);
    setVal("img_monomaker_enable", p.imgMonoMakerEnable ? 1.0f : 0.0f);
    setVal("img_monomaker", p.imgMonoMaker);
    setVal("img_monomaker_slope", static_cast<float>(p.imgMonoMakerSlope));
    setVal("img_pan", p.imgPan);
    setVal("img_safe_width", p.imgSafeWidth ? 1.0f : 0.0f);

    // Limiter
    setVal("lim_bypass", p.limBypass ? 1.0f : 0.0f);
    setVal("lim_thresh", p.limThresh);
    setVal("lim_ceiling", p.limCeiling);
    setVal("lim_release", p.limRelease);
    setVal("lim_fast", p.limFast ? 1.0f : 0.0f);
    setVal("lim_lookahead", static_cast<float>(p.limLookahead));
    setVal("lim_hq", p.limHq ? 1.0f : 0.0f);
}

inline PresetState getPresetByIndex(int index) {
    switch (index) {
        case 1: {
            // 1. Modern Pop & EDM Starting Point (Target: 1-3 dB GR, -1.0 dBTP)
            PresetState p;
            p.name = "1. Modern Pop & EDM Starting Point";
            p.eqBypass = false;
            p.eqBands[0] = { true, false, 3, 1, 0, 30.0f, 0.0f, 0.707f };  // 24dB Sub Cut
            p.eqBands[1] = { true, false, 0, 0, 0, 58.0f, 1.2f, 1.1f };
            p.eqBands[2] = { true, false, 0, 0, 0, 260.0f, -1.5f, 1.4f };
            p.eqBands[3] = { true, false, 0, 0, 0, 3200.0f, 1.2f, 1.0f };
            p.eqBands[4] = { true, false, 2, 0, 0, 10500.0f, 1.5f, 0.707f };

            p.mbBypass = false;
            p.mbXoverLow = 160.0f;
            p.mbXoverHigh = 3200.0f;
            p.mbLow = { -16.0f, 2.2f, 25.0f, 120.0f, 0.5f, false, false, false };
            p.mbMid = { -18.0f, 1.8f, 15.0f, 100.0f, 0.4f, false, false, false };
            p.mbHigh = { -20.0f, 2.0f, 10.0f, 80.0f, 0.6f, false, false, false };

            p.satBypass = false;
            p.satMode = 0; // Tape
            p.satDrive = 2.5f;
            p.satWarmth = 0.15f;
            p.satMix = 0.65f;

            p.imgBypass = false;
            p.imgWidth = 1.16f;
            p.imgMonoMakerEnable = true;
            p.imgMonoMaker = 110.0f;
            p.imgMonoMakerSlope = 0;

            p.limBypass = false;
            p.limThresh = 2.0f;
            p.limCeiling = -1.0f;
            p.limRelease = 70.0f;
            p.limLookahead = 1; // 3 ms
            return p;
        }
        case 2: {
            // 2. Warm Analog & Vinyl Starting Point (Target: 1-2 dB GR, -1.0 dBTP)
            PresetState p;
            p.name = "2. Warm Analog & Vinyl Starting Point";
            p.eqBypass = false;
            p.eqBands[0] = { true, false, 3, 0, 0, 28.0f, 0.0f, 0.707f };
            p.eqBands[1] = { true, false, 1, 0, 0, 95.0f, 1.5f, 0.707f };
            p.eqBands[2] = { true, false, 0, 0, 0, 420.0f, -1.0f, 1.1f };
            p.eqBands[3] = { true, false, 0, 0, 0, 2400.0f, 0.8f, 0.9f };
            p.eqBands[4] = { true, false, 2, 0, 0, 12000.0f, -0.8f, 0.707f };

            p.mbBypass = false;
            p.mbXoverLow = 220.0f;
            p.mbXoverHigh = 2800.0f;
            p.mbLow = { -16.0f, 1.6f, 40.0f, 200.0f, 0.4f, false, false, false };
            p.mbMid = { -18.0f, 1.5f, 30.0f, 160.0f, 0.3f, false, false, false };
            p.mbHigh = { -20.0f, 1.5f, 20.0f, 140.0f, 0.2f, false, false, false };

            p.satBypass = false;
            p.satMode = 1; // Tube
            p.satDrive = 3.5f;
            p.satWarmth = 0.35f;
            p.satMix = 0.75f;

            p.imgBypass = false;
            p.imgWidth = 1.10f;
            p.imgMonoMakerEnable = true;
            p.imgMonoMaker = 130.0f;

            p.limBypass = false;
            p.limThresh = 1.5f;
            p.limCeiling = -1.0f;
            p.limRelease = 120.0f;
            p.limLookahead = 1;
            return p;
        }
        case 3: {
            // 3. Hip-Hop & Trap Starting Point (Target: 2-4 dB GR, -1.0 dBTP)
            PresetState p;
            p.name = "3. Hip-Hop & Trap Starting Point";
            p.eqBypass = false;
            p.eqBands[0] = { true, false, 3, 1, 0, 28.0f, 0.0f, 0.707f };
            p.eqBands[1] = { true, false, 0, 0, 0, 52.0f, 2.0f, 1.2f };
            p.eqBands[2] = { true, false, 0, 0, 0, 290.0f, -1.8f, 1.5f };
            p.eqBands[3] = { true, false, 0, 0, 0, 3800.0f, 1.4f, 1.1f };
            p.eqBands[4] = { true, false, 2, 0, 0, 11000.0f, 1.2f, 0.707f };

            p.mbBypass = false;
            p.mbXoverLow = 135.0f;
            p.mbXoverHigh = 3600.0f;
            p.mbLow = { -15.0f, 2.6f, 20.0f, 110.0f, 0.8f, false, false, false };
            p.mbMid = { -18.0f, 2.0f, 15.0f, 95.0f, 0.5f, false, false, false };
            p.mbHigh = { -20.0f, 2.0f, 8.0f, 70.0f, 0.5f, false, false, false };

            p.satBypass = false;
            p.satMode = 2; // SoftClip
            p.satDrive = 3.0f;
            p.satWarmth = 0.15f;
            p.satMix = 0.70f;

            p.imgBypass = false;
            p.imgWidth = 1.15f;
            p.imgMonoMakerEnable = true;
            p.imgMonoMaker = 120.0f;
            p.imgMonoMakerSlope = 1; // 24 dB/oct tight sub mono

            p.limBypass = false;
            p.limThresh = 3.0f;
            p.limCeiling = -1.0f;
            p.limRelease = 60.0f;
            p.limLookahead = 1;
            return p;
        }
        case 4: {
            // 4. Acoustic & Indie Starting Point (Target: 0-1 dB GR, -1.0 dBTP)
            PresetState p;
            p.name = "4. Acoustic & Indie Starting Point";
            p.eqBypass = false;
            p.eqBands[0] = { true, false, 3, 0, 0, 30.0f, 0.0f, 0.707f };
            p.eqBands[1] = { true, false, 0, 0, 0, 110.0f, 0.5f, 0.8f };
            p.eqBands[2] = { true, false, 0, 0, 0, 350.0f, -1.0f, 1.0f };
            p.eqBands[3] = { true, false, 0, 0, 0, 2800.0f, 0.8f, 0.9f };
            p.eqBands[4] = { true, false, 2, 0, 0, 12000.0f, 1.0f, 0.707f };

            p.mbBypass = false;
            p.mbXoverLow = 200.0f;
            p.mbXoverHigh = 3200.0f;
            p.mbLow = { -16.0f, 1.3f, 50.0f, 220.0f, 0.2f, false, false, false };
            p.mbMid = { -18.0f, 1.25f, 40.0f, 180.0f, 0.2f, false, false, false };
            p.mbHigh = { -20.0f, 1.3f, 25.0f, 140.0f, 0.2f, false, false, false };

            p.satBypass = false;
            p.satMode = 0; // Tape
            p.satDrive = 1.2f;
            p.satWarmth = 0.20f;
            p.satMix = 0.50f;

            p.imgBypass = false;
            p.imgWidth = 1.10f;
            p.imgMonoMakerEnable = true;
            p.imgMonoMaker = 85.0f;

            p.limBypass = false;
            p.limThresh = 0.5f;
            p.limCeiling = -1.0f;
            p.limRelease = 140.0f;
            p.limLookahead = 2; // 5 ms transparent
            return p;
        }
        case 5: {
            // 5. Rock & Metal Starting Point (Target: 2-5 dB GR, -1.0 dBTP)
            PresetState p;
            p.name = "5. Rock & Metal Starting Point";
            p.eqBypass = false;
            p.eqBands[0] = { true, false, 3, 1, 0, 35.0f, 0.0f, 0.707f };
            p.eqBands[1] = { true, false, 0, 0, 0, 95.0f, 1.5f, 1.1f };
            p.eqBands[2] = { true, false, 0, 0, 0, 380.0f, -2.0f, 1.4f };
            p.eqBands[3] = { true, false, 0, 0, 0, 2600.0f, 1.8f, 1.1f };
            p.eqBands[4] = { true, false, 2, 0, 0, 9500.0f, 1.2f, 0.707f };

            p.mbBypass = false;
            p.mbXoverLow = 180.0f;
            p.mbXoverHigh = 3000.0f;
            p.mbLow = { -16.0f, 2.4f, 20.0f, 100.0f, 0.5f, false, false, false };
            p.mbMid = { -16.0f, 2.2f, 12.0f, 85.0f, 0.6f, false, false, false };
            p.mbHigh = { -18.0f, 2.2f, 8.0f, 70.0f, 0.4f, false, false, false };

            p.satBypass = false;
            p.satMode = 0; // Tape
            p.satDrive = 3.5f;
            p.satWarmth = 0.15f;
            p.satMix = 0.75f;

            p.imgBypass = false;
            p.imgWidth = 1.18f;
            p.imgMonoMakerEnable = true;
            p.imgMonoMaker = 115.0f;

            p.limBypass = false;
            p.limThresh = 3.0f;
            p.limCeiling = -1.0f;
            p.limRelease = 50.0f;
            p.limLookahead = 1;
            return p;
        }
        default: {
            // 6. Default Flat Starting Point (100% transparent, all modules bypassed)
            PresetState p;
            p.name = "Default Flat Starting Point";
            return p;
        }
    }
}

} // namespace FactoryPresets
