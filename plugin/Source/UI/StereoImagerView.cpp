#include "StereoImagerView.h"
#include <algorithm>
#include <cmath>

// =============================================================================
// BloomImagerKnob — Open Bloom Arc (3.2px) + Thin Vector Glyph
// =============================================================================
BloomImagerKnob::BloomImagerKnob (GlyphKind kind, const juce::String& labelText)
    : glyphKind (kind), paramLabel (labelText)
{
    setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    setRotaryParameters (-juce::MathConstants<float>::pi * 0.75f,
                         juce::MathConstants<float>::pi * 0.75f,
                         true);
}

juce::String BloomImagerKnob::formatValueText() const
{
    float val = static_cast<float> (getValue());
    switch (glyphKind)
    {
        case GlyphKind::Width:
            return juce::String (juce::roundToInt (val * 100.0f)) + "%";
        case GlyphKind::MonoCut:
            return juce::String (juce::roundToInt (val)) + " Hz";
        case GlyphKind::Pan:
        {
            int pct = juce::roundToInt (val * 50.0f);
            if (pct == 0) return "C";
            return (pct < 0 ? "L" : "R") + juce::String (std::abs (pct));
        }
        default:
            return juce::String (val, 2);
    }
}

void BloomImagerKnob::drawGlyph (juce::Graphics& g, float cx, float cy, float norm, juce::Colour col) const
{
    juce::Graphics::ScopedSaveState ss (g);

    switch (glyphKind)
    {
        case GlyphKind::Width:
        {
            float spread = juce::jmap (norm, 0.0f, 1.0f, 2.0f, 12.5f);
            g.setColour (col.withAlpha (0.22f));
            g.drawLine (cx, cy - 11.0f, cx, cy + 11.0f, 0.75f);

            g.setColour (col.withAlpha (0.14f));
            g.fillEllipse (cx - spread, cy - 9.0f, spread * 2.0f, 18.0f);
            g.setColour (col);
            g.drawEllipse (cx - spread, cy - 9.0f, spread * 2.0f, 18.0f, 1.05f);

            g.fillEllipse (cx - spread - 1.3f, cy - 1.3f, 2.6f, 2.6f);
            g.fillEllipse (cx + spread - 1.3f, cy - 1.3f, 2.6f, 2.6f);
            break;
        }

        case GlyphKind::MonoCut:
        {
            float pinch = juce::jmap (norm, 0.0f, 1.0f, 0.0f, 7.0f);
            g.setColour (col.withAlpha (0.22f));
            g.drawLine (cx - 12.0f, cy, cx + 12.0f, cy, 0.75f);

            juce::Path funnel;
            funnel.startNewSubPath (cx - 10.5f + pinch * 0.6f, cy + 9.0f);
            funnel.quadraticTo (cx - 9.0f, cy, cx - 10.5f, cy - 9.0f);
            funnel.lineTo (cx + 10.5f, cy - 9.0f);
            funnel.quadraticTo (cx + 9.0f, cy, cx + 10.5f - pinch * 0.6f, cy + 9.0f);
            funnel.closeSubPath();

            g.setColour (col.withAlpha (0.14f));
            g.fillPath (funnel);
            g.setColour (col);
            g.strokePath (funnel, juce::PathStrokeType (1.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.fillEllipse (cx - 1.5f, cy + 4.5f, 3.0f, 3.0f);
            break;
        }

        case GlyphKind::Pan:
        {
            float angle = juce::jmap (norm, 0.0f, 1.0f, -0.85f, 0.85f);
            g.setColour (col.withAlpha (0.22f));
            g.drawLine (cx - 12.0f, cy, cx + 12.0f, cy, 0.75f);

            float tipX = cx + std::sin (angle) * 10.5f;
            float tipY = cy - std::cos (angle) * 10.5f;
            g.setColour (col);
            g.drawLine (cx, cy + 4.0f, tipX, tipY, 1.15f);
            g.fillEllipse (tipX - 1.6f, tipY - 1.6f, 3.2f, 3.2f);
            g.drawEllipse (cx - 3.0f, cy + 1.0f, 6.0f, 6.0f, 0.9f);
            break;
        }
    }
}

void BloomImagerKnob::paint (juce::Graphics& g)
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

    // 2. Bold Active Sweep Arc (bipolar from center for Pan, no endpoint dot)
    if (glyphKind == GlyphKind::Pan)
    {
        float a0 = std::min (0.0f, valAngle);
        float a1 = std::max (0.0f, valAngle);
        if (a1 - a0 > 0.02f)
        {
            juce::Path valArc;
            valArc.addCentredArc (cx, cy, radius, radius, 0.0f, a0, a1, true);
            g.setColour (hovered ? PaperTheme::C::inkBlack : juce::Colour (0xff22393e));
            g.strokePath (valArc, juce::PathStrokeType (3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
    }
    else if (norm > 0.005f)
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
// PolarGoniometerComponent — Polar Level Radar Fan on #88c8b6
// =============================================================================
PolarGoniometerComponent::PolarGoniometerComponent()
{
    envBins.fill (0.0f);
    peakBins.fill (0.0f);
}

void PolarGoniometerComponent::updateData (const ModuleMeters& meters, float correlation, bool held)
{
    correlationVal = correlation;
    isHeld = held;

    if (! held)
    {
        std::array<float, numAngleBins> frameBins {};
        int writeIdx = meters.stereoWriteIndex.load (std::memory_order_relaxed);
        const int numSamples = 512;

        float maxAmp = 0.12f;
        for (int i = 0; i < numSamples; ++i)
        {
            int idx = (writeIdx - 1 - i + ModuleMeters::stereoBufferSize) % ModuleMeters::stereoBufferSize;
            float l = meters.stereoBufferL[static_cast<size_t> (idx)];
            float r = meters.stereoBufferR[static_cast<size_t> (idx)];
            float mid  = (l + r) * 0.7071f;
            float side = (l - r) * 0.7071f;
            float amp = std::sqrt (mid * mid + side * side);
            maxAmp = std::max (maxAmp, amp);
        }

        for (int i = 0; i < numSamples; ++i)
        {
            int idx = (writeIdx - 1 - i + ModuleMeters::stereoBufferSize) % ModuleMeters::stereoBufferSize;
            float l = meters.stereoBufferL[static_cast<size_t> (idx)];
            float r = meters.stereoBufferR[static_cast<size_t> (idx)];

            float mid  = (l + r) * 0.7071f;
            float side = (l - r) * 0.7071f;
            float amp  = juce::jlimit (0.0f, 1.0f, std::sqrt (mid * mid + side * side) / maxAmp);

            // Angle in [-pi/2 .. +pi/2]: 0 = pure Mono (M), -pi/4 = +L, +pi/4 = +R, +-pi/2 = pure Side
            float angle = std::atan2 (side, std::abs (mid) + 1e-5f);
            float u = (angle + juce::MathConstants<float>::halfPi) / juce::MathConstants<float>::pi;
            int bin = juce::jlimit (0, numAngleBins - 1, static_cast<int> (u * static_cast<float> (numAngleBins - 1)));
            frameBins[static_cast<size_t> (bin)] = std::max (frameBins[static_cast<size_t> (bin)], amp);

            if (i < numDots)
            {
                float age = 1.0f - (static_cast<float> (i) / static_cast<float> (numDots));
                // Polar Sample dot (upper semicircle)
                polarDots[static_cast<size_t> (i)] = { std::sin (angle) * amp, std::cos (angle) * amp, age };
                // Lissajous dot (45-deg rotated Mid/Side)
                lissDots[static_cast<size_t> (i)]  = { juce::jlimit (-1.0f, 1.0f, side / maxAmp),
                                                       juce::jlimit (-1.0f, 1.0f, mid / maxAmp), age };
            }
        }

        // Spatial 3-tap smoothing + temporal ballistics
        for (int b = 0; b < numAngleBins; ++b)
        {
            float p = frameBins[static_cast<size_t> (std::max (0, b - 1))];
            float c = frameBins[static_cast<size_t> (b)];
            float n = frameBins[static_cast<size_t> (std::min (numAngleBins - 1, b + 1))];
            float smoothFrame = 0.25f * p + 0.50f * c + 0.25f * n;

            if (smoothFrame > envBins[static_cast<size_t> (b)])
                envBins[static_cast<size_t> (b)] = 0.45f * envBins[static_cast<size_t> (b)] + 0.55f * smoothFrame;
            else
                envBins[static_cast<size_t> (b)] = 0.80f * envBins[static_cast<size_t> (b)] + 0.20f * smoothFrame;

            if (envBins[static_cast<size_t> (b)] > peakBins[static_cast<size_t> (b)])
                peakBins[static_cast<size_t> (b)] = envBins[static_cast<size_t> (b)];
            else
                peakBins[static_cast<size_t> (b)] *= 0.965f;
        }
    }

    repaint();
}

void PolarGoniometerComponent::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (6.0f);
    if (bounds.getWidth() < 40.0f || bounds.getHeight() < 40.0f)
        return;

    juce::Colour traceCol = (correlationVal > 0.15f) ? juce::Colour (0xff226b4a)
                          : (correlationVal >= 0.0f) ? juce::Colour (0xff9a6715)
                                                     : juce::Colour (0xff9b2626);

    if (viewMode == ViewMode::Lissajous)
    {
        float cx = bounds.getCentreX();
        float cy = bounds.getCentreY();
        float maxR = std::min (bounds.getWidth(), bounds.getHeight()) * 0.44f;
        if (maxR < 20.0f) return;

        // 45-degree rotated diamond (Ozone Lissajous style)
        juce::Path diamond;
        diamond.startNewSubPath (cx, cy - maxR);
        diamond.lineTo (cx + maxR, cy);
        diamond.lineTo (cx, cy + maxR);
        diamond.lineTo (cx - maxR, cy);
        diamond.closeSubPath();
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.20f));
        g.strokePath (diamond, juce::PathStrokeType (1.15f));

        // Central M and S crosshairs
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.14f));
        g.drawLine (cx - maxR, cy, cx + maxR, cy, 0.9f);
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.26f));
        g.drawLine (cx, cy - maxR, cx, cy + maxR, 1.2f);

        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (10.5f, true));
        g.drawText ("M", juce::Rectangle<float> (cx - 10.0f, cy - maxR - 15.0f, 20.0f, 14.0f), juce::Justification::centred, false);
        g.drawText ("L", juce::Rectangle<float> (cx - maxR * 0.62f - 14.0f, cy - maxR * 0.62f - 8.0f, 14.0f, 14.0f), juce::Justification::centred, false);
        g.drawText ("R", juce::Rectangle<float> (cx + maxR * 0.62f, cy - maxR * 0.62f - 8.0f, 14.0f, 14.0f), juce::Justification::centred, false);

        for (const auto& pt : lissDots)
        {
            float px = cx + pt.x * maxR * 0.92f;
            float py = cy - pt.y * maxR * 0.92f;
            g.setColour (traceCol.withAlpha (0.08f + 0.52f * pt.alpha * pt.alpha));
            g.fillEllipse (px - 1.35f, py - 1.35f, 2.7f, 2.7f);
        }

        if (isHeld)
        {
            g.setColour (PaperTheme::C::inkMuted);
            g.setFont (PaperTheme::C::font (9.0f, true));
            g.drawText ("HELD", juce::Rectangle<float> (cx - 20.0f, cy + maxR + 2.0f, 40.0f, 12.0f), juce::Justification::centred, false);
        }
        return;
    }

    float cx = bounds.getCentreX();
    float cy = bounds.getBottom() - 18.0f;
    float maxR = std::min (bounds.getWidth() * 0.46f, bounds.getHeight() - 36.0f);
    if (maxR < 20.0f)
        return;

    // Semi-circular Radar Rings (180 deg)
    for (float scale : { 1.0f, 0.66f, 0.33f })
    {
        juce::Path arc;
        arc.addCentredArc (cx, cy, maxR * scale, maxR * scale, 0.0f,
                           -juce::MathConstants<float>::halfPi, juce::MathConstants<float>::halfPi, true);
        g.setColour (PaperTheme::C::inkBlack.withAlpha (scale == 1.0f ? 0.20f : 0.10f));
        g.strokePath (arc, juce::PathStrokeType (scale == 1.0f ? 1.15f : 0.85f));
    }

    // Baseline S axis & Central M mono guide
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.18f));
    g.drawLine (cx - maxR, cy, cx + maxR, cy, 1.0f);
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.28f));
    g.drawLine (cx, cy, cx, cy - maxR, 1.3f);

    // 45-degree +L / +R safe boundary guides
    float diagSpan = maxR * 0.7071f;
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.14f));
    g.drawLine (cx, cy, cx - diagSpan, cy - diagSpan, 1.0f);
    g.drawLine (cx, cy, cx + diagSpan, cy - diagSpan, 1.0f);

    // Labels
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (10.5f, true));
    g.drawText ("M",  juce::Rectangle<float> (cx - 10.0f, cy - maxR - 16.0f, 20.0f, 14.0f), juce::Justification::centred, false);
    g.drawText ("+L", juce::Rectangle<float> (cx - diagSpan - 22.0f, cy - diagSpan - 12.0f, 22.0f, 14.0f), juce::Justification::centred, false);
    g.drawText ("+R", juce::Rectangle<float> (cx + diagSpan + 2.0f, cy - diagSpan - 12.0f, 22.0f, 14.0f), juce::Justification::centred, false);
    g.drawText ("-S", juce::Rectangle<float> (cx - maxR - 18.0f, cy - 7.0f, 16.0f, 14.0f), juce::Justification::centredRight, false);
    g.drawText ("+S", juce::Rectangle<float> (cx + maxR + 2.0f, cy - 7.0f, 16.0f, 14.0f), juce::Justification::centredLeft, false);

    if (viewMode == ViewMode::PolarSample)
    {
        for (const auto& pt : polarDots)
        {
            float px = cx + pt.x * maxR;
            float py = cy - pt.y * maxR;
            g.setColour (traceCol.withAlpha (0.10f + 0.58f * pt.alpha * pt.alpha));
            g.fillEllipse (px - 1.35f, py - 1.35f, 2.7f, 2.7f);
        }
    }
    else
    {
        juce::Path envPath, peakPath;
        envPath.startNewSubPath (cx, cy);
        for (int b = 0; b < numAngleBins; ++b)
        {
            float u = static_cast<float> (b) / static_cast<float> (numAngleBins - 1);
            float angle = -juce::MathConstants<float>::halfPi + u * juce::MathConstants<float>::pi;
            float rEnv  = juce::jlimit (0.04f, 1.0f, envBins[static_cast<size_t> (b)]) * maxR;
            float rPeak = juce::jlimit (0.04f, 1.0f, peakBins[static_cast<size_t> (b)]) * maxR;

            float px = cx + std::sin (angle) * rEnv;
            float py = cy - std::cos (angle) * rEnv;
            envPath.lineTo (px, py);

            float pkx = cx + std::sin (angle) * rPeak;
            float pky = cy - std::cos (angle) * rPeak;
            if (b == 0) peakPath.startNewSubPath (pkx, pky);
            else        peakPath.lineTo (pkx, pky);
        }
        envPath.closeSubPath();

        g.setColour (traceCol.withAlpha (0.28f));
        g.fillPath (envPath);
        g.setColour (traceCol.withAlpha (0.85f));
        g.strokePath (envPath, juce::PathStrokeType (1.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.35f));
        g.strokePath (peakPath, juce::PathStrokeType (1.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    if (isHeld)
    {
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (9.0f, true));
        g.drawText ("HELD", juce::Rectangle<float> (cx - 20.0f, cy + 3.0f, 40.0f, 12.0f), juce::Justification::centred, false);
    }
}

void StereoImagerView::ModeIconButton::paintButton (juce::Graphics& g, bool isMouseOver, bool /*isButtonDown*/)
{
    auto r = getLocalBounds().toFloat().reduced (3.0f);
    bool on = getToggleState();
    juce::Colour col = on ? PaperTheme::C::inkBlack : PaperTheme::C::inkMuted.withAlpha (isMouseOver ? 0.9f : 0.65f);

    if (on)
    {
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.10f));
        g.fillRoundedRectangle (getLocalBounds().toFloat().reduced (1.0f), 4.0f);
    }

    float cx = r.getCentreX();
    float cy = r.getBottom() - 3.0f;
    float rad = std::min (r.getWidth() * 0.44f, r.getHeight() - 5.0f);

    g.setColour (col);
    if (mode == PolarGoniometerComponent::ViewMode::Lissajous)
    {
        float dcy = r.getCentreY();
        float dr = std::min (r.getWidth(), r.getHeight()) * 0.38f;
        juce::Path d;
        d.startNewSubPath (cx, dcy - dr);
        d.lineTo (cx + dr, dcy);
        d.lineTo (cx, dcy + dr);
        d.lineTo (cx - dr, dcy);
        d.closeSubPath();
        g.strokePath (d, juce::PathStrokeType (1.25f));
        g.drawLine (cx, dcy - dr * 0.5f, cx, dcy + dr * 0.5f, 1.0f);
    }
    else
    {
        juce::Path arc;
        arc.addCentredArc (cx, cy, rad, rad, 0.0f, -juce::MathConstants<float>::halfPi, juce::MathConstants<float>::halfPi, true);
        arc.closeSubPath();
        g.strokePath (arc, juce::PathStrokeType (1.2f));
        if (mode == PolarGoniometerComponent::ViewMode::PolarLevel)
        {
            g.drawLine (cx, cy, cx - rad * 0.45f, cy - rad * 0.65f, 1.0f);
            g.drawLine (cx, cy, cx, cy - rad * 0.85f, 1.0f);
            g.drawLine (cx, cy, cx + rad * 0.45f, cy - rad * 0.65f, 1.0f);
        }
        else
        {
            g.fillEllipse (cx - 1.2f, cy - rad * 0.65f, 2.4f, 2.4f);
            g.fillEllipse (cx - 3.5f, cy - rad * 0.40f, 2.0f, 2.0f);
            g.fillEllipse (cx + 1.8f, cy - rad * 0.45f, 2.0f, 2.0f);
        }
    }
}

// =============================================================================
// StereoImagerView — Borderless Top Stage + 3 Spacious Bloom Knobs
// =============================================================================
StereoImagerView::StereoImagerView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef)
    : meters (metersRef)
{
    addAndMakeVisible (goniometer);

    auto setModeBtn = [&] (ModeIconButton& b, PolarGoniometerComponent::ViewMode m)
    {
        b.setRadioGroupId (7701);
        b.onClick = [this, m] { goniometer.setViewMode (m); };
        addAndMakeVisible (b);
    };
    setModeBtn (polarLevelBtn,  PolarGoniometerComponent::ViewMode::PolarLevel);
    setModeBtn (polarSampleBtn, PolarGoniometerComponent::ViewMode::PolarSample);
    setModeBtn (lissajousBtn,   PolarGoniometerComponent::ViewMode::Lissajous);
    polarSampleBtn.setToggleState (true, juce::dontSendNotification);

    auto unbypassImg = [&apvts]
    {
        if (auto* bp = apvts.getParameter ("img_bypass"))
            if (bp->getValue() > 0.5f) bp->setValueNotifyingHost (0.0f);
    };

    widthKnob.setDoubleClickReturnValue (true, 1.0);
    widthKnob.onDragStart = unbypassImg;
    addAndMakeVisible (widthKnob);
    widthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "img_width", widthKnob);

    monoMakerKnob.setDoubleClickReturnValue (true, 120.0);
    monoMakerKnob.onDragStart = unbypassImg;
    addAndMakeVisible (monoMakerKnob);
    monoMakerAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "img_monomaker", monoMakerKnob);

    panKnob.setDoubleClickReturnValue (true, 0.0);
    panKnob.onDragStart = unbypassImg;
    addAndMakeVisible (panKnob);
    panAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "img_pan", panKnob);

    startTimerHz (30);
}

StereoImagerView::~StereoImagerView()
{
    stopTimer();
}

void StereoImagerView::timerCallback()
{
    uint64_t ctr = meters.audioActivityCounter.load (std::memory_order_relaxed);
    if (ctr != lastAudioCounter)
    {
        lastAudioCounter = ctr;
        idleFrames = 0;
        isHeld = false;
        hasValidFrame = true;
        currentCorrelation = meters.stereoCorrelation.load (std::memory_order_relaxed);
        currentEffWidth = meters.imgEffectiveWidth.load (std::memory_order_relaxed);
        currentSafeWidthActive = meters.imgSafeWidthActive.load (std::memory_order_relaxed);
    }
    else if (hasValidFrame)
    {
        if (++idleFrames > 4)
            isHeld = true;
    }

    currentMonoMakerEnabled = meters.imgMonoMakerEnabled.load (std::memory_order_relaxed);
    currentMonoMakerFreq = meters.imgMonoMakerFreq.load (std::memory_order_relaxed);
    currentMonoMakerSlope = meters.imgMonoMakerSlope.load (std::memory_order_relaxed);

    goniometer.updateData (meters, currentCorrelation, isHeld);
    repaint();
}

void StereoImagerView::paint (juce::Graphics& g)
{
    if (topStageArea.isEmpty())
        return;

    // Quiet, compact readouts flanking the centered Polar Visualizer
    float corr = juce::jlimit (-1.0f, 1.0f, currentCorrelation);
    juce::Colour statusCol = (corr > 0.15f) ? juce::Colour (0xff226b4a)
                           : (corr >= 0.0f) ? juce::Colour (0xff9a6715)
                                            : juce::Colour (0xff9b2626);

    g.setColour (statusCol);
    g.setFont (PaperTheme::C::font (11.5f, true));
    g.drawText ("CORR " + juce::String (corr >= 0.0f ? "+" : "") + juce::String (corr, 2),
                juce::Rectangle<float> (topStageArea.getX() + 6.0f, topStageArea.getY() + 34.0f, 120.0f, 16.0f),
                juce::Justification::centredLeft, false);

    juce::String mmText = currentMonoMakerEnabled
        ? (juce::String (juce::roundToInt (currentMonoMakerFreq)) + " Hz · " + (currentMonoMakerSlope >= 1 ? "24 dB/oct" : "12 dB/oct"))
        : "OFF";
    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (PaperTheme::C::font (11.5f, true));
    g.drawText ("EFF. WIDTH " + juce::String (juce::roundToInt (currentEffWidth * 100.0f)) + "%",
                juce::Rectangle<float> (topStageArea.getRight() - 170.0f, topStageArea.getY() + 4.0f, 164.0f, 16.0f),
                juce::Justification::centredRight, false);
    g.setColour (currentSafeWidthActive ? juce::Colour (0xff9a6715) : PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (10.5f, currentSafeWidthActive));
    g.drawText (currentSafeWidthActive ? "SAFE WIDTH ACTIVE" : ("MONO MAKER: " + mmText),
                juce::Rectangle<float> (topStageArea.getRight() - 190.0f, topStageArea.getY() + 20.0f, 184.0f, 14.0f),
                juce::Justification::centredRight, false);
}

void StereoImagerView::resized()
{
    auto bounds = getLocalBounds().reduced (18, 6);

    // 1. Top ~54%: Centered Polar Level Radar Fan
    int topH = juce::jlimit (170, 310, static_cast<int> (bounds.getHeight() * 0.54f));
    topStageArea = bounds.removeFromTop (topH).toFloat();

    int goniW = juce::jlimit (260, 480, static_cast<int> (topStageArea.getWidth() * 0.55f));
    goniometer.setBounds (static_cast<int> (topStageArea.getCentreX()) - goniW / 2,
                          static_cast<int> (topStageArea.getY()),
                          goniW,
                          static_cast<int> (topStageArea.getHeight()));

    int bx = static_cast<int> (topStageArea.getX()) + 4;
    int by = static_cast<int> (topStageArea.getY()) + 2;
    polarLevelBtn.setBounds  (bx,      by, 28, 22);
    polarSampleBtn.setBounds (bx + 30, by, 28, 22);
    lissajousBtn.setBounds   (bx + 60, by, 28, 22);

    bounds.removeFromTop (12);

    // 2. Bottom ~46%: 3 Centered Spacious Bloom Knobs (WIDTH, MONO CUT, PAN)
    int knobRowW = std::min (bounds.getWidth() - 40, 620);
    auto knobRow = bounds.withSizeKeepingCentre (knobRowW, bounds.getHeight());
    int colW = knobRow.getWidth() / 3;

    widthKnob.setBounds     (knobRow.getX(),            knobRow.getY(), colW, knobRow.getHeight());
    monoMakerKnob.setBounds (knobRow.getX() + colW,     knobRow.getY(), colW, knobRow.getHeight());
    panKnob.setBounds       (knobRow.getX() + colW * 2, knobRow.getY(), colW, knobRow.getHeight());
}
