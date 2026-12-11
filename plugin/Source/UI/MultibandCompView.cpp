#include "MultibandCompView.h"
#include <algorithm>
#include <cmath>

namespace
{
    juce::String formatFreqCompact (float freq)
    {
        if (freq >= 1000.0f)
        {
            float k = freq / 1000.0f;
            juce::String s = (k >= 10.0f) ? juce::String (juce::roundToInt (k))
                                          : juce::String (k, 1);
            if (s.endsWith (".0"))
                s = s.dropLastCharacters (2);
            return s + "k";
        }
        return juce::String (juce::roundToInt (freq));
    }

    juce::String formatFreqWithUnit (float freq)
    {
        return formatFreqCompact (freq) + " Hz";
    }
}

// =============================================================================
// BloomDynamicsKnob — Open Bloom Arc + Interactive Vector Glyph + External Label
// =============================================================================
BloomDynamicsKnob::BloomDynamicsKnob (GlyphKind kind, const juce::String& labelText)
    : glyphKind (kind), paramLabel (labelText)
{
    setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    setRotaryParameters (-juce::MathConstants<float>::pi * 0.75f,
                         juce::MathConstants<float>::pi * 0.75f,
                         true);
}

juce::String BloomDynamicsKnob::formatValueText() const
{
    float val = static_cast<float> (getValue());
    switch (glyphKind)
    {
        case GlyphKind::Threshold:
            return juce::String (val, 1) + " dB";
        case GlyphKind::Ratio:
            return juce::String (val, 1) + ":1";
        case GlyphKind::MakeupGain:
            return (val >= 0.0f ? "+" : "") + juce::String (val, 1) + " dB";
        case GlyphKind::Attack:
        case GlyphKind::Release:
            return juce::String (juce::roundToInt (val)) + " ms";
        default:
            return juce::String (val, 1);
    }
}

void BloomDynamicsKnob::drawGlyph (juce::Graphics& g, float cx, float cy, float norm, juce::Colour col) const
{
    juce::Graphics::ScopedSaveState ss (g);

    switch (glyphKind)
    {
        case GlyphKind::Threshold:
        {
            // Smooth audio crest + descending dashed ceiling line clamping the peak
            float ceilY = juce::jmap (norm, 0.0f, 1.0f, cy + 4.5f, cy - 8.5f);
            float baseY = cy + 8.5f;
            float peakY = cy - 9.5f;
            float clampedPeakY = std::max (peakY, ceilY);

            juce::Path waveFill;
            waveFill.startNewSubPath (cx - 13.0f, baseY);
            waveFill.quadraticTo (cx - 7.5f, baseY, cx - 5.0f, cy + 1.0f);
            waveFill.quadraticTo (cx - 2.5f, clampedPeakY, cx, clampedPeakY);
            waveFill.quadraticTo (cx + 2.5f, clampedPeakY, cx + 5.0f, cy + 1.0f);
            waveFill.quadraticTo (cx + 7.5f, baseY, cx + 13.0f, baseY);
            waveFill.closeSubPath();

            g.setColour (col.withAlpha (0.14f));
            g.fillPath (waveFill);

            juce::Path waveStroke;
            waveStroke.startNewSubPath (cx - 13.0f, baseY);
            waveStroke.quadraticTo (cx - 7.5f, baseY, cx - 5.0f, cy + 1.0f);
            waveStroke.quadraticTo (cx - 2.5f, clampedPeakY, cx, clampedPeakY);
            waveStroke.quadraticTo (cx + 2.5f, clampedPeakY, cx + 5.0f, cy + 1.0f);
            waveStroke.quadraticTo (cx + 7.5f, baseY, cx + 13.0f, baseY);
            g.setColour (col);
            g.strokePath (waveStroke, juce::PathStrokeType (1.05f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            float dashLengths[2] = { 2.6f, 2.2f };
            g.setColour (col.withAlpha (0.88f));
            g.drawDashedLine (juce::Line<float> (cx - 14.0f, ceilY, cx + 14.0f, ceilY),
                              dashLengths, 2, 0.95f);
            g.fillEllipse (cx - 1.4f, ceilY - 1.4f, 2.8f, 2.8f);
            break;
        }

        case GlyphKind::Ratio:
        {
            float bendY = juce::jmap (norm, 0.0f, 1.0f, cy - 9.0f, cy + 0.5f);
            float kneeX = cx - 1.5f;

            // Subtle baseline floor
            g.setColour (col.withAlpha (0.20f));
            g.drawLine (cx - 12.0f, cy + 9.0f, cx + 12.0f, cy + 9.0f, 0.75f);

            juce::Path fillPath;
            fillPath.startNewSubPath (cx - 11.5f, cy + 9.0f);
            fillPath.lineTo (kneeX - 1.8f, cy + 1.8f);
            fillPath.quadraticTo (kneeX, cy, kneeX + 2.2f, (cy + bendY) * 0.5f - (bendY - cy) * 0.3f);
            fillPath.lineTo (cx + 11.5f, bendY);
            fillPath.lineTo (cx + 11.5f, cy + 9.0f);
            fillPath.closeSubPath();

            g.setColour (col.withAlpha (0.14f));
            g.fillPath (fillPath);

            juce::Path strokePath;
            strokePath.startNewSubPath (cx - 11.5f, cy + 9.0f);
            strokePath.lineTo (kneeX - 1.6f, cy + 1.6f);
            strokePath.quadraticTo (kneeX, cy, kneeX + 2.0f, cy + (bendY - cy) * 0.16f);
            strokePath.lineTo (cx + 11.5f, bendY);
            g.setColour (col);
            g.strokePath (strokePath, juce::PathStrokeType (1.1f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.fillEllipse (kneeX - 1.45f, cy - 1.45f, 2.9f, 2.9f);
            break;
        }

        case GlyphKind::MakeupGain:
        {
            float spread = juce::jmap (norm, 0.0f, 1.0f, 0.4f, 6.2f);
            float outerScale = juce::jmap (norm, 0.0f, 1.0f, 0.72f, 1.14f);
            float outerAlpha = juce::jmap (norm, 0.0f, 1.0f, 0.34f, 0.90f);
            float coreScale  = juce::jmap (norm, 0.0f, 1.0f, 0.72f, 1.24f);
            g.addTransform (juce::AffineTransform::rotation (-0.38f, cx, cy));

            float x1 = cx - 2.2f - spread * 0.45f;
            float rx1 = 6.2f * (0.85f + 0.20f * norm);
            float ry1 = 9.5f * (0.85f + 0.20f * norm);
            g.setColour (col.withAlpha (0.13f + 0.12f * norm));
            g.fillEllipse (x1 - rx1, cy - ry1, rx1 * 2.0f, ry1 * 2.0f);
            g.setColour (col);
            g.drawEllipse (x1 - rx1, cy - ry1, rx1 * 2.0f, ry1 * 2.0f, 0.95f);

            float x2 = cx + spread * 0.65f;
            float rx2 = 8.6f * outerScale;
            float ry2 = 12.2f * outerScale;
            g.setColour (col.withAlpha (outerAlpha));
            g.drawEllipse (x2 - rx2, cy - ry2, rx2 * 2.0f, ry2 * 2.0f, 0.85f);

            float x3 = cx + 1.8f + spread * 1.15f;
            float rx3 = 3.0f * coreScale;
            float ry3 = 4.7f * coreScale;
            g.setColour (col);
            g.fillEllipse (x3 - rx3, cy - ry3, rx3 * 2.0f, ry3 * 2.0f);
            break;
        }

        case GlyphKind::Attack:
        {
            float peakX = juce::jmap (norm, 0.0f, 1.0f, cx - 7.5f, cx + 2.0f);
            juce::Path fillPath;
            fillPath.startNewSubPath (cx - 13.0f, cy + 7.5f);
            fillPath.lineTo (peakX, cy - 9.0f);
            fillPath.quadraticTo ((peakX + cx + 13.0f) * 0.46f, cy + 1.5f, cx + 13.0f, cy + 4.0f);
            fillPath.lineTo (cx + 13.0f, cy + 7.5f);
            fillPath.closeSubPath();

            g.setColour (col.withAlpha (0.14f));
            g.fillPath (fillPath);

            juce::Path strokePath;
            strokePath.startNewSubPath (cx - 13.0f, cy + 7.5f);
            strokePath.lineTo (peakX, cy - 9.0f);
            strokePath.quadraticTo ((peakX + cx + 13.0f) * 0.46f, cy + 1.5f, cx + 13.0f, cy + 4.0f);
            g.setColour (col);
            g.strokePath (strokePath, juce::PathStrokeType (1.05f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.fillEllipse (peakX - 1.45f, cy - 10.45f, 2.9f, 2.9f);
            break;
        }

        case GlyphKind::Release:
        {
            // Complementary envelope to Attack: fast rise to peak, exponential release tail stretching right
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

void BloomDynamicsKnob::paint (juce::Graphics& g)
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

    // 2. Active Value Sweep Arc (bold, crisp, no endpoint dot)
    if (glyphKind == GlyphKind::MakeupGain)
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

    // 3. Larger Crisp Vector Glyph Centered Inside Ring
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
// CrossoverSpectrumComponent — Interactive 3-Band Canvas + Selection + FFT + GR
// =============================================================================
CrossoverSpectrumComponent::CrossoverSpectrumComponent (juce::AudioProcessorValueTreeState& apvtsRef,
                                                        ModuleMeters& metersRef)
    : apvts (apvtsRef), meters (metersRef)
{
}

void CrossoverSpectrumComponent::setSelectedBand (int idx)
{
    int clamped = juce::jlimit (0, 2, idx);
    if (selectedBand != clamped)
    {
        selectedBand = clamped;
        repaint();
    }
}

juce::Rectangle<float> CrossoverSpectrumComponent::getPlotBounds() const
{
    auto b = getLocalBounds().toFloat();
    return juce::Rectangle<float> (b.getX() + 18.0f,
                                   b.getY() + 18.0f,
                                   std::max (10.0f, b.getWidth() - 36.0f),
                                   std::max (10.0f, b.getHeight() - 40.0f));
}

float CrossoverSpectrumComponent::freqToX (float freq, const juce::Rectangle<float>& bounds) const
{
    constexpr float minF = 20.0f;
    constexpr float maxF = 20000.0f;
    float norm = std::log10 (juce::jlimit (minF, maxF, freq) / minF) / std::log10 (maxF / minF);
    return bounds.getX() + norm * bounds.getWidth();
}

float CrossoverSpectrumComponent::xToFreq (float x, const juce::Rectangle<float>& bounds) const
{
    constexpr float minF = 20.0f;
    constexpr float maxF = 20000.0f;
    float norm = juce::jlimit (0.0f, 1.0f, (x - bounds.getX()) / std::max (1.0f, bounds.getWidth()));
    return minF * std::pow (maxF / minF, norm);
}

float CrossoverSpectrumComponent::threshToY (float threshDb, const juce::Rectangle<float>& bounds) const
{
    float norm = juce::jlimit (0.0f, 40.0f, -threshDb) / 40.0f;
    return bounds.getY() + 12.0f + norm * (bounds.getHeight() * 0.84f);
}

float CrossoverSpectrumComponent::yToThresh (float y, const juce::Rectangle<float>& bounds) const
{
    float norm = juce::jlimit (0.0f, 1.0f, (y - (bounds.getY() + 12.0f)) / std::max (1.0f, bounds.getHeight() * 0.84f));
    float raw = -norm * 40.0f;
    return std::round (raw * 2.0f) * 0.5f;
}

void CrossoverSpectrumComponent::beginGesture (const juce::String& paramId)
{
    if (auto* p = apvts.getParameter (paramId))
        p->beginChangeGesture();
}

void CrossoverSpectrumComponent::setParamNormalizedValue (const juce::String& paramId, float rawValue)
{
    if (auto* p = apvts.getParameter (paramId))
        p->setValueNotifyingHost (p->getNormalisableRange().convertTo0to1 (rawValue));
}

void CrossoverSpectrumComponent::endGesture (const juce::String& paramId)
{
    if (auto* p = apvts.getParameter (paramId))
        p->endChangeGesture();
}

void CrossoverSpectrumComponent::updateData (float lowMidFreq,
                                             float midHighFreq,
                                             const std::array<BandVisualState, 3>& bandStates,
                                             float phase)
{
    spectrumProcessor.processNextBlock (meters);
    xover1 = lowMidFreq;
    xover2 = midHighFreq;
    bands = bandStates;
    organicPhase = phase;
    repaint();
}

void CrossoverSpectrumComponent::paint (juce::Graphics& g)
{
    auto bounds = getPlotBounds();
    if (bounds.getWidth() < 20.0f || bounds.getHeight() < 20.0f)
        return;

    float split1X = freqToX (xover1, bounds);
    float split2X = freqToX (xover2, bounds);

    struct ZoneInfo { float sx; float ex; const char* title; };
    const ZoneInfo zones[3] = {
        { bounds.getX(), split1X, "LOW" },
        { split1X, split2X, "MID" },
        { split2X, bounds.getRight(), "HIGH" }
    };

    // 1. Soft Active Band Wash (borderless focus tint) & Muted Band Dimming
    for (int i = 0; i < 3; ++i)
    {
        float sx = zones[i].sx;
        float ex = zones[i].ex;
        float rw = std::max (0.0f, ex - sx);
        if (rw <= 2.0f) continue;

        if (i == selectedBand)
        {
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.045f));
            g.fillRect (sx, bounds.getY(), rw, bounds.getHeight());
        }
        else if (bands[static_cast<size_t> (i)].muted)
        {
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.025f));
            g.fillRect (sx, bounds.getY(), rw, bounds.getHeight());
        }
    }

    // 2. Borderless Logarithmic Frequency Grid
    const float minorFreqs[] = { 30.f, 40.f, 60.f, 70.f, 80.f, 90.f, 300.f, 400.f, 600.f, 700.f, 800.f, 900.f, 3000.f, 4000.f, 6000.f, 7000.f, 8000.f, 9000.f };
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.07f));
    for (float f : minorFreqs)
    {
        float x = freqToX (f, bounds);
        g.drawLine (x, bounds.getY(), x, bounds.getBottom(), 1.0f);
    }

    const float majorFreqs[] = { 20.f, 50.f, 100.f, 200.f, 500.f, 1000.f, 2000.f, 5000.f, 10000.f, 20000.f };
    const char* majorLabels[] = { "", "50", "100", "200", "500", "1k", "2k", "5k", "10k", "" };
    g.setFont (PaperTheme::C::font (11.5f, false));
    for (int i = 0; i < 10; ++i)
    {
        float x = freqToX (majorFreqs[i], bounds);
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.14f));
        g.drawLine (x, bounds.getY(), x, bounds.getBottom(), 1.0f);

        if (majorLabels[i][0] != '\0')
        {
            g.setColour (PaperTheme::C::inkMuted);
            g.drawText (majorLabels[i], juce::Rectangle<float> (x - 18.0f, bounds.getBottom() + 4.0f, 36.0f, 15.0f), juce::Justification::centred, false);
        }
    }

    // Ceiling & baseline hairlines
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.20f));
    g.drawLine (bounds.getX(), bounds.getY(), bounds.getRight(), bounds.getY(), 1.0f);
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.12f));
    g.drawLine (bounds.getX(), bounds.getBottom(), bounds.getRight(), bounds.getBottom(), 1.0f);

    // 3. Live Subtle FFT Curve
    const auto& spec = spectrumProcessor.getSpectrumData();
    if (! spec.empty())
    {
        juce::Path fftPath;
        const int numPts = static_cast<int> (spec.size());
        for (int i = 0; i < numPts; ++i)
        {
            float u = static_cast<float> (i) / static_cast<float> (numPts - 1);
            float x = bounds.getX() + u * bounds.getWidth();
            float y = bounds.getBottom() - juce::jlimit (0.0f, 1.0f, spec[static_cast<size_t> (i)]) * bounds.getHeight() * 0.85f;
            if (i == 0)
                fftPath.startNewSubPath (x, y);
            else
                fftPath.lineTo (x, y);
        }

        juce::Path fftFill (fftPath);
        fftFill.lineTo (bounds.getRight(), bounds.getBottom());
        fftFill.lineTo (bounds.getX(), bounds.getBottom());
        fftFill.closeSubPath();

        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.08f));
        g.fillPath (fftFill);

        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.22f));
        g.strokePath (fftPath, juce::PathStrokeType (1.25f));
    }

    // 4. Per-Band Translucent GR Curtain, Dashed Threshold Line & Status Header
    for (int i = 0; i < 3; ++i)
    {
        const auto& b = bands[static_cast<size_t> (i)];
        float sx = zones[i].sx;
        float ex = zones[i].ex;
        float rw = std::max (0.0f, ex - sx);
        bool isSel = (i == selectedBand);

        if (b.grDb > 0.05f && ! b.bypassed && ! b.muted && rw > 4.0f)
        {
            float dropPx = juce::jlimit (0.0f, 1.0f, b.grDb / 10.0f) * bounds.getHeight() * 0.56f;
            juce::Path curtain;
            curtain.startNewSubPath (sx, bounds.getY());
            constexpr int steps = 32;
            for (int s = 0; s <= steps; ++s)
            {
                float u = static_cast<float> (s) / static_cast<float> (steps);
                float px = sx + u * rw;
                float edgeFade = std::sin (u * juce::MathConstants<float>::pi);
                float wave = 1.0f + 0.14f * std::sin (u * 9.0f + organicPhase * 1.4f + static_cast<float> (i));
                float py = bounds.getY() + dropPx * (0.35f + 0.65f * edgeFade) * wave;
                curtain.lineTo (px, py);
            }
            curtain.lineTo (ex, bounds.getY());
            curtain.closeSubPath();

            g.setColour (PaperTheme::C::inkBlack.withAlpha (isSel ? 0.18f : 0.12f));
            g.fillPath (curtain);
        }

        // Draggable dashed Threshold hairline
        float ty = threshToY (b.threshDb, bounds);
        float dash[2] = { 4.0f, 4.0f };
        float threshAlpha = (b.muted || b.bypassed) ? 0.18f : (isSel ? 0.68f : 0.36f);
        g.setColour (PaperTheme::C::inkBlack.withAlpha (threshAlpha));
        g.drawDashedLine (juce::Line<float> (sx + 4.0f, ty, ex - 4.0f, ty), dash, 2, isSel ? 1.6f : 1.2f);

        // Zone summary floating near top center of region
        if (rw > 60.0f)
        {
            juce::String zoneText = juce::String (zones[i].title) + "  |  " + juce::String (b.threshDb, 1) + " dB";
            if (b.grDb > 0.1f && ! b.bypassed && ! b.muted)
                zoneText += "  (-" + juce::String (b.grDb, 1) + ")";

            if (b.soloed)   zoneText += "  [S]";
            if (b.muted)    zoneText += "  [M]";
            if (b.bypassed) zoneText += "  [BP]";

            g.setColour (b.muted ? PaperTheme::C::inkBlack.withAlpha (0.34f)
                                 : (isSel ? PaperTheme::C::inkBlack : PaperTheme::C::inkMuted));
            g.setFont (PaperTheme::C::font (12.0f, isSel));
            g.drawText (zoneText, juce::Rectangle<float> (sx + 4.0f, bounds.getY() + 8.0f, rw - 8.0f, 16.0f), juce::Justification::centred, true);
        }
    }

    // 5. Draggable Crossover Split Handles
    const float splitXs[2] = { split1X, split2X };
    const float splitFreqs[2] = { xover1, xover2 };
    for (int i = 0; i < 2; ++i)
    {
        float sx = splitXs[i];
        bool active = (draggingSplit == i || hoveredSplit == i);

        g.setColour (PaperTheme::C::inkBlack);
        g.drawLine (sx, bounds.getY(), sx, bounds.getBottom(), 1.8f);

        float cy = bounds.getCentreY();
        g.setColour (PaperTheme::C::inkBlack.withAlpha (active ? 0.32f : 0.18f));
        g.drawEllipse (sx - 11.5f, cy - 11.5f, 23.0f, 23.0f, 1.4f);

        g.setColour (active ? PaperTheme::C::inkBlack : PaperTheme::C::inkBorder);
        g.fillEllipse (sx - 7.0f, cy - 7.0f, 14.0f, 14.0f);

        g.setColour (PaperTheme::C::inkBlack);
        g.setFont (PaperTheme::C::font (11.5f, false));
        g.drawText (formatFreqWithUnit (splitFreqs[i]), juce::Rectangle<float> (sx - 36.0f, bounds.getY() - 16.0f, 72.0f, 15.0f), juce::Justification::centred, false);
    }
}

void CrossoverSpectrumComponent::mouseMove (const juce::MouseEvent& e)
{
    auto bounds = getPlotBounds();
    float mx = static_cast<float> (e.x);
    float x1 = freqToX (xover1, bounds);
    float x2 = freqToX (xover2, bounds);

    int nextHover = -1;
    if (std::abs (mx - x1) <= 13.0f) nextHover = 0;
    else if (std::abs (mx - x2) <= 13.0f) nextHover = 1;

    if (nextHover != hoveredSplit)
    {
        hoveredSplit = nextHover;
        repaint();
    }

    setMouseCursor (hoveredSplit != -1
                        ? juce::MouseCursor::LeftRightResizeCursor
                        : juce::MouseCursor::UpDownResizeCursor);
}

void CrossoverSpectrumComponent::mouseDown (const juce::MouseEvent& e)
{
    auto bounds = getPlotBounds();
    float mx = static_cast<float> (e.x);
    float my = static_cast<float> (e.y);
    float x1 = freqToX (xover1, bounds);
    float x2 = freqToX (xover2, bounds);

    if (std::abs (mx - x1) <= 13.0f)
    {
        draggingSplit = 0;
        beginGesture ("mb_crossover_lowmid");
        return;
    }
    if (std::abs (mx - x2) <= 13.0f)
    {
        draggingSplit = 1;
        beginGesture ("mb_crossover_midhigh");
        return;
    }

    int zoneIdx = (mx < x1) ? 0 : (mx < x2 ? 1 : 2);
    if (zoneIdx != selectedBand)
    {
        selectedBand = zoneIdx;
        if (onBandSelected)
            onBandSelected (zoneIdx);
    }

    draggingThresh = zoneIdx;
    const char* paramIds[3] = { "mb_low_thresh", "mb_mid_thresh", "mb_high_thresh" };
    beginGesture (paramIds[draggingThresh]);
    setParamNormalizedValue (paramIds[draggingThresh], yToThresh (my, bounds));
}

void CrossoverSpectrumComponent::mouseDrag (const juce::MouseEvent& e)
{
    auto bounds = getPlotBounds();
    float mx = static_cast<float> (e.x);
    float my = static_cast<float> (e.y);

    if (draggingSplit == 0)
    {
        float nextF = juce::jlimit (60.0f, std::min (1000.0f, xover2 * 0.72f), xToFreq (mx, bounds));
        setParamNormalizedValue ("mb_crossover_lowmid", nextF);
    }
    else if (draggingSplit == 1)
    {
        float nextF = juce::jlimit (std::max (1000.0f, xover1 * 1.4f), 14000.0f, xToFreq (mx, bounds));
        setParamNormalizedValue ("mb_crossover_midhigh", nextF);
    }
    else if (draggingThresh >= 0 && draggingThresh <= 2)
    {
        const char* paramIds[3] = { "mb_low_thresh", "mb_mid_thresh", "mb_high_thresh" };
        setParamNormalizedValue (paramIds[draggingThresh], yToThresh (my, bounds));
    }
}

void CrossoverSpectrumComponent::mouseUp (const juce::MouseEvent& e)
{
    juce::ignoreUnused (e);
    if (draggingSplit == 0) endGesture ("mb_crossover_lowmid");
    else if (draggingSplit == 1) endGesture ("mb_crossover_midhigh");
    else if (draggingThresh >= 0 && draggingThresh <= 2)
    {
        const char* paramIds[3] = { "mb_low_thresh", "mb_mid_thresh", "mb_high_thresh" };
        endGesture (paramIds[draggingThresh]);
    }
    draggingSplit = -1;
    draggingThresh = -1;
}

// =============================================================================
// MultibandCompView — Interactive 3-Band Canvas + Focused 5-Knob Bloom Stage
// =============================================================================
MultibandCompView::MultibandCompView (juce::AudioProcessorValueTreeState& apvts, ModuleMeters& metersRef)
    : state (apvts),
      meters (metersRef),
      spectrumVisualizer (apvts, metersRef)
{
    addAndMakeVisible (spectrumVisualizer);
    spectrumVisualizer.onBandSelected = [this] (int idx) { selectBand (idx); };

    auto setupUnderlineBtn = [this] (juce::TextButton& btn)
    {
        btn.setClickingTogglesState (true);
        btn.getProperties().set ("fontSize", 15.0f);
        btn.setColour (juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
        btn.setColour (juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
        btn.setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkBlack);
        btn.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
        addAndMakeVisible (btn);
    };

    setupUnderlineBtn (lowTabBtn);
    setupUnderlineBtn (midTabBtn);
    setupUnderlineBtn (highTabBtn);

    lowTabBtn.onClick  = [this] { selectBand (0); };
    midTabBtn.onClick  = [this] { selectBand (1); };
    highTabBtn.onClick = [this] { selectBand (2); };

    setupUnderlineBtn (soloBtn);
    setupUnderlineBtn (muteBtn);
    setupUnderlineBtn (bypassBtn);

    addAndMakeVisible (threshKnob);
    addAndMakeVisible (ratioKnob);
    addAndMakeVisible (attackKnob);
    addAndMakeVisible (releaseKnob);
    addAndMakeVisible (makeupKnob);

    selectBand (0);
    startTimerHz (30);
}

MultibandCompView::~MultibandCompView()
{
    stopTimer();
    sliderAttachments.clear();
    buttonAttachments.clear();
}

void MultibandCompView::selectBand (int bandIdx)
{
    activeBandIndex = juce::jlimit (0, 2, bandIdx);
    spectrumVisualizer.setSelectedBand (activeBandIndex);

    lowTabBtn.setToggleState  (activeBandIndex == 0, juce::dontSendNotification);
    midTabBtn.setToggleState  (activeBandIndex == 1, juce::dontSendNotification);
    highTabBtn.setToggleState (activeBandIndex == 2, juce::dontSendNotification);

    attachControlsForBand (activeBandIndex);

    const auto& activeBtn = (activeBandIndex == 0) ? lowTabBtn : (activeBandIndex == 1 ? midTabBtn : highTabBtn);
    if (activeBtn.getWidth() > 0)
        rangeLabelArea = juce::Rectangle<int> (activeBtn.getBounds().getCentreX() - 60,
                                               activeBtn.getBottom() + 4,
                                               120,
                                               16);

    timerCallback();
    repaint();
}

void MultibandCompView::attachControlsForBand (int bandIdx)
{
    sliderAttachments.clear();
    buttonAttachments.clear();

    const char* prefixes[3] = { "mb_low", "mb_mid", "mb_high" };
    juce::String prefix = prefixes[bandIdx];

    double defThresh  = (bandIdx == 0) ? -12.0 : (bandIdx == 1 ? -14.0 : -16.0);
    double defRatio   = (bandIdx == 0) ? 2.5   : (bandIdx == 1 ? 2.0   : 1.8);
    double defAttack  = (bandIdx == 0) ? 25.0  : (bandIdx == 1 ? 15.0  : 10.0);
    double defRelease = (bandIdx == 0) ? 180.0 : (bandIdx == 1 ? 120.0 : 80.0);

    threshKnob.setDoubleClickReturnValue  (true, defThresh);
    ratioKnob.setDoubleClickReturnValue   (true, defRatio);
    attackKnob.setDoubleClickReturnValue  (true, defAttack);
    releaseKnob.setDoubleClickReturnValue (true, defRelease);
    makeupKnob.setDoubleClickReturnValue  (true, 0.0);

    sliderAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (state, prefix + "_thresh",  threshKnob));
    sliderAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (state, prefix + "_ratio",   ratioKnob));
    sliderAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (state, prefix + "_attack",  attackKnob));
    sliderAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (state, prefix + "_release", releaseKnob));
    sliderAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (state, prefix + "_makeup",  makeupKnob));

    buttonAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (state, prefix + "_solo",   soloBtn));
    buttonAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (state, prefix + "_mute",   muteBtn));
    buttonAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (state, prefix + "_bypass", bypassBtn));
}

float MultibandCompView::readParam (const juce::String& paramId) const
{
    if (auto* p = state.getRawParameterValue (paramId))
        return p->load();
    return 0.0f;
}

void MultibandCompView::timerCallback()
{
    organicPhase += 0.08f;
    if (organicPhase > 628.318f)
        organicPhase -= 628.318f;

    float lowGr  = meters.compLowGR.load();
    float midGr  = meters.compMidGR.load();
    float highGr = meters.compHighGR.load();

    float f1 = readParam ("mb_crossover_lowmid");
    float f2 = readParam ("mb_crossover_midhigh");

    bool lowSolo  = readParam ("mb_low_solo")  > 0.5f;
    bool midSolo  = readParam ("mb_mid_solo")  > 0.5f;
    bool highSolo = readParam ("mb_high_solo") > 0.5f;
    bool anySolo  = lowSolo || midSolo || highSolo;

    bool lowMute  = (readParam ("mb_low_mute")  > 0.5f) || (anySolo && ! lowSolo);
    bool midMute  = (readParam ("mb_mid_mute")  > 0.5f) || (anySolo && ! midSolo);
    bool highMute = (readParam ("mb_high_mute") > 0.5f) || (anySolo && ! highSolo);

    bool lowByp  = readParam ("mb_low_bypass")  > 0.5f;
    bool midByp  = readParam ("mb_mid_bypass")  > 0.5f;
    bool highByp = readParam ("mb_high_bypass") > 0.5f;

    std::array<CrossoverSpectrumComponent::BandVisualState, 3> bandStates {{
        { readParam ("mb_low_thresh"),  lowGr,  lowSolo,  lowMute,  lowByp },
        { readParam ("mb_mid_thresh"),  midGr,  midSolo,  midMute,  midByp },
        { readParam ("mb_high_thresh"), highGr, highSolo, highMute, highByp }
    }};

    spectrumVisualizer.updateData (f1, f2, bandStates, organicPhase);

    activeGrDb = bandStates[static_cast<size_t> (activeBandIndex)].grDb;
    if (activeBandIndex == 0)
        activeRangeText = "20 - " + formatFreqWithUnit (f1);
    else if (activeBandIndex == 1)
        activeRangeText = formatFreqCompact (f1) + " - " + formatFreqWithUnit (f2);
    else
        activeRangeText = formatFreqCompact (f2) + " - 20k Hz";

    repaint (grMeterArea.expanded (24, 24));
    repaint (rangeLabelArea.expanded (20, 4));
}

void MultibandCompView::paint (juce::Graphics& g)
{
    // 1. Active Band Frequency Range centered directly below active band tab
    if (! rangeLabelArea.isEmpty())
    {
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (12.5f, false));
        g.drawText (activeRangeText,
                    rangeLabelArea.toFloat(),
                    juce::Justification::centred,
                    false);
    }

    // 2. Vertical Downward GR Meter on the Left-Hand Side
    if (grMeterArea.isEmpty())
        return;

    float railCx = static_cast<float> (grMeterArea.getCentreX());
    float topY   = static_cast<float> (grMeterArea.getY());
    float botY   = static_cast<float> (grMeterArea.getBottom());

    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (13.0f, true));
    g.drawText ("GR", juce::Rectangle<float> (railCx - 24.0f, topY - 2.0f, 48.0f, 16.0f), juce::Justification::centred, false);

    float trackTop = topY + 21.0f;
    float trackBot = botY - 22.0f;
    float trackH = std::max (28.0f, trackBot - trackTop);
    float barW = 6.0f;

    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.14f));
    g.fillRoundedRectangle (railCx - barW * 0.5f, trackTop, barW, trackH, 3.0f);

    float grNorm = juce::jlimit (0.0f, 1.0f, activeGrDb / 10.0f);
    if (grNorm > 0.005f)
    {
        g.setColour (PaperTheme::C::inkBlack);
        g.fillRoundedRectangle (railCx - barW * 0.5f, trackTop, barW, trackH * grNorm, 3.0f);
    }

    juce::String grText = (activeGrDb > 0.08f) ? ("-" + juce::String (activeGrDb, 1)) : "0.0";
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.88f));
    g.setFont (PaperTheme::C::font (12.5f, false));
    g.drawText (grText + " dB", juce::Rectangle<float> (railCx - 34.0f, botY - 17.0f, 68.0f, 17.0f), juce::Justification::centred, false);
}

void MultibandCompView::resized()
{
    auto bounds = getLocalBounds().reduced (14, 4);

    // 1. Top ~51%: Interactive 3-Band Crossover + Live Spectrum Canvas
    int topH = juce::jlimit (160, 300, static_cast<int> (bounds.getHeight() * 0.51f));
    spectrumVisualizer.setBounds (bounds.removeFromTop (topH));

    bounds.removeFromTop (8);

    // 2. Lower Stage:
    //    Left Side:  Vertical GR Meter
    //    Center Top: Horizontal LOW / MID / HIGH Tabs (+ frequency range)
    //    Center:     5 Bigger Bloom Knobs
    //    Right Side: Vertically stacked S / M / BP Toggles
    auto lower = bounds.reduced (12, 4);

    int sideColW  = 92;
    auto leftCol  = lower.removeFromLeft (sideColW);
    auto rightCol = lower.removeFromRight (sideColW);
    auto centerArea = lower.reduced (8, 0);

    const int btnH = 30;
    const int btnGap = 16;
    const int stackH = btnH * 3 + btnGap * 2;

    // Left Side: Vertical GR meter aligned symmetrically with S / M / BP stack
    int sideStartY = leftCol.getCentreY() - stackH / 2;
    grMeterArea = juce::Rectangle<int> (leftCol.getX(), sideStartY - 10, leftCol.getWidth(), stackH + 32);

    // Right Side: Vertically stacked S / M / BP
    int togBtnW = 60;
    int togX = rightCol.getCentreX() - togBtnW / 2;
    soloBtn.setBounds   (togX, sideStartY,                        togBtnW, btnH);
    muteBtn.setBounds   (togX, sideStartY + btnH + btnGap,        togBtnW, btnH);
    bypassBtn.setBounds (togX, sideStartY + (btnH + btnGap) * 2,  togBtnW, btnH);

    // Center Top: Horizontal LOW / MID / HIGH Tabs + Range centered below active tab
    auto bandBar = centerArea.removeFromTop (52);
    int tabW = 64;
    int tabGap = 28;
    int totalTabsW = tabW * 3 + tabGap * 2;
    int tabStartX = bandBar.getCentreX() - totalTabsW / 2;

    lowTabBtn.setBounds  (tabStartX,                       bandBar.getY(), tabW, 28);
    midTabBtn.setBounds  (tabStartX + tabW + tabGap,       bandBar.getY(), tabW, 28);
    highTabBtn.setBounds (tabStartX + (tabW + tabGap) * 2, bandBar.getY(), tabW, 28);

    const auto& activeBtn = (activeBandIndex == 0) ? lowTabBtn : (activeBandIndex == 1 ? midTabBtn : highTabBtn);
    rangeLabelArea = juce::Rectangle<int> (activeBtn.getBounds().getCentreX() - 65,
                                           activeBtn.getBottom() + 4,
                                           130,
                                           18);

    centerArea.removeFromTop (4);

    // Center Main: 5 Bigger Bloom Knobs centered symmetrically
    int knobRowW = std::min (centerArea.getWidth(), 820);
    auto knobRow = centerArea.withSizeKeepingCentre (knobRowW, centerArea.getHeight());
    int colW = knobRow.getWidth() / 5;

    threshKnob.setBounds  (knobRow.getX(),             knobRow.getY(), colW, knobRow.getHeight());
    ratioKnob.setBounds   (knobRow.getX() + colW,      knobRow.getY(), colW, knobRow.getHeight());
    attackKnob.setBounds  (knobRow.getX() + colW * 2,  knobRow.getY(), colW, knobRow.getHeight());
    releaseKnob.setBounds (knobRow.getX() + colW * 3,  knobRow.getY(), colW, knobRow.getHeight());
    makeupKnob.setBounds  (knobRow.getX() + colW * 4,  knobRow.getY(), colW, knobRow.getHeight());
}
