#include "EQModuleView.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace
{
    const char* getFilterTypeName (MasteringEQ::FilterType t)
    {
        switch (t)
        {
            case MasteringEQ::FilterType::Peak:      return "PEAK";
            case MasteringEQ::FilterType::LowShelf:  return "LOW SHELF";
            case MasteringEQ::FilterType::HighShelf: return "HIGH SHELF";
            case MasteringEQ::FilterType::LowCut:    return "LOW CUT";
            case MasteringEQ::FilterType::HighCut:   return "HIGH CUT";
            case MasteringEQ::FilterType::BandPass:  return "BAND PASS";
            case MasteringEQ::FilterType::Notch:     return "NOTCH";
            default:                                 return "PEAK";
        }
    }

    const char* getRoutingName (MasteringEQ::Routing r)
    {
        switch (r)
        {
            case MasteringEQ::Routing::Stereo: return "STEREO";
            case MasteringEQ::Routing::Mid:    return "MID";
            case MasteringEQ::Routing::Side:   return "SIDE";
            case MasteringEQ::Routing::Left:   return "LEFT";
            case MasteringEQ::Routing::Right:  return "RIGHT";
            default:                           return "STEREO";
        }
    }

    bool typeHasGain (MasteringEQ::FilterType t)
    {
        return (t == MasteringEQ::FilterType::Peak
             || t == MasteringEQ::FilterType::LowShelf
             || t == MasteringEQ::FilterType::HighShelf);
    }
}

// ==============================================================================
// InteractiveEQGraph Implementation (Pro-Q4 + VoidDAW Cytomic SVF)
// ==============================================================================
InteractiveEQGraph::InteractiveEQGraph (juce::AudioProcessorValueTreeState& state, MasteringEQ& eqProcessor, ModuleMeters& metersRef)
    : apvts (state), eq (eqProcessor), meters (metersRef)
{
    syncEQFromAPVTS();
    startTimerHz (30);
}

InteractiveEQGraph::~InteractiveEQGraph()
{
    eq.setListenBand (-1);
    stopTimer();
}

void InteractiveEQGraph::timerCallback()
{
    if (showFft)
        spectrumProcessor.processNextBlock (meters);

    syncEQFromAPVTS();

    if (qHighlightEnergy > 0.001f)
    {
        qHighlightEnergy *= 0.88f;
        if (qHighlightEnergy < 0.001f)
            qHighlightEnergy = 0.0f;
    }

    if (routingPulseEnergy > 0.001f)
    {
        routingPulseEnergy *= 0.92f;
        if (routingPulseEnergy < 0.001f)
            routingPulseEnergy = 0.0f;
    }

    organicPhase += 0.07f;
    if (organicPhase > 628.318f)
        organicPhase -= 628.318f;

    repaint();
}

float InteractiveEQGraph::getParamValue (const juce::String& paramId) const
{
    if (paramId.isEmpty()) return 0.0f;
    if (auto* param = apvts.getParameter (paramId))
        return param->getNormalisableRange().convertFrom0to1 (param->getValue());
    return 0.0f;
}

void InteractiveEQGraph::setParamValue (const juce::String& paramId, float value)
{
    if (paramId.isEmpty()) return;
    if (auto* param = apvts.getParameter (paramId))
    {
        float norm = param->getNormalisableRange().convertTo0to1 (value);
        param->setValueNotifyingHost (norm);
    }
}

MasteringEQ::BandParams InteractiveEQGraph::readBandFromAPVTS (int idx) const
{
    MasteringEQ::BandParams bp;
    if (idx < 0 || idx >= MasteringEQ::kNumBands) return bp;

    auto prefix = "eq_b" + juce::String (idx) + "_";
    bp.enabled  = getParamValue (prefix + "enable") > 0.5f;
    bp.bypassed = getParamValue (prefix + "bypass") > 0.5f;
    bp.type     = static_cast<MasteringEQ::FilterType> (static_cast<int> (std::round (getParamValue (prefix + "type"))));
    bp.slope    = static_cast<int> (std::round (getParamValue (prefix + "slope")));
    bp.routing  = static_cast<MasteringEQ::Routing> (static_cast<int> (std::round (getParamValue (prefix + "routing"))));
    bp.freqHz   = getParamValue (prefix + "freq");
    bp.gainDb   = getParamValue (prefix + "gain");
    bp.q        = getParamValue (prefix + "q");
    return bp;
}

void InteractiveEQGraph::writeBandToAPVTS (int idx, const MasteringEQ::BandParams& bp)
{
    if (idx < 0 || idx >= MasteringEQ::kNumBands) return;

    auto prefix = "eq_b" + juce::String (idx) + "_";
    setParamValue (prefix + "enable", bp.enabled ? 1.0f : 0.0f);
    setParamValue (prefix + "bypass", bp.bypassed ? 1.0f : 0.0f);
    setParamValue (prefix + "type", static_cast<float> (static_cast<int> (bp.type)));
    setParamValue (prefix + "slope", static_cast<float> (bp.slope));
    setParamValue (prefix + "routing", static_cast<float> (static_cast<int> (bp.routing)));
    setParamValue (prefix + "freq", juce::jlimit (20.0f, 20000.0f, bp.freqHz));
    setParamValue (prefix + "gain", juce::jlimit (-18.0f, 18.0f, bp.gainDb));
    setParamValue (prefix + "q", juce::jlimit (0.1f, 12.0f, bp.q));
    setParamValue ("eq_bypass", 0.0f);
    eq.setBypass (false);
    eq.setBand (idx, bp);
}

void InteractiveEQGraph::syncEQFromAPVTS()
{
    eq.setBypass (getParamValue ("eq_bypass") > 0.5f);
    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
        eq.setBand (i, readBandFromAPVTS (i));

    eq.setListenBand (listenEnabled ? selectedBandIndex : -1);
}

juce::Rectangle<float> InteractiveEQGraph::getPlotBounds() const
{
    return getLocalBounds().toFloat()
        .withTrimmedLeft (32.0f)
        .withTrimmedRight (32.0f)
        .withTrimmedTop (26.0f)
        .withTrimmedBottom (20.0f);
}

float InteractiveEQGraph::freqToX (float freq, const juce::Rectangle<float>& b) const
{
    constexpr float minF = 20.0f;
    constexpr float maxF = 20000.0f;
    float norm = (std::log10 (std::max (minF, freq)) - std::log10 (minF)) / (std::log10 (maxF) - std::log10 (minF));
    return b.getX() + norm * b.getWidth();
}

float InteractiveEQGraph::xToFreq (float x, const juce::Rectangle<float>& b) const
{
    constexpr float minF = 20.0f;
    constexpr float maxF = 20000.0f;
    float norm = juce::jlimit (0.0f, 1.0f, (x - b.getX()) / std::max (1.0f, b.getWidth()));
    return std::pow (10.0f, std::log10 (minF) + norm * (std::log10 (maxF) - std::log10 (minF)));
}

float InteractiveEQGraph::gainToY (float gainDb, const juce::Rectangle<float>& b) const
{
    float midY = b.getCentreY();
    float span = b.getHeight() * 0.5f;
    return midY - (gainDb / 18.0f) * span;
}

float InteractiveEQGraph::yToGain (float y, const juce::Rectangle<float>& b) const
{
    float midY = b.getCentreY();
    float span = b.getHeight() * 0.5f;
    if (span <= 0.0f) return 0.0f;
    return juce::jlimit (-18.0f, 18.0f, ((midY - y) / span) * 18.0f);
}

juce::Point<float> InteractiveEQGraph::getNodePosition (int bandIdx, const juce::Rectangle<float>& b) const
{
    auto bp = readBandFromAPVTS (bandIdx);
    float x = freqToX (bp.freqHz, b);
    float y = typeHasGain (bp.type) ? gainToY (bp.gainDb, b) : gainToY (0.0f, b);
    return { x, y };
}

void InteractiveEQGraph::setSelectedBand (int idx)
{
    if (idx >= 0 && idx < MasteringEQ::kNumBands)
    {
        selectedBandIndex = idx;
        if (onSelectionChanged) onSelectionChanged (idx);
        repaint();
    }
}

void InteractiveEQGraph::resetAllBands()
{
    const bool  defEn[8]   = { true, true, true, true, true, false, false, false };
    const int   defType[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    const float defFreq[8] = { 60.0f, 200.0f, 650.0f, 2500.0f, 8000.0f, 1000.0f, 3500.0f, 12000.0f };
    const float defQ[8]    = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        MasteringEQ::BandParams bp;
        bp.enabled  = defEn[i];
        bp.bypassed = false;
        bp.type     = static_cast<MasteringEQ::FilterType> (defType[i]);
        bp.slope    = 0;
        bp.routing  = MasteringEQ::Routing::Stereo;
        bp.freqHz   = defFreq[i];
        bp.gainDb   = 0.0f;
        bp.q        = defQ[i];
        writeBandToAPVTS (i, bp);
    }

    listenEnabled = false;
    eq.setListenBand (-1);
    if (onSelectionChanged) onSelectionChanged (selectedBandIndex);
    repaint();
}

void InteractiveEQGraph::applyPreset (int presetId)
{
    if (presetId == 1) // Bass Warmth
    {
        auto bp = readBandFromAPVTS (1);
        bp.enabled = true; bp.bypassed = false;
        bp.type = MasteringEQ::FilterType::LowShelf;
        bp.freqHz = 95.0f; bp.gainDb = 3.5f; bp.q = 0.707f;
        writeBandToAPVTS (1, bp);
        setSelectedBand (1);
    }
    else if (presetId == 2) // Air Shine
    {
        auto bp = readBandFromAPVTS (4);
        bp.enabled = true; bp.bypassed = false;
        bp.type = MasteringEQ::FilterType::HighShelf;
        bp.freqHz = 10500.0f; bp.gainDb = 3.0f; bp.q = 0.707f;
        writeBandToAPVTS (4, bp);
        setSelectedBand (4);
    }
    repaint();
}

bool InteractiveEQGraph::isDedicatedFilterActive (bool isLowCut) const
{
    auto targetType = isLowCut ? MasteringEQ::FilterType::LowCut : MasteringEQ::FilterType::HighCut;
    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        auto bp = readBandFromAPVTS (i);
        if (bp.enabled && ! bp.bypassed && bp.type == targetType)
            return true;
    }
    return false;
}

void InteractiveEQGraph::toggleDedicatedFilter (bool isLowCut)
{
    auto targetType = isLowCut ? MasteringEQ::FilterType::LowCut : MasteringEQ::FilterType::HighCut;
    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        auto bp = readBandFromAPVTS (i);
        if (bp.enabled && bp.type == targetType)
        {
            bp.bypassed = ! bp.bypassed;
            writeBandToAPVTS (i, bp);
            if (! bp.bypassed) setSelectedBand (i);
            repaint();
            return;
        }
    }

    // Create a new LowCut / HighCut in the first free slot (or slot 0 / 7)
    int slot = isLowCut ? 0 : 7;
    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        if (! readBandFromAPVTS (i).enabled) { slot = i; break; }
    }
    MasteringEQ::BandParams bp;
    bp.enabled  = true;
    bp.bypassed = false;
    bp.type     = targetType;
    bp.slope    = 1; // 24 dB/oct default for cuts
    bp.freqHz   = isLowCut ? 30.0f : 18000.0f;
    bp.gainDb   = 0.0f;
    bp.q        = 0.707f;
    writeBandToAPVTS (slot, bp);
    setSelectedBand (slot);
    repaint();
}

void InteractiveEQGraph::cycleSelectedType()
{
    auto bp = readBandFromAPVTS (selectedBandIndex);
    if (! bp.enabled) return;
    int next = (static_cast<int> (bp.type) + 1) % 7;
    bp.type = static_cast<MasteringEQ::FilterType> (next);
    writeBandToAPVTS (selectedBandIndex, bp);
    if (onSelectionChanged) onSelectionChanged (selectedBandIndex);
    repaint();
}

void InteractiveEQGraph::toggleSelectedSlope()
{
    auto bp = readBandFromAPVTS (selectedBandIndex);
    if (! bp.enabled) return;
    bp.slope = (bp.slope == 0) ? 1 : 0;
    writeBandToAPVTS (selectedBandIndex, bp);
    if (onSelectionChanged) onSelectionChanged (selectedBandIndex);
    repaint();
}

void InteractiveEQGraph::cycleSelectedRouting()
{
    auto bp = readBandFromAPVTS (selectedBandIndex);
    if (! bp.enabled) return;
    int next = (static_cast<int> (bp.routing) + 1) % 5;
    bp.routing = static_cast<MasteringEQ::Routing> (next);
    writeBandToAPVTS (selectedBandIndex, bp);

    routingPulseEnergy = 1.0f;
    routingPulseBand = selectedBandIndex;
    routingPulseMode = bp.routing;

    if (onSelectionChanged) onSelectionChanged (selectedBandIndex);
    repaint();
}

void InteractiveEQGraph::toggleSelectedBypass()
{
    auto bp = readBandFromAPVTS (selectedBandIndex);
    if (! bp.enabled) return;
    bp.bypassed = ! bp.bypassed;
    writeBandToAPVTS (selectedBandIndex, bp);
    if (onSelectionChanged) onSelectionChanged (selectedBandIndex);
    repaint();
}

void InteractiveEQGraph::deleteSelectedBand()
{
    auto bp = readBandFromAPVTS (selectedBandIndex);
    bp.enabled = false;
    bp.gainDb = 0.0f;
    writeBandToAPVTS (selectedBandIndex, bp);
    listenEnabled = false;
    eq.setListenBand (-1);

    // Select another active band if available
    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        if (readBandFromAPVTS (i).enabled)
        {
            selectedBandIndex = i;
            break;
        }
    }
    if (onSelectionChanged) onSelectionChanged (selectedBandIndex);
    repaint();
}

void InteractiveEQGraph::setListenActive (bool listen)
{
    listenEnabled = listen;
    eq.setListenBand (listenEnabled ? selectedBandIndex : -1);
    repaint();
}

bool InteractiveEQGraph::isListenActive() const
{
    return listenEnabled;
}

void InteractiveEQGraph::resized()
{
}

void InteractiveEQGraph::paint (juce::Graphics& g)
{
    auto fullB = getLocalBounds().toFloat();
    auto b = getPlotBounds();
    const float midY = b.getCentreY();

    // 1. Accurate Log-Frequency Grid Lines (Minor + Major)
    const float minorFreqs[] = { 30.0f, 40.0f, 60.0f, 70.0f, 80.0f, 90.0f,
                                 300.0f, 400.0f, 600.0f, 700.0f, 800.0f, 900.0f,
                                 3000.0f, 4000.0f, 6000.0f, 7000.0f, 8000.0f, 9000.0f };
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.045f));
    for (float f : minorFreqs)
    {
        float x = freqToX (f, b);
        g.drawVerticalLine (static_cast<int> (std::round (x)), b.getY(), b.getBottom());
    }

    const float freqGrid[] = { 20.0f, 50.0f, 100.0f, 200.0f, 500.0f, 1000.0f, 2000.0f, 5000.0f, 10000.0f, 20000.0f };
    const char* freqLabels[] = { "20", "50", "100", "200", "500", "1k", "2k", "5k", "10k", "20k" };

    g.setFont (PaperTheme::C::font (10.0f, true));

    for (int i = 0; i < 10; ++i)
    {
        float x = freqToX (freqGrid[i], b);
        bool isMajor = (freqGrid[i] == 100.0f || freqGrid[i] == 1000.0f || freqGrid[i] == 10000.0f);

        g.setColour (PaperTheme::C::inkBlack.withAlpha (isMajor ? 0.13f : 0.08f));
        g.drawVerticalLine (static_cast<int> (std::round (x)), b.getY(), b.getBottom());

        g.setColour (PaperTheme::C::inkMuted.withAlpha (isMajor ? 0.95f : 0.7f));
        g.drawText (freqLabels[i], static_cast<int> (std::round (x) - 16.0f), static_cast<int> (b.getBottom() + 4.0f), 32, 14, juce::Justification::centred);
    }

    // 2. Decibel Grid Lines & Labels
    const float dbLevels[] = { 18.0f, 12.0f, 6.0f, 0.0f, -6.0f, -12.0f, -18.0f };
    for (float db : dbLevels)
    {
        float y = gainToY (db, b);
        bool isZero = (db == 0.0f);

        g.setColour (PaperTheme::C::inkBlack.withAlpha (isZero ? 0.22f : 0.07f));
        g.drawHorizontalLine (static_cast<int> (std::round (y)), b.getX(), b.getRight());

        g.setColour (PaperTheme::C::inkMuted.withAlpha (isZero ? 0.95f : 0.7f));
        juce::String dbText = (db > 0 ? "+" : "") + juce::String (static_cast<int> (db));
        g.drawText (dbText, 0, static_cast<int> (std::round (y) - 6.0f), 26, 12, juce::Justification::right);
        g.drawText (dbText, static_cast<int> (b.getRight() + 6.0f), static_cast<int> (std::round (y) - 6.0f), 26, 12, juce::Justification::left);
    }

    // 3. Real-time FFT Frequency Spectrum Analyzer
    if (showFft)
    {
        const auto& spec = spectrumProcessor.getSpectrumData();
        const float graphBottom = b.getBottom();
        const float graphTop = b.getY();
        const float graphHeight = graphBottom - graphTop;

        float maxVal = 0.0f;
        for (float v : spec)
            if (v > maxVal) maxVal = v;

        if (maxVal > 0.015f)
        {
            juce::Path fftPath;
            bool started = false;

            for (size_t i = 0; i < spec.size(); ++i)
            {
                float normBin = static_cast<float> (i) / static_cast<float> (spec.size() - 1);
                float freq = 20.0f * std::pow (20000.0f / 20.0f, normBin);
                float x = freqToX (freq, b);

                float val = spec[i];
                float y = juce::jlimit (graphTop, graphBottom, graphBottom - val * (graphHeight * 0.94f));

                if (! started)
                {
                    fftPath.startNewSubPath (x, graphBottom);
                    fftPath.lineTo (x, y);
                    started = true;
                }
                else
                {
                    fftPath.lineTo (x, y);
                }
            }

            if (started)
            {
                fftPath.lineTo (b.getRight(), graphBottom);
                juce::Path fillPath = fftPath;
                fillPath.closeSubPath();

                float alphaScale = std::min (1.0f, (maxVal - 0.015f) * 3.0f);
                juce::ColourGradient fftGrad (PaperTheme::C::inkBlack.withAlpha (0.20f * alphaScale), b.getCentreX(), graphTop,
                                              PaperTheme::C::inkBlack.withAlpha (0.04f * alphaScale), b.getCentreX(), graphBottom, false);
                g.setGradientFill (fftGrad);
                g.fillPath (fillPath);

                g.setColour (PaperTheme::C::inkBorder.withAlpha (0.28f * alphaScale));
                g.strokePath (fftPath, juce::PathStrokeType (1.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            }
        }
    }

    // 4. Adaptive Frequency Sampling (VoidEQ5 style — crisp even at Q=12)
    std::vector<float> curveFreqs;
    constexpr int kBasePts = 220;
    curveFreqs.reserve (kBasePts + MasteringEQ::kNumBands * 24);
    for (int i = 0; i < kBasePts; ++i)
    {
        float nx = static_cast<float> (i) / static_cast<float> (kBasePts - 1);
        curveFreqs.push_back (20.0f * std::pow (1000.0f, nx));
    }

    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        auto bp = readBandFromAPVTS (i);
        if (bp.enabled && ! bp.bypassed && bp.q > 1.2f)
        {
            int extraPts = (bp.q > 6.0f) ? 14 : 8;
            float spread = 0.65f / bp.q;
            for (int j = -extraPts; j <= extraPts; ++j)
            {
                float tt = static_cast<float> (j) / static_cast<float> (extraPts);
                float extraF = bp.freqHz * (1.0f + tt * tt * tt * spread);
                if (extraF >= 20.0f && extraF <= 20000.0f)
                    curveFreqs.push_back (extraF);
            }
        }
    }
    std::sort (curveFreqs.begin(), curveFreqs.end());

    // 5. All Active Bands Subtle Curves + Highlighted Focus Band Fill (Pro-Q4 style)
    int focusBand = (hoveredBandIndex >= 0) ? hoveredBandIndex : selectedBandIndex;
    for (int bi = 0; bi < MasteringEQ::kNumBands; ++bi)
    {
        auto bbp = readBandFromAPVTS (bi);
        if (! bbp.enabled || bbp.bypassed)
            continue;

        bool isFocus = (bi == focusBand);
        juce::Path bandPath;
        for (size_t i = 0; i < curveFreqs.size(); ++i)
        {
            float x = freqToX (curveFreqs[i], b);
            double mag = eq.getBandMagnitudeForFrequency (bi, curveFreqs[i]);
            float magDb = static_cast<float> (juce::Decibels::gainToDecibels (std::max (1e-6, mag)));
            float y = juce::jlimit (b.getY(), b.getBottom(), gainToY (magDb, b));
            if (i == 0) bandPath.startNewSubPath (x, y);
            else bandPath.lineTo (x, y);
        }

        if (isFocus)
        {
            juce::Path bandFill = bandPath;
            bandFill.lineTo (b.getRight(), midY);
            bandFill.lineTo (b.getX(), midY);
            bandFill.closeSubPath();

            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.13f + qHighlightEnergy * 0.12f));
            g.fillPath (bandFill);

            g.setColour (PaperTheme::C::inkBorder.withAlpha (0.6f));
            g.strokePath (bandPath, juce::PathStrokeType (1.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
        else
        {
            g.setColour (PaperTheme::C::inkBorder.withAlpha (0.28f));
            g.strokePath (bandPath, juce::PathStrokeType (1.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
    }

    // 5.5 LISTEN Mode: Borderless Luminous Breathing Mist Cloud (Bloom-inspired, zero outline)
    if (listenEnabled && selectedBandIndex >= 0 && selectedBandIndex < MasteringEQ::kNumBands)
    {
        auto lbp = readBandFromAPVTS (selectedBandIndex);
        if (lbp.enabled)
        {
            auto nodePt = getNodePosition (selectedBandIndex, b);
            const float effQ = std::max (1.2f, lbp.q);
            const float f0 = std::max (20.0f, lbp.freqHz);
            const float bwOct = 1.0f / effQ;
            float xLow  = freqToX (std::max (20.0f, f0 * std::pow (2.0f, -bwOct * 0.85f)), b);
            float xHigh = freqToX (std::min (20000.0f, f0 * std::pow (2.0f, bwOct * 0.85f)), b);
            float bwPx  = std::max (48.0f, xHigh - xLow);

            float cy = juce::jlimit (b.getY() + 36.0f, b.getBottom() - 36.0f,
                                     nodePt.y * 0.65f + midY * 0.35f);

            // Layered soft feathered luminous plumes (no strokes, pure soft glow)
            constexpr int numPlumes = 7;
            for (int p = 0; p < numPlumes; ++p)
            {
                float fp = static_cast<float> (p) / static_cast<float> (numPlumes - 1);
                float phase = organicPhase + fp * 1.9f;
                float breathe = 1.0f + 0.12f * std::sin (phase) + 0.06f * std::cos (phase * 1.7f);

                float offX = (fp - 0.5f) * bwPx * 0.55f + std::sin (phase * 0.8f) * 8.0f;
                float offY = std::cos (phase * 1.1f + fp * 2.3f) * 14.0f;

                float rx = (bwPx * 0.42f + 24.0f) * breathe * (0.75f + 0.35f * std::sin (fp * 3.14f));
                float ry = (b.getHeight() * 0.30f) * breathe * (0.7f + 0.3f * std::cos (fp * 2.4f));

                float cx = nodePt.x + offX;
                float py = cy + offY;

                juce::Colour glowCol = (p % 2 == 0) ? PaperTheme::C::inkBlack : PaperTheme::C::inkBorder;
                float peakAlpha = (p % 2 == 0) ? 0.16f : 0.11f;

                juce::ColourGradient plume (glowCol.withAlpha (peakAlpha), cx, py,
                                            glowCol.withAlpha (0.0f), cx + rx, py + ry * 0.25f, true);
                g.setGradientFill (plume);
                g.fillEllipse (cx - rx, py - ry, rx * 2.0f, ry * 2.0f);
            }
        }
    }

    // 5.75 Transient Luminous Routing Glow (borderless breathing clouds, fades out ~1s)
    if (routingPulseEnergy > 0.01f && routingPulseBand >= 0 && routingPulseBand < MasteringEQ::kNumBands)
    {
        auto rbp = readBandFromAPVTS (routingPulseBand);
        if (rbp.enabled)
        {
            auto pt = getNodePosition (routingPulseBand, b);
            float e = routingPulseEnergy;
            float expand = 1.0f + (1.0f - e) * 0.35f;

            auto drawSoftPlume = [&] (float cx, float cy, float rx, float ry, bool lightCore, float alphaMul)
            {
                juce::Colour col = lightCore ? PaperTheme::C::inkBlack : PaperTheme::C::inkBorder;
                float a = (lightCore ? 0.22f : 0.15f) * e * alphaMul;
                juce::ColourGradient grad (col.withAlpha (a), cx, cy,
                                           col.withAlpha (0.0f), cx + rx, cy, true);
                g.setGradientFill (grad);
                g.fillEllipse (cx - rx, cy - ry, rx * 2.0f, ry * 2.0f);
            };

            if (routingPulseMode == MasteringEQ::Routing::Stereo)
            {
                for (int k = 0; k < 4; ++k)
                {
                    float fk = static_cast<float> (k);
                    float ang = organicPhase + fk * 1.57f;
                    drawSoftPlume (pt.x + std::cos (ang) * 14.0f, pt.y + std::sin (ang) * 10.0f,
                                   (68.0f - fk * 8.0f) * expand, (52.0f - fk * 6.0f) * expand, k % 2 == 0, 1.0f);
                }
            }
            else if (routingPulseMode == MasteringEQ::Routing::Mid)
            {
                for (int k = 0; k < 4; ++k)
                {
                    float fk = static_cast<float> (k) - 1.5f;
                    drawSoftPlume (pt.x + std::sin (organicPhase + fk) * 4.0f, pt.y + fk * 18.0f * expand,
                                   34.0f * expand, 58.0f * expand, k % 2 == 0, 1.0f);
                }
            }
            else if (routingPulseMode == MasteringEQ::Routing::Side)
            {
                for (int side = -1; side <= 1; side += 2)
                {
                    for (int k = 0; k < 3; ++k)
                    {
                        float fk = static_cast<float> (k);
                        drawSoftPlume (pt.x + side * (46.0f + fk * 10.0f) * expand,
                                       pt.y + std::sin (organicPhase + fk * 1.8f) * 10.0f,
                                       (46.0f - fk * 6.0f) * expand, (54.0f - fk * 5.0f) * expand, k != 1, 1.0f);
                    }
                }
            }
            else if (routingPulseMode == MasteringEQ::Routing::Left)
            {
                for (int k = 0; k < 4; ++k)
                {
                    float fk = static_cast<float> (k);
                    drawSoftPlume (pt.x - (24.0f + fk * 14.0f) * expand,
                                   pt.y + std::cos (organicPhase + fk) * 10.0f,
                                   (56.0f - fk * 7.0f) * expand, (44.0f - fk * 5.0f) * expand, k % 2 == 0, 1.0f);
                }
            }
            else if (routingPulseMode == MasteringEQ::Routing::Right)
            {
                for (int k = 0; k < 4; ++k)
                {
                    float fk = static_cast<float> (k);
                    drawSoftPlume (pt.x + (24.0f + fk * 14.0f) * expand,
                                   pt.y + std::cos (organicPhase + fk) * 10.0f,
                                   (56.0f - fk * 7.0f) * expand, (44.0f - fk * 5.0f) * expand, k % 2 == 0, 1.0f);
                }
            }

            // Soft fading mode text
            g.setFont (PaperTheme::C::font (11.0f, true));
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.85f * e));
            float labelY = pt.y - 26.0f - (1.0f - e) * 12.0f;
            g.drawText (getRoutingName (routingPulseMode),
                        static_cast<int> (pt.x - 44.0f), static_cast<int> (labelY),
                        88, 16, juce::Justification::centred);
        }
    }

    // 6. Master Combined EQ Response Curve
    if (! curveFreqs.empty())
    {
        juce::Path curvePath;
        for (size_t i = 0; i < curveFreqs.size(); ++i)
        {
            float x = freqToX (curveFreqs[i], b);
            double mag = eq.getMagnitudeForFrequency (curveFreqs[i]);
            float magDb = static_cast<float> (juce::Decibels::gainToDecibels (std::max (1e-6, mag)));
            float y = juce::jlimit (b.getY(), b.getBottom(), gainToY (magDb, b));
            if (i == 0) curvePath.startNewSubPath (x, y);
            else curvePath.lineTo (x, y);
        }

        juce::Path fillPath = curvePath;
        fillPath.lineTo (b.getRight(), midY);
        fillPath.lineTo (b.getX(), midY);
        fillPath.closeSubPath();

        g.setColour (PaperTheme::C::inkBorder.withAlpha (0.10f));
        g.fillPath (fillPath);

        g.setColour (PaperTheme::C::inkBlack);
        g.strokePath (curvePath, juce::PathStrokeType (2.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // 7. Interactive EQ Band Nodes
    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        auto bp = readBandFromAPVTS (i);
        if (! bp.enabled)
            continue;

        auto pt = getNodePosition (i, b);
        bool isHover = (i == hoveredBandIndex);
        bool isSel   = (i == selectedBandIndex);
        bool isActive = ! bp.bypassed;

        // Crosshairs while dragging
        if (isSel && isDragging)
        {
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.20f));
            g.drawVerticalLine (static_cast<int> (std::round (pt.x)), b.getY(), b.getBottom());
            if (typeHasGain (bp.type))
                g.drawHorizontalLine (static_cast<int> (std::round (pt.y)), b.getX(), b.getRight());
        }

        float nodeRadius = (isHover || isSel) ? 11.0f : 9.0f;

        if (isHover || isSel)
        {
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.22f));
            g.fillEllipse (pt.x - nodeRadius - 3.5f, pt.y - nodeRadius - 3.5f, (nodeRadius + 3.5f) * 2.0f, (nodeRadius + 3.5f) * 2.0f);
        }

        juce::Colour diskCol = isActive ? (isSel ? PaperTheme::C::inkBlack : PaperTheme::C::inkBorder)
                                        : PaperTheme::C::inkMuted.withAlpha (0.45f);
        g.setColour (diskCol);
        g.fillEllipse (pt.x - nodeRadius, pt.y - nodeRadius, nodeRadius * 2.0f, nodeRadius * 2.0f);

        g.setColour (PaperTheme::C::paperBg);
        g.drawEllipse (pt.x - nodeRadius, pt.y - nodeRadius, nodeRadius * 2.0f, nodeRadius * 2.0f, 2.0f);

        g.setColour (isSel ? PaperTheme::C::paperBg : juce::Colours::white);
        g.setFont (PaperTheme::C::font (nodeRadius * 1.0f, true));
        g.drawText (juce::String (i + 1),
                    static_cast<int> (pt.x - nodeRadius), static_cast<int> (pt.y - nodeRadius),
                    static_cast<int> (nodeRadius * 2.0f), static_cast<int> (nodeRadius * 2.0f),
                    juce::Justification::centred);
    }

    // 8. Top-Right Readout + Subtle Hint
    if (focusBand >= 0 && focusBand < MasteringEQ::kNumBands)
    {
        auto bp = readBandFromAPVTS (focusBand);
        if (bp.enabled)
        {
            juce::String fStr = (bp.freqHz >= 1000.0f)
                ? (juce::String (bp.freqHz / 1000.0f, 2) + " kHz")
                : (juce::String (static_cast<int> (std::round (bp.freqHz))) + " Hz");

            juce::String tip = "BAND " + juce::String (focusBand + 1)
                             + "  |  " + getFilterTypeName (bp.type)
                             + "  |  " + fStr;
            if (typeHasGain (bp.type))
                tip += juce::String ("  |  ") + (bp.gainDb > 0 ? "+" : "") + juce::String (bp.gainDb, 1) + " dB";
            tip += "  |  Q " + juce::String (bp.q, 2);
            if (bp.bypassed) tip += "  |  BYPASSED";
            if (listenEnabled) tip += "  |  LISTEN";

            g.setFont (PaperTheme::C::font (11.5f, true));
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.85f));
            g.drawText (tip, static_cast<int> (b.getX()), static_cast<int> (fullB.getY() + 2.0f),
                        static_cast<int> (b.getWidth()), 16, juce::Justification::centredRight);
        }
    }

    g.setFont (PaperTheme::C::font (10.0f, false));
    g.setColour (PaperTheme::C::inkMuted.withAlpha (0.75f));
    g.drawText ("DOUBLE-CLICK CANVAS TO ADD BAND  |  SCROLL FOR Q  |  RIGHT-CLICK NODE FOR OPTIONS",
                static_cast<int> (b.getX()), static_cast<int> (fullB.getY() + 2.0f),
                static_cast<int> (b.getWidth() * 0.55f), 16, juce::Justification::centredLeft);
}

void InteractiveEQGraph::mouseMove (const juce::MouseEvent& e)
{
    auto b = getPlotBounds();
    int newHover = -1;

    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        if (! readBandFromAPVTS (i).enabled) continue;
        auto pt = getNodePosition (i, b);
        if (pt.getDistanceFrom (e.position) <= 18.0f)
        {
            newHover = i;
            break;
        }
    }

    if (newHover != hoveredBandIndex)
    {
        hoveredBandIndex = newHover;
        setMouseCursor (hoveredBandIndex >= 0 ? juce::MouseCursor::DraggingHandCursor : juce::MouseCursor::NormalCursor);
        repaint();
    }
}

void InteractiveEQGraph::mouseExit (const juce::MouseEvent&)
{
    if (hoveredBandIndex != -1)
    {
        hoveredBandIndex = -1;
        setMouseCursor (juce::MouseCursor::NormalCursor);
        repaint();
    }
}

void InteractiveEQGraph::showBandContextMenu (int bandIdx)
{
    auto bp = readBandFromAPVTS (bandIdx);
    if (! bp.enabled) return;

    juce::PopupMenu menu;
    menu.setLookAndFeel (&getLookAndFeel());
    menu.addSectionHeader ("Band " + juce::String (bandIdx + 1) + " Filter Type");
    menu.addItem (1, "Peak", true, bp.type == MasteringEQ::FilterType::Peak);
    menu.addItem (2, "Low Shelf", true, bp.type == MasteringEQ::FilterType::LowShelf);
    menu.addItem (3, "High Shelf", true, bp.type == MasteringEQ::FilterType::HighShelf);
    menu.addItem (4, "Low Cut (HPF)", true, bp.type == MasteringEQ::FilterType::LowCut);
    menu.addItem (5, "High Cut (LPF)", true, bp.type == MasteringEQ::FilterType::HighCut);
    menu.addItem (6, "Band Pass", true, bp.type == MasteringEQ::FilterType::BandPass);
    menu.addItem (7, "Notch", true, bp.type == MasteringEQ::FilterType::Notch);
    menu.addSeparator();
    menu.addItem (10, "12 dB/oct Slope", true, bp.slope == 0);
    menu.addItem (11, "24 dB/oct Slope", true, bp.slope == 1);
    menu.addSeparator();
    menu.addItem (20, "Stereo", true, bp.routing == MasteringEQ::Routing::Stereo);
    menu.addItem (21, "Mid Only", true, bp.routing == MasteringEQ::Routing::Mid);
    menu.addItem (22, "Side Only", true, bp.routing == MasteringEQ::Routing::Side);
    menu.addSeparator();
    menu.addItem (30, bp.bypassed ? "Enable Band" : "Bypass Band");
    menu.addItem (31, "Delete Band");

    auto nodePt = getNodePosition (bandIdx, getPlotBounds());
    auto screenPt = localPointToGlobal (nodePt.toInt());
    juce::Rectangle<int> anchor (screenPt.x + 14, screenPt.y - 10, 1, 1);

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this).withTargetScreenArea (anchor),
        [this, bandIdx] (int res)
        {
            if (res == 0) return;
            auto cur = readBandFromAPVTS (bandIdx);
            if (res >= 1 && res <= 7) cur.type = static_cast<MasteringEQ::FilterType> (res - 1);
            else if (res == 10) cur.slope = 0;
            else if (res == 11) cur.slope = 1;
            else if (res == 20) { cur.routing = MasteringEQ::Routing::Stereo; routingPulseEnergy = 1.0f; routingPulseBand = bandIdx; routingPulseMode = cur.routing; }
            else if (res == 21) { cur.routing = MasteringEQ::Routing::Mid;    routingPulseEnergy = 1.0f; routingPulseBand = bandIdx; routingPulseMode = cur.routing; }
            else if (res == 22) { cur.routing = MasteringEQ::Routing::Side;   routingPulseEnergy = 1.0f; routingPulseBand = bandIdx; routingPulseMode = cur.routing; }
            else if (res == 30) cur.bypassed = ! cur.bypassed;
            else if (res == 31)
            {
                setSelectedBand (bandIdx);
                deleteSelectedBand();
                return;
            }
            writeBandToAPVTS (bandIdx, cur);
            if (onSelectionChanged) onSelectionChanged (bandIdx);
            repaint();
        });
}

void InteractiveEQGraph::mouseDown (const juce::MouseEvent& e)
{
    auto b = getPlotBounds();

    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        if (! readBandFromAPVTS (i).enabled) continue;
        auto pt = getNodePosition (i, b);
        if (pt.getDistanceFrom (e.position) <= 18.0f)
        {
            setSelectedBand (i);
            hoveredBandIndex = i;

            if (e.mods.isPopupMenu())
            {
                showBandContextMenu (i);
                return;
            }

            if (e.mods.isAltDown())
            {
                auto bp = readBandFromAPVTS (i);
                bp.gainDb = 0.0f;
                writeBandToAPVTS (i, bp);
                if (onSelectionChanged) onSelectionChanged (i);
                repaint();
                return;
            }

            isDragging = true;
            repaint();
            return;
        }
    }
}

void InteractiveEQGraph::mouseDrag (const juce::MouseEvent& e)
{
    if (! isDragging || selectedBandIndex < 0 || selectedBandIndex >= MasteringEQ::kNumBands)
        return;

    auto b = getPlotBounds();
    auto bp = readBandFromAPVTS (selectedBandIndex);
    if (! bp.enabled) return;

    bp.freqHz = juce::jlimit (20.0f, 20000.0f, xToFreq (e.position.x, b));

    if (typeHasGain (bp.type))
    {
        bp.gainDb = juce::jlimit (-18.0f, 18.0f, yToGain (e.position.y, b));
    }

    writeBandToAPVTS (selectedBandIndex, bp);
    if (onSelectionChanged) onSelectionChanged (selectedBandIndex);
    repaint();
}

void InteractiveEQGraph::mouseUp (const juce::MouseEvent&)
{
    if (isDragging)
    {
        isDragging = false;
        repaint();
    }
}

void InteractiveEQGraph::mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& wheel)
{
    int target = (hoveredBandIndex >= 0) ? hoveredBandIndex : selectedBandIndex;
    if (target < 0 || target >= MasteringEQ::kNumBands) return;

    auto bp = readBandFromAPVTS (target);
    if (! bp.enabled) return;

    float factor = std::exp (wheel.deltaY * 0.65f);
    bp.q = juce::jlimit (0.1f, 12.0f, bp.q * factor);
    writeBandToAPVTS (target, bp);

    qHighlightEnergy = 1.0f;
    if (onSelectionChanged) onSelectionChanged (target);
    repaint();
}

void InteractiveEQGraph::mouseDoubleClick (const juce::MouseEvent& e)
{
    auto b = getPlotBounds();

    // 1. Double-click existing node: reset gain to 0 dB (or toggle bypass if already 0)
    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        auto bp = readBandFromAPVTS (i);
        if (! bp.enabled) continue;
        auto pt = getNodePosition (i, b);
        if (pt.getDistanceFrom (e.position) <= 18.0f)
        {
            if (typeHasGain (bp.type) && std::abs (bp.gainDb) > 0.1f)
                bp.gainDb = 0.0f;
            else
                bp.bypassed = ! bp.bypassed;

            writeBandToAPVTS (i, bp);
            setSelectedBand (i);
            return;
        }
    }

    // 2. Pro-Q4 behavior: Double-click empty canvas to create/activate a band right there
    if (! b.contains (e.position))
        return;

    int freeSlot = -1;
    for (int i = 0; i < MasteringEQ::kNumBands; ++i)
    {
        if (! readBandFromAPVTS (i).enabled)
        {
            freeSlot = i;
            break;
        }
    }
    if (freeSlot < 0)
        return; // All 8 bands already active

    float freq = juce::jlimit (20.0f, 20000.0f, xToFreq (e.position.x, b));
    float gain = juce::jlimit (-18.0f, 18.0f, yToGain (e.position.y, b));

    MasteringEQ::BandParams bp;
    bp.enabled  = true;
    bp.bypassed = false;
    bp.routing  = MasteringEQ::Routing::Stereo;
    bp.freqHz   = freq;

    if (freq < 65.0f && gain < -3.0f)
    {
        bp.type = MasteringEQ::FilterType::LowCut;
        bp.slope = 1;
        bp.gainDb = 0.0f;
        bp.q = 0.707f;
    }
    else if (freq > 12000.0f && gain < -3.0f)
    {
        bp.type = MasteringEQ::FilterType::HighCut;
        bp.slope = 1;
        bp.gainDb = 0.0f;
        bp.q = 0.707f;
    }
    else
    {
        bp.type = MasteringEQ::FilterType::Peak;
        bp.gainDb = gain;
        bp.q = 1.0f;
    }

    writeBandToAPVTS (freeSlot, bp);
    setSelectedBand (freeSlot);
}

// ==============================================================================
// EQModuleView Implementation
// ==============================================================================
EQModuleView::EQModuleView (juce::AudioProcessorValueTreeState& apvts, MasteringEQ& eq, ModuleMeters& metersRef)
    : graph (apvts, eq, metersRef)
{
    addAndMakeVisible (graph);

    // Pro-Q4 Band Strip Controls (borderless Bloom text controls)
    auto setupBtn = [this] (juce::TextButton& btn, juce::Colour col)
    {
        btn.setColour (juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
        btn.setColour (juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
        btn.setColour (juce::TextButton::textColourOffId, col);
        btn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkBlack);
        addAndMakeVisible (btn);
    };

    setupBtn (bandTypeBtn, PaperTheme::C::inkBlack);
    bandTypeBtn.onClick = [this] { graph.cycleSelectedType(); updateControlStates(); };

    setupBtn (bandSlopeBtn, PaperTheme::C::inkMuted);
    bandSlopeBtn.onClick = [this] { graph.toggleSelectedSlope(); updateControlStates(); };

    setupBtn (bandRouteBtn, PaperTheme::C::inkMuted);
    bandRouteBtn.onClick = [this] { graph.cycleSelectedRouting(); updateControlStates(); };

    bandListenBtn.setClickingTogglesState (true);
    setupBtn (bandListenBtn, PaperTheme::C::inkMuted);
    bandListenBtn.onClick = [this] { graph.setListenActive (bandListenBtn.getToggleState()); updateControlStates(); };

    bandBypassBtn.setClickingTogglesState (true);
    setupBtn (bandBypassBtn, PaperTheme::C::inkMuted);
    bandBypassBtn.onClick = [this] { graph.toggleSelectedBypass(); updateControlStates(); };

    setupBtn (bandDeleteBtn, PaperTheme::C::inkMuted);
    bandDeleteBtn.onClick = [this] { graph.deleteSelectedBand(); updateControlStates(); };

    // Bottom Bar Controls
    fftToggleBtn.setClickingTogglesState (true);
    fftToggleBtn.setToggleState (true, juce::dontSendNotification);
    setupBtn (fftToggleBtn, PaperTheme::C::inkMuted);
    fftToggleBtn.onClick = [this]
    {
        graph.setFftEnabled (fftToggleBtn.getToggleState());
        updateControlStates();
    };

    lowCutBtn.setClickingTogglesState (true);
    setupBtn (lowCutBtn, PaperTheme::C::inkMuted);
    lowCutBtn.onClick = [this] { graph.toggleDedicatedFilter (true); updateControlStates(); };

    highCutBtn.setClickingTogglesState (true);
    setupBtn (highCutBtn, PaperTheme::C::inkMuted);
    highCutBtn.onClick = [this] { graph.toggleDedicatedFilter (false); updateControlStates(); };

    setupBtn (flatBtn, PaperTheme::C::inkBlack);
    flatBtn.onClick = [this] { graph.resetAllBands(); updateControlStates(); };

    setupBtn (bassBoostBtn, PaperTheme::C::inkBlack);
    bassBoostBtn.onClick = [this] { graph.applyPreset (1); updateControlStates(); };

    setupBtn (airShineBtn, PaperTheme::C::inkBlack);
    airShineBtn.onClick = [this] { graph.applyPreset (2); updateControlStates(); };

    graph.onSelectionChanged = [this] (int) { updateControlStates(); };

    updateControlStates();
    startTimerHz (15);
}

EQModuleView::~EQModuleView()
{
    stopTimer();
}

void EQModuleView::timerCallback()
{
    updateControlStates();
}

void EQModuleView::updateControlStates()
{
    int sel = graph.getSelectedBand();
    auto bp = graph.readBandFromAPVTS (sel);

    bool valid = bp.enabled;
    bandTypeBtn.setVisible (valid);
    bandRouteBtn.setVisible (valid);
    bandListenBtn.setVisible (valid);
    bandBypassBtn.setVisible (valid);
    bandDeleteBtn.setVisible (valid);
    bandSlopeBtn.setVisible (valid && (bp.type == MasteringEQ::FilterType::LowCut || bp.type == MasteringEQ::FilterType::HighCut));

    if (valid)
    {
        bandTypeBtn.setButtonText (getFilterTypeName (bp.type));
        bandSlopeBtn.setButtonText (bp.slope == 0 ? "12dB" : "24dB");
        bandRouteBtn.setButtonText (getRoutingName (bp.routing));
        bandListenBtn.setToggleState (graph.isListenActive(), juce::dontSendNotification);
        bandBypassBtn.setToggleState (bp.bypassed, juce::dontSendNotification);
    }

    lowCutBtn.setToggleState (graph.isDedicatedFilterActive (true), juce::dontSendNotification);
    highCutBtn.setToggleState (graph.isDedicatedFilterActive (false), juce::dontSendNotification);
}

void EQModuleView::paint (juce::Graphics& g)
{
    juce::ignoreUnused (g);
}

void EQModuleView::resized()
{
    auto bounds = getLocalBounds().reduced (6);

    int optH = 30;
    graph.setBounds (bounds.removeFromTop (bounds.getHeight() - optH));
    bounds.removeFromTop (4);

    auto bar = bounds;

    // Left: HPF / LPF / FFT
    lowCutBtn.setBounds (bar.removeFromLeft (56));
    bar.removeFromLeft (4);
    highCutBtn.setBounds (bar.removeFromLeft (56));
    bar.removeFromLeft (4);
    fftToggleBtn.setBounds (bar.removeFromLeft (56));

    // Right: RESET / BASS + / AIR +
    airShineBtn.setBounds (bar.removeFromRight (56));
    bar.removeFromRight (4);
    bassBoostBtn.setBounds (bar.removeFromRight (64));
    bar.removeFromRight (4);
    flatBtn.setBounds (bar.removeFromRight (64));

    // Center: Pro-Q4 Band Strip (Type | Slope | Routing | Listen | Bypass | Delete)
    int centerW = 86 + 52 + 66 + 68 + 68 + 64;
    auto centerBar = bar.withSizeKeepingCentre (std::min (bar.getWidth(), centerW), bar.getHeight());
    bandTypeBtn.setBounds   (centerBar.removeFromLeft (86));
    bandSlopeBtn.setBounds  (centerBar.removeFromLeft (52));
    bandRouteBtn.setBounds  (centerBar.removeFromLeft (66));
    bandListenBtn.setBounds (centerBar.removeFromLeft (68));
    bandBypassBtn.setBounds (centerBar.removeFromLeft (68));
    bandDeleteBtn.setBounds (centerBar.removeFromLeft (64));
}
