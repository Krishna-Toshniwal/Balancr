#include "PatchCableComponent.h"
#include "CustomLookAndFeel.h"
#include <cmath>

PatchCableComponent::PatchCableComponent()
{
    setInterceptsMouseClicks (false, false);
    startTimerHz (30);
}

PatchCableComponent::~PatchCableComponent()
{
    stopTimer();
}

void PatchCableComponent::clearConnections()
{
    connections.clear();
}

void PatchCableComponent::addConnection (const juce::Point<float>& start, const juce::Point<float>& end, juce::Colour color, float signalLevel, float sag)
{
    CableConnection c;
    c.startPoint = start;
    c.endPoint = end;
    c.cableColour = color;
    c.signalLevel = signalLevel;
    c.sagFactor = sag;

    connections.push_back (c);
}

void PatchCableComponent::setConnection (int index, const juce::Point<float>& start, const juce::Point<float>& end, juce::Colour color, float signalLevel, float sag)
{
    if (index >= 0 && index < static_cast<int> (connections.size()))
    {
        connections[index].startPoint = start;
        connections[index].endPoint = end;
        connections[index].cableColour = color;
        connections[index].signalLevel = signalLevel;
        connections[index].sagFactor = sag;
    }
    else if (index == static_cast<int> (connections.size()))
    {
        addConnection (start, end, color, signalLevel, sag);
    }
}

void PatchCableComponent::setConnectionSignal (int index, float signalLevel)
{
    if (index >= 0 && index < static_cast<int> (connections.size()))
    {
        connections[index].signalLevel = signalLevel;
    }
}

void PatchCableComponent::triggerWobble()
{
    wobbleEnergy = 1.0f;
}

void PatchCableComponent::timerCallback()
{
    animationPhase += 0.035f;
    if (animationPhase > 1.0f)
        animationPhase -= 1.0f;

    if (wobbleEnergy > 0.001f)
    {
        wobblePhase += 0.35f;
        wobbleEnergy *= 0.91f;
    }
    else
    {
        wobbleEnergy = 0.0f;
    }

    repaint();
}

void PatchCableComponent::drawStudioJackPlug (juce::Graphics& g, float x, float y, bool facingRight, juce::Colour col)
{
    float barrelW = 12.0f;
    float barrelH = 8.0f;
    float startX = facingRight ? x : x - barrelW;

    juce::Rectangle<float> barrel (startX, y - barrelH * 0.5f, barrelW, barrelH);

    // Metallic barrel body
    g.setColour (PaperTheme::C::paperCardAlt);
    g.fillRect (barrel);

    // Hand-drawn pencil outline
    g.setColour (PaperTheme::C::inkBorder);
    g.drawRect (barrel, 1.2f);

    // Knurled rings
    g.setColour (PaperTheme::C::inkMuted.withAlpha (0.6f));
    float step = barrelW / 3.0f;
    for (int i = 1; i <= 2; ++i)
    {
        float rx = barrel.getX() + i * step;
        g.drawVerticalLine (static_cast<int> (rx), barrel.getY(), barrel.getBottom());
    }

    // Color ID ring on the boot
    float bootW = 4.0f;
    float bootX = facingRight ? barrel.getX() : barrel.getRight() - bootW;
    juce::Rectangle<float> boot (bootX, barrel.getY(), bootW, barrelH);
    g.setColour (col);
    g.fillRect (boot);
}

void PatchCableComponent::drawSingleCable (juce::Graphics& g, const CableConnection& conn)
{
    auto p1 = conn.startPoint;
    auto p2 = conn.endPoint;

    // Calculate wobble dynamic sag
    float wobbleOffset = 0.0f;
    if (wobbleEnergy > 0.001f)
    {
        wobbleOffset = 22.0f * wobbleEnergy * std::sin (wobblePhase);
    }
    float effectiveSag = conn.sagFactor + wobbleOffset;

    juce::Path cablePath;
    cablePath.startNewSubPath (p1);

    float dx = p2.x - p1.x;
    float dy = p2.y - p1.y;

    if (std::abs (dx) < 1.0f && std::abs (dy) < 1.0f)
        return;

    // Physics catenary droop
    float midX = (p1.x + p2.x) * 0.5f;
    float midY = std::max (p1.y, p2.y) + effectiveSag;
    cablePath.quadraticTo (midX, midY, p2.x, p2.y);

    // 1. Soft Graphite Shadow
    g.setColour (PaperTheme::C::inkMuted.withAlpha (0.16f));
    juce::Path shadowPath = cablePath;
    shadowPath.applyTransform (juce::AffineTransform::translation (2.0f, 3.0f));
    g.strokePath (shadowPath, juce::PathStrokeType (3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 2. Hand-drawn Thread Ink Stroke Outer
    g.setColour (conn.cableColour.withAlpha (0.45f));
    g.strokePath (cablePath, juce::PathStrokeType (3.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 3. Core Cable Wire
    g.setColour (conn.cableColour);
    g.strokePath (cablePath, juce::PathStrokeType (2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 4. Fine Top Specular Highlight
    g.setColour (PaperTheme::C::paperCard.withAlpha (0.35f));
    juce::Path highlightPath = cablePath;
    highlightPath.applyTransform (juce::AffineTransform::translation (0.0f, -0.6f));
    g.strokePath (highlightPath, juce::PathStrokeType (1.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 5. Flowing Signal Ink Pulse (audio reactive)
    float pathLen = cablePath.getLength();
    if (pathLen > 4.0f)
    {
        // Primary Pulse
        float normPhase = animationPhase;
        auto pulsePoint = cablePath.getPointAlongPath (pathLen * normPhase);

        float sig = std::max (conn.signalLevel, 0.2f);
        float pulseR = 3.5f + sig * 3.5f;

        // Glowing Ink Halo
        g.setColour (conn.cableColour.withAlpha (0.45f));
        g.fillEllipse (pulsePoint.x - pulseR, pulsePoint.y - pulseR, pulseR * 2.0f, pulseR * 2.0f);

        // Core Ink Dot
        g.setColour (PaperTheme::C::inkBlack);
        g.fillEllipse (pulsePoint.x - 1.8f, pulsePoint.y - 1.8f, 3.6f, 3.6f);

        // Secondary offset pulse for long cables
        if (pathLen > 80.0f)
        {
            float secondPhase = std::fmod (animationPhase + 0.5f, 1.0f);
            auto p2pt = cablePath.getPointAlongPath (pathLen * secondPhase);
            float r2 = 2.5f + sig * 2.0f;
            g.setColour (conn.cableColour.withAlpha (0.3f));
            g.fillEllipse (p2pt.x - r2, p2pt.y - r2, r2 * 2.0f, r2 * 2.0f);
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.8f));
            g.fillEllipse (p2pt.x - 1.2f, p2pt.y - 1.2f, 2.4f, 2.4f);
        }
    }

    // 6. Plugs and Ports at both ends
    bool isLeftToRight = (p1.x < p2.x);
    drawStudioJackPlug (g, p1.x, p1.y, isLeftToRight, conn.cableColour);
    drawStudioJackPlug (g, p2.x, p2.y, ! isLeftToRight, conn.cableColour);

    CustomLookAndFeel::drawSketchPort (g, p1.x, p1.y, 8.0f, conn.cableColour);
    CustomLookAndFeel::drawSketchPort (g, p2.x, p2.y, 8.0f, conn.cableColour);
}

void PatchCableComponent::paint (juce::Graphics& g)
{
    for (const auto& conn : connections)
    {
        drawSingleCable (g, conn);
    }
}
