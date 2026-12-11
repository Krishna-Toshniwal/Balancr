#include "TransportBarView.h"
#include "CustomLookAndFeel.h"
#include "../DSP/FactoryPresets.h"

void WaveformProgressBar::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    float barY = bounds.getCentreY() - 1.0f;
    g.setColour (PaperTheme::C::inkBlack.withAlpha (0.12f));
    g.fillRect (bounds.getX(), barY, bounds.getWidth(), 2.0f);
    float fillW = static_cast<float> (progress) * bounds.getWidth();
    g.setColour (PaperTheme::C::inkBorder);
    g.fillRect (bounds.getX(), barY, fillW, 2.0f);
}

void WaveformProgressBar::mouseDown (const juce::MouseEvent& event)
{
    float ratio = static_cast<float> (event.x) / static_cast<float> (getWidth());
    if (onSeek)
        onSeek (juce::jlimit (0.0, 1.0, static_cast<double> (ratio)));
}

void TransportIconButton::paintButton (juce::Graphics& g, bool isMouseOver, bool isButtonDown)
{
    auto b = getLocalBounds().toFloat().reduced (4.0f);
    float cx = b.getCentreX();
    float cy = b.getCentreY();

    bool active = getToggleState() || secondaryState;
    juce::Colour col = active ? PaperTheme::C::inkBlack : PaperTheme::C::inkMuted;
    if (isMouseOver || isButtonDown)
        col = PaperTheme::C::inkBlack;

    g.setColour (col);

    if (kind == LoadFolder)
    {
        // Clean rounded folder icon (17x13)
        float w = 17.0f, h = 13.0f;
        float x = cx - w * 0.5f, y = cy - h * 0.5f;

        juce::Path p;
        p.startNewSubPath (x, y + 2.5f);
        p.lineTo (x, y + h);
        p.lineTo (x + w, y + h);
        p.lineTo (x + w, y + 2.5f);
        p.lineTo (x + 8.0f, y + 2.5f);
        p.lineTo (x + 6.2f, y);
        p.lineTo (x, y);
        p.closeSubPath();

        auto rounded = p.createPathWithRoundedCorners (1.8f);
        g.strokePath (rounded, juce::PathStrokeType (1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }
    else if (kind == PlayPause)
    {
        if (secondaryState)
        {
            // Clean rounded Pause bars
            float barW = 3.2f;
            float barH = 13.0f;
            g.fillRoundedRectangle (cx - 4.6f, cy - barH * 0.5f, barW, barH, 1.2f);
            g.fillRoundedRectangle (cx + 1.4f, cy - barH * 0.5f, barW, barH, 1.2f);
        }
        else
        {
            // Clean rounded Play triangle (13px tall)
            juce::Path tri;
            tri.startNewSubPath (cx - 4.5f, cy - 6.8f);
            tri.lineTo (cx + 6.5f, cy);
            tri.lineTo (cx - 4.5f, cy + 6.8f);
            tri.closeSubPath();
            g.fillPath (tri.createPathWithRoundedCorners (1.6f));
        }
    }
    else if (kind == Loop)
    {
        // Classic clean DAW Loop / Repeat icon (18x12)
        float hw = 8.0f, hh = 4.5f;
        juce::Path topArc, botArc;

        // Top line going right -> arrowhead
        topArc.startNewSubPath (cx - hw, cy - 1.0f);
        topArc.lineTo (cx - hw, cy - hh);
        topArc.lineTo (cx + hw - 1.0f, cy - hh);
        g.strokePath (topArc.createPathWithRoundedCorners (2.5f),
                      juce::PathStrokeType (1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        juce::Path topHead;
        topHead.startNewSubPath (cx + hw - 4.0f, cy - hh - 3.0f);
        topHead.lineTo (cx + hw - 0.5f, cy - hh);
        topHead.lineTo (cx + hw - 4.0f, cy - hh + 3.0f);
        g.strokePath (topHead, juce::PathStrokeType (1.8f, juce::PathStrokeType::mitered, juce::PathStrokeType::rounded));

        // Bottom line going left -> arrowhead
        botArc.startNewSubPath (cx + hw, cy + 1.0f);
        botArc.lineTo (cx + hw, cy + hh);
        botArc.lineTo (cx - hw + 1.0f, cy + hh);
        g.strokePath (botArc.createPathWithRoundedCorners (2.5f),
                      juce::PathStrokeType (1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        juce::Path botHead;
        botHead.startNewSubPath (cx - hw + 4.0f, cy + hh - 3.0f);
        botHead.lineTo (cx - hw + 0.5f, cy + hh);
        botHead.lineTo (cx - hw + 4.0f, cy + hh + 3.0f);
        g.strokePath (botHead, juce::PathStrokeType (1.8f, juce::PathStrokeType::mitered, juce::PathStrokeType::rounded));
    }
}

// -----------------------------------------------------------------------------
// TransportBarView
// -----------------------------------------------------------------------------
TransportBarView::TransportBarView (MasteringChainAudioProcessor& p)
    : processor (p)
{
    loadWavButton.setTooltip ("Load Audio File (WAV / AIFF / FLAC)");
    addAndMakeVisible (loadWavButton);
    loadWavButton.onClick = [this] { chooseWavFile(); };

    fileInfoLabel.setText ("NO FILE LOADED (DAW INPUT)", juce::dontSendNotification);
    fileInfoLabel.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    fileInfoLabel.setColour (juce::Label::textColourId, PaperTheme::C::inkMuted);
    addAndMakeVisible (fileInfoLabel);

    // Preset Selector
    presetSelector.setTextWhenNothingSelected ("Select Preset...");
    presetSelector.addItem ("1. Modern Pop & EDM Starting Point", 1);
    presetSelector.addItem ("2. Warm Analog & Vinyl Starting Point", 2);
    presetSelector.addItem ("3. Hip-Hop & Trap Starting Point", 3);
    presetSelector.addItem ("4. Acoustic & Indie Starting Point", 4);
    presetSelector.addItem ("5. Rock & Metal Starting Point", 5);
    presetSelector.addItem ("Default Flat Starting Point", 6);
    addAndMakeVisible (presetSelector);

    presetSelector.onChange = [this]
    {
        int selectedId = presetSelector.getSelectedId();
        if (selectedId > 0)
        {
            loadPreset (selectedId);
        }
    };

    playButton.setTooltip ("Play / Pause");
    addAndMakeVisible (playButton);
    playButton.onClick = [this]
    {
        auto& player = processor.getAudioPlayer();
        if (player.isPlaying()) player.pause();
        else player.play();
    };

    pauseButton.setVisible (false);
    stopButton.setVisible (false);
    fileInfoLabel.setVisible (false);
    inputGainSlider.setVisible (false);
    outputGainSlider.setVisible (false);
    exportButton.setVisible (false);

    loopToggle.setClickingTogglesState (true);
    loopToggle.setToggleState (false, juce::dontSendNotification);
    loopToggle.setTooltip ("Loop Playback");
    addAndMakeVisible (loopToggle);
    loopToggle.onClick = [this] { processor.getAudioPlayer().setLooping (loopToggle.getToggleState()); };

    addAndMakeVisible (progressBar);
    progressBar.onSeek = [this] (double ratio)
    {
        processor.getAudioPlayer().setPositionRatio (ratio);
    };

    // In / Out Gains
    inputGainSlider.setName ("In Gain");
    inputGainSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    inputGainSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    inputGainSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkBlueprint);
    addAndMakeVisible (inputGainSlider);
    inGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processor.getAPVTS(), "input_gain", inputGainSlider);

    outputGainSlider.setName ("Out Gain");
    outputGainSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    outputGainSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    outputGainSlider.setColour (juce::Slider::rotarySliderFillColourId, PaperTheme::C::inkForest);
    addAndMakeVisible (outputGainSlider);
    outGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processor.getAPVTS(), "output_gain", outputGainSlider);

    startTimerHz (30);
}

TransportBarView::~TransportBarView()
{
    stopTimer();
}

void TransportBarView::timerCallback()
{
    auto& player = processor.getAudioPlayer();
    if (player.hasFileLoaded())
    {
        progressBar.setProgress (player.getProgressRatio());
    }
    playButton.setSecondaryState (player.isPlaying());

    float targetAnim = player.hasFileLoaded() ? 1.0f : 0.0f;
    if (std::abs (trackInfoAnim - targetAnim) > 0.002f)
    {
        trackInfoAnim += (targetAnim - trackInfoAnim) * 0.22f;
        if (std::abs (trackInfoAnim - targetAnim) <= 0.002f)
            trackInfoAnim = targetAnim;
        resized();
    }
    repaint();
}

void TransportBarView::setParamValue (const juce::String& paramId, float value)
{
    if (auto* param = processor.getAPVTS().getParameter (paramId))
    {
        float normalized = param->getValueForText (juce::String (value));
        juce::ignoreUnused (normalized);
        param->setValueNotifyingHost (param->getNormalisableRange().convertTo0to1 (value));
    }
}

void TransportBarView::loadPreset (int presetIndex)
{
    FactoryPresets::applyPreset (processor.getAPVTS(), FactoryPresets::getPresetByIndex (presetIndex));
}

void TransportBarView::chooseWavFile()
{
    fileChooser = std::make_unique<juce::FileChooser> (
        "Select Audio Track to Master (WAV, AIFF, FLAC)...",
        juce::File::getSpecialLocation (juce::File::userMusicDirectory),
        "*.wav;*.aif;*.aiff;*.flac;*.mp3;*.ogg");

    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;
    fileChooser->launchAsync (chooserFlags, [this] (const juce::FileChooser& fc)
    {
        auto result = fc.getResult();
        if (result.existsAsFile())
        {
            if (processor.getAudioPlayer().loadFile (result))
            {
                fileInfoLabel.setText (result.getFileName().toUpperCase(), juce::dontSendNotification);
            }
        }
    });
}

void TransportBarView::exportMasterWav()
{
    auto& player = processor.getAudioPlayer();
    if (! player.hasFileLoaded())
    {
        juce::AlertWindow::showMessageBoxAsync (
            juce::AlertWindow::WarningIcon,
            "No File Loaded",
            "Please click 'LOAD WAV' to load an audio file before exporting a master.");
        return;
    }

    fileChooser = std::make_unique<juce::FileChooser> (
        "Save Mastered 24-Bit WAV As...",
        juce::File::getSpecialLocation (juce::File::userMusicDirectory).getChildFile ("Mastered_Track.wav"),
        "*.wav");

    auto saveFlags = juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::warnAboutOverwriting;
    fileChooser->launchAsync (saveFlags, [this] (const juce::FileChooser& fc)
    {
        auto result = fc.getResult();
        if (result != juce::File())
        {
            auto& player = processor.getAudioPlayer();
            bool wasPlaying = player.isPlaying();
            player.pause();

            // Suspend real-time audio thread to prevent data races on DSP state
            processor.suspendProcessing (true);

            double prevSr = processor.getSampleRate() > 0.0 ? processor.getSampleRate() : 44100.0;
            int prevBlock = processor.getBlockSize() > 0 ? processor.getBlockSize() : 512;
            double renderSr = player.getLoadedSampleRate() > 0 ? static_cast<double> (player.getLoadedSampleRate()) : prevSr;

            processor.prepareToPlay (renderSr, 1024);

            bool success = player.renderMasterToFile (
                result,
                [this] (juce::AudioBuffer<float>& buf)
                {
                    processor.processMasteringChain (buf);
                },
                nullptr);

            // Restore real-time DSP spec and resume processing
            processor.prepareToPlay (prevSr, prevBlock);
            processor.suspendProcessing (false);

            if (wasPlaying)
                player.play();
            if (success)
            {
                juce::AlertWindow::showMessageBoxAsync (
                    juce::AlertWindow::InfoIcon,
                    "Mastering Export Complete",
                    "The mastered audio track has been saved successfully to:\n" + result.getFullPathName());
            }
            else
            {
                juce::AlertWindow::showMessageBoxAsync (
                    juce::AlertWindow::WarningIcon,
                    "Export Failed",
                    "Could not write the mastered file to destination.");
            }
        }
    });
}

static juce::String formatTimeMmSs (double seconds)
{
    int totalSec = std::max (0, static_cast<int> (std::floor (seconds)));
    int mins = totalSec / 60;
    int secs = totalSec % 60;
    return juce::String::formatted ("%02d:%02d", mins, secs);
}

void TransportBarView::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (PaperTheme::C::font (17.0f, true));
    g.drawText ("B A L A N C R", bounds.withWidth (180.0f), juce::Justification::centredLeft);

    if (trackInfoAnim > 0.02f && processor.getAudioPlayer().hasFileLoaded())
    {
        auto& player = processor.getAudioPlayer();
        float eased = 1.0f - std::pow (1.0f - trackInfoAnim, 3.0f);

        float x1 = static_cast<float> (playButton.getRight() + 10);
        float x2 = static_cast<float> (loopToggle.getX() - 10);
        float infoW = x2 - x1;

        if (infoW > 40.0f)
        {
            juce::Rectangle<float> pill (x1, (bounds.getHeight() - 28.0f) * 0.5f, infoW, 28.0f);
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.065f * eased));
            g.fillRoundedRectangle (pill, 14.0f);

            juce::String trackName = player.getLoadedFileName().upToLastOccurrenceOf (".", false, false);
            if (trackName.length() > 20)
                trackName = trackName.substring (0, 18) + "..";

            int bpm = player.getEstimatedBpm();
            juce::String bpmText = juce::String (bpm) + " BPM";

            juce::String durText = formatTimeMmSs (player.getCurrentPosition())
                                 + " / "
                                 + formatTimeMmSs (player.getLengthInSeconds());

            g.setFont (PaperTheme::C::font (11.5f, true));

            float padX = 14.0f;
            float innerW = infoW - padX * 2.0f;
            float nameW = innerW * 0.44f;
            float bpmW  = innerW * 0.24f;
            float durW  = innerW * 0.32f;

            float rx = pill.getX() + padX;
            g.setColour (PaperTheme::C::inkBlack.withAlpha (eased));
            g.drawFittedText (trackName, juce::Rectangle<int> (static_cast<int> (rx), static_cast<int> (pill.getY()), static_cast<int> (nameW), static_cast<int> (pill.getHeight())),
                              juce::Justification::centredLeft, 1);

            rx += nameW;
            g.setColour (PaperTheme::C::inkMuted.withAlpha (eased));
            g.drawFittedText (bpmText, juce::Rectangle<int> (static_cast<int> (rx), static_cast<int> (pill.getY()), static_cast<int> (bpmW), static_cast<int> (pill.getHeight())),
                              juce::Justification::centred, 1);

            rx += bpmW;
            g.setColour (PaperTheme::C::inkBlack.withAlpha (0.85f * eased));
            g.drawFittedText (durText, juce::Rectangle<int> (static_cast<int> (rx), static_cast<int> (pill.getY()), static_cast<int> (durW), static_cast<int> (pill.getHeight())),
                              juce::Justification::centredRight, 1);
        }
    }
}

void TransportBarView::resized()
{
    auto bounds = getLocalBounds();

    float eased = 1.0f - std::pow (1.0f - trackInfoAnim, 3.0f);

    int iconW = 32;
    int gap = 18;
    float baseTotalW = static_cast<float> (iconW * 3 + gap * 2);
    float infoSlotW  = std::min (350.0f, std::max (140.0f, static_cast<float> (bounds.getWidth()) - 620.0f));
    float totalW     = baseTotalW + eased * infoSlotW;

    int cx = static_cast<int> (std::round ((static_cast<float> (bounds.getWidth()) - totalW) * 0.5f));
    int cy = (bounds.getHeight() - 28) / 2;

    loadWavButton.setBounds (cx, cy, iconW, 28);
    playButton.setBounds (loadWavButton.getRight() + gap, cy, iconW, 28);
    loopToggle.setBounds (static_cast<int> (std::round (playButton.getRight() + gap + eased * infoSlotW)), cy, iconW, 28);

    presetSelector.setBounds (bounds.getRight() - 235, cy, 235, 28);
}
