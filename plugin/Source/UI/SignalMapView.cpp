#include "SignalMapView.h"

SignalMapView::SignalMapView (ModuleMeters& metersRef) : meters (metersRef)
{
    closeButton.setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    closeButton.setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkBlack);
    closeButton.onClick = [this] { if (onClose) onClose(); };
    addAndMakeVisible (closeButton);
    startTimerHz (15);
}

SignalMapView::~SignalMapView()
{
    stopTimer();
}

void SignalMapView::timerCallback()
{
    const auto counter = meters.audioActivityCounter.load (std::memory_order_relaxed);
    if (counter == lastAudioCounter)
        return;

    lastAudioCounter = counter;
    for (int stage = 0; stage < ModuleMeters::kSignalMapStages; ++stage)
    {
        const auto& ring = meters.signalMapRings[static_cast<size_t> (stage)];
        const int write = meters.signalMapWriteIndices[static_cast<size_t> (stage)].load (std::memory_order_acquire);
        float peak = 0.0f;
        for (int i = 0; i < ModuleMeters::kSignalMapScopeSize; ++i)
        {
            const int read = (write + i) % ModuleMeters::kSignalMapScopeSize;
            const float sample = ring[static_cast<size_t> (read)];
            snapshots[static_cast<size_t> (stage)][static_cast<size_t> (i)] = sample;
            peak = std::max (peak, std::abs (sample));
        }
        peakValues[static_cast<size_t> (stage)] = peak;
    }
    repaint();
}

void SignalMapView::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    g.setColour (PaperTheme::C::paperBg.withAlpha (0.96f));
    g.fillRoundedRectangle (bounds, 8.0f);
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.22f));
    g.drawRoundedRectangle (bounds.reduced (0.5f), 8.0f, 1.0f);

    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (PaperTheme::C::font (15.0f, true));
    g.drawText ("SIGNAL MAP", bounds.reduced (22.0f, 14.0f).withHeight (20.0f), juce::Justification::centredLeft, false);
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (10.5f, false));
    g.drawText ("LIVE TIME-DOMAIN SNAPSHOT · POST-STAGE AUDIO", bounds.reduced (22.0f, 35.0f).withHeight (16.0f), juce::Justification::centredLeft, false);

    const juce::String names[] = { "INPUT", "PARAMETRIC EQ", "DYNAMICS", "EXCITER", "IMAGER", "LIMITER" };
    const juce::String subtitles[] = { "source waveform", "frequency response", "level response", "harmonic response", "stereo response", "true-peak response" };
    auto grid = bounds.reduced (22.0f, 62.0f);
    const float gap = 18.0f;
    const float nodeW = (grid.getWidth() - 2.0f * gap) / 3.0f;
    const float nodeH = (grid.getHeight() - gap) / 2.0f;
    for (int stage = 0; stage < ModuleMeters::kSignalMapStages; ++stage)
    {
        const int col = stage % 3;
        const int row = stage / 3;
        auto node = juce::Rectangle<float> (grid.getX() + col * (nodeW + gap), grid.getY() + row * (nodeH + gap), nodeW, nodeH);
        drawNode (g, node, stage == 0 ? -1 : stage - 1, stage, names[stage], subtitles[stage]);

        if (col < 2)
        {
            const float y = node.getCentreY();
            const float x0 = node.getRight() + 3.0f;
            const float x1 = x0 + gap - 6.0f;
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.35f));
            g.drawLine (x0, y, x1, y, 1.0f);
            g.drawLine (x1 - 4.0f, y - 3.0f, x1, y, 1.0f);
            g.drawLine (x1 - 4.0f, y + 3.0f, x1, y, 1.0f);
        }
        else if (stage == 2)
        {
            const float x = node.getCentreX();
            const float y0 = node.getBottom() + 3.0f;
            const float y1 = y0 + gap - 6.0f;
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.35f));
            g.drawLine (x, y0, x, y1, 1.0f);
            g.drawLine (x - 3.0f, y1 - 4.0f, x, y1, 1.0f);
            g.drawLine (x + 3.0f, y1 - 4.0f, x, y1, 1.0f);
        }
    }
}

void SignalMapView::drawNode (juce::Graphics& g, juce::Rectangle<float> area, int inputStage, int outputStage,
                              const juce::String& name, const juce::String& subtitle) const
{
    g.setColour (PaperTheme::C::paperCard);
    g.fillRoundedRectangle (area, 6.0f);
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.19f));
    g.drawRoundedRectangle (area.reduced (0.5f), 6.0f, 1.0f);

    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (PaperTheme::C::font (11.0f, true));
    g.drawText (juce::String (outputStage + 1).paddedLeft ('0', 2) + "  " + name, area.reduced (12.0f, 9.0f).withHeight (14.0f), juce::Justification::centredLeft, false);
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (9.0f, false));
    g.drawText (subtitle, area.reduced (12.0f, 24.0f).withHeight (12.0f), juce::Justification::centredLeft, false);

    auto drawWaveform = [&] (juce::Rectangle<float> scope, int waveformStage, const juce::String& label, juce::Colour colour)
    {
        const float cy = scope.getCentreY();
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.10f));
        g.drawLine (scope.getX(), cy, scope.getRight(), cy, 1.0f);
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (PaperTheme::C::font (8.0f, true));
        g.drawText (label, scope.withWidth (22.0f).reduced (2.0f, 0.0f), juce::Justification::centredLeft, false);

        const auto& waveform = snapshots[static_cast<size_t> (waveformStage)];
        juce::Path path;
        constexpr int drawPoints = 96;
        for (int i = 0; i < drawPoints; ++i)
        {
            const int source = i * (ModuleMeters::kSignalMapScopeSize - 1) / (drawPoints - 1);
            const float x = scope.getX() + 23.0f + static_cast<float> (i) / static_cast<float> (drawPoints - 1) * (scope.getWidth() - 23.0f);
            const float y = cy - juce::jlimit (-1.0f, 1.0f, waveform[static_cast<size_t> (source)]) * scope.getHeight() * 0.35f;
            if (i == 0) path.startNewSubPath (x, y); else path.lineTo (x, y);
        }
        g.setColour (colour);
        g.strokePath (path, juce::PathStrokeType (1.15f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    };

    auto waveformArea = area.reduced (12.0f, 43.0f);
    if (inputStage < 0)
        drawWaveform (waveformArea, outputStage, "LIVE", juce::Colour (0xff195248));
    else
    {
        auto inputScope = waveformArea.removeFromTop ((waveformArea.getHeight() - 5.0f) * 0.5f);
        waveformArea.removeFromTop (5.0f);
        drawWaveform (inputScope, inputStage, "IN", juce::Colour (0xff59787a));
        drawWaveform (waveformArea, outputStage, "OUT", juce::Colour (0xff195248));
    }

    const float pk = peakValues[static_cast<size_t> (outputStage)];
    const auto peakText = pk > 1.0e-5f ? juce::String (juce::Decibels::gainToDecibels (pk), 1) + " dBFS" : "— dBFS";
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (8.5f, true));
    g.drawText ("PEAK " + peakText, area.reduced (12.0f, 9.0f).withY (area.getBottom() - 19.0f).withHeight (11.0f), juce::Justification::centredRight, false);
}

void SignalMapView::resized()
{
    closeButton.setBounds (getWidth() - 102, 13, 82, 24);
}
