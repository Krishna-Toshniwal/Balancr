#include "SaturatorView.h"
#include <algorithm>
#include <cmath>

// =============================================================================
// BloomExciterKnob — Open Bloom Arc (3.2px) + Thin Vector Glyph
// =============================================================================
BloomExciterKnob::BloomExciterKnob (GlyphKind kind, const juce::String& labelText)
    : glyphKind (kind), paramLabel (labelText)
{
    setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    setRotaryParameters (-juce::MathConstants<float>::pi * 0.75f,
                         juce::MathConstants<float>::pi * 0.75f,
                         true);
}

juce::String BloomExciterKnob::formatValueText() const
{
    float val = static_cast<float> (getValue());
    if (glyphKind == GlyphKind::Drive)
        return (val >= 0.0f ? "+" : "") + juce::String (val, 1) + " dB";

    return juce::String (juce::roundToInt (val * 100.0f)) + "%";
}

void BloomExciterKnob::drawGlyph (juce::Graphics& g, float cx, float cy, float norm, juce::Colour col) const
{
    juce::Graphics::ScopedSaveState ss (g);

    switch (glyphKind)
    {
        case GlyphKind::Drive:
        {
            float sat = juce::jmap (norm, 0.0f, 1.0f, 0.15f, 1.0f);
            float c1 = juce::jmap (sat, 0.0f, 1.0f, cx - 3.0f, cx - 11.0f);
            float c2 = juce::jmap (sat, 0.0f, 1.0f, cx + 3.0f, cx + 11.0f);

            g.setColour (col.withAlpha (0.18f));
            g.drawLine (cx - 13.0f, cy, cx + 13.0f, cy, 0.75f);
            g.drawLine (cx, cy - 11.0f, cx, cy + 11.0f, 0.75f);

            juce::Path sCurve;
            sCurve.startNewSubPath (cx - 13.0f, cy + 9.0f);
            sCurve.cubicTo (c1, cy + 9.0f, cx - 4.0f, cy, cx, cy);
            sCurve.cubicTo (cx + 4.0f, cy, c2, cy - 9.0f, cx + 13.0f, cy - 9.0f);
            g.setColour (col);
            g.strokePath (sCurve, juce::PathStrokeType (1.15f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.fillEllipse (cx - 1.5f, cy - 1.5f, 3.0f, 3.0f);
            break;
        }

        case GlyphKind::Warmth:
        {
            float rOuter = juce::jmap (norm, 0.0f, 1.0f, 8.5f, 12.5f);
            float rMid   = rOuter * 0.68f;
            float outerAlpha = juce::jmap (norm, 0.0f, 1.0f, 0.28f, 0.85f);

            g.setColour (col.withAlpha (0.18f + 0.28f * norm));
            g.fillEllipse (cx - 4.2f, cy - 4.2f, 8.4f, 8.4f);
            g.setColour (col);
            g.drawEllipse (cx - 4.2f, cy - 4.2f, 8.4f, 8.4f, 1.0f);

            g.setColour (col.withAlpha (0.45f + 0.40f * norm));
            g.drawEllipse (cx - rMid, cy - rMid, rMid * 2.0f, rMid * 2.0f, 0.95f);

            // Dashed outer aura ring
            juce::Path outerRing;
            outerRing.addEllipse (cx - rOuter, cy - rOuter, rOuter * 2.0f, rOuter * 2.0f);
            juce::PathStrokeType stroke (0.9f);
            float dashes[2] = { 3.0f, 2.2f };
            juce::Path dashedOuter;
            stroke.createDashedStroke (dashedOuter, outerRing, dashes, 2);
            g.setColour (col.withAlpha (outerAlpha));
            g.fillPath (dashedOuter);
            break;
        }

        case GlyphKind::Mix:
        {
            float sep = juce::jmap (norm, 0.0f, 1.0f, 6.8f, 1.0f);
            float r = 8.2f;

            g.setColour (col.withAlpha (0.08f));
            g.fillEllipse (cx - sep - r, cy - r, r * 2.0f, r * 2.0f);
            g.setColour (col.withAlpha (0.65f));
            g.drawEllipse (cx - sep - r, cy - r, r * 2.0f, r * 2.0f, 0.95f);

            g.setColour (col.withAlpha (0.10f + 0.18f * norm));
            g.fillEllipse (cx + sep - r, cy - r, r * 2.0f, r * 2.0f);
            g.setColour (col);
            g.drawEllipse (cx + sep - r, cy - r, r * 2.0f, r * 2.0f, 1.05f);
            break;
        }
    }
}

void BloomExciterKnob::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    if (bounds.getWidth() < 24.0f || bounds.getHeight() < 40.0f)
        return;

    const bool hovered = isMouseOverOrDragging();
    const juce::Colour inkCol = hovered ? PaperTheme::C::inkBlack : juce::Colour (0xff243d42);

    float textH = 34.0f;
    float arcAvailH = std::max (40.0f, bounds.getHeight() - textH - 4.0f);
    float radius = juce::jmin (37.0f, std::min (bounds.getWidth() * 0.40f, arcAvailH * 0.48f));
    float cx = bounds.getCentreX();
    float cy = bounds.getY() + arcAvailH * 0.52f;

    float startAngle = -juce::MathConstants<float>::pi * 0.75f;
    float endAngle   =  juce::MathConstants<float>::pi * 0.75f;
    float norm = static_cast<float> (valueToProportionOfLength (getValue()));
    norm = juce::jlimit (0.0f, 1.0f, norm);
    float valAngle = startAngle + norm * (endAngle - startAngle);

    // 1. Delicate Bloom Track Arc
    juce::Path bgArc;
    bgArc.addCentredArc (cx, cy, radius, radius, 0.0f, startAngle, endAngle, true);
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.22f));
    g.strokePath (bgArc, juce::PathStrokeType (1.45f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 2. Bold Active Sweep Arc (no endpoint dot)
    if (norm > 0.005f)
    {
        juce::Path valArc;
        valArc.addCentredArc (cx, cy, radius, radius, 0.0f, startAngle, valAngle, true);
        g.setColour (hovered ? PaperTheme::C::inkBlack : juce::Colour (0xff22393e));
        g.strokePath (valArc, juce::PathStrokeType (3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // 3. Thin Crisp Vector Glyph Centered Inside Ring
    {
        juce::Graphics::ScopedSaveState gs (g);
        float glyphScale = radius / 21.5f;
        g.addTransform (juce::AffineTransform::scale (glyphScale, glyphScale, cx, cy));
        drawGlyph (g, cx, cy, norm, inkCol);
    }

    // 4. Stacked Label + Readout Cleanly Below Arc
    float labelTop = cy + radius * 0.88f + 5.0f;
    g.setColour (hovered ? PaperTheme::C::inkBlack : PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (11.5f, true));
    g.drawText (paramLabel, juce::Rectangle<float> (bounds.getX(), labelTop, bounds.getWidth(), 14.0f), juce::Justification::centred, false);

    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.90f));
    g.setFont (PaperTheme::C::font (12.5f, false));
    g.drawText (formatValueText(), juce::Rectangle<float> (bounds.getX(), labelTop + 14.0f, bounds.getWidth(), 15.0f), juce::Justification::centred, false);
}

// =============================================================================
// SaturatorView — Borderless Full-Width Harmonic Analyzer + 3 Modes + 3 Knobs
// =============================================================================
SaturatorView::SaturatorView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef)
    : meters (metersRef),
      state (apvts)
{
    modeSelector.addItem ("Tape", 1);
    modeSelector.addItem ("Tube", 2);
    modeSelector.addItem ("Soft Clip", 3);
    modeSelector.setVisible (false);
    addChildComponent (modeSelector);
    modeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
        apvts, "sat_mode", modeSelector);

    auto setupModeBtn = [this] (juce::TextButton& btn, int modeId)
    {
        btn.setClickingTogglesState (false);
        btn.getProperties().set ("fontSize", 15.0f);
        btn.setColour (juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
        btn.setColour (juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
        btn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
        btn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkBlack);
        addAndMakeVisible (btn);
        btn.onClick = [this, modeId] { setMode (modeId); };
    };

    setupModeBtn (tapeModeBtn, 1);
    setupModeBtn (tubeModeBtn, 2);
    setupModeBtn (softClipModeBtn, 3);

    driveKnob.setDoubleClickReturnValue (true, 2.0);
    addAndMakeVisible (driveKnob);
    driveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "sat_drive", driveKnob);

    warmthKnob.setDoubleClickReturnValue (true, 0.5);
    addAndMakeVisible (warmthKnob);
    warmthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "sat_warmth", warmthKnob);

    mixKnob.setDoubleClickReturnValue (true, 0.85);
    addAndMakeVisible (mixKnob);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "sat_mix", mixKnob);

    updateModeButtons (modeSelector.getSelectedId());
    modeSelector.onChange = [this] { updateModeButtons (modeSelector.getSelectedId()); };

    auto unbypass = [this]
    {
        if (auto* bp = state.getParameter ("sat_bypass"))
            if (bp->getValue() > 0.5f) bp->setValueNotifyingHost (0.0f);
    };
    driveKnob.onDragStart  = unbypass;
    warmthKnob.onDragStart = unbypass;
    mixKnob.onDragStart    = unbypass;

    startTimerHz (30);
}

SaturatorView::~SaturatorView()
{
    stopTimer();
}

void SaturatorView::setMode (int modeId)
{
    if (auto* bp = state.getParameter ("sat_bypass"))
        if (bp->getValue() > 0.5f) bp->setValueNotifyingHost (0.0f);
    modeSelector.setSelectedId (modeId, juce::sendNotificationSync);
    updateModeButtons (modeId);
}

void SaturatorView::updateModeButtons (int selectedId)
{
    tapeModeBtn.setToggleState     (selectedId == 1, juce::dontSendNotification);
    tubeModeBtn.setToggleState     (selectedId == 2, juce::dontSendNotification);
    softClipModeBtn.setToggleState (selectedId == 3, juce::dontSendNotification);
    repaint();
}

void SaturatorView::timerCallback()
{
    uint64_t ctr = meters.audioActivityCounter.load (std::memory_order_relaxed);
    if (ctr != lastAudioCounter)
    {
        lastAudioCounter = ctr;
        idleFrames = 0;
        isHeld = false;
        hasValidFrame = true;

        float sr = std::max (8000.0f, meters.currentSampleRate.load (std::memory_order_relaxed));
        SpectrumProcessor::computeRingSpectrum (
            meters.exciterPreRing, meters.exciterPreWriteIndex.load (std::memory_order_relaxed),
            sr, exciterFFT, exciterWindow, exciterWorkFft, preSpecBins.data(), numSpecBins);
        SpectrumProcessor::computeRingSpectrum (
            meters.exciterPostRing, meters.exciterPostWriteIndex.load (std::memory_order_relaxed),
            sr, exciterFFT, exciterWindow, exciterWorkFft, postSpecBins.data(), numSpecBins);

        // The analysis bins are intentionally kept raw above for the numeric
        // readouts.  For the visual, use a compact Gaussian average across
        // neighbouring log-frequency bins and different attack/release rates.
        // This preserves broad harmonic changes but removes one-bin FFT chatter.
        auto smoothForDisplay = [this] (const auto& source, auto& destination)
        {
            std::array<float, numSpecBins> spatial {};
            for (int i = 0; i < numSpecBins; ++i)
            {
                const auto bin = [&] (int offset)
                {
                    return source[static_cast<size_t> (juce::jlimit (0, numSpecBins - 1, i + offset))];
                };
                spatial[static_cast<size_t> (i)] =
                    (bin (-2) + 4.0f * bin (-1) + 6.0f * bin (0) + 4.0f * bin (1) + bin (2)) / 16.0f;
            }

            for (int i = 0; i < numSpecBins; ++i)
            {
                auto& shown = destination[static_cast<size_t> (i)];
                const float target = spatial[static_cast<size_t> (i)];
                if (! spectrumDisplayInitialised)
                    shown = target;
                else
                    shown += (target - shown) * (target > shown ? 0.42f : 0.18f);
            }
        };
        smoothForDisplay (preSpecBins,  displayPreSpecBins);
        smoothForDisplay (postSpecBins, displayPostSpecBins);
        spectrumDisplayInitialised = true;

        // Compute broadband Process Delta, High-Band Lift (4-12 kHz), and Out RMS from ring
        double preSumDb = 0.0, postSumDb = 0.0;
        double hiPreSum = 0.0, hiPostSum = 0.0;
        int hiCount = 0;
        for (int i = 0; i < numSpecBins; ++i)
        {
            float preDb  = preSpecBins[static_cast<size_t> (i)] * 60.0f - 60.0f;
            float postDb = postSpecBins[static_cast<size_t> (i)] * 60.0f - 60.0f;
            preSumDb  += preDb;
            postSumDb += postDb;

            float normBin = static_cast<float> (i) / static_cast<float> (numSpecBins - 1);
            float freq = 20.0f * std::pow (20000.0f / 20.0f, normBin);
            if (freq >= 4000.0f && freq <= 12000.0f)
            {
                hiPreSum  += preDb;
                hiPostSum += postDb;
                ++hiCount;
            }
        }
        processDeltaDb = static_cast<float> ((postSumDb - preSumDb) / numSpecBins);
        if (hiCount > 0)
            highLiftDb = static_cast<float> ((hiPostSum - hiPreSum) / hiCount) - processDeltaDb;

        // Post-exciter short-term RMS from last 1024 samples
        int wIdx = meters.exciterPostWriteIndex.load (std::memory_order_relaxed);
        double sqSum = 0.0;
        for (int i = 0; i < 1024; ++i)
        {
            int sIdx = (wIdx - 1024 + i + ModuleMeters::kFftRingSize) % ModuleMeters::kFftRingSize;
            float s = meters.exciterPostRing[static_cast<size_t> (sIdx)];
            sqSum += static_cast<double> (s) * static_cast<double> (s);
        }
        float rms = static_cast<float> (std::sqrt (sqSum / 1024.0));
        outRmsDb = (rms > 1e-5f) ? 20.0f * std::log10 (rms) : -60.0f;
    }
    else if (hasValidFrame)
    {
        if (++idleFrames > 4)
            isHeld = true; // Freeze display & show HELD indicator
    }

    int currId = modeSelector.getSelectedId();
    if ((currId == 1 && ! tapeModeBtn.getToggleState()) ||
        (currId == 2 && ! tubeModeBtn.getToggleState()) ||
        (currId == 3 && ! softClipModeBtn.getToggleState()))
    {
        updateModeButtons (currId);
    }

    if (! analyzerArea.isEmpty())
        repaint (analyzerArea.toNearestInt().expanded (8));
}

void SaturatorView::paint (juce::Graphics& g)
{
    if (analyzerArea.isEmpty())
        return;

    const float aw = analyzerArea.getWidth();
    const float ah = analyzerArea.getHeight();
    if (aw < 40.0f || ah < 40.0f)
        return;

    const float padL = analyzerArea.getX() + 38.0f;
    const float padR = analyzerArea.getRight() - 14.0f;
    const float padT = analyzerArea.getY() + 26.0f;
    const float padB = analyzerArea.getBottom() - 34.0f;
    const float plotW = std::max (20.0f, padR - padL);
    const float plotH = std::max (20.0f, padB - padT);

    // 1. Header + HELD pill + Borderless Legend
    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (PaperTheme::C::font (12.0f, true));
    g.drawText ("PROCESS DELTA",
                juce::Rectangle<float> (padL, analyzerArea.getY() + 2.0f, 140.0f, 16.0f),
                juce::Justification::centredLeft, false);

    if (isHeld)
    {
        auto heldRect = juce::Rectangle<float> (padL + 126.0f, analyzerArea.getY() + 3.0f, 40.0f, 14.0f);
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.10f));
        g.fillRoundedRectangle (heldRect, 3.0f);
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (9.0f, true));
        g.drawText ("HELD", heldRect, juce::Justification::centred, false);
    }

    // Legend on top-right: INPUT (line)  OUTPUT (dark)  ADDED (teal-accent)
    g.setFont (PaperTheme::C::font (11.0f, false));
    float lx = padR;
    auto drawLegend = [&] (const juce::String& lbl, int kind)
    {
        float tw = 46.0f;
        lx -= tw;
        g.setColour (PaperTheme::C::inkMuted);
        g.drawText (lbl, juce::Rectangle<float> (lx, analyzerArea.getY() + 2.0f, tw, 16.0f), juce::Justification::centredLeft, false);
        lx -= 14.0f;
        if (kind == 0)
        {
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.40f));
            g.drawLine (lx - 2.0f, analyzerArea.getY() + 10.0f, lx + 10.0f, analyzerArea.getY() + 10.0f, 1.6f);
            lx -= 18.0f;
        }
        else
        {
            g.setColour (kind == 1 ? PaperTheme::C::inkBlack : juce::Colour (0xff3f746d));
            g.fillRoundedRectangle (lx, analyzerArea.getY() + 5.5f, 9.0f, 9.0f, 2.0f);
            lx -= 16.0f;
        }
    };
    drawLegend ("ADDED",  2);
    drawLegend ("OUTPUT", 1);
    drawLegend ("INPUT",  0);

    // 2. Horizontal dB Grid (0 dB .. -60)
    const char* dbLabels[6] = { "0 dB", "-12", "-24", "-36", "-48", "-60" };
    g.setFont (PaperTheme::C::font (10.5f, false));
    for (int idx = 0; idx < 6; ++idx)
    {
        float y = padT + (static_cast<float> (idx) / 5.0f) * plotH;
        g.setColour (PaperTheme::C::inkBlack.withAlpha (idx == 5 ? 0.22f : 0.09f));
        g.drawLine (padL, y, padL + plotW, y, 1.0f);

        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.48f));
        g.drawText (dbLabels[idx],
                    juce::Rectangle<float> (padL - 38.0f, y - 7.0f, 32.0f, 14.0f),
                    juce::Justification::centredRight, false);
    }

    // 3. Log-Frequency Grid Labels (20 Hz .. 20 kHz, no fake f0..5f)
    struct FreqMark { float freq; const char* label; };
    const FreqMark marks[5] = {
        { 50.0f,    "50 Hz" },
        { 200.0f,   "200 Hz" },
        { 1000.0f,  "1 kHz" },
        { 4000.0f,  "4 kHz" },
        { 12000.0f, "12 kHz" }
    };
    const float logSpan = std::log10 (20000.0f / 20.0f);
    for (const auto& m : marks)
    {
        float u = std::log10 (m.freq / 20.0f) / logSpan;
        float sx = padL + u * plotW;
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.09f));
        g.drawLine (sx, padT, sx, padB, 1.0f);
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (9.5f, false));
        g.drawText (m.label, juce::Rectangle<float> (sx - 24.0f, padB + 3.0f, 48.0f, 12.0f),
                    juce::Justification::centred, false);
    }

    // 4. Live Level-Matched Input, Output & Delta Paths
    if (hasValidFrame)
    {
        // Level-match offset in normalized [0..1] units (60 dB scale)
        float normOffset = processDeltaDb / 60.0f;

        juce::Path inPath, outPath, deltaPosPath, deltaNegPath;
        std::array<juce::Point<float>, numSpecBins> inPoints {};
        std::array<juce::Point<float>, numSpecBins> outPoints {};
        std::array<juce::Point<float>, numSpecBins> posPoints {};
        std::array<juce::Point<float>, numSpecBins> negPoints {};
        for (int i = 0; i < numSpecBins; ++i)
        {
            float u = static_cast<float> (i) / static_cast<float> (numSpecBins - 1);
            float sx = padL + u * plotW;

            float inNorm  = juce::jlimit (0.0f, 1.0f, displayPreSpecBins[static_cast<size_t> (i)]);
            float outNorm = juce::jlimit (0.0f, 1.0f, displayPostSpecBins[static_cast<size_t> (i)]);
            float matchedOut = juce::jlimit (0.0f, 1.0f, outNorm - normOffset);

            float inY  = padB - inNorm * plotH;
            float outY = padB - outNorm * plotH;
            float posY = padB - std::max (inNorm, matchedOut) * plotH;
            float negY = padB - std::min (inNorm, matchedOut) * plotH;

            inPoints[static_cast<size_t> (i)]  = { sx, inY };
            outPoints[static_cast<size_t> (i)] = { sx, outY };
            posPoints[static_cast<size_t> (i)] = { sx, posY };
            negPoints[static_cast<size_t> (i)] = { sx, negY };
        }

        // Catmull-Rom-derived Bezier segments keep each trace continuous and
        // "lined", without overshooting the measured points.
        auto appendSmoothPath = [] (juce::Path& path, const auto& points)
        {
            path.startNewSubPath (points[0]);
            for (int i = 0; i < numSpecBins - 1; ++i)
            {
                const auto& p0 = points[static_cast<size_t> (std::max (0, i - 1))];
                const auto& p1 = points[static_cast<size_t> (i)];
                const auto& p2 = points[static_cast<size_t> (i + 1)];
                const auto& p3 = points[static_cast<size_t> (std::min (numSpecBins - 1, i + 2))];
                constexpr float tension = 0.42f;
                const auto c1 = p1 + (p2 - p0) * (tension / 3.0f);
                const auto c2 = p2 - (p3 - p1) * (tension / 3.0f);
                path.cubicTo (c1, c2, p2);
            }
        };
        appendSmoothPath (inPath, inPoints);
        appendSmoothPath (outPath, outPoints);
        appendSmoothPath (deltaPosPath, posPoints);
        appendSmoothPath (deltaNegPath, negPoints);

        for (int i = numSpecBins - 1; i >= 0; --i)
        {
            const auto& inputPoint = inPoints[static_cast<size_t> (i)];
            deltaPosPath.lineTo (inputPoint);
            deltaNegPath.lineTo (inputPoint);
        }
        deltaPosPath.closeSubPath();
        deltaNegPath.closeSubPath();

        // Restrained accent fill where level-matched output > input (harmonics added)
        g.setColour (juce::Colour (0xff195248).withAlpha (0.48f));
        g.fillPath (deltaPosPath);

        // Subtle muted fill where Warmth attenuates highs relative to input
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.14f));
        g.fillPath (deltaNegPath);

        // Input as muted thin line
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.42f));
        g.strokePath (inPath, juce::PathStrokeType (1.25f));

        // Output as main line
        g.setColour (PaperTheme::C::inkBlack);
        g.strokePath (outPath, juce::PathStrokeType (1.9f));
    }

    // 5. Three Compact Real Readouts below plot
    auto formatDb = [] (float v) {
        return juce::String (v >= 0.0f ? "+" : "") + juce::String (v, 1) + " dB";
    };
    float readoutY = padB + 17.0f;
    float colW = plotW / 3.0f;
    auto drawReadout = [&] (int col, const juce::String& title, const juce::String& val)
    {
        juce::Rectangle<float> r (padL + col * colW, readoutY, colW, 14.0f);
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (9.5f, false));
        g.drawText (title + ": ", r.withWidth (colW * 0.58f), juce::Justification::centredRight, false);
        g.setColour (PaperTheme::C::inkBlack);
        g.setFont (PaperTheme::C::font (10.0f, true));
        g.drawText (val, r.withLeft (r.getX() + colW * 0.60f), juce::Justification::centredLeft, false);
    };
    drawReadout (0, "DELTA", formatDb (processDeltaDb));
    drawReadout (1, "4-12k LIFT", formatDb (highLiftDb));
    drawReadout (2, "OUT RMS", juce::String (outRmsDb, 1) + " dBFS");
}

void SaturatorView::resized()
{
    auto bounds = getLocalBounds().reduced (14, 4);

    // 1. Top ~52%: Full-Width Borderless Harmonic Analyzer
    int topH = juce::jlimit (160, 300, static_cast<int> (bounds.getHeight() * 0.52f));
    analyzerArea = bounds.removeFromTop (topH).toFloat();

    bounds.removeFromTop (8);

    // 2. Center Mode Tabs (TAPE · TUBE · SOFT CLIP)
    auto modeBar = bounds.removeFromTop (34);
    int modeW = 92;
    int modeGap = 24;
    int totalModeW = modeW * 3 + modeGap * 2;
    int mx = modeBar.getCentreX() - totalModeW / 2;

    tapeModeBtn.setBounds     (mx,                       modeBar.getY(), modeW, 30);
    tubeModeBtn.setBounds     (mx + modeW + modeGap,     modeBar.getY(), modeW, 30);
    softClipModeBtn.setBounds (mx + (modeW + modeGap) * 2, modeBar.getY(), modeW, 30);

    bounds.removeFromTop (6);

    // 3. Bottom Open Stage: 3 Centered Spacious Bloom Knobs (DRIVE, WARMTH, MIX)
    int knobRowW = std::min (bounds.getWidth() - 40, 620);
    auto knobRow = bounds.withSizeKeepingCentre (knobRowW, bounds.getHeight());
    int colW = knobRow.getWidth() / 3;

    driveKnob.setBounds  (knobRow.getX(),            knobRow.getY(), colW, knobRow.getHeight());
    warmthKnob.setBounds (knobRow.getX() + colW,     knobRow.getY(), colW, knobRow.getHeight());
    mixKnob.setBounds    (knobRow.getX() + colW * 2, knobRow.getY(), colW, knobRow.getHeight());
}
