#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <vector>

struct CableConnection
{
    juce::Point<float> startPoint;
    juce::Point<float> endPoint;
    juce::Colour cableColour;
    float signalLevel = 0.0f; // 0.0 to 1.0 for dynamic pulse animation
    float sagFactor = 40.0f;
};

class PatchCableComponent : public juce::Component, public juce::Timer
{
public:
    PatchCableComponent();
    ~PatchCableComponent() override;

    void clearConnections();
    void addConnection (const juce::Point<float>& start, const juce::Point<float>& end, juce::Colour color, float signalLevel = 0.0f, float sag = 40.0f);
    void setConnection (int index, const juce::Point<float>& start, const juce::Point<float>& end, juce::Colour color, float signalLevel = 0.0f, float sag = 40.0f);

    void setConnectionSignal (int index, float signalLevel);
    int getConnectionCount() const { return static_cast<int> (connections.size()); }

    void triggerWobble();

    void paint (juce::Graphics& g) override;
    void timerCallback() override;

private:
    std::vector<CableConnection> connections;
    float animationPhase = 0.0f;
    float wobbleEnergy = 0.0f;
    float wobblePhase = 0.0f;

    void drawSingleCable (juce::Graphics& g, const CableConnection& conn);
    void drawStudioJackPlug (juce::Graphics& g, float x, float y, bool facingRight, juce::Colour col);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PatchCableComponent)
};
