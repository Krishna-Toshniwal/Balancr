#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout MasteringChainAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Master Gains
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "input_gain", 1 }, "Input Gain",
        juce::NormalisableRange<float> (-24.0f, 24.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "output_gain", 1 }, "Output Gain",
        juce::NormalisableRange<float> (-24.0f, 24.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    // -------------------------------------------------------------
    // EQ Parameters (8 Flexible Pro-Q Style Bands)
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "eq_bypass", 1 }, "EQ Bypass", false));

    const bool  defaultEnables[8] = { true, true, true, true, true, false, false, false };
    const int   defaultTypes[8]   = { 0, 0, 0, 0, 0, 0, 0, 0 }; // All flat Peak mode by default
    const float defaultFreqs[8]   = { 60.0f, 200.0f, 650.0f, 2500.0f, 8000.0f, 1000.0f, 3500.0f, 12000.0f };
    const float defaultQs[8]      = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

    for (int i = 0; i < 8; ++i)
    {
        auto prefix = "eq_b" + juce::String (i) + "_";
        auto labelPrefix = "EQ B" + juce::String (i + 1) + " ";

        params.push_back (std::make_unique<juce::AudioParameterBool> (
            juce::ParameterID { prefix + "enable", 1 }, labelPrefix + "Enable", defaultEnables[i]));
        params.push_back (std::make_unique<juce::AudioParameterBool> (
            juce::ParameterID { prefix + "bypass", 1 }, labelPrefix + "Bypass", false));
        params.push_back (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { prefix + "type", 1 }, labelPrefix + "Type",
            juce::StringArray { "Peak", "Low Shelf", "High Shelf", "Low Cut", "High Cut", "Band Pass", "Notch" },
            defaultTypes[i]));
        params.push_back (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { prefix + "slope", 1 }, labelPrefix + "Slope",
            juce::StringArray { "12 dB/oct", "24 dB/oct" }, 0));
        params.push_back (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { prefix + "routing", 1 }, labelPrefix + "Routing",
            juce::StringArray { "Stereo", "Mid", "Side", "Left", "Right" }, 0));
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "freq", 1 }, labelPrefix + "Freq",
            juce::NormalisableRange<float> (20.0f, 20000.0f, 0.1f, 0.25f), defaultFreqs[i],
            juce::AudioParameterFloatAttributes().withLabel ("Hz")));
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "gain", 1 }, labelPrefix + "Gain",
            juce::NormalisableRange<float> (-18.0f, 18.0f, 0.1f), 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "q", 1 }, labelPrefix + "Q",
            juce::NormalisableRange<float> (0.1f, 12.0f, 0.01f, 0.4f), defaultQs[i]));
    }

    // -------------------------------------------------------------
    // Multiband Compressor Parameters
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_bypass", 1 }, "Multiband Bypass", false));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_crossover_lowmid", 1 }, "Low-Mid Crossover",
        juce::NormalisableRange<float> (60.0f, 1000.0f, 1.0f, 0.4f), 250.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_crossover_midhigh", 1 }, "Mid-High Crossover",
        juce::NormalisableRange<float> (1000.0f, 14000.0f, 1.0f, 0.4f), 3500.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_knee", 1 }, "Multiband Knee",
        juce::NormalisableRange<float> (0.0f, 12.0f, 0.1f), 4.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_detector_blend", 1 }, "Detector Peak/RMS",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.25f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_lookahead", 1 }, "Multiband Lookahead",
        juce::NormalisableRange<float> (0.0f, 5.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_sc_hpf", 1 }, "Sidechain HPF",
        juce::NormalisableRange<float> (0.0f, 250.0f, 1.0f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));

    // Low Band
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_low_thresh", 1 }, "Low Band Thresh",
        juce::NormalisableRange<float> (-40.0f, 0.0f, 0.1f), -12.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_low_ratio", 1 }, "Low Band Ratio",
        juce::NormalisableRange<float> (1.0f, 20.0f, 0.1f, 0.5f), 2.5f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_low_attack", 1 }, "Low Band Attack",
        juce::NormalisableRange<float> (1.0f, 150.0f, 0.1f, 0.4f), 25.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_low_release", 1 }, "Low Band Release",
        juce::NormalisableRange<float> (20.0f, 1000.0f, 1.0f, 0.4f), 180.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_low_makeup", 1 }, "Low Band Makeup",
        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_low_bypass", 1 }, "Low Band Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_low_mute", 1 }, "Low Band Mute", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_low_solo", 1 }, "Low Band Solo", false));

    // Mid Band
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_mid_thresh", 1 }, "Mid Band Thresh",
        juce::NormalisableRange<float> (-40.0f, 0.0f, 0.1f), -14.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_mid_ratio", 1 }, "Mid Band Ratio",
        juce::NormalisableRange<float> (1.0f, 20.0f, 0.1f, 0.5f), 2.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_mid_attack", 1 }, "Mid Band Attack",
        juce::NormalisableRange<float> (1.0f, 150.0f, 0.1f, 0.4f), 15.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_mid_release", 1 }, "Mid Band Release",
        juce::NormalisableRange<float> (20.0f, 1000.0f, 1.0f, 0.4f), 120.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_mid_makeup", 1 }, "Mid Band Makeup",
        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_mid_bypass", 1 }, "Mid Band Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_mid_mute", 1 }, "Mid Band Mute", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_mid_solo", 1 }, "Mid Band Solo", false));

    // High Band
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_high_thresh", 1 }, "High Band Thresh",
        juce::NormalisableRange<float> (-40.0f, 0.0f, 0.1f), -16.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_high_ratio", 1 }, "High Band Ratio",
        juce::NormalisableRange<float> (1.0f, 20.0f, 0.1f, 0.5f), 1.8f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_high_attack", 1 }, "High Band Attack",
        juce::NormalisableRange<float> (1.0f, 150.0f, 0.1f, 0.4f), 10.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_high_release", 1 }, "High Band Release",
        juce::NormalisableRange<float> (20.0f, 1000.0f, 1.0f, 0.4f), 80.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mb_high_makeup", 1 }, "High Band Makeup",
        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_high_bypass", 1 }, "High Band Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_high_mute", 1 }, "High Band Mute", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "mb_high_solo", 1 }, "High Band Solo", false));

    // -------------------------------------------------------------
    // Saturator Parameters
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "sat_bypass", 1 }, "Saturator Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "sat_mode", 1 }, "Saturator Mode",
        juce::StringArray { "Tape", "Tube", "Soft Clip" }, 0));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "sat_drive", 1 }, "Saturator Drive",
        juce::NormalisableRange<float> (0.0f, 24.0f, 0.1f), 2.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "sat_warmth", 1 }, "Saturator Warmth",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.25f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "sat_mix", 1 }, "Saturator Mix",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.85f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "sat_in_trim", 1 }, "Saturator Input Trim",
        juce::NormalisableRange<float> (-18.0f, 18.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "sat_out_trim", 1 }, "Saturator Output Trim",
        juce::NormalisableRange<float> (-18.0f, 18.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "sat_autogain", 1 }, "Saturator Auto Gain", true));

    // -------------------------------------------------------------
    // Stereo Imager Parameters
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "img_bypass", 1 }, "Imager Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "img_width", 1 }, "Stereo Width",
        juce::NormalisableRange<float> (0.0f, 2.0f, 0.01f), 1.15f));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "img_monomaker_enable", 1 }, "Mono Maker Enable", false));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "img_monomaker", 1 }, "Mono Maker Freq",
        juce::NormalisableRange<float> (20.0f, 300.0f, 1.0f, 0.4f), 100.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "img_monomaker_slope", 1 }, "Mono Maker Slope",
        juce::StringArray { "12 dB/oct", "24 dB/oct" }, 0));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "img_pan", 1 }, "Balance",
        juce::NormalisableRange<float> (-1.0f, 1.0f, 0.01f), 0.0f));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "img_safe_width", 1 }, "Mono Safe Width", true));

    // -------------------------------------------------------------
    // Color Bass Resonator Parameters
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "cb_bypass", 1 }, "Color Bass Bypass", true));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "cb_root", 1 }, "Root Note",
        juce::StringArray { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }, 3));
    params.push_back (std::make_unique<juce::AudioParameterInt> (
        juce::ParameterID { "cb_octave", 1 }, "Octave", 1, 5, 3));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "cb_chord", 1 }, "Chord Harmony",
        juce::StringArray { "Unison", "Octaves", "Power 5th", "Minor Triad", "Major Triad", "Minor 7th", "Major 7th", "Minor 9th", "Sus4" }, 5));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "cb_decay", 1 }, "Decay Time",
        juce::NormalisableRange<float> (0.05f, 3.5f, 0.01f, 0.5f), 0.8f,
        juce::AudioParameterFloatAttributes().withLabel ("s")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "cb_damp", 1 }, "Damping Frequency",
        juce::NormalisableRange<float> (500.0f, 20000.0f, 1.0f, 0.35f), 8000.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "cb_spread", 1 }, "Chroma Spread",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.70f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "cb_transient_duck", 1 }, "Transient Punch",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.50f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "cb_mix", 1 }, "Color Mix",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.75f));

    // -------------------------------------------------------------
    // Limiter Parameters
    // -------------------------------------------------------------
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "lim_bypass", 1 }, "Limiter Bypass", false));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "lim_thresh", 1 }, "Input Drive",
        juce::NormalisableRange<float> (0.0f, 24.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "lim_ceiling", 1 }, "Limiter Ceiling",
        juce::NormalisableRange<float> (-12.0f, 0.0f, 0.05f), -1.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dBTP")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "lim_release", 1 }, "Limiter Release",
        juce::NormalisableRange<float> (10.0f, 600.0f, 1.0f, 0.4f), 80.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "lim_fast", 1 }, "Limiter Fast Lookahead", false));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "lim_lookahead", 1 }, "Limiter Lookahead",
        juce::StringArray { "1 ms", "3 ms", "5 ms" }, 1));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "lim_hq", 1 }, "Limiter High Quality (8x)", false));

    return { params.begin(), params.end() };
}

MasteringChainAudioProcessor::MasteringChainAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (juce::JUCEApplicationBase::isStandaloneApp()
                           ? BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                           : BusesProperties()
                             #if ! JucePlugin_IsMidiEffect
                              #if ! JucePlugin_IsSynth
                               .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                              #endif
                               .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                             #endif
                       ),
       apvts (*this, nullptr, "Parameters", createParameterLayout())
#else
     : apvts (*this, nullptr, "Parameters", createParameterLayout())
#endif
{
}

MasteringChainAudioProcessor::~MasteringChainAudioProcessor()
{
}

const juce::String MasteringChainAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool MasteringChainAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool MasteringChainAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool MasteringChainAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double MasteringChainAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int MasteringChainAudioProcessor::getNumPrograms()
{
    return 1;
}

int MasteringChainAudioProcessor::getCurrentProgram()
{
    return 0;
}

void MasteringChainAudioProcessor::setCurrentProgram (int)
{
}

const juce::String MasteringChainAudioProcessor::getProgramName (int)
{
    return {};
}

void MasteringChainAudioProcessor::changeProgramName (int, const juce::String&)
{
}

void MasteringChainAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    currentBlockSize = samplesPerBlock;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (samplesPerBlock);
    spec.numChannels = 2;

    audioPlayer.prepareToPlay (sampleRate, samplesPerBlock);
    eq.prepare (spec);
    multibandComp.prepare (spec);
    saturator.prepare (spec);
    stereoImager.prepare (spec);
    colorBass.prepare (sampleRate, samplesPerBlock);
    limiter.prepare (spec);
    setLatencySamples (multibandComp.getLatencySamples() + saturator.getLatencySamples() + limiter.getLatencySamples());

    meters.prepare (sampleRate);
    meters.currentSampleRate.store (static_cast<float> (sampleRate));
}

void MasteringChainAudioProcessor::releaseResources()
{
    audioPlayer.releaseResources();
    colorBass.reset();
}

bool MasteringChainAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

   #if ! JucePlugin_IsSynth
    if (! juce::JUCEApplicationBase::isStandaloneApp()
        && layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}

void MasteringChainAudioProcessor::updateParametersFromAPVTS()
{
    // EQ (8 Flexible Pro-Q Style Bands)
    eq.setBypass (apvts.getRawParameterValue ("eq_bypass")->load() > 0.5f);
    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        auto prefix = "eq_b" + juce::String (i) + "_";
        MasteringEQ::BandParams bp;
        bp.enabled  = apvts.getRawParameterValue (prefix + "enable")->load() > 0.5f;
        bp.bypassed = apvts.getRawParameterValue (prefix + "bypass")->load() > 0.5f;
        bp.type     = static_cast<MasteringEQ::FilterType> (static_cast<int> (std::round (apvts.getRawParameterValue (prefix + "type")->load())));
        bp.slope    = static_cast<int> (std::round (apvts.getRawParameterValue (prefix + "slope")->load()));
        bp.routing  = static_cast<MasteringEQ::Routing> (static_cast<int> (std::round (apvts.getRawParameterValue (prefix + "routing")->load())));
        bp.freqHz   = apvts.getRawParameterValue (prefix + "freq")->load();
        bp.gainDb   = apvts.getRawParameterValue (prefix + "gain")->load();
        bp.q        = apvts.getRawParameterValue (prefix + "q")->load();
        eq.setBand (i, bp);
    }

    // Multiband
    multibandComp.setBypass (apvts.getRawParameterValue ("mb_bypass")->load() > 0.5f);
    multibandComp.setCrossoverFrequencies (apvts.getRawParameterValue ("mb_crossover_lowmid")->load(),
                                          apvts.getRawParameterValue ("mb_crossover_midhigh")->load());

    const float mbKnee = apvts.getRawParameterValue ("mb_knee")->load();
    const float mbBlend = apvts.getRawParameterValue ("mb_detector_blend")->load();
    const float mbLookahead = apvts.getRawParameterValue ("mb_lookahead")->load();
    const float mbScHpf = apvts.getRawParameterValue ("mb_sc_hpf")->load();

    auto makeMbBand = [&](const juce::String& prefix) {
        MultibandCompressor::BandParams p;
        p.thresholdDb = apvts.getRawParameterValue (prefix + "_thresh")->load();
        p.ratio = apvts.getRawParameterValue (prefix + "_ratio")->load();
        p.attackMs = apvts.getRawParameterValue (prefix + "_attack")->load();
        p.releaseMs = apvts.getRawParameterValue (prefix + "_release")->load();
        p.makeupGainDb = apvts.getRawParameterValue (prefix + "_makeup")->load();
        p.kneeDb = mbKnee;
        p.detectorBlend = mbBlend;
        p.lookaheadMs = mbLookahead;
        p.sidechainHpfHz = mbScHpf;
        p.bypass = apvts.getRawParameterValue (prefix + "_bypass")->load() > 0.5f;
        p.mute = apvts.getRawParameterValue (prefix + "_mute")->load() > 0.5f;
        p.solo = apvts.getRawParameterValue (prefix + "_solo")->load() > 0.5f;
        return p;
    };

    multibandComp.setLowBandParams (makeMbBand ("mb_low"));
    multibandComp.setMidBandParams (makeMbBand ("mb_mid"));
    multibandComp.setHighBandParams (makeMbBand ("mb_high"));

    // Saturator
    auto satModeIdx = static_cast<int> (apvts.getRawParameterValue ("sat_mode")->load());
    saturator.setBypass (apvts.getRawParameterValue ("sat_bypass")->load() > 0.5f);
    saturator.setParameters (
        static_cast<Saturator::SaturationMode> (satModeIdx),
        apvts.getRawParameterValue ("sat_drive")->load(),
        apvts.getRawParameterValue ("sat_warmth")->load(),
        apvts.getRawParameterValue ("sat_mix")->load());
    saturator.setInputTrimDb (apvts.getRawParameterValue ("sat_in_trim")->load());
    saturator.setOutputTrimDb (apvts.getRawParameterValue ("sat_out_trim")->load());
    saturator.setAutoGain (apvts.getRawParameterValue ("sat_autogain")->load() > 0.5f);

    // Stereo Imager
    stereoImager.setBypass (apvts.getRawParameterValue ("img_bypass")->load() > 0.5f);
    stereoImager.setMonoMakerEnabled (apvts.getRawParameterValue ("img_monomaker_enable")->load() > 0.5f);
    stereoImager.setMonoMakerSlope (static_cast<StereoImager::MonoMakerSlope> (
        static_cast<int> (std::round (apvts.getRawParameterValue ("img_monomaker_slope")->load()))));
    stereoImager.setMonoSafeProtection (apvts.getRawParameterValue ("img_safe_width")->load() > 0.5f);
    stereoImager.setParameters (
        apvts.getRawParameterValue ("img_width")->load(),
        apvts.getRawParameterValue ("img_monomaker")->load(),
        apvts.getRawParameterValue ("img_pan")->load());

    // Color Bass Resonator
    colorBass.setBypass (apvts.getRawParameterValue ("cb_bypass")->load() > 0.5f);
    colorBass.setParameters (
        static_cast<int> (apvts.getRawParameterValue ("cb_root")->load()),
        static_cast<int> (apvts.getRawParameterValue ("cb_octave")->load()),
        static_cast<ColorBassResonator::ChordType> (static_cast<int> (apvts.getRawParameterValue ("cb_chord")->load())),
        apvts.getRawParameterValue ("cb_decay")->load(),
        apvts.getRawParameterValue ("cb_damp")->load(),
        apvts.getRawParameterValue ("cb_spread")->load(),
        apvts.getRawParameterValue ("cb_transient_duck")->load(),
        apvts.getRawParameterValue ("cb_mix")->load());

    // Limiter
    limiter.setBypass (apvts.getRawParameterValue ("lim_bypass")->load() > 0.5f);
    limiter.setInputDriveDb (apvts.getRawParameterValue ("lim_thresh")->load());
    limiter.setCeilingDb (apvts.getRawParameterValue ("lim_ceiling")->load());
    limiter.setReleaseMs (apvts.getRawParameterValue ("lim_release")->load());
    limiter.setHighQuality (apvts.getRawParameterValue ("lim_hq")->load() > 0.5f);
    int laIdx = static_cast<int> (std::round (apvts.getRawParameterValue ("lim_lookahead")->load()));
    if (apvts.getRawParameterValue ("lim_fast")->load() > 0.5f && laIdx == 1)
        laIdx = 0;
    limiter.setLookaheadMode (static_cast<BrickwallLimiter::LookaheadMode> (std::clamp (laIdx, 0, 2)));
}

void MasteringChainAudioProcessor::processMasteringChain (juce::AudioBuffer<float>& buffer)
{
    updateParametersFromAPVTS();

    const int numSamples = buffer.getNumSamples();
    if (numSamples == 0) return;

    // Apply Input Gain
    float inGainDb = apvts.getRawParameterValue ("input_gain")->load();
    if (std::abs (inGainDb) > 0.001f)
        buffer.applyGain (juce::Decibels::decibelsToGain (inGainDb));

    // Measure input peak, true peak & wire 0
    meters.processInput (buffer);
    float inMagL = buffer.getMagnitude (0, 0, numSamples);
    float inMagR = (buffer.getNumChannels() > 1) ? buffer.getMagnitude (1, 0, numSamples) : inMagL;
    meters.inputPeakL.store (inMagL);
    meters.inputPeakR.store (inMagR);
    meters.wireSignalLevel[0].store (std::max (inMagL, inMagR));
    meters.pushSignalMapStage (0, buffer);

    // 1. Mastering EQ
    {
        juce::dsp::AudioBlock<float> block (buffer);
        juce::dsp::ProcessContextReplacing<float> context (block);
        eq.process (context);
    }
    float eqMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[1].store (eqMag);
    meters.pushAudioBlock (buffer);
    meters.pushSignalMapStage (1, buffer);

    // 2. Multiband Compressor
    multibandComp.process (buffer);
    meters.compLowGR.store (multibandComp.getLowGainReductionDb());
    meters.compMidGR.store (multibandComp.getMidGainReductionDb());
    meters.compHighGR.store (multibandComp.getHighGainReductionDb());
    float compMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[2].store (compMag);
    meters.pushSignalMapStage (2, buffer);

    // 3. Saturator
    meters.pushExciterPreBlock (buffer);
    saturator.process (buffer);
    meters.pushExciterPostBlock (buffer);
    meters.saturatorDriveAmount.store (saturator.getCurrentDriveActivity());
    float satMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[3].store (satMag);
    meters.pushSignalMapStage (3, buffer);

    // 4. Color Bass Resonator (before Stereo Imager so generated bass respects mono-maker)
    colorBass.process (buffer);
    float cbMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[4].store (cbMag);

    // 5. Stereo Imager
    stereoImager.process (buffer);
    meters.pushImagerPostBlock (buffer);
    meters.stereoCorrelation.store (stereoImager.getStereoCorrelation());
    float effW = stereoImager.getEffectiveWidth();
    float reqW = apvts.getRawParameterValue ("img_width")->load();
    meters.imgEffectiveWidth.store (effW, std::memory_order_relaxed);
    meters.imgMonoMakerEnabled.store (apvts.getRawParameterValue ("img_monomaker_enable")->load() > 0.5f, std::memory_order_relaxed);
    meters.imgMonoMakerFreq.store (apvts.getRawParameterValue ("img_monomaker")->load(), std::memory_order_relaxed);
    meters.imgMonoMakerSlope.store (static_cast<int> (std::round (apvts.getRawParameterValue ("img_monomaker_slope")->load())), std::memory_order_relaxed);
    meters.imgSafeWidthActive.store ((apvts.getRawParameterValue ("img_safe_width")->load() > 0.5f) && (reqW - effW > 0.03f), std::memory_order_relaxed);
    float imgMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[5].store (imgMag);
    meters.pushSignalMapStage (4, buffer);

    // 6. Limiter
    limiter.process (buffer);
    meters.limiterGR.store (limiter.getCurrentGainReductionDb());
    meters.limTruePeakDb.store (limiter.getOutputPeakDb(), std::memory_order_relaxed);
    meters.limLookaheadIdx.store (static_cast<int> (std::round (apvts.getRawParameterValue ("lim_lookahead")->load())), std::memory_order_relaxed);
    meters.limHighQuality.store (apvts.getRawParameterValue ("lim_hq")->load() > 0.5f, std::memory_order_relaxed);
    float limMag = buffer.getMagnitude (0, numSamples);
    meters.wireSignalLevel[6].store (limMag);
    meters.pushSignalMapStage (5, buffer);

    // Apply Output Gain
    float outGainDb = apvts.getRawParameterValue ("output_gain")->load();
    if (std::abs (outGainDb) > 0.001f)
        buffer.applyGain (juce::Decibels::decibelsToGain (outGainDb));

    // Measure output peak, true peak & LUFS
    meters.processOutput (buffer);
    float outMagL = buffer.getMagnitude (0, 0, numSamples);
    float outMagR = (buffer.getNumChannels() > 1) ? buffer.getMagnitude (1, 0, numSamples) : outMagL;
    meters.outputPeakL.store (outMagL);
    meters.outputPeakR.store (outMagR);
}

void MasteringChainAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    colorBass.processMidi (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // If audioPlayer has a file playing (e.g. standalone/preview mode), fetch audio from it
    if (audioPlayer.isPlaying())
    {
        buffer.clear();
        audioPlayer.getNextAudioBlock (buffer, buffer.getNumSamples());
    }
    else if (juce::JUCEApplicationBase::isStandaloneApp())
    {
        buffer.clear();
    }

    processMasteringChain (buffer);
}

bool MasteringChainAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* MasteringChainAudioProcessor::createEditor()
{
    return new MasteringChainAudioProcessorEditor (*this);
}

void MasteringChainAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("schemaVersion", 2, nullptr);
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MasteringChainAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
    {
        auto tree = juce::ValueTree::fromXml (*xmlState);
        int version = static_cast<int> (tree.getProperty ("schemaVersion", 0));
        if (version >= 2 || tree.getNumChildren() > 0)
        {
            apvts.replaceState (tree);
        }
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MasteringChainAudioProcessor();
}
