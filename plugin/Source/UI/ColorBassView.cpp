#include "ColorBassView.h"
#include <cmath>

// -----------------------------------------------------------------------------
// ChromaKeyboardComponent Implementation
// -----------------------------------------------------------------------------
ChromaKeyboardComponent::ChromaKeyboardComponent()
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

bool ChromaKeyboardComponent::isBlackKey (int midi) const
{
    int semitone = midi % 12;
    return (semitone == 1 || semitone == 3 || semitone == 6 || semitone == 8 || semitone == 10);
}

void ChromaKeyboardComponent::updateKeyboard (const std::vector<int>& activeNotes, int rootMidiNote)
{
    activeMidiNotes = activeNotes;
    currentRootMidi = rootMidiNote;
    repaint();
}

juce::Rectangle<float> ChromaKeyboardComponent::getKeyBounds (int midi) const
{
    auto b = getLocalBounds().toFloat().reduced (2.0f);
    // Count white keys in range
    int whiteKeyCount = 0;
    for (int m = startMidi; m < startMidi + numKeys; ++m)
        if (! isBlackKey (m))
            ++whiteKeyCount;

    float whiteW = b.getWidth() / static_cast<float> (whiteKeyCount);
    float whiteH = b.getHeight();
    float blackW = whiteW * 0.62f;
    float blackH = whiteH * 0.62f;

    if (! isBlackKey (midi))
    {
        // Find index of this white key
        int whiteIdx = 0;
        for (int m = startMidi; m < midi; ++m)
            if (! isBlackKey (m))
                ++whiteIdx;

        return juce::Rectangle<float> (b.getX() + whiteIdx * whiteW, b.getY(), whiteW - 1.0f, whiteH);
    }
    else
    {
        // Black key is between two white keys
        int prevWhiteIdx = 0;
        for (int m = startMidi; m < midi; ++m)
            if (! isBlackKey (m))
                ++prevWhiteIdx;

        float whiteX = b.getX() + prevWhiteIdx * whiteW;
        return juce::Rectangle<float> (whiteX - blackW * 0.5f, b.getY(), blackW, blackH);
    }
}

void ChromaKeyboardComponent::paint (juce::Graphics& g)
{
    auto b = getLocalBounds().toFloat().reduced (2.0f);

    // Frame background
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (b, 4.0f);
    CustomLookAndFeel::drawSketchRect (g, b, 4.0f, PaperTheme::C::inkBorder, 1.0f);

    // 1. Draw White Keys First
    for (int m = startMidi; m < startMidi + numKeys; ++m)
    {
        if (isBlackKey (m))
            continue;

        auto kb = getKeyBounds (m);
        bool isActive = (std::find (activeMidiNotes.begin(), activeMidiNotes.end(), m) != activeMidiNotes.end());
        bool isRoot = (m % 12 == currentRootMidi % 12);

        juce::Colour keyCol = PaperTheme::C::paperCard;
        if (isActive)
        {
            keyCol = isRoot ? PaperTheme::C::inkTerracotta.withAlpha (0.45f)
                            : PaperTheme::C::inkPurple.withAlpha (0.35f);
        }

        g.setColour (keyCol);
        g.fillRoundedRectangle (kb, 2.0f);
        g.setColour (PaperTheme::C::inkBorder.withAlpha (0.7f));
        g.drawRoundedRectangle (kb, 2.0f, 1.0f);

        // Note letter on C keys
        if (m % 12 == 0)
        {
            g.setColour (PaperTheme::C::inkMuted);
            g.setFont (juce::FontOptions (8.0f, juce::Font::bold));
            int oct = (m / 12) - 1;
            g.drawText ("C" + juce::String (oct), kb.getX(), kb.getBottom() - 12.0f, kb.getWidth(), 10.0f, juce::Justification::centred);
        }
    }

    // 2. Draw Black Keys On Top
    for (int m = startMidi; m < startMidi + numKeys; ++m)
    {
        if (! isBlackKey (m))
            continue;

        auto kb = getKeyBounds (m);
        bool isActive = (std::find (activeMidiNotes.begin(), activeMidiNotes.end(), m) != activeMidiNotes.end());
        bool isRoot = (m % 12 == currentRootMidi % 12);

        juce::Colour keyCol = PaperTheme::C::inkBlack;
        if (isActive)
        {
            keyCol = isRoot ? PaperTheme::C::inkTerracotta
                            : PaperTheme::C::inkPurple;
        }

        g.setColour (keyCol);
        g.fillRoundedRectangle (kb, 2.0f);
        g.setColour (PaperTheme::C::inkBorder);
        g.drawRoundedRectangle (kb, 2.0f, 1.0f);
    }
}

void ChromaKeyboardComponent::mouseDown (const juce::MouseEvent& e)
{
    // Check black keys first (top layer)
    for (int m = startMidi; m < startMidi + numKeys; ++m)
    {
        if (isBlackKey (m) && getKeyBounds (m).contains (e.position))
        {
            if (onKeyClicked)
                onKeyClicked (m);
            return;
        }
    }

    // Check white keys
    for (int m = startMidi; m < startMidi + numKeys; ++m)
    {
        if (! isBlackKey (m) && getKeyBounds (m).contains (e.position))
        {
            if (onKeyClicked)
                onKeyClicked (m);
            return;
        }
    }
}

// -----------------------------------------------------------------------------
// ChromaHarmonicScope Implementation
// -----------------------------------------------------------------------------
void ChromaHarmonicScope::updateData (const std::vector<ColorBassResonator::ActiveVoiceInfo>& voices,
                                      float transientActivity, bool isMidiTracking,
                                      const juce::String& chordName, const juce::String& rootName)
{
    activeVoices = voices;
    currentTransient = transientActivity;
    isMidiActive = isMidiTracking;
    chordText = chordName;
    rootText = rootName;

    animPhase += 0.08f;
    if (animPhase > juce::MathConstants<float>::twoPi)
        animPhase -= juce::MathConstants<float>::twoPi;

    repaint();
}

void ChromaHarmonicScope::paint (juce::Graphics& g)
{
    auto b = getLocalBounds().toFloat().reduced (4.0f);

    // Screen base
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (b, 4.0f);
    CustomLookAndFeel::drawSketchRect (g, b, 4.0f, PaperTheme::C::inkBorder, 1.2f);

    // Header badge bar
    auto header = b.removeFromTop (22.0f);
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText ("COLOR BASS RESONANT CHORD SPECTRUM", header.getX() + 8.0f, header.getY() + 3.0f, 220.0f, 14.0f, juce::Justification::centredLeft);

    // Active Chord badge on right of header
    juce::String status = rootText + " " + chordText;
    if (isMidiActive)
        status += "  •  [MIDI TRACKING ACTIVE]";

    juce::Colour badgeCol = isMidiActive ? PaperTheme::C::inkForest : PaperTheme::C::inkPurple;
    g.setColour (badgeCol);
    g.setFont (juce::FontOptions (9.0f, juce::Font::bold));
    g.drawText (status, header.getRight() - 260.0f, header.getY() + 3.0f, 252.0f, 14.0f, juce::Justification::centredRight);

    // Frequency grid
    auto scopeArea = b.reduced (8.0f, 6.0f);
    float btmY = scopeArea.getBottom() - 14.0f;
    float topY = scopeArea.getY() + 4.0f;
    float heightSpan = btmY - topY;

    auto freqToX = [&] (float freq) -> float
    {
        float minF = 30.0f;
        float maxF = 12000.0f;
        float norm = std::log10 (juce::jlimit (minF, maxF, freq) / minF) / std::log10 (maxF / minF);
        return scopeArea.getX() + norm * scopeArea.getWidth();
    };

    // Horizontal scale lines
    g.setColour (PaperTheme::C::inkGridMajor);
    g.drawHorizontalLine (static_cast<int> (btmY), scopeArea.getX(), scopeArea.getRight());
    g.drawHorizontalLine (static_cast<int> (topY + heightSpan * 0.5f), scopeArea.getX(), scopeArea.getRight());

    // Frequency tick markings
    const float freqs[] = { 60.0f, 120.0f, 250.0f, 500.0f, 1000.0f, 2000.0f, 4000.0f, 8000.0f };
    const char* freqNames[] = { "60", "120", "250", "500", "1k", "2k", "4k", "8k" };
    g.setFont (juce::FontOptions (7.5f, juce::Font::plain));

    for (int i = 0; i < 8; ++i)
    {
        float fx = freqToX (freqs[i]);
        g.setColour (PaperTheme::C::inkGrid);
        g.drawVerticalLine (static_cast<int> (fx), topY, btmY);
        g.setColour (PaperTheme::C::inkMuted.withAlpha (0.6f));
        g.drawText (freqNames[i], fx - 12.0f, btmY + 2.0f, 24.0f, 10.0f, juce::Justification::centred);
    }

    // Draw Resonating Harmonic Pillars & Bells
    for (size_t i = 0; i < activeVoices.size(); ++i)
    {
        const auto& v = activeVoices[i];
        float fx = freqToX (v.currentFreq);

        float energy = juce::jlimit (0.05f, 1.0f, v.amplitude * 4.0f + 0.35f);
        float pillarH = energy * heightSpan;
        float pillarY = btmY - pillarH;
        float pillarW = 16.0f;

        // Choose color per interval
        juce::Colour voiceCol = (i == 0) ? PaperTheme::C::inkTerracotta :
                                (i == 1) ? PaperTheme::C::inkAmber :
                                (i == 2) ? PaperTheme::C::inkBlueprint :
                                (i == 3) ? PaperTheme::C::inkPurple : PaperTheme::C::inkForest;

        // Resonator glow bell shape
        juce::Path bell;
        bell.startNewSubPath (fx - pillarW, btmY);
        bell.quadraticTo (fx - 4.0f, pillarY + 10.0f, fx, pillarY);
        bell.quadraticTo (fx + 4.0f, pillarY + 10.0f, fx + pillarW, btmY);
        bell.closeSubPath();

        g.setColour (voiceCol.withAlpha (0.22f));
        g.fillPath (bell);
        g.setColour (voiceCol);
        g.strokePath (bell, juce::PathStrokeType (1.5f));

        // Note letter badge on top of pillar
        int noteNum = v.midiNote;
        juce::String noteName = ColorBassResonator::getNoteName (noteNum);
        int noteOct = (noteNum / 12) - 1;
        juce::String fullNote = noteName + juce::String (noteOct);

        juce::Rectangle<float> noteTag (fx - 14.0f, pillarY - 14.0f, 28.0f, 12.0f);
        g.setColour (PaperTheme::C::paperCard);
        g.fillRoundedRectangle (noteTag, 2.0f);
        g.setColour (voiceCol);
        g.drawRoundedRectangle (noteTag, 2.0f, 1.0f);
        g.setFont (juce::FontOptions (7.5f, juce::Font::bold));
        g.drawText (fullNote, noteTag, juce::Justification::centred);
    }

    // Transient attack burst wave on top
    if (currentTransient > 0.05f)
    {
        float burstAlpha = juce::jlimit (0.0f, 0.4f, currentTransient * 0.4f);
        g.setColour (PaperTheme::C::inkTerracotta.withAlpha (burstAlpha));
        g.drawHorizontalLine (static_cast<int> (topY + 10.0f), scopeArea.getX(), scopeArea.getRight());
    }
}

// -----------------------------------------------------------------------------
// ColorBassView Implementation
// -----------------------------------------------------------------------------
ColorBassView::ColorBassView (juce::AudioProcessorValueTreeState& apvts,
                             ColorBassResonator& resonatorRef,
                             ModuleMeters& metersRef)
    : resonator (resonatorRef),
      meters (metersRef)
{
    addAndMakeVisible (harmonicScope);
    addAndMakeVisible (keyboard);

    // Root Note Selector
    static const char* noteList[] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    for (int i = 0; i < 12; ++i)
        rootSelector.addItem (noteList[i], i + 1);
    rootSelector.setSelectedId (1);
    addAndMakeVisible (rootSelector);
    rootAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
        apvts, "cb_root", rootSelector);

    // Octave Selector
    for (int i = 1; i <= 5; ++i)
        octaveSelector.addItem ("Octave " + juce::String (i), i);
    octaveSelector.setSelectedId (3);
    addAndMakeVisible (octaveSelector);
    octaveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
        apvts, "cb_octave", octaveSelector);

    // Chord Selector
    chordSelector.addItem ("1. Unison", 1);
    chordSelector.addItem ("2. Octaves", 2);
    chordSelector.addItem ("3. Power 5th", 3);
    chordSelector.addItem ("4. Minor Triad", 4);
    chordSelector.addItem ("5. Major Triad", 5);
    chordSelector.addItem ("6. Minor 7th (Vibrant)", 6);
    chordSelector.addItem ("7. Major 7th (Dream)", 7);
    chordSelector.addItem ("8. Minor 9th (Lush)", 8);
    chordSelector.addItem ("9. Sus4", 9);
    chordSelector.setSelectedId (6); // Minor 7th default
    addAndMakeVisible (chordSelector);
    chordAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
        apvts, "cb_chord", chordSelector);

    // Keyboard interactive click: change root & octave
    keyboard.onKeyClicked = [this] (int midi)
    {
        int newRoot = midi % 12;
        int newOct = (midi / 12) - 1;
        newOct = juce::jlimit (1, 5, newOct);

        rootSelector.setSelectedId (newRoot + 1, juce::sendNotificationSync);
        octaveSelector.setSelectedId (newOct, juce::sendNotificationSync);
    };

    // Knobs setup
    auto setupRotary = [this] (juce::Slider& s, const juce::String& name, juce::Colour col)
    {
        s.setName (name);
        s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        s.setColour (juce::Slider::rotarySliderFillColourId, col);
        addAndMakeVisible (s);
    };

    setupRotary (decaySlider, "Decay", PaperTheme::C::inkPurple);
    decayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "cb_decay", decaySlider);

    setupRotary (dampSlider, "Damping", PaperTheme::C::inkAmber);
    dampAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "cb_damp", dampSlider);

    setupRotary (spreadSlider, "Chroma", PaperTheme::C::inkBlueprint);
    spreadAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "cb_spread", spreadSlider);

    setupRotary (punchSlider, "Punch", PaperTheme::C::inkTerracotta);
    punchAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "cb_transient_duck", punchSlider);

    setupRotary (mixSlider, "Color Mix", PaperTheme::C::inkForest);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        apvts, "cb_mix", mixSlider);

    startTimerHz (30);
}

ColorBassView::~ColorBassView()
{
    stopTimer();
}

void ColorBassView::timerCallback()
{
    std::vector<ColorBassResonator::ActiveVoiceInfo> voiceList;
    std::vector<int> activeMidiNotes;

    int nVoices = resonator.getNumActiveVoices();
    for (int i = 0; i < nVoices; ++i)
    {
        auto info = resonator.getVoiceInfo (i);
        voiceList.push_back (info);
        activeMidiNotes.push_back (info.midiNote);
    }

    int currentRoot = rootSelector.getSelectedId() - 1;
    int currentOct = octaveSelector.getSelectedId();
    int rootMidi = (currentOct + 1) * 12 + currentRoot;

    harmonicScope.updateData (voiceList,
                              resonator.getCurrentTransientEnergy(),
                              resonator.isMidiActive(),
                              chordSelector.getText(),
                              rootSelector.getText());

    keyboard.updateKeyboard (activeMidiNotes, rootMidi);
}

juce::Rectangle<float> ColorBassView::getScopeBounds() const
{
    auto b = getLocalBounds().toFloat().reduced (12.0f, 6.0f);
    float topH = std::min (b.getHeight() * 0.44f, 180.0f);
    return juce::Rectangle<float> (b.getX(), b.getY(), b.getWidth(), topH);
}

juce::Rectangle<float> ColorBassView::getKeyboardBounds() const
{
    auto sc = getScopeBounds();
    auto b = getLocalBounds().toFloat().reduced (12.0f, 6.0f);
    float kbY = sc.getBottom() + 6.0f;
    float kbH = 46.0f;
    return juce::Rectangle<float> (b.getX(), kbY, b.getWidth(), kbH);
}

juce::Rectangle<float> ColorBassView::getControlsBayBounds() const
{
    auto kb = getKeyboardBounds();
    auto b = getLocalBounds().toFloat().reduced (12.0f, 6.0f);
    float topY = kb.getBottom() + 8.0f;
    float h = b.getBottom() - topY;
    return juce::Rectangle<float> (b.getX(), topY, b.getWidth(), h);
}

void ColorBassView::paint (juce::Graphics& g)
{
    auto bay = getControlsBayBounds();

    g.setColour (PaperTheme::C::paperCard.withAlpha (0.85f));
    g.fillRoundedRectangle (bay, 5.0f);
    CustomLookAndFeel::drawSketchRect (g, bay, 5.0f, PaperTheme::C::inkBorder.withAlpha (0.6f), 1.0f);

    // Labels for selector menus
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText ("ROOT NOTE", rootSelector.getX(), rootSelector.getY() - 12, rootSelector.getWidth(), 12, juce::Justification::centred);
    g.drawText ("OCTAVE", octaveSelector.getX(), octaveSelector.getY() - 12, octaveSelector.getWidth(), 12, juce::Justification::centred);
    g.drawText ("CHORD HARMONY", chordSelector.getX(), chordSelector.getY() - 12, chordSelector.getWidth(), 12, juce::Justification::centred);
}

void ColorBassView::resized()
{
    auto bounds = getLocalBounds().reduced (12, 6);

    auto sc = getScopeBounds().toNearestInt();
    harmonicScope.setBounds (sc);

    auto kb = getKeyboardBounds().toNearestInt();
    keyboard.setBounds (kb);

    auto bay = getControlsBayBounds().toNearestInt().reduced (10, 6);

    // Left side: Selectors (Root, Octave, Chord)
    int selColW = std::min (240, bay.getWidth() / 3);
    auto selArea = bay.removeFromLeft (selColW);

    int selRowH = (selArea.getHeight() - 14) / 3;
    int selW = selArea.getWidth();

    rootSelector.setBounds (selArea.getX(), selArea.getY() + 10, selW / 2 - 4, selRowH);
    octaveSelector.setBounds (selArea.getX() + selW / 2 + 4, selArea.getY() + 10, selW / 2 - 4, selRowH);
    chordSelector.setBounds (selArea.getX(), selArea.getY() + 10 + selRowH + 6, selW, selRowH);

    bay.removeFromLeft (16);

    // Right side: 5 balanced studio knobs
    int knobCount = 5;
    int knobW = bay.getWidth() / knobCount;
    int knobH = bay.getHeight();

    decaySlider.setBounds (bay.getX(), bay.getY(), knobW, knobH);
    dampSlider.setBounds (bay.getX() + knobW, bay.getY(), knobW, knobH);
    spreadSlider.setBounds (bay.getX() + knobW * 2, bay.getY(), knobW, knobH);
    punchSlider.setBounds (bay.getX() + knobW * 3, bay.getY(), knobW, knobH);
    mixSlider.setBounds (bay.getX() + knobW * 4, bay.getY(), knobW, knobH);
}
