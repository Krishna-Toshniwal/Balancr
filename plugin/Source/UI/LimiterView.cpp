#include "LimiterView.h"
#include <algorithm>
#include <cmath>

// =============================================================================
// BloomLimiterKnob — Open Bloom Arc (3.2px) + Thin Vector Glyph
// =============================================================================
BloomLimiterKnob::BloomLimiterKnob (GlyphKind kind, const juce::String& labelText)
    : glyphKind (kind), paramLabel (labelText)
{
    setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    setRotaryParameters (-juce::MathConstants<float>::pi * 0.75f,
                         juce::MathConstants<float>::pi * 0.75f,
                         true);
}

juce::String BloomLimiterKnob::formatValueText() const
{
    float val = static_cast<float> (getValue());
    switch (glyphKind)
    {
        case GlyphKind::Drive:
            return (val >= 0.0f ? "+" : "") + juce::String (val, 1) + " dB";
        case GlyphKind::Ceiling:
            return juce::String (val, 1) + " dBTP";
        case GlyphKind::Release:
            return juce::String (juce::roundToInt (val)) + " ms";
        default:
            return juce::String (val, 1);
    }
}

void BloomLimiterKnob::drawGlyph (juce::Graphics& g, float cx, float cy, float norm, juce::Colour col) const
{
    juce::Graphics::ScopedSaveState ss (g);

    switch (glyphKind)
    {
        case GlyphKind::Drive:
        {
            float peakY = juce::jmap (norm, 0.0f, 1.0f, cy + 2.0f, cy - 10.5f);
            float baseY = cy + 8.5f;
            float wallY = cy - 7.5f;
            float drawPeak = std::max (wallY, peakY);

            g.setColour (col.withAlpha (0.24f));
            g.drawLine (cx - 13.0f, wallY, cx + 13.0f, wallY, 0.85f);

            juce::Path fill;
            fill.startNewSubPath (cx - 13.0f, baseY);
            fill.quadraticTo (cx - 6.0f, baseY, cx - 3.5f, drawPeak);
            fill.lineTo (cx + 3.5f, drawPeak);
            fill.quadraticTo (cx + 6.0f, baseY, cx + 13.0f, baseY);
            fill.closeSubPath();
            g.setColour (col.withAlpha (0.14f));
            g.fillPath (fill);

            juce::Path stroke;
            stroke.startNewSubPath (cx - 13.0f, baseY);
            stroke.quadraticTo (cx - 6.0f, baseY, cx - 3.5f, drawPeak);
            stroke.lineTo (cx + 3.5f, drawPeak);
            stroke.quadraticTo (cx + 6.0f, baseY, cx + 13.0f, baseY);
            g.setColour (col);
            g.strokePath (stroke, juce::PathStrokeType (1.05f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.fillEllipse (cx - 1.45f, drawPeak - 1.45f, 2.9f, 2.9f);
            break;
        }

        case GlyphKind::Ceiling:
        {
            float wallY = juce::jmap (norm, 0.0f, 1.0f, cy + 4.5f, cy - 7.5f);
            float dash[2] = { 2.6f, 2.0f };

            g.setColour (col);
            g.drawLine (cx - 13.0f, wallY, cx + 13.0f, wallY, 1.25f);

            g.setColour (col.withAlpha (0.45f));
            g.drawDashedLine (juce::Line<float> (cx - 10.0f, wallY + 4.5f, cx + 10.0f, wallY + 4.5f), dash, 2, 0.8f);

            // Upward peak arrow touching ceiling
            g.setColour (col);
            g.drawLine (cx, cy + 9.0f, cx, wallY + 2.0f, 1.0f);
            g.drawLine (cx - 3.2f, wallY + 5.2f, cx, wallY + 2.0f, 1.0f);
            g.drawLine (cx + 3.2f, wallY + 5.2f, cx, wallY + 2.0f, 1.0f);
            break;
        }

        case GlyphKind::Release:
        {
            float tailEndX = juce::jmap (norm, 0.0f, 1.0f, cx - 1.0f, cx + 13.0f);
            float peakX = cx - 7.5f;
            float peakY = cy - 8.5f;
            float baseY = cy + 7.5f;

            g.setColour (col.withAlpha (0.20f));
            g.drawLine (cx - 13.0f, baseY, cx + 13.0f, baseY, 0.75f);

            juce::Path fillPath;
            fillPath.startNewSubPath (cx - 13.0f, baseY);
            fillPath.lineTo (peakX, peakY);
            fillPath.quadraticTo (peakX + (tailEndX - peakX) * 0.35f, baseY - 1.5f, tailEndX, baseY);
            fillPath.closeSubPath();

            g.setColour (col.withAlpha (0.14f));
            g.fillPath (fillPath);

            juce::Path strokePath;
            strokePath.startNewSubPath (cx - 13.0f, baseY);
            strokePath.lineTo (peakX, peakY);
            strokePath.quadraticTo (peakX + (tailEndX - peakX) * 0.35f, baseY - 1.5f, tailEndX, baseY);
            g.setColour (col);
            g.strokePath (strokePath, juce::PathStrokeType (1.05f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.fillEllipse (peakX - 1.45f, peakY - 1.45f, 2.9f, 2.9f);
            break;
        }
    }
}

void BloomLimiterKnob::paint (juce::Graphics& g)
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
// ScrollingLimiterScope — Borderless Peak & GR Timeline on #88c8b6
// =============================================================================
ScrollingLimiterScope::ScrollingLimiterScope()
    : prePeakHistory (bufferSize, -60.0f),
      peakHistory (bufferSize, -60.0f),
      grHistory (bufferSize, 0.0f)
{
}

void ScrollingLimiterScope::pushSample (float prePeakDb, float outTruePeakDb, float grDb, float ceilingDb)
{
    prePeakHistory[static_cast<size_t> (writeIndex)] = juce::jlimit (-24.0f, 3.0f, prePeakDb);
    peakHistory[static_cast<size_t> (writeIndex)]    = juce::jlimit (-24.0f, 0.5f, outTruePeakDb);
    grHistory[static_cast<size_t> (writeIndex)]      = juce::jlimit (0.0f, 24.0f, grDb);
    currentCeiling = ceilingDb;

    writeIndex = (writeIndex + 1) % bufferSize;
    repaint();
}

void ScrollingLimiterScope::setStatusInfo (const juce::String& lookaheadQualText, bool held)
{
    statusInfoText = lookaheadQualText;
    isHeld = held;
    repaint();
}

void ScrollingLimiterScope::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (4.0f);
    if (bounds.getWidth() < 40.0f || bounds.getHeight() < 40.0f)
        return;

    const auto inputCol = juce::Colour (0xff355f61);
    const auto outputCol = juce::Colour (0xff102a2e);
    const auto grCol = juce::Colour (0xff19675c);

    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (PaperTheme::C::font (12.0f, true));
    g.drawText ("LIMITER TRACE",
                juce::Rectangle<float> (bounds.getX() + 30.0f, bounds.getY() + 2.0f, 130.0f, 16.0f),
                juce::Justification::centredLeft, false);

    if (isHeld)
    {
        auto heldRect = juce::Rectangle<float> (bounds.getX() + 195.0f, bounds.getY() + 3.0f, 40.0f, 14.0f);
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.10f));
        g.fillRoundedRectangle (heldRect, 3.0f);
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (9.0f, true));
        g.drawText ("HELD", heldRect, juce::Justification::centred, false);
    }

    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (10.5f, false));
    g.drawText (statusInfoText,
                juce::Rectangle<float> (bounds.getRight() - 135.0f, bounds.getY() + 2.0f, 130.0f, 16.0f),
                juce::Justification::centredRight, false);

    float scopeX = bounds.getX() + 34.0f;
    float scopeR = bounds.getRight() - 6.0f;
    float scopeW = std::max (10.0f, scopeR - scopeX);
    float dx = scopeW / static_cast<float> (bufferSize - 1);

    // Separate lanes prevent the common ambiguity where output level and gain
    // reduction appear to be the same waveform. The upper lane is level/TP;
    // the lower lane is reduction only.
    float levelTop = bounds.getY() + 25.0f;
    float levelBot = levelTop + std::max (48.0f, (bounds.getHeight() - 42.0f) * 0.62f);
    float grTop = levelBot + 14.0f;
    float grBot = bounds.getBottom() - 8.0f;
    if (grBot - grTop < 28.0f)
    {
        grTop = levelBot + 8.0f;
        grBot = levelBot + 32.0f;
    }

    auto levelDbToY = [&] (float db) -> float
    {
        constexpr float floorDb = -12.0f;
        return levelBot - juce::jlimit (0.0f, 1.0f, (db - floorDb) / -floorDb) * (levelBot - levelTop);
    };
    auto grDbToY = [&] (float db) -> float
    {
        constexpr float maxGr = 9.0f;
        return grBot - juce::jlimit (0.0f, 1.0f, db / maxGr) * (grBot - grTop);
    };

    // Upper level lane: input and post-limiter true peak.
    const float levelGridDbs[] = { 0.0f, -3.0f, -6.0f, -9.0f, -12.0f };
    g.setFont (PaperTheme::C::font (10.5f, false));
    for (float db : levelGridDbs)
    {
        float y = levelDbToY (db);
        g.setColour (PaperTheme::C::inkBlack.withAlpha (db == -12.0f ? 0.18f : 0.08f));
        g.drawLine (scopeX, y, scopeR, y, 1.0f);

        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.48f));
        g.drawText (juce::String (static_cast<int> (db)),
                    juce::Rectangle<float> (bounds.getX(), y - 7.0f, 28.0f, 14.0f),
                    juce::Justification::centredRight, false);
    }

    // Ceiling is a named, high-contrast reference—not another anonymous trace.
    float ceilY = levelDbToY (currentCeiling);
    float ceilDashes[] = { 4.0f, 3.0f };
    g.setColour (grCol.withAlpha (0.90f));
    g.drawDashedLine (juce::Line<float> (scopeX, ceilY, scopeR, ceilY), ceilDashes, 2, 1.3f);
    g.setColour (grCol);
    g.setFont (PaperTheme::C::font (9.0f, true));
    g.drawText ("CEILING " + juce::String (currentCeiling, 1) + " dBTP",
                juce::Rectangle<float> (scopeX + 5.0f, ceilY - 13.0f, 118.0f, 12.0f),
                juce::Justification::centredLeft, false);

    // Gain-reduction lane and labels.
    const float grGridDbs[] = { 0.0f, 3.0f, 6.0f, 9.0f };
    for (float db : grGridDbs)
    {
        float y = grDbToY (db);
        g.setColour (PaperTheme::C::inkBlack.withAlpha (db == 0.0f ? 0.18f : 0.07f));
        g.drawLine (scopeX, y, scopeR, y, 1.0f);
    }
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (9.0f, true));
    g.drawText ("GAIN REDUCTION", juce::Rectangle<float> (scopeX, grTop - 12.0f, 112.0f, 11.0f),
                juce::Justification::centredLeft, false);
    g.drawText ("0", juce::Rectangle<float> (bounds.getX(), grDbToY (0.0f) - 7.0f, 28.0f, 14.0f), juce::Justification::centredRight, false);
    g.drawText ("-9", juce::Rectangle<float> (bounds.getX(), grDbToY (9.0f) - 7.0f, 28.0f, 14.0f), juce::Justification::centredRight, false);

    // A filled GR trace belongs solely in its own lane.
    juce::Path grPath;
    bool hasGr = false;
    for (int i = 0; i < bufferSize; ++i)
    {
        int readIdx = (writeIndex + i) % bufferSize;
        float gr = grHistory[static_cast<size_t> (readIdx)];
        float x = scopeX + i * dx;
        float y = grDbToY (gr);
        if (gr > 0.05f) hasGr = true;

        if (i == 0)
        {
            grPath.startNewSubPath (x, grDbToY (0.0f));
            grPath.lineTo (x, y);
        }
        else
        {
            grPath.lineTo (x, y);
        }
    }
    grPath.lineTo (scopeX + (bufferSize - 1) * dx, grDbToY (0.0f));
    grPath.closeSubPath();

    if (hasGr)
    {
        g.setColour (grCol.withAlpha (0.28f));
        g.fillPath (grPath);
        g.setColour (grCol.withAlpha (0.90f));
        g.strokePath (grPath, juce::PathStrokeType (1.5f));
    }

    // Clear, independently labelled level traces.
    juce::Path prePath, peakPath;
    for (int i = 0; i < bufferSize; ++i)
    {
        int readIdx = (writeIndex + i) % bufferSize;
        float pre  = prePeakHistory[static_cast<size_t> (readIdx)];
        float peak = peakHistory[static_cast<size_t> (readIdx)];
        float x = scopeX + i * dx;
        float yPre  = levelDbToY (pre);
        float yPeak = levelDbToY (peak);
        if (i == 0)
        {
            prePath.startNewSubPath (x, yPre);
            peakPath.startNewSubPath (x, yPeak);
        }
        else
        {
            prePath.lineTo (x, yPre);
            peakPath.lineTo (x, yPeak);
        }
    }

    g.setColour (inputCol.withAlpha (0.75f));
    g.strokePath (prePath, juce::PathStrokeType (1.15f));

    g.setColour (outputCol.withAlpha (0.20f));
    g.strokePath (peakPath, juce::PathStrokeType (3.2f));
    g.setColour (outputCol);
    g.strokePath (peakPath, juce::PathStrokeType (1.55f));

    // Compact key makes the graph self-explanatory without a separate manual.
    const float keyY = levelTop + 3.0f;
    auto key = [&] (float x, juce::Colour colour, const juce::String& text)
    {
        g.setColour (colour);
        g.drawLine (x, keyY + 5.0f, x + 11.0f, keyY + 5.0f, 1.5f);
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (8.5f, true));
        g.drawText (text, juce::Rectangle<float> (x + 14.0f, keyY - 1.0f, 44.0f, 12.0f), juce::Justification::centredLeft, false);
    };
    key (scopeR - 137.0f, inputCol, "INPUT");
    key (scopeR - 76.0f, outputCol, "OUTPUT");
}

// =============================================================================
// LimiterView — Borderless Timeline + Levels + Underline Fast Lookahead + 3 Knobs
// =============================================================================
LimiterView::LimiterView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef)
    : meters (metersRef)
{
    addAndMakeVisible (scope);

    threshKnob.setDoubleClickReturnValue (true, 0.0);
    addAndMakeVisible (threshKnob);
    threshAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "lim_thresh", threshKnob);

    ceilingKnob.setDoubleClickReturnValue (true, -0.2);
    addAndMakeVisible (ceilingKnob);
    ceilingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "lim_ceiling", ceilingKnob);

    releaseKnob.setDoubleClickReturnValue (true, 50.0);
    addAndMakeVisible (releaseKnob);
    releaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "lim_release", releaseKnob);

    fastLookaheadBtn.setClickingTogglesState (true);
    fastLookaheadBtn.getProperties().set ("fontSize", 14.0f);
    fastLookaheadBtn.setColour (juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    fastLookaheadBtn.setColour (juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
    fastLookaheadBtn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
    fastLookaheadBtn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkBlack);
    addAndMakeVisible (fastLookaheadBtn);
    fastAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        apvts, "lim_fast", fastLookaheadBtn);

    auto unbypassLim = [&apvts]
    {
        if (auto* bp = apvts.getParameter ("lim_bypass"))
            if (bp->getValue() > 0.5f) bp->setValueNotifyingHost (0.0f);
    };
    threshKnob.onDragStart  = unbypassLim;
    ceilingKnob.onDragStart = unbypassLim;
    releaseKnob.onDragStart = unbypassLim;

    startTimerHz (30);
}

LimiterView::~LimiterView()
{
    stopTimer();
}

void LimiterView::timerCallback()
{
    float ceilingDb = static_cast<float> (ceilingKnob.getValue());
    int laIdx = meters.limLookaheadIdx.load (std::memory_order_relaxed);
    bool hq8x = meters.limHighQuality.load (std::memory_order_relaxed);
    juce::String laStr = (laIdx == 0) ? "1 ms" : (laIdx == 2 ? "5 ms" : "3 ms");
    scope.setStatusInfo (laStr + " · " + (hq8x ? "8x HQ" : "4x TP"), isHeld);

    uint64_t ctr = meters.audioActivityCounter.load (std::memory_order_relaxed);
    if (ctr != lastAudioCounter)
    {
        lastAudioCounter = ctr;
        idleFrames = 0;
        isHeld = false;
        hasValidFrame = true;

        currentGrDb = meters.limiterGR.load (std::memory_order_relaxed);
        if (currentGrDb > maxGrDb)
            maxGrDb = currentGrDb;
        else
            maxGrDb *= 0.975f;

        currentInPeakDb = meters.getInputPeakDb();
        currentOutTruePeakDb = meters.limTruePeakDb.load (std::memory_order_relaxed);
        currentShortTermLufs = meters.getShortTermLufs();

        float preLimLin = meters.wireSignalLevel[5].load (std::memory_order_relaxed);
        float driveGain = juce::Decibels::decibelsToGain (static_cast<float> (threshKnob.getValue()));
        float preLimDb = (preLimLin * driveGain > 1e-5f)
                             ? juce::Decibels::gainToDecibels (preLimLin * driveGain)
                             : -60.0f;

        // The editor ticks at 30 Hz for responsive controls, but a limiter
        // history sampled at that rate scrolls too quickly to inspect. Keep
        // the scope at 10 Hz, yielding an eight-second readable window.
        if (++scopeFrameDivider >= 3)
        {
            scopeFrameDivider = 0;
            scope.pushSample (preLimDb, currentOutTruePeakDb, currentGrDb, ceilingDb);
        }
    }
    else if (hasValidFrame)
    {
        if (++idleFrames > 4)
            isHeld = true;
    }

    if (! metersArea.isEmpty())
        repaint (metersArea.toNearestInt().expanded (8));
}

void LimiterView::paint (juce::Graphics& g)
{
    if (metersArea.isEmpty())
        return;

    // Soft vertical hairline separating scope and telemetry rail
    float divX = metersArea.getX() - 10.0f;
    float yTop = metersArea.getY() + 14.0f;
    float yBot = metersArea.getBottom() - 14.0f;
    juce::ColourGradient vGrad (PaperTheme::C::inkBlack.withAlpha (0.0f), divX, yTop,
                                PaperTheme::C::inkBlack.withAlpha (0.0f), divX, yBot, false);
    vGrad.addColour (0.22, PaperTheme::C::inkBlack.withAlpha (0.14f));
    vGrad.addColour (0.78, PaperTheme::C::inkBlack.withAlpha (0.14f));
    g.setGradientFill (vGrad);
    g.fillRect (divX, yTop, 1.0f, yBot - yTop);

    auto m = metersArea;
    float ceilingDb = static_cast<float> (ceilingKnob.getValue());
    bool tpOver = (hasValidFrame && currentOutTruePeakDb > ceilingDb + 0.05f);
    bool heavyGr = (hasValidFrame && currentGrDb > 4.0f);

    juce::Colour stateCol = tpOver ? juce::Colour (0xff9b2626)
                          : heavyGr ? juce::Colour (0xff9a6715)
                                    : juce::Colour (0xff226b4a);
    juce::String stateStr = tpOver ? "WARNING: TP OVER"
                          : heavyGr ? "CAUTION: >4 dB GR"
                                    : "SAFE";

    // Dominant Status Pill
    auto pill = juce::Rectangle<float> (m.getX(), m.getY() + 2.0f, m.getWidth(), 18.0f);
    g.setColour (stateCol.withAlpha (0.14f));
    g.fillRoundedRectangle (pill, 4.0f);
    g.setColour (stateCol);
    g.setFont (PaperTheme::C::font (10.0f, true));
    g.drawText (stateStr, pill, juce::Justification::centred, false);

    // Large Current GR + Peak-Hold Readout
    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (PaperTheme::C::font (18.0f, true));
    g.drawText ("-" + juce::String (currentGrDb, 1) + " dB",
                juce::Rectangle<float> (m.getX(), m.getY() + 26.0f, m.getWidth(), 22.0f),
                juce::Justification::centred, false);
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (9.5f, false));
    g.drawText ("GR  (HOLD -" + juce::String (maxGrDb, 1) + ")",
                juce::Rectangle<float> (m.getX(), m.getY() + 47.0f, m.getWidth(), 13.0f),
                juce::Justification::centred, false);

    // Compact Readouts: OUT TP, IN PEAK, ST LUFS
    auto drawRow = [&] (float y, const juce::String& label, const juce::String& val, juce::Colour valCol)
    {
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (9.5f, false));
        g.drawText (label, juce::Rectangle<float> (m.getX(), y, m.getWidth() * 0.45f, 15.0f),
                    juce::Justification::centredLeft, false);
        g.setColour (valCol);
        g.setFont (PaperTheme::C::font (10.5f, true));
        g.drawText (val, juce::Rectangle<float> (m.getX() + m.getWidth() * 0.42f, y, m.getWidth() * 0.58f, 15.0f),
                    juce::Justification::centredRight, false);
    };

    auto fmtDb = [] (float v, const char* unit) -> juce::String {
        return (v <= -59.5f) ? ("-inf " + juce::String (unit)) : (juce::String (v, 1) + " " + unit);
    };

    float y0 = m.getY() + 70.0f;
    drawRow (y0,        "OUT TP",  fmtDb (currentOutTruePeakDb, "dBTP"), tpOver ? stateCol : PaperTheme::C::inkBlack);
    drawRow (y0 + 20.0f,"IN PEAK", fmtDb (currentInPeakDb, "dBFS"), PaperTheme::C::inkBlack);
    drawRow (y0 + 40.0f,"ST LUFS", (currentShortTermLufs <= -59.5f) ? "-inf LUFS" : (juce::String (currentShortTermLufs, 1) + " LUFS"), PaperTheme::C::inkBlack);
}

void LimiterView::resized()
{
    auto bounds = getLocalBounds().reduced (14, 4);

    // 1. Top ~52%: Borderless Scope + Telemetry Rail
    int topH = juce::jlimit (165, 300, static_cast<int> (bounds.getHeight() * 0.52f));
    auto topArea = bounds.removeFromTop (topH);

    int meterW = 152;
    auto rightArea = topArea.removeFromRight (meterW);
    metersArea = rightArea.toFloat();
    topArea.removeFromRight (18);
    scope.setBounds (topArea);

    bounds.removeFromTop (8);

    // 2. Centered Underline Toggle: FAST LOOKAHEAD
    auto togBar = bounds.removeFromTop (30);
    int togW = 160;
    fastLookaheadBtn.setBounds (togBar.getCentreX() - togW / 2, togBar.getY(), togW, 28);

    bounds.removeFromTop (6);

    // 3. Bottom Open Stage: 3 Centered Spacious Bloom Knobs (DRIVE, CEILING, RELEASE)
    int knobRowW = std::min (bounds.getWidth() - 40, 620);
    auto knobRow = bounds.withSizeKeepingCentre (knobRowW, bounds.getHeight());
    int colW = knobRow.getWidth() / 3;

    threshKnob.setBounds  (knobRow.getX(),            knobRow.getY(), colW, knobRow.getHeight());
    ceilingKnob.setBounds (knobRow.getX() + colW,     knobRow.getY(), colW, knobRow.getHeight());
    releaseKnob.setBounds (knobRow.getX() + colW * 2, knobRow.getY(), colW, knobRow.getHeight());
}
